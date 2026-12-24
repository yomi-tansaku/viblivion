#include "BSHavok/bhkCharacterMovement.h"

#ifdef VIBLIVION

#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkWorld.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <math.h>

namespace bhkCharacterMovement
{
    namespace
    {
        // Tracks visual vertical smoothing for the active player (or ridden horse) controller only.
        // Used for discrete TryStepUpProbe pops and rare fMaxLag catch-ups; normal stair descent
        // glides the physics hull directly as a virtual ramp.
        const bhkCharacterController* s_pCameraStepController = 0;
        float s_fCameraStepOffsetZ = 0.0f;

        // Bounded ABI-safe state table for active virtual downward-ramp glides (all grounded actors).
        // Pointers are only compared as keys (never dereferenced) and cleared on touchdown/miss/teleport.
        // Uses an LRU sequence counter so busy cells with many NPCs never prematurely age out entries.
        struct RampGlideEntry
        {
            const bhkCharacterController* pController;
            float fRemainingGap;
            UInt32 uiLastSeq;
        };
        const int kMaxRampGlideEntries = 32;
        RampGlideEntry s_aRampGlides[kMaxRampGlideEntries];
        UInt32 s_uiGlideSeq = 0;

        RampGlideEntry* FindRampGlide(const bhkCharacterController* apController)
        {
            if (!apController)
                return 0;
            for (int i = 0; i < kMaxRampGlideEntries; i++)
            {
                if (s_aRampGlides[i].pController == apController)
                    return &s_aRampGlides[i];
            }
            return 0;
        }

        void SetRampGlide(const bhkCharacterController* apController, float afRemainingGap)
        {
            if (!apController)
                return;
            if (afRemainingGap <= 0.02f)
            {
                if (RampGlideEntry* pEntry = FindRampGlide(apController))
                {
                    pEntry->pController = 0;
                    pEntry->fRemainingGap = 0.0f;
                    pEntry->uiLastSeq = 0;
                }
                return;
            }
            const UInt32 uiSeq = ++s_uiGlideSeq;
            if (RampGlideEntry* pExisting = FindRampGlide(apController))
            {
                pExisting->fRemainingGap = afRemainingGap;
                pExisting->uiLastSeq = uiSeq;
                return;
            }
            int iSlot = 0;
            UInt32 uiOldestAge = 0;
            bool bHaveCandidate = false;
            for (int i = 0; i < kMaxRampGlideEntries; i++)
            {
                if (!s_aRampGlides[i].pController)
                {
                    iSlot = i;
                    break;
                }
                const UInt32 uiAge = uiSeq - s_aRampGlides[i].uiLastSeq;
                if (!bHaveCandidate || uiAge > uiOldestAge)
                {
                    bHaveCandidate = true;
                    uiOldestAge = uiAge;
                    iSlot = i;
                }
            }
            s_aRampGlides[iSlot].pController = apController;
            s_aRampGlides[iSlot].fRemainingGap = afRemainingGap;
            s_aRampGlides[iSlot].uiLastSeq = uiSeq;
        }

        void ClearRampGlide(const bhkCharacterController* apController)
        {
            SetRampGlide(apController, 0.0f);
        }

        void RecordCameraStepDelta(const bhkCharacterController* apController, float afDeltaZGameUnits)
        {
            if (!apController || apController != s_pCameraStepController)
                return;
            if (fabsf(afDeltaZGameUnits) < 0.25f)
                return;
            // Stepping down (-deltaZ) adds a positive camera offset so the eye glides down smoothly.
            s_fCameraStepOffsetZ -= afDeltaZGameUnits;
            if (s_fCameraStepOffsetZ > 28.0f)
                s_fCameraStepOffsetZ = 28.0f;
            else if (s_fCameraStepOffsetZ < -28.0f)
                s_fCameraStepOffsetZ = -28.0f;
        }

        enum GroundSnapResult
        {
            GSR_MISS = 0,
            GSR_SNAPPED = 1,
            GSR_EDGE_BLOCKED = 2,
        };

        // Solid static/keyframed filter for sweep-based step-up and ground-snap probes.
        // Excludes actors/creatures (L_BIPED, L_CHARCONTROLLER), dynamic clutter/props, water, and triggers.
        bool IsWalkableSweepHit(const hkRootCdPoint& arHit)
        {
            const hkCollidable* pColl = arHit.m_rootCollidableB;
            if (!pColl)
                return false;
            hkRigidBody* pBody = hkGetRigidBody(pColl);
            if (!pBody || pBody->getMotionType() < hkMotion::MOTION_KEYFRAMED)
                return false;
            switch (CFilter(pColl->getCollisionFilterInfo()).GetLayer())
            {
            case L_CLUTTER:
            case L_WEAPON:
            case L_PROJECTILE:
            case L_SPELL:
            case L_BIPED:
            case L_PROPS:
            case L_WATER:
            case L_TRIGGER:
            case L_NONCOLLIDABLE:
            case L_CLOUDTRAP:
            case L_PORTAL:
            case L_CHARCONTROLLER:
            case L_AVOIDBOX:
                return false;
            default:
                return true;
            }
        }

        bool FindClosestWalkableCastHit(const hkAllCdPointCollector& arCollector, const hkVector4& arCastDir,
            float afMaxDot, hkRootCdPoint& arOutHit)
        {
            bool bFound = false;
            float fBestFrac = 2.0f;
            const hkArray<hkRootCdPoint>& rHits = arCollector.getHits();
            for (int i = 0; i < rHits.getSize(); i++)
            {
                const hkRootCdPoint& rHit = rHits[i];
                if (!IsWalkableSweepHit(rHit))
                    continue;
                if (rHit.m_contact.getSeparatingNormal().dot3(arCastDir) >= afMaxDot)
                    continue;
                float fFrac = rHit.m_contact.getDistance();
                if (fFrac < fBestFrac)
                {
                    fBestFrac = fFrac;
                    arOutHit = rHit;
                    bFound = true;
                }
            }
            return bFound;
        }

        // Accepts walkable landing normals directly, or verifies via short local-space downward rays
        // slightly past a rounded capsule/convex corner or stair lip that the surface ahead is a walkable tread.
        bool VerifyLandingFaceWalkable(const hkRootCdPoint& arDropHit, const hkVector4& arHorizDir,
            float afBaseZ, float afStepHeight, float afMaxSlopeCos)
        {
            if (arDropHit.m_contact.getSeparatingNormal()(2) >= afMaxSlopeCos)
                return true;
            const hkCollidable* pColl = arDropHit.m_rootCollidableB;
            hkRigidBody* pBody = pColl ? hkGetRigidBody(pColl) : 0;
            const hkShape* pShape = pColl ? pColl->getShape() : 0;
            if (!pBody || !pShape)
                return false;
            hkVector4 kContactPos = arDropHit.m_contact.getPosition();
            float fMaxRayZ = afBaseZ + afStepHeight + 0.5f;
            // Allow up to 2.5 hk (~17.5 game units) above the contact point so grazing lower down a tall
            // lip/nosing still starts above the tread top while staying far below overhead spiral flights.
            float fLocalRayZ = kContactPos(2) + 2.5f;
            float fRayStartZ = (fLocalRayZ < fMaxRayZ) ? fLocalRayZ : fMaxRayZ;
            hkTransform kTransform = pBody->getTransform();
            static const float kOffsets[2] = { 0.45f, 0.85f };
            for (int i = 0; i < 2; i++)
            {
                hkVector4 kRayFrom = kContactPos;
                kRayFrom(0) += arHorizDir(0) * kOffsets[i];
                kRayFrom(1) += arHorizDir(1) * kOffsets[i];
                kRayFrom(2) = fRayStartZ;
                hkVector4 kRayTo = kRayFrom;
                kRayTo(2) = afBaseZ - 0.1f;
                hkShapeRayCastInput rci;
                rci.m_filterInfo = 0;
                rci.m_rayShapeCollectionFilter = 0;
                rci.m_from.setTransformedInversePos(kTransform, kRayFrom);
                rci.m_to.setTransformedInversePos(kTransform, kRayTo);
                hkShapeRayCastOutput rco;
                rco.m_hitFraction = 1.0f;
                pShape->castRay(rci, rco);
                if (!rco.hasHit())
                    continue;
                hkVector4 kWorldNorm;
                kWorldNorm.setRotatedDir(kTransform.getRotation(), rco.m_normal);
                kWorldNorm.normalize3();
                if (kWorldNorm(2) < 0.0f)
                    kWorldNorm.setNeg4(kWorldNorm);
                float fHitZ = kRayFrom(2) + (kRayTo(2) - kRayFrom(2)) * rco.m_hitFraction;
                if (kWorldNorm(2) >= afMaxSlopeCos && fHitZ > afBaseZ + 0.005f && fHitZ <= afBaseZ + afStepHeight + 0.05f)
                    return true;
            }
            return false;
        }

        // OpenMW-style 3-cast step-up probe (lift -> advance -> drop) using the controller's own shape phantom.
        // Retries once with a short horizontal pullback (up to 0.35 hk, ~2.45 game units) if lifting straight up
        // hits a sloped/overhanging stair nosing or starts embedded in one (never bypasses flat overhead ceilings).
        bool TryStepUpProbe(hkShapePhantom* apPhantom, hkCharacterProxy* apProxy, bhkWorld* apWorld,
            const hkVector4& arStartPos, const hkVector4& arRemainHoriz, float afStepHeight, float afMaxSlopeCos,
            hkVector4& arOutLandingPos, float* apOutAdvanceFrac)
        {
            if (!apPhantom || !apProxy || afStepHeight <= 0.01f)
                return false;
            hkVector4 kHorizDir = arRemainHoriz;
            kHorizDir(2) = 0.0f;
            float fHorizLenSq = kHorizDir.lengthSquared3();
            if (fHorizLenSq < 1e-6f)
                return false;
            float fHorizLen = sqrtf(fHorizLenSq);
            kHorizDir.mul4(1.0f / fHorizLen);

            const float fkeepDist = apProxy->m_keepDistance;
            const float fkeepTol = fkeepDist + apProxy->m_keepContactTolerance;
            hkLinearCastInput castInput;
            castInput.m_startPointTolerance = 0.01f;
            castInput.m_maxExtraPenetration = 0.01f;
            hkAllCdPointCollector castCollector;
            hkAllCdPointCollector startCollector;
            hkVector4 kUpDir;
            kUpDir.set(0.0f, 0.0f, 1.0f, 0.0f);
            hkVector4 kDownDir;
            kDownDir.set(0.0f, 0.0f, -1.0f, 0.0f);
            hkVector4 kBackDir;
            kBackDir.setNeg4(kHorizDir);

            bool bSuccess = false;
            float fOutAdvanceFrac = 1.0f;
            bool bTryPullback = false;
            if (apWorld)
                apWorld->MarkForWrite();

            for (int iLiftAttempt = 0; iLiftAttempt < 2 && !bSuccess; iLiftAttempt++)
            {
                hkVector4 kLiftStart = arStartPos;
                hkVector4 kAdvanceVec = arRemainHoriz;
                float fBackDist = 0.0f;
                if (iLiftAttempt == 1)
                {
                    if (!bTryPullback)
                        break;
                    const float fMaxPullback = 0.35f;
                    hkVector4 kBackTo;
                    kBackTo.setAddMul4(arStartPos, kBackDir, fMaxPullback);
                    castInput.m_to = kBackTo;
                    castCollector.reset();
                    apPhantom->setPositionAndLinearCast(arStartPos, castInput, castCollector, 0);
                    float fBackFrac = 1.0f;
                    hkRootCdPoint kBackHit;
                    if (FindClosestWalkableCastHit(castCollector, kBackDir, -0.1f, kBackHit))
                    {
                        fBackFrac = kBackHit.m_contact.getDistance() - (0.02f / fMaxPullback);
                        if (fBackFrac < 0.0f)
                            fBackFrac = 0.0f;
                    }
                    if (fBackFrac < 0.3f)
                        break;
                    fBackDist = fMaxPullback * fBackFrac;
                    hkVector4 kBackDelta;
                    kBackDelta.setMul4(fBackDist, kBackDir);
                    kLiftStart.setAdd4(arStartPos, kBackDelta);
                    kAdvanceVec.setSub4(arRemainHoriz, kBackDelta);
                }

                float fAdvLenSq = kAdvanceVec.lengthSquared3();
                if (fAdvLenSq < 1e-6f)
                    continue;
                float fAdvLen = sqrtf(fAdvLenSq);

                // 1. Lift up by fStepHeight, stopping cleanly below ceilings/overhangs.
                hkVector4 kLiftTo = kLiftStart;
                kLiftTo(2) += afStepHeight;
                castInput.m_to = kLiftTo;
                castCollector.reset();
                apPhantom->setPositionAndLinearCast(kLiftStart, castInput, castCollector, 0);
                float fLiftFrac = 1.0f;
                hkRootCdPoint kHit;
                bool bHitOverhang = false;
                float fOverhangNormZ = -1.0f;
                if (FindClosestWalkableCastHit(castCollector, kUpDir, -0.1f, kHit))
                {
                    bHitOverhang = true;
                    fOverhangNormZ = kHit.m_contact.getSeparatingNormal()(2);
                    fLiftFrac = kHit.m_contact.getDistance() - (0.05f / afStepHeight);
                    if (fLiftFrac < 0.0f)
                        fLiftFrac = 0.0f;
                }
                float fActualLift = fLiftFrac * afStepHeight;
                if (fActualLift < 0.05f)
                {
                    if (iLiftAttempt == 0 && bHitOverhang && fOverhangNormZ > -0.85f)
                        bTryPullback = true;
                    continue;
                }
                hkVector4 kLiftedPos = kLiftStart;
                kLiftedPos(2) += fActualLift;

                // 2. Advance horizontally along kAdvanceVec; retry with pullback if embedded in a lip.
                hkVector4 kAdvanceTo;
                kAdvanceTo.setAdd4(kLiftedPos, kAdvanceVec);
                castInput.m_to = kAdvanceTo;
                castCollector.reset();
                startCollector.reset();
                apPhantom->setPositionAndLinearCast(kLiftedPos, castInput, castCollector, &startCollector);
                bool bPenetrating = false;
                const hkArray<hkRootCdPoint>& rStartHits = startCollector.getHits();
                for (int i = 0; i < rStartHits.getSize(); i++)
                {
                    if (IsWalkableSweepHit(rStartHits[i]) && rStartHits[i].m_contact.getDistance() < -0.15f)
                    {
                        bPenetrating = true;
                        break;
                    }
                }
                if (bPenetrating)
                {
                    if (iLiftAttempt == 0)
                        bTryPullback = true;
                    continue;
                }
                float fAdvanceFrac = 1.0f;
                if (FindClosestWalkableCastHit(castCollector, kHorizDir, -0.1f, kHit))
                {
                    // Cap pullback at 10% of step length so small high-FPS steps aren't aborted early.
                    float fAdvancePullback = fAdvLen * 0.1f;
                    if (fAdvancePullback > 0.02f)
                        fAdvancePullback = 0.02f;
                    fAdvanceFrac = kHit.m_contact.getDistance() - (fAdvancePullback / fAdvLen);
                    if (fAdvanceFrac < 0.05f)
                    {
                        if (iLiftAttempt == 0 && bHitOverhang && fOverhangNormZ > -0.85f)
                            bTryPullback = true;
                        continue;
                    }
                }
                float fForwardDist = fAdvanceFrac * fAdvLen - fBackDist;
                if (fForwardDist < 0.001f)
                {
                    if (iLiftAttempt == 0 && bHitOverhang && fOverhangNormZ > -0.85f)
                        bTryPullback = true;
                    continue;
                }
                hkVector4 kAdvancedPos;
                kAdvancedPos.setAddMul4(kLiftedPos, kAdvanceVec, fAdvanceFrac);

                // 3. Drop back down to rest at keepDistance above the step tread.
                float fDropDist = fActualLift + fkeepDist;
                hkVector4 kDropTo = kAdvancedPos;
                kDropTo(2) -= fDropDist;
                castInput.m_to = kDropTo;
                castCollector.reset();
                apPhantom->setPositionAndLinearCast(kAdvancedPos, castInput, castCollector, 0);
                if (!FindClosestWalkableCastHit(castCollector, kDownDir, -0.01f, kHit))
                {
                    if (iLiftAttempt == 0 && bHitOverhang && fOverhangNormZ > -0.85f)
                        bTryPullback = true;
                    continue;
                }
                float fDropNormalZ = kHit.m_contact.getSeparatingNormal()(2);
                float fPullback = (fDropNormalZ >= afMaxSlopeCos) ? (fkeepDist / fDropNormalZ) : fkeepDist;
                if (fPullback > fkeepDist * 1.5f)
                    fPullback = fkeepDist * 1.5f;
                float fAdjustedDrop = kHit.m_contact.getDistance() * fDropDist - fPullback;
                if (fAdjustedDrop < 0.0f)
                    fAdjustedDrop = 0.0f;
                arOutLandingPos = kAdvancedPos;
                arOutLandingPos(2) -= fAdjustedDrop;
                if (arOutLandingPos(2) <= arStartPos(2) + 0.003f || arOutLandingPos(2) > arStartPos(2) + afStepHeight + 0.05f)
                    continue;
                if (!VerifyLandingFaceWalkable(kHit, kHorizDir, arStartPos(2), afStepHeight, afMaxSlopeCos))
                {
                    if (iLiftAttempt == 0 && bHitOverhang && fOverhangNormZ > -0.85f)
                        bTryPullback = true;
                    continue;
                }
                fOutAdvanceFrac = fForwardDist / fHorizLen;
                if (fOutAdvanceFrac > 1.0f)
                    fOutAdvanceFrac = 1.0f;
                bSuccess = true;
            }

            apPhantom->setPosition(bSuccess ? arOutLandingPos : arStartPos, fkeepTol);
            if (apWorld)
                apWorld->UnMarkForWrite();
            if (bSuccess && apOutAdvanceFrac)
                *apOutAdvanceFrac = fOutAdvanceFrac;
            return bSuccess;
        }

        GroundSnapResult ComputeRampGlideDrop(const hkVector4& arStartPos, float afRawSnapDrop, float afStepDown,
            float afAllowedDrop, float afMaxLag, hkVector4& arOutSnapPos, float& arOutActualDrop,
            float& arOutRemainingGap)
        {
            if (afRawSnapDrop <= 0.005f)
                return GSR_EDGE_BLOCKED;
            if (afRawSnapDrop > afStepDown + 0.01f)
                return GSR_MISS;
            float fStep = afRawSnapDrop;
            if (fStep > afAllowedDrop)
                fStep = afAllowedDrop;
            if (afRawSnapDrop - fStep > afMaxLag)
                fStep = afRawSnapDrop - afMaxLag;
            // Finish the final ~0.14 game units cleanly so the glide never asymptotes above the tread.
            if (afRawSnapDrop - fStep <= 0.02f)
                fStep = afRawSnapDrop;
            arOutActualDrop = fStep;
            arOutRemainingGap = afRawSnapDrop - fStep;
            arOutSnapPos = arStartPos;
            arOutSnapPos(2) -= fStep;
            return GSR_SNAPPED;
        }

        // OpenMW-style downward ground-snap sweep (sStepSizeDown) turned into a virtual downward ramp:
        // moves the physics hull smoothly down at up to afAllowedDrop (clamped so residual lag never
        // exceeds afMaxLag < afStepDown), and drops cleanly off ledges taller than afStepDown.
        GroundSnapResult TryGroundSnapProbe(hkShapePhantom* apPhantom, hkCharacterProxy* apProxy, bhkWorld* apWorld,
            const hkVector4& arStartPos, float afStepDown, float afMaxSlopeCos, float afAllowedDrop,
            float afMaxLag, hkVector4& arOutSnapPos, float& arOutActualDrop, float& arOutRemainingGap)
        {
            arOutActualDrop = 0.0f;
            arOutRemainingGap = 0.0f;
            if (!apPhantom || !apProxy || afStepDown <= 0.01f)
                return GSR_MISS;
            const float fkeepDist = apProxy->m_keepDistance;
            const float fkeepTol = fkeepDist + apProxy->m_keepContactTolerance;
            const float fDropDist = afStepDown + fkeepDist;
            hkVector4 kDownDir;
            kDownDir.set(0.0f, 0.0f, -1.0f, 0.0f);
            hkVector4 kDropTo = arStartPos;
            kDropTo(2) -= fDropDist;

            hkLinearCastInput castInput;
            castInput.m_startPointTolerance = 0.01f;
            castInput.m_maxExtraPenetration = 0.01f;
            castInput.m_to = kDropTo;
            hkAllCdPointCollector castCollector;

            GroundSnapResult eResult = GSR_MISS;
            if (apWorld)
                apWorld->MarkForWrite();

            apPhantom->setPositionAndLinearCast(arStartPos, castInput, castCollector, 0);
            hkRootCdPoint kHit;
            if (FindClosestWalkableCastHit(castCollector, kDownDir, -0.01f, kHit))
            {
                float fNormalZ = kHit.m_contact.getSeparatingNormal()(2);
                float fHitDist = kHit.m_contact.getDistance() * fDropDist;
                if (fNormalZ >= afMaxSlopeCos)
                {
                    float fSnapDrop = fHitDist - (fkeepDist / fNormalZ);
                    if (fSnapDrop > 0.005f && fSnapDrop <= afStepDown + 0.01f)
                    {
                        eResult = ComputeRampGlideDrop(arStartPos, fSnapDrop, afStepDown, afAllowedDrop,
                            afMaxLag, arOutSnapPos, arOutActualDrop, arOutRemainingGap);
                    }
                    else if (fHitDist <= fkeepDist + 0.15f)
                    {
                        eResult = GSR_EDGE_BLOCKED;
                    }
                }
                else
                {
                    // Closest hit is a curved/conical tread lip (fNormalZ < afMaxSlopeCos).
                    // Reuse castCollector to check whether a walkable lower tread also lies within fDropDist
                    // (distinguishing stair descent from a steep cliff) so rounded hulls snap down smoothly too.
                    bool bHasWalkableBelow = false;
                    float fMaxWalkableDrop = afStepDown + 0.01f;
                    const hkArray<hkRootCdPoint>& rHits = castCollector.getHits();
                    for (int i = 0; i < rHits.getSize(); i++)
                    {
                        const hkRootCdPoint& rCandidate = rHits[i];
                        if (!IsWalkableSweepHit(rCandidate))
                            continue;
                        float fCandNormZ = rCandidate.m_contact.getSeparatingNormal()(2);
                        if (fCandNormZ >= afMaxSlopeCos)
                        {
                            float fCandDrop = rCandidate.m_contact.getDistance() * fDropDist - (fkeepDist / fCandNormZ);
                            if (fCandDrop <= afStepDown + 0.01f)
                            {
                                bHasWalkableBelow = true;
                                if (fCandDrop >= 0.0f && fCandDrop < fMaxWalkableDrop)
                                    fMaxWalkableDrop = fCandDrop;
                            }
                        }
                    }
                    if (bHasWalkableBelow)
                    {
                        float fSnapDrop = fHitDist - fkeepDist;
                        if (fSnapDrop > fMaxWalkableDrop)
                            fSnapDrop = fMaxWalkableDrop;
                        if (fSnapDrop > 0.005f && fSnapDrop <= afStepDown + 0.01f)
                        {
                            eResult = ComputeRampGlideDrop(arStartPos, fSnapDrop, afStepDown, afAllowedDrop,
                                afMaxLag, arOutSnapPos, arOutActualDrop, arOutRemainingGap);
                        }
                        else
                        {
                            eResult = GSR_EDGE_BLOCKED;
                        }
                    }
                    else if (fHitDist <= fkeepDist + 0.15f)
                    {
                        // Curved/conical hull is still grazing an upper stair-tread lip or steep face right underneath;
                        // do not snap through it and do not prematurely force HK_CHARACTER_IN_AIR.
                        eResult = GSR_EDGE_BLOCKED;
                    }
                }
            }

            apPhantom->setPosition(eResult == GSR_SNAPPED ? arOutSnapPos : arStartPos, fkeepTol);
            if (apWorld)
                apWorld->UnMarkForWrite();
            return eResult;
        }
    }  // namespace

    bool IsActivePush(float afVelocityTime, const hkVector4& arVelocityMod)
    {
        // fKnockbackTime defaults to 1.0s and decays linearly, so gating by current push speed (> 0.5 hk/s)
        // avoids fighting knockback while restoring stair handling once the shove fades out.
        return afVelocityTime > 0.0f
            && (afVelocityTime * afVelocityTime * arVelocityMod.lengthSquared3()) > 0.25f;
    }

    bool FlattenWallConstraint(hkSurfaceConstraintInfo* apConstraint, float afSurfaceVerticalComponent)
    {
        float fplaneW = apConstraint->m_plane(3);
        apConstraint->m_plane(2) = 0.0f;
        if (apConstraint->m_plane.lengthSquared3() > 1e-6f)
            apConstraint->m_plane.normalize3();
        apConstraint->m_plane(3) = fplaneW;
        return afSurfaceVerticalComponent < 0.20000000298023224f;
    }

    void AdjustStepConstraint(hkCharacterProxy* apProxy, const hkRootCdPoint& arPoint, hkRigidBody* apBody,
        hkSurfaceConstraintInfo* apConstraint, hkVector4& arTempSupportNormal, const hkVector4& arOutVelocity,
        UInt32 aiFlags, bool abCheckSupport, bool abNoFriction, bool abActivePush, hkCharacterStateType aeState,
        bool abJumping, bool abUseZ)
    {
        float fpenetration = 0.0f;
        if (!abCheckSupport && apProxy)
        {
            // extractSurfaceConstraintInfo already clamped negative m_plane(3) to 0 and added
            // outward recovery velocity along the riser normal; read raw distance from arPoint instead.
            float frawPlaneDist = arPoint.m_contact.getDistance() - apProxy->m_keepDistance;
            if (frawPlaneDist < -HK_REAL_EPSILON)
            {
                fpenetration = -frawPlaneDist;
                if (fpenetration > 1.0f)
                    fpenetration = 1.0f;
                if (apBody && apBody->getMotionType() == hkMotion::MOTION_FIXED)
                    apConstraint->m_velocity.setZero4();
            }
        }
        if ((aiFlags & 8) != 0)
        {
            arTempSupportNormal(2) = 1.0f;
            arTempSupportNormal.normalize3();
            // During Integrate, tilt the step plane upward (preserving plane distance w) instead of
            // flattening it into a vertical wall, and apply only penetration-proportional lift (no +1.5f hop)
            // so stairs remain climbable smoothly without sideways deflection while TryStepUpProbe handles tall risers.
            // Only tilt/lift opposing risers (not trailing tread lips when descending stairs), and skip while
            // being pushed by damage/traps/explosions so knockback isn't deflected upward.
            hkVector4 kMoveHoriz = arOutVelocity;
            kMoveHoriz(2) = 0.0f;
            const bool bOpposingRiser = (kMoveHoriz.lengthSquared3() < 1e-6f)
                || (arPoint.m_contact.getSeparatingNormal().dot3(kMoveHoriz) < 0.0f);
            if (!abCheckSupport && !abActivePush && bOpposingRiser
                && aeState == HK_CHARACTER_ON_GROUND && !abJumping && !abUseZ)
            {
                float fplaneW = apConstraint->m_plane(3);
                apConstraint->m_plane = arTempSupportNormal;
                apConstraint->m_plane(3) = fplaneW;
                if (fpenetration > 0.0f)
                    apConstraint->m_velocity(2) += fpenetration * 5.0f;
            }
        }
        else
        {
            arTempSupportNormal(2) = 1.0f;
            arTempSupportNormal.normalize3();
            if (!abNoFriction)
                apConstraint->m_extraDownStaticFriction = 5.770000457763672f;
        }
    }

    void ApplyPostIntegrateFixes(bhkCharacterController& arController, hkCharacterProxy* apProxy,
        hkShapePhantom* apPhantom, bhkWorld* apWorld, const hkVector4& arPreIntPos, const hkVector4& arPreIntVel,
        hkVector4& arVelocity, float afDeltaTime, float afStepHeight, float afMaxSlope, bool abWasOnGround,
        bool abSupported, bool abStill, bool abSlowSolve, bool abOnElevator)
    {
        if (!apProxy)
            return;
        const bool bBeingPushed = IsActivePush(arController.fVelocityTime, arController.VelocityMod);

        // Prevent air control from sliding upward along steep unwalkable walls/cliffs while
        // still letting floor landings stop cleanly at 0.0f (do not restore negative fall speed).
        if (!bBeingPushed && arController.GetState() == HK_CHARACTER_IN_AIR && !arController.QUseZ()
            && !arController.QIsSwimming() && !arController.QIsFlying() && !abOnElevator)
        {
            hkVector4 vPost = apProxy->getLinearVelocity();
            const float fMaxUpZ = (arPreIntVel(2) > 0.0f) ? arPreIntVel(2) : 0.0f;
            if (vPost(2) > fMaxUpZ)
            {
                vPost(2) = fMaxUpZ;
                apProxy->setLinearVelocity(vPost);
                arVelocity(2) = vPost(2);
            }
            // Fire fall damage when slamming onto a slope/floor that drops vertical speed below
            // QJumpFallVelocityMin() without yet setting SUPPORT (e.g., SLIDING steep terrain).
            const float fFallVelMin = bhkCharacterController::QJumpFallVelocityMin();
            if (!abSupported && arController.fDamageTime > 0.0f && -arPreIntVel(2) >= fFallVelMin && -vPost(2) < fFallVelMin)
            {
                const hkArray<hkRootCdPoint>& rManifold = apProxy->getManifold();
                for (int i = 0; i < rManifold.getSize(); i++)
                {
                    const hkRootCdPoint& rPt = rManifold[i];
                    if (IsWalkableSweepHit(rPt) && rPt.m_contact.getSeparatingNormal()(2) >= 0.35f)
                    {
                        arController.SetHitDamage(true);
                        break;
                    }
                }
            }
        }

        // Skip step-up and ground-snap probes while swimming, flying, jumping, on keyframed elevators,
        // or being pushed by damage/traps/explosions (VelocityMod / fVelocityTime).
        if (!apPhantom || abSlowSolve || bBeingPushed
            || !abWasOnGround || arController.GetState() != HK_CHARACTER_ON_GROUND
            || arController.GetFlag(bhkCharacterController::JUMPING) || arController.QUseZ()
            || arController.QIsSwimming() || arController.QIsFlying() || abOnElevator)
        {
            ClearRampGlide(&arController);
            return;
        }

        const bool bWasRampGliding = IsRampGliding(&arController);
        hkVector4 kPostIntPos = apProxy->getPosition();
        hkVector4 kActualHoriz;
        kActualHoriz.setSub4(kPostIntPos, arPreIntPos);
        kActualHoriz(2) = 0.0f;
        const float fActualHorizMoved = sqrtf(kActualHoriz.lengthSquared3());
        bool bSteppedUp = false;
        if (!abStill)
        {
            hkVector4 kDesiredHoriz;
            kDesiredHoriz.setMul4(afDeltaTime, arPreIntVel);
            kDesiredHoriz(2) = 0.0f;
            float fDesiredLenSq = kDesiredHoriz.lengthSquared3();
            if (fDesiredLenSq > 1e-5f)
            {
                // Measure forward progress along kDesiredDir (not total speed squared) so diagonal/perpendicular
                // stair crossings and slight bottom-curb bevel slowdowns reliably wake up TryStepUpProbe.
                float fDesiredLen = sqrtf(fDesiredLenSq);
                hkVector4 kDesiredDir;
                kDesiredDir.setMul4(1.0f / fDesiredLen, kDesiredHoriz);
                float fForwardProgress = kActualHoriz.dot3(kDesiredDir);
                hkVector4 kRemainHoriz;
                kRemainHoriz.setSub4(kDesiredHoriz, kActualHoriz);
                kRemainHoriz(2) = 0.0f;
                if (fForwardProgress < fDesiredLen * 0.95f
                    && kRemainHoriz.dot3(kDesiredDir) > 0.0f && kRemainHoriz.lengthSquared3() > 1e-5f)
                {
                    // Check for a steep opposing riser normal in the manifold directly (do not let upward
                    // bevel ride-up trick a slope guard into skipping TryStepUpProbe on curbs/shallow steps).
                    bool bBlockedBySteepContact = false;
                    const hkArray<hkRootCdPoint>& rManifold = apProxy->getManifold();
                    for (int i = 0; i < rManifold.getSize(); i++)
                    {
                        const hkRootCdPoint& rPt = rManifold[i];
                        if (!IsWalkableSweepHit(rPt))
                            continue;
                        const hkVector4& rNorm = rPt.m_contact.getSeparatingNormal();
                        if (rNorm(2) >= -0.75f && rNorm(2) < afMaxSlope && rNorm.dot3(kDesiredDir) < -0.15f)
                        {
                            bBlockedBySteepContact = true;
                            break;
                        }
                    }
                    if (bBlockedBySteepContact)
                    {
                        // Allow up to 2 bounded step-up iterations per sub-step for fast travel across
                        // long staircases (e.g., 30 FPS / horses), capping combined vertical gain at 1.5x fStepHeight.
                        hkVector4 kCurPos = kPostIntPos;
                        hkVector4 kIterRemain = kRemainHoriz;
                        const float fBaseZ = kPostIntPos(2);
                        const float fMaxTotalRise = afStepHeight * 1.5f;
                        for (int iStepIter = 0; iStepIter < 2; iStepIter++)
                        {
                            float fIterStepHeight = afStepHeight;
                            if (iStepIter > 0)
                            {
                                float fRiseBudget = fMaxTotalRise - (kCurPos(2) - fBaseZ);
                                if (fRiseBudget <= 0.05f)
                                    break;
                                if (fRiseBudget < fIterStepHeight)
                                    fIterStepHeight = fRiseBudget;
                            }
                            hkVector4 kStepLanding;
                            float fAdvanceFrac = 1.0f;
                            if (!TryStepUpProbe(apPhantom, apProxy, apWorld, kCurPos, kIterRemain,
                                    fIterStepHeight, afMaxSlope, kStepLanding, &fAdvanceFrac))
                                break;
                            hkVector4 kConsumed;
                            kConsumed.setSub4(kStepLanding, kCurPos);
                            kConsumed(2) = 0.0f;
                            kCurPos = kStepLanding;
                            bSteppedUp = true;
                            if (fAdvanceFrac >= 0.99f)
                                break;
                            kIterRemain.sub4(kConsumed);
                            kIterRemain(2) = 0.0f;
                            if (kIterRemain.dot3(kDesiredDir) <= 0.0f || kIterRemain.lengthSquared3() <= 1e-5f)
                                break;
                        }
                        if (bSteppedUp)
                        {
                            ClearRampGlide(&arController);
                            RecordCameraStepDelta(&arController, (kCurPos(2) - fBaseZ) * 6.999040126800537f);
                            kPostIntPos = kCurPos;
                            apProxy->m_oldDisplacement.setZero4();
                            hkVector4 vRestore = arPreIntVel;
                            if (vRestore(2) < 0.0f)
                                vRestore(2) = 0.0f;
                            apProxy->setLinearVelocity(vRestore);
                            arVelocity = vRestore;
                            arController.SetSupported(true);
                            arController.SetCanJump(true);
                        }
                    }
                }
            }
        }

        // Virtual downward-ramp glide: skip when stationary and already grounded (no active glide) so
        // stopping on a ramp or stair never sinks/jitters. While moving down stairs, glide the physics
        // hull itself along a ~49-deg speed-proportional slope (lag capped at 0.65x fStepDown so long
        // steep stairs can never trigger a false GSR_MISS), matching the ramp-like feel of climbing up.
        if (!bSteppedUp && apProxy->getLinearVelocity()(2) <= 0.0f && !(abStill && abSupported && !bWasRampGliding))
        {
            float fStepDown = afStepHeight;
            if (fStepDown > 4.5f)
                fStepDown = 4.5f;
            const float fDt = (afDeltaTime > 0.0f && afDeltaTime < 0.05f) ? afDeltaTime : (1.0f / 60.0f);
            const float fMaxLag = fStepDown * 0.65f;
            float fAllowedDrop = fStepDown;
            if (!abStill)
            {
                const float fRampDrop = fActualHorizMoved * 1.15f;
                const float fFloorDrop = 12.0f * fDt;
                fAllowedDrop = (fRampDrop > fFloorDrop) ? fRampDrop : fFloorDrop;
            }
            else if (afDeltaTime > 0.0f && afDeltaTime < 0.05f)
            {
                const float fFrames60 = afDeltaTime * 60.0f;
                const float fFloorDrop = 12.0f * afDeltaTime;
                fAllowedDrop = 0.5f * fFrames60;
                if (fAllowedDrop < fFloorDrop)
                    fAllowedDrop = fFloorDrop;
            }
            hkVector4 kSnapPos;
            float fActualDrop = 0.0f;
            float fRemainingGap = 0.0f;
            GroundSnapResult eSnap = TryGroundSnapProbe(apPhantom, apProxy, apWorld, kPostIntPos,
                fStepDown, afMaxSlope, fAllowedDrop, fMaxLag, kSnapPos, fActualDrop, fRemainingGap);
            if (eSnap == GSR_SNAPPED)
            {
                SetRampGlide(&arController, fRemainingGap);
                // Only apply camera offset smoothing if fMaxLag forced an abrupt catch-up beyond the ramp glide.
                if (fActualDrop > fAllowedDrop + 0.05f)
                    RecordCameraStepDelta(&arController, -(fActualDrop - fAllowedDrop) * 6.999040126800537f);
                apProxy->m_oldDisplacement.setZero4();
                hkVector4 vPost = apProxy->getLinearVelocity();
                if (vPost(2) < 0.0f)
                    vPost(2) = 0.0f;
                apProxy->setLinearVelocity(vPost);
                arVelocity = vPost;
                arController.SetSupported(true);
                arController.SetCanJump(true);
            }
            else if (eSnap == GSR_EDGE_BLOCKED)
            {
                ClearRampGlide(&arController);
            }
            else if (eSnap == GSR_MISS && !abSupported)
            {
                ClearRampGlide(&arController);
                // Clear SUPPORT/SUPPORT2 for post-Move readers (e.g., Actor.cpp) and transition
                // to HK_CHARACTER_IN_AIR immediately; Move() resets SUPPORT2 and overwrites SUPPORT
                // at the start of the next sub-step, so clearing the flags alone would be ignored.
                arController.SetSupported2(false);
                arController.SetSupported(false);
                arController.eWantState = HK_CHARACTER_IN_AIR;
                arController.UpdateState();
            }
        }
        else if (bSteppedUp || (abSupported && apProxy->getLinearVelocity()(2) > 0.0f))
        {
            ClearRampGlide(&arController);
        }
    }

    bool IsRampGliding(const bhkCharacterController* apController)
    {
        RampGlideEntry* pEntry = FindRampGlide(apController);
        return pEntry && pEntry->fRemainingGap > 0.02f;
    }

    void ResetCameraStepOffset(const bhkCharacterController* apController)
    {
        if (apController)
            ClearRampGlide(apController);
        else
        {
            for (int i = 0; i < kMaxRampGlideEntries; i++)
            {
                s_aRampGlides[i].pController = 0;
                s_aRampGlides[i].fRemainingGap = 0.0f;
                s_aRampGlides[i].uiLastSeq = 0;
            }
        }
        if (!apController || apController == s_pCameraStepController)
            s_fCameraStepOffsetZ = 0.0f;
    }

    float UpdateCameraStepOffset(const bhkCharacterController* apController, float afDeltaTime, bool abReset)
    {
        if (apController != s_pCameraStepController)
        {
            s_pCameraStepController = apController;
            s_fCameraStepOffsetZ = 0.0f;
            return 0.0f;
        }
        if (abReset || !apController || afDeltaTime <= 0.0f || afDeltaTime > 0.1f)
        {
            s_fCameraStepOffsetZ = 0.0f;
            return 0.0f;
        }
        if (fabsf(s_fCameraStepOffsetZ) < 0.05f)
        {
            s_fCameraStepOffsetZ = 0.0f;
            return 0.0f;
        }
        // Smooth exponential decay (half-life ~0.043s) turns discrete stair snaps into a ramp-like glide
        // identically across 30, 60, 120, and 240 FPS without lagging or detaching the physics hull.
        s_fCameraStepOffsetZ *= expf(-16.0f * afDeltaTime);
        if (fabsf(s_fCameraStepOffsetZ) < 0.05f)
            s_fCameraStepOffsetZ = 0.0f;
        return s_fCameraStepOffsetZ;
    }
}  // namespace bhkCharacterMovement

#endif  // VIBLIVION
