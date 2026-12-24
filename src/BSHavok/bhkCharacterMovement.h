#pragma once

#ifdef VIBLIVION

#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
#include "Types.h"

class bhkCharacterController;
class bhkWorld;
class hkCharacterProxy;
class hkRigidBody;
class hkShapePhantom;
class hkVector4;
struct hkRootCdPoint;
struct hkSurfaceConstraintInfo;

namespace bhkCharacterMovement
{
    // True while meaningful external knockback/push (damage, traps, explosions, heavy NPC shoves) is active.
    bool IsActivePush(float afVelocityTime, const hkVector4& arVelocityMod);

    // Flattens an unwalkable grounded wall constraint plane in place (preserving plane distance w)
    // so hkSimplexSolver does not accumulate redundant slanted+vertical plane pairs.
    // Returns true if the caller should skip counting this contact as invalid (n.z < 0.2f).
    bool FlattenWallConstraint(hkSurfaceConstraintInfo* apConstraint, float afSurfaceVerticalComponent);

    // Adjusts a NotStep == false stair/step contact constraint using un-clamped penetration depth
    // from arPoint (extractSurfaceConstraintInfo already clamped m_plane(3) to 0 and added outward
    // recovery velocity along the riser normal).
    void AdjustStepConstraint(hkCharacterProxy* apProxy, const hkRootCdPoint& arPoint, hkRigidBody* apBody,
        hkSurfaceConstraintInfo* apConstraint, hkVector4& arTempSupportNormal, const hkVector4& arOutVelocity,
        UInt32 aiFlags, bool abCheckSupport, bool abNoFriction, bool abActivePush, hkCharacterStateType aeState,
        bool abJumping, bool abUseZ);

    // Runs post-Integrate airborne clamps, steep-slope fall-damage impact detection, the bounded
    // 2-iteration OpenMW-style step-up probe, and the downward ground-snap/ledge-release sweep.
    void ApplyPostIntegrateFixes(bhkCharacterController& arController, hkCharacterProxy* apProxy,
        hkShapePhantom* apPhantom, bhkWorld* apWorld, const hkVector4& arPreIntPos, const hkVector4& arPreIntVel,
        hkVector4& arVelocity, float afDeltaTime, float afStepHeight, float afMaxSlope, bool abWasOnGround,
        bool abSupported, bool abStill, bool abSlowSolve, bool abOnElevator);

    // True while apController is smoothly descending a virtual ramp between stair treads (keeps
    // ON_GROUND active past m_keepContactTolerance without flickering into HK_CHARACTER_IN_AIR).
    bool IsRampGliding(const bhkCharacterController* apController);

    // Clears any pending player camera vertical step-smoothing offset and virtual ramp-glide state
    // (e.g., on teleport, load, or death).
    void ResetCameraStepOffset(const bhkCharacterController* apController = 0);

    // Decays and returns the player camera vertical step-smoothing offset in game units so instant
    // physics step-downs/step-ups glide smoothly like a ramp while keeping physics snapped to the tread.
    float UpdateCameraStepOffset(const bhkCharacterController* apController, float afDeltaTime, bool abReset);
}  // namespace bhkCharacterMovement

#endif  // VIBLIVION
