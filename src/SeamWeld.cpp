// Runtime descending vertex-normal seam welding for NPC and player body parts.
#include "SeamWeld.h"
#ifdef VIBLIVION

#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "RenderThread.h"
#include "TESShared/TESObjectREFR.h"
#include <math.h>
#include <stdint.h>
#include <string.h>
#include <vector>

namespace
{
enum SeamTier
{
    SEAM_HEAD = 0,
    SEAM_UPPER_BODY,
    SEAM_ARMS,
    SEAM_HAND,
    SEAM_LOWER_BODY,
    SEAM_FOOT,
    SEAM_TIER_COUNT
};

static inline NiPoint3 SeamMinPt(const NiPoint3& arA, const NiPoint3& arB)
{
    return NiPoint3(arA.x < arB.x ? arA.x : arB.x, arA.y < arB.y ? arA.y : arB.y, arA.z < arB.z ? arA.z : arB.z);
}

static inline NiPoint3 SeamMaxPt(const NiPoint3& arA, const NiPoint3& arB)
{
    return NiPoint3(arA.x > arB.x ? arA.x : arB.x, arA.y > arB.y ? arA.y : arB.y, arA.z > arB.z ? arA.z : arB.z);
}

static inline bool SeamPointInBox(const NiPoint3& arP, const NiPoint3& arMin, const NiPoint3& arMax)
{
    return arP.x >= arMin.x && arP.x <= arMax.x && arP.y >= arMin.y && arP.y <= arMax.y && arP.z >= arMin.z &&
           arP.z <= arMax.z;
}

static NiPoint3 SeamRotateMinimalArc(const NiPoint3& arFrom, const NiPoint3& arTo, const NiPoint3& arVec)
{
    float fDot = arFrom.Dot(arTo);
    if (fDot >= 0.99999f)
        return arVec;
    if (fDot <= -0.99999f)
    {
        NiPoint3 kAxis = (fabsf(arFrom.x) < 0.9f ? NiPoint3::UNIT_X : NiPoint3::UNIT_Y).Cross(arFrom);
        if (kAxis.Unitize() == 0.0f)
            return arVec;
        return kAxis * (2.0f * kAxis.Dot(arVec)) - arVec;
    }
    NiPoint3 kC = arFrom.Cross(arTo);
    float fS = 1.0f + fDot;
    float fInv = 1.0f / sqrtf(fS * fS + kC.SqrLength());
    float qw = fS * fInv;
    NiPoint3 qv(kC.x * fInv, kC.y * fInv, kC.z * fInv);
    NiPoint3 t = qv.Cross(arVec) * 2.0f;
    return arVec + t * qw + qv.Cross(t);
}

static NiTransform SeamGetTransformToRoot(const NiAVObject* apObj, const NiAVObject* apRoot)
{
    NiTransform kOut;
    kOut.MakeIdentity();
    const NiAVObject* pCur = apObj;
    int iDepth = 0;
    while (pCur && pCur != apRoot && iDepth < 128)
    {
        kOut = pCur->GetLocalTransform() * kOut;
        pCur = pCur->GetParent();
        ++iDepth;
    }
    if (pCur != apRoot)
        return apObj->GetWorldTransform();
    return kOut;
}

struct SeamBox
{
    NiPoint3 kMin;
    NiPoint3 kMax;
};

struct SeamBoneMat
{
    UInt32 uiBone;
    float m[3][3];
};

struct SeamWriteEntry
{
    UInt32 uiVert;
    NiPoint3 kNewBind;
};

struct SeamGridEntry
{
    int ix;
    int iy;
    int iz;
    int iMesh;
    UInt32 uiVert;
    int iNext;
};

struct SeamEdgeEntry
{
    UInt32 uiA;
    UInt32 uiB;
    UInt8 ucCount;
    int iNext;
};

struct SeamMatAccum
{
    float m[3][3];
};

struct SeamScratch
{
    std::vector<float> vWeightSum;
    std::vector<UInt32> vFallbackVerts;
    std::vector<SeamMatAccum> vAccum;
    std::vector<SeamGridEntry> vEntries;
    std::vector<int> vHeads;
    std::vector<int> vHits;
    std::vector<UInt32> vKeptTris;
    std::vector<int> vCanon;
    std::vector<UInt8> vCanonBnd;
    std::vector<SeamEdgeEntry> vEdges;
    std::vector<int> vEdgeHeads;
};

struct SeamMeshPose
{
    NiTriBasedGeom* pGeom;
    const NiPoint3* pBindNorms;
    bool bSkinned;
    bool bHasBoundary;
    std::vector<NiPoint3> vPos;
    std::vector<SeamBoneMat> vBoneMats;
    NiMatrix3 kFallbackScaled;
    std::vector<SeamBox> vOverlapBoxes;
    std::vector<int> vLinearIdx;
    std::vector<NiMatrix3> vBindLinear;
    std::vector<NiPoint3> vNorm;
    std::vector<UInt8> vHasNorm;
    std::vector<UInt8> vIsBoundary;
    std::vector<SeamWriteEntry> vDirtyWrites;
    NiPoint3 kMin;
    NiPoint3 kMax;

    SeamMeshPose()
        : pGeom(0), pBindNorms(0), bSkinned(false), bHasBoundary(false), kFallbackScaled(NiMatrix3::ZERO),
          kMin(NiPoint3::ZERO), kMax(NiPoint3::ZERO)
    {}
};

static inline bool SeamIsFinite(const NiPoint3& arV)
{
    return (arV.x - arV.x) == 0.0f && (arV.y - arV.y) == 0.0f && (arV.z - arV.z) == 0.0f;
}

static inline bool SeamGetLinearMatrix(const SeamMeshPose& arPose, UInt32 uiVert, int& arSlot, const NiMatrix3*& arpMat)
{
    if (!arPose.bSkinned)
    {
        if (uiVert >= arPose.vHasNorm.size())
            return false;
        arSlot = (int)uiVert;
        arpMat = &arPose.kFallbackScaled;
        return true;
    }
    int iSlot = arPose.vLinearIdx[uiVert];
    if (iSlot < 0 || (size_t)iSlot >= arPose.vBindLinear.size())
        return false;
    arSlot = iSlot;
    arpMat = &arPose.vBindLinear[iSlot];
    return true;
}

static bool SeamGetPosedNormal(SeamMeshPose& arPose, UInt32 uiVert, NiPoint3& arOut)
{
    int iSlot = -1;
    const NiMatrix3* pMat = 0;
    if (!SeamGetLinearMatrix(arPose, uiVert, iSlot, pMat))
        return false;
    if (!arPose.vHasNorm[iSlot])
    {
        NiMatrix3 kInv;
        if (!pMat->Inverse(kInv))
        {
            arPose.vHasNorm[iSlot] = 2;
            return false;
        }
        NiPoint3 kN = kInv.Transpose() * arPose.pBindNorms[uiVert];
        if (kN.Unitize() == 0.0f || !SeamIsFinite(kN))
        {
            arPose.vHasNorm[iSlot] = 2;
            return false;
        }
        arPose.vNorm[iSlot] = kN;
        arPose.vHasNorm[iSlot] = 1;
    }
    if (arPose.vHasNorm[iSlot] != 1)
        return false;
    arOut = arPose.vNorm[iSlot];
    return true;
}

static inline void SeamReadMatrix3(const NiMatrix3& arSrc, float aDst[3][3])
{
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            aDst[r][c] = arSrc.GetEntry(r, c);
}

static bool SeamBuildMeshPositions(NiTriBasedGeom* apGeom, const NiAVObject* apRoot, SeamMeshPose& arOut,
                                   SeamScratch& arScratch)
{
    NiGeometryData* pData = apGeom ? apGeom->GetModelData() : 0;
    if (!pData)
        return false;
    const UInt32 uiVerts = pData->GetVertexCount();
    const NiPoint3* pVerts = pData->GetVertices();
    const NiPoint3* pNorms = pData->GetNormals();
    if (!uiVerts || !pVerts || !pNorms)
        return false;

    arOut.pGeom = apGeom;
    arOut.pBindNorms = pNorms;
    arOut.vPos.resize(uiVerts);
    arOut.vBoneMats.clear();
    arOut.vOverlapBoxes.clear();
    arOut.vLinearIdx.clear();
    arOut.vBindLinear.clear();
    arOut.vNorm.clear();
    arOut.vHasNorm.clear();
    arOut.bHasBoundary = false;
    arOut.vIsBoundary.clear();
    arOut.vDirtyWrites.clear();

    NiSkinInstance* pSkin = apGeom->GetSkinInstance();
    NiSkinData* pSkinData = pSkin ? pSkin->GetSkinData() : 0;
    NiAVObject* const* ppBones = pSkin ? pSkin->GetBones() : 0;

    if (pSkinData && ppBones && pSkinData->GetBoneCount() && pSkinData->GetBoneData())
    {
        arOut.bSkinned = true;
        arOut.vPos.assign(uiVerts, NiPoint3::ZERO);
        arScratch.vWeightSum.assign(uiVerts, 0.0f);
        const UInt32 uiBones = pSkinData->GetBoneCount();
        const NiSkinData::BoneData* pBoneData = pSkinData->GetBoneData();
        arOut.vBoneMats.reserve(uiBones);
        for (UInt32 b = 0; b < uiBones; b++)
        {
            if (!ppBones[b] || !pBoneData[b].m_usVerts || !pBoneData[b].m_pkBoneVertData)
                continue;
            NiTransform kSkinToRoot = SeamGetTransformToRoot(ppBones[b], apRoot) * pBoneData[b].m_kSkinToBone;
            NiMatrix3 kScaledRot = kSkinToRoot.m_Rotate * kSkinToRoot.m_fScale;
            SeamBoneMat kBM;
            kBM.uiBone = b;
            SeamReadMatrix3(kScaledRot, kBM.m);
            arOut.vBoneMats.push_back(kBM);

            const float(*m)[3] = kBM.m;
            const NiPoint3& kT = kSkinToRoot.m_Translate;
            const NiSkinData::BoneVertData* pBVD = pBoneData[b].m_pkBoneVertData;
            for (UInt32 j = 0; j < pBoneData[b].m_usVerts; j++)
            {
                UInt32 v = pBVD[j].m_usVert;
                if (v >= uiVerts)
                    continue;
                float fW = pBVD[j].m_fWeight;
                const NiPoint3& kV = pVerts[v];
                NiPoint3& kOut = arOut.vPos[v];
                kOut.x += (m[0][0] * kV.x + m[0][1] * kV.y + m[0][2] * kV.z + kT.x) * fW;
                kOut.y += (m[1][0] * kV.x + m[1][1] * kV.y + m[1][2] * kV.z + kT.y) * fW;
                kOut.z += (m[2][0] * kV.x + m[2][1] * kV.y + m[2][2] * kV.z + kT.z) * fW;
                arScratch.vWeightSum[v] += fW;
            }
        }
        NiTransform kFallback = SeamGetTransformToRoot(apGeom, apRoot);
        arOut.kFallbackScaled = kFallback.m_Rotate * kFallback.m_fScale;
        float fb[3][3];
        SeamReadMatrix3(arOut.kFallbackScaled, fb);
        const NiPoint3& kFT = kFallback.m_Translate;
        arOut.vLinearIdx.assign(uiVerts, -1);
        for (UInt32 v = 0; v < uiVerts; v++)
        {
            if (arScratch.vWeightSum[v] <= 1e-6f)
            {
                const NiPoint3& kV = pVerts[v];
                arOut.vPos[v].x = fb[0][0] * kV.x + fb[0][1] * kV.y + fb[0][2] * kV.z + kFT.x;
                arOut.vPos[v].y = fb[1][0] * kV.x + fb[1][1] * kV.y + fb[1][2] * kV.z + kFT.y;
                arOut.vPos[v].z = fb[2][0] * kV.x + fb[2][1] * kV.y + fb[2][2] * kV.z + kFT.z;
                arOut.vLinearIdx[v] = -2;
            }
        }
    }
    else
    {
        arOut.bSkinned = false;
        NiTransform kToRoot = SeamGetTransformToRoot(apGeom, apRoot);
        arOut.kFallbackScaled = kToRoot.m_Rotate * kToRoot.m_fScale;
        float m[3][3];
        SeamReadMatrix3(arOut.kFallbackScaled, m);
        const NiPoint3& kT = kToRoot.m_Translate;
        for (UInt32 v = 0; v < uiVerts; v++)
        {
            const NiPoint3& kV = pVerts[v];
            arOut.vPos[v].x = m[0][0] * kV.x + m[0][1] * kV.y + m[0][2] * kV.z + kT.x;
            arOut.vPos[v].y = m[1][0] * kV.x + m[1][1] * kV.y + m[1][2] * kV.z + kT.y;
            arOut.vPos[v].z = m[2][0] * kV.x + m[2][1] * kV.y + m[2][2] * kV.z + kT.z;
        }
    }

    arOut.kMin = arOut.vPos[0];
    arOut.kMax = arOut.vPos[0];
    for (UInt32 v = 1; v < uiVerts; v++)
    {
        arOut.kMin = SeamMinPt(arOut.kMin, arOut.vPos[v]);
        arOut.kMax = SeamMaxPt(arOut.kMax, arOut.vPos[v]);
    }
    return true;
}

static bool SeamPointInAnyBox(const NiPoint3& arP, const std::vector<SeamBox>& arBoxes)
{
    for (size_t i = 0; i < arBoxes.size(); i++)
        if (SeamPointInBox(arP, arBoxes[i].kMin, arBoxes[i].kMax))
            return true;
    return false;
}

static void SeamBuildMeshLinear(SeamMeshPose& arPose, SeamScratch& arScratch)
{
    if (arPose.vOverlapBoxes.empty())
    {
        std::vector<SeamBoneMat>().swap(arPose.vBoneMats);
        return;
    }
    const UInt32 uiVerts = (UInt32)arPose.vPos.size();
    if (!arPose.bSkinned)
    {
        arPose.vNorm.resize(uiVerts);
        arPose.vHasNorm.assign(uiVerts, 0);
        return;
    }

    std::vector<UInt32>& vFallbackVerts = arScratch.vFallbackVerts;
    vFallbackVerts.clear();
    UInt32 uiWeightedSlots = 0;
    for (UInt32 v = 0; v < uiVerts; v++)
    {
        if (!SeamPointInAnyBox(arPose.vPos[v], arPose.vOverlapBoxes))
            continue;
        if (arPose.vLinearIdx[v] == -1)
            arPose.vLinearIdx[v] = (int)(uiWeightedSlots++);
        else if (arPose.vLinearIdx[v] == -2)
            vFallbackVerts.push_back(v);
    }

    arPose.vBindLinear.reserve(uiWeightedSlots + vFallbackVerts.size());
    if (uiWeightedSlots > 0)
    {
        SeamMatAccum kZero;
        memset(kZero.m, 0, sizeof(kZero.m));
        std::vector<SeamMatAccum>& vAccum = arScratch.vAccum;
        vAccum.assign(uiWeightedSlots, kZero);

        NiSkinInstance* pSkin = arPose.pGeom->GetSkinInstance();
        NiSkinData* pSkinData = pSkin ? pSkin->GetSkinData() : 0;
        const NiSkinData::BoneData* pBoneData = pSkinData ? pSkinData->GetBoneData() : 0;
        if (pBoneData)
        {
            for (size_t i = 0; i < arPose.vBoneMats.size(); i++)
            {
                const SeamBoneMat& rBM = arPose.vBoneMats[i];
                const NiSkinData::BoneData& rBD = pBoneData[rBM.uiBone];
                const NiSkinData::BoneVertData* pBVD = rBD.m_pkBoneVertData;
                const float(*m)[3] = rBM.m;
                for (UInt32 j = 0; j < rBD.m_usVerts; j++)
                {
                    UInt32 v = pBVD[j].m_usVert;
                    if (v >= uiVerts)
                        continue;
                    int iSlot = arPose.vLinearIdx[v];
                    if (iSlot < 0)
                        continue;
                    float fW = pBVD[j].m_fWeight;
                    float(*dst)[3] = vAccum[iSlot].m;
                    dst[0][0] += m[0][0] * fW;
                    dst[0][1] += m[0][1] * fW;
                    dst[0][2] += m[0][2] * fW;
                    dst[1][0] += m[1][0] * fW;
                    dst[1][1] += m[1][1] * fW;
                    dst[1][2] += m[1][2] * fW;
                    dst[2][0] += m[2][0] * fW;
                    dst[2][1] += m[2][1] * fW;
                    dst[2][2] += m[2][2] * fW;
                }
            }
        }

        arPose.vBindLinear.resize(uiWeightedSlots);
        for (UInt32 s = 0; s < uiWeightedSlots; s++)
            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++)
                    arPose.vBindLinear[s].SetEntry(r, c, vAccum[s].m[r][c]);
    }

    for (size_t i = 0; i < vFallbackVerts.size(); i++)
    {
        arPose.vLinearIdx[vFallbackVerts[i]] = (int)arPose.vBindLinear.size();
        arPose.vBindLinear.push_back(arPose.kFallbackScaled);
    }

    arPose.vNorm.resize(arPose.vBindLinear.size());
    arPose.vHasNorm.assign(arPose.vBindLinear.size(), 0);
    std::vector<SeamBoneMat>().swap(arPose.vBoneMats);
}

static int SeamTierFromName(const char* apcName, bool abAllowHeadParts)
{
    if (!apcName || !apcName[0])
        return -1;
    if (abAllowHeadParts)
    {
        if (!_strnicmp(apcName, "FaceGenFace", 11))
            return SEAM_HEAD;
        if (!_strnicmp(apcName, "UpperBody", 9))
            return SEAM_UPPER_BODY;
        if (!_strnicmp(apcName, "Arms", 4))
            return SEAM_ARMS;
        if (!_strnicmp(apcName, "Hand", 4))
            return SEAM_HAND;
        if (!_strnicmp(apcName, "LowerBody", 9))
            return SEAM_LOWER_BODY;
        if (!_strnicmp(apcName, "Foot", 4))
            return SEAM_FOOT;
        return -1;
    }
    // BipedAnim container nodes are formatted as "<Slot> <EditorID> (<FormID>)".
    static const struct
    {
        const char* pcPrefix;
        size_t uiLen;
        int iTier;
    } kContainerSlots[] = {
        {"UpperBody", 9, SEAM_UPPER_BODY}, {"Arms", 4, SEAM_ARMS}, {"Hand", 4, SEAM_HAND},
        {"LowerBody", 9, SEAM_LOWER_BODY}, {"Foot", 4, SEAM_FOOT},
    };
    for (size_t i = 0; i < sizeof(kContainerSlots) / sizeof(kContainerSlots[0]); i++)
    {
        size_t uiLen = kContainerSlots[i].uiLen;
        if (!_strnicmp(apcName, kContainerSlots[i].pcPrefix, uiLen) &&
            (apcName[uiLen] == '\0' || apcName[uiLen] == ' '))
            return kContainerSlots[i].iTier;
    }
    return -1;
}

static int SeamClassifyGeom(NiTriBasedGeom* apGeom, const NiAVObject* apRoot)
{
    if (!apGeom)
        return -1;
    NiMaterialProperty* pMat = NiDynamicCast(NiMaterialProperty, apGeom->GetProperty(NiProperty::MATERIAL));
    if (!pMat || !pMat->GetName() || _stricmp(pMat->GetName(), "skin"))
        return -1;
    int iTier = SeamTierFromName(apGeom->GetName(), true);
    if (iTier >= 0)
        return iTier;
    // Fallback to ancestor biped slot node for custom bodies or exposed-skin armor sub-meshes.
    const NiAVObject* pCur = apGeom->GetParent();
    int iDepth = 0;
    while (pCur && pCur != apRoot && iDepth < 64)
    {
        iTier = SeamTierFromName(pCur->GetName(), false);
        if (iTier >= 0)
            return iTier;
        pCur = pCur->GetParent();
        ++iDepth;
    }
    return -1;
}

static void SeamCollectGeoms(NiAVObject* apObj, NiAVObject* apRoot,
                             std::vector<NiTriBasedGeom*> aGeoms[SEAM_TIER_COUNT], int iDepth)
{
    if (!apObj || iDepth > 64)
        return;
    NiTriBasedGeom* pGeom = apObj->IsTriBasedGeom();
    if (pGeom)
    {
        int iTier = SeamClassifyGeom(pGeom, apRoot);
        if (iTier >= 0 && iTier < SEAM_TIER_COUNT)
            aGeoms[iTier].push_back(pGeom);
        return;
    }
    NiNode* pNode = apObj->IsNode();
    if (!pNode)
        return;
    UInt32 uiCount = pNode->GetArrayCount();
    for (UInt32 i = 0; i < uiCount; i++)
        SeamCollectGeoms(pNode->GetAt(i), apRoot, aGeoms, iDepth + 1);
}

static bool SeamBoxesOverlap(const SeamMeshPose& arA, const SeamMeshPose& arB, float afTol)
{
    return arA.kMax.x + afTol >= arB.kMin.x && arA.kMin.x - afTol <= arB.kMax.x && arA.kMax.y + afTol >= arB.kMin.y &&
           arA.kMin.y - afTol <= arB.kMax.y && arA.kMax.z + afTol >= arB.kMin.z && arA.kMin.z - afTol <= arB.kMax.z;
}

static inline bool SeamGridCoord(float afVal, float afInvCell, int& arCoord)
{
    float fScaled = afVal * afInvCell;
    if (!(fabsf(fScaled) <= 1e7f))
        return false;
    arCoord = (int)floorf(fScaled);
    return true;
}

static inline UInt32 SeamHashCell(int ix, int iy, int iz)
{
    return ((UInt32)ix * 73856093u) ^ ((UInt32)iy * 19349663u) ^ ((UInt32)iz * 83492791u);
}

static inline void SeamPushGridEntry(std::vector<SeamGridEntry>& arEntries, std::vector<int>& arHeads, UInt32 auiMask,
                                     int aix, int aiy, int aiz, int aiMesh, UInt32 auiVert)
{
    UInt32 uiH = SeamHashCell(aix, aiy, aiz) & auiMask;
    SeamGridEntry kE = {aix, aiy, aiz, aiMesh, auiVert, arHeads[uiH]};
    arHeads[uiH] = (int)arEntries.size();
    arEntries.push_back(kE);
}

static inline void SeamGatherCellHits(const std::vector<SeamGridEntry>& arEntries, const std::vector<int>& arHeads,
                                      UInt32 auiMask, const NiPoint3& arPos, float afInvCell, std::vector<int>& arHits)
{
    arHits.clear();
    int cx, cy, cz;
    if (!SeamGridCoord(arPos.x, afInvCell, cx) || !SeamGridCoord(arPos.y, afInvCell, cy) ||
        !SeamGridCoord(arPos.z, afInvCell, cz))
        return;
    for (int dz = -1; dz <= 1; dz++)
        for (int dy = -1; dy <= 1; dy++)
            for (int dx = -1; dx <= 1; dx++)
            {
                int nx = cx + dx, ny = cy + dy, nz = cz + dz;
                for (int e = arHeads[SeamHashCell(nx, ny, nz) & auiMask]; e >= 0; e = arEntries[e].iNext)
                    if (arEntries[e].ix == nx && arEntries[e].iy == ny && arEntries[e].iz == nz)
                        arHits.push_back(e);
            }
}

static inline size_t SeamNextPow2(size_t auiMin)
{
    size_t uiBuckets = 64;
    while (uiBuckets < auiMin && uiBuckets < (size_t)(1u << 20))
        uiBuckets <<= 1;
    return uiBuckets;
}

static inline void SeamAddEdge(std::vector<SeamEdgeEntry>& arEdges, std::vector<int>& arHeads, UInt32 auiMask,
                               UInt32 auiA, UInt32 auiB)
{
    if (auiA == auiB)
        return;
    if (auiA > auiB)
    {
        UInt32 uiTmp = auiA;
        auiA = auiB;
        auiB = uiTmp;
    }
    UInt32 uiH = ((auiA * 73856093u) ^ (auiB * 19349663u)) & auiMask;
    for (int e = arHeads[uiH]; e >= 0; e = arEdges[e].iNext)
    {
        if (arEdges[e].uiA == auiA && arEdges[e].uiB == auiB)
        {
            if (arEdges[e].ucCount < 2)
                arEdges[e].ucCount++;
            return;
        }
    }
    SeamEdgeEntry kE = {auiA, auiB, 1, arHeads[uiH]};
    arHeads[uiH] = (int)arEdges.size();
    arEdges.push_back(kE);
}

static bool SeamCollectKeptTris(const NiGeometryData* apData, UInt32 auiVerts, const std::vector<int>& arCanon,
                                std::vector<UInt32>& arKeptTris)
{
    const bool bIsShape = apData->IsKindOf(&NiTriShapeData::ms_RTTI);
    const bool bIsStrips = !bIsShape && apData->IsKindOf(&NiTriStripsData::ms_RTTI);
    if (!bIsShape && !bIsStrips)
        return false;

    arKeptTris.clear();
    if (bIsShape)
    {
        const NiTriShapeData* pShape = (const NiTriShapeData*)apData;
        const UInt16* pTris = pShape->GetTriList();
        const size_t uiTriCount = pShape->GetTriangleCount();
        if (!pTris || uiTriCount * 3 > pShape->GetTriListLength())
            return false;
        for (size_t t = 0; t < uiTriCount; t++)
        {
            UInt32 i0 = pTris[t * 3];
            UInt32 i1 = pTris[t * 3 + 1];
            UInt32 i2 = pTris[t * 3 + 2];
            if (i0 >= auiVerts || i1 >= auiVerts || i2 >= auiVerts || i0 == i1 || i1 == i2 || i0 == i2)
                continue;
            if (arCanon[i0] != -2 && arCanon[i1] != -2 && arCanon[i2] != -2)
                continue;
            arKeptTris.push_back(i0);
            arKeptTris.push_back(i1);
            arKeptTris.push_back(i2);
        }
    }
    else
    {
        const NiTriStripsData* pStrips = (const NiTriStripsData*)apData;
        const UInt16 uiStrips = pStrips->GetStripCount();
        const UInt16* pLens = pStrips->GetStripLengths();
        const UInt16* pLists = pStrips->GetStripLists();
        if (!uiStrips || !pLens || !pLists)
            return false;
        UInt32 uiOffset = 0;
        for (UInt16 s = 0; s < uiStrips; s++)
        {
            UInt16 uiLen = pLens[s];
            for (UInt16 k = 0; k + 2 < uiLen; k++)
            {
                UInt32 i0 = pLists[uiOffset + k];
                UInt32 i1 = pLists[uiOffset + k + 1];
                UInt32 i2 = pLists[uiOffset + k + 2];
                if (i0 >= auiVerts || i1 >= auiVerts || i2 >= auiVerts || i0 == i1 || i1 == i2 || i0 == i2)
                    continue;
                if (arCanon[i0] != -2 && arCanon[i1] != -2 && arCanon[i2] != -2)
                    continue;
                arKeptTris.push_back(i0);
                arKeptTris.push_back(i1);
                arKeptTris.push_back(i2);
            }
            uiOffset += uiLen;
        }
    }
    return true;
}

// Canonicalize coincident bind-space corners in vKeptTris and build unique edges; returns canonical vertex count.
static UInt32 SeamCanonicalizeAndBuildEdges(const NiPoint3* apBindVerts, SeamScratch& arScratch)
{
    const float fInvCell = 1000.0f;
    const float fCoincSqr = 1e-8f;
    const std::vector<UInt32>& vKeptTris = arScratch.vKeptTris;
    std::vector<int>& vCanon = arScratch.vCanon;
    std::vector<SeamGridEntry>& vEntries = arScratch.vEntries;
    std::vector<int>& vHeads = arScratch.vHeads;

    const size_t uiBuckets = SeamNextPow2(vKeptTris.size() / 2);
    const UInt32 uiMask = (UInt32)(uiBuckets - 1);
    vEntries.clear();
    vHeads.assign(uiBuckets, -1);

    UInt32 uiNextCanon = 0;
    for (size_t i = 0; i < vKeptTris.size(); i++)
    {
        UInt32 v = vKeptTris[i];
        if (vCanon[v] >= 0)
            continue;
        const NiPoint3& kBP = apBindVerts[v];
        int ix, iy, iz;
        if (!SeamGridCoord(kBP.x, fInvCell, ix) || !SeamGridCoord(kBP.y, fInvCell, iy) ||
            !SeamGridCoord(kBP.z, fInvCell, iz))
        {
            vCanon[v] = (int)(uiNextCanon++);
            continue;
        }
        // Cell size (0.001) is 10x the coincidence radius (0.0001), so a shifted 2x2x2 probe covers all twins.
        const int bx = (kBP.x * fInvCell - (float)ix < 0.5f) ? (ix - 1) : ix;
        const int by = (kBP.y * fInvCell - (float)iy < 0.5f) ? (iy - 1) : iy;
        const int bz = (kBP.z * fInvCell - (float)iz < 0.5f) ? (iz - 1) : iz;
        int iFound = -1;
        for (int dz = 0; dz <= 1 && iFound < 0; dz++)
        {
            for (int dy = 0; dy <= 1 && iFound < 0; dy++)
            {
                for (int dx = 0; dx <= 1 && iFound < 0; dx++)
                {
                    int nx = bx + dx, ny = by + dy, nz = bz + dz;
                    for (int e = vHeads[SeamHashCell(nx, ny, nz) & uiMask]; e >= 0; e = vEntries[e].iNext)
                    {
                        const SeamGridEntry& rE = vEntries[e];
                        if (rE.ix == nx && rE.iy == ny && rE.iz == nz &&
                            (apBindVerts[rE.uiVert] - kBP).SqrLength() <= fCoincSqr)
                        {
                            iFound = rE.iMesh;
                            break;
                        }
                    }
                }
            }
        }
        if (iFound < 0)
        {
            iFound = (int)(uiNextCanon++);
            SeamPushGridEntry(vEntries, vHeads, uiMask, ix, iy, iz, iFound, v);
        }
        vCanon[v] = iFound;
    }

    const size_t uiEdgeBuckets = SeamNextPow2(vKeptTris.size());
    const UInt32 uiEdgeMask = (UInt32)(uiEdgeBuckets - 1);
    std::vector<SeamEdgeEntry>& vEdges = arScratch.vEdges;
    std::vector<int>& vEdgeHeads = arScratch.vEdgeHeads;
    vEdges.clear();
    vEdgeHeads.assign(uiEdgeBuckets, -1);
    for (size_t i = 0; i < vKeptTris.size(); i += 3)
    {
        UInt32 c0 = (UInt32)vCanon[vKeptTris[i]];
        UInt32 c1 = (UInt32)vCanon[vKeptTris[i + 1]];
        UInt32 c2 = (UInt32)vCanon[vKeptTris[i + 2]];
        if (c0 == c1 || c1 == c2 || c0 == c2)
            continue;
        SeamAddEdge(vEdges, vEdgeHeads, uiEdgeMask, c0, c1);
        SeamAddEdge(vEdges, vEdgeHeads, uiEdgeMask, c1, c2);
        SeamAddEdge(vEdges, vEdgeHeads, uiEdgeMask, c2, c0);
    }

    return uiNextCanon;
}

static void SeamBuildMeshBoundary(SeamMeshPose& arPose, SeamScratch& arScratch)
{
    arPose.bHasBoundary = false;
    arPose.vIsBoundary.clear();
    if (arPose.vOverlapBoxes.empty() || !arPose.pGeom)
        return;
    NiGeometryData* pData = arPose.pGeom->GetModelData();
    if (!pData)
        return;
    const UInt32 uiVerts = pData->GetVertexCount();
    const NiPoint3* pBindVerts = pData->GetVertices();
    if (!uiVerts || !pBindVerts)
        return;

    // Pad overlap boxes slightly so UV-split twins near a rim stay included with all incident triangles.
    const NiPoint3 kTriPad(0.01f, 0.01f, 0.01f);
    std::vector<int>& vCanon = arScratch.vCanon;
    vCanon.assign(uiVerts, -1);
    for (UInt32 v = 0; v < uiVerts; v++)
    {
        const NiPoint3& kP = arPose.vPos[v];
        for (size_t i = 0; i < arPose.vOverlapBoxes.size(); i++)
        {
            if (SeamPointInBox(kP, arPose.vOverlapBoxes[i].kMin - kTriPad, arPose.vOverlapBoxes[i].kMax + kTriPad))
            {
                vCanon[v] = -2;
                break;
            }
        }
    }

    std::vector<UInt32>& vKeptTris = arScratch.vKeptTris;
    if (!SeamCollectKeptTris(pData, uiVerts, vCanon, vKeptTris))
        return;

    arPose.vIsBoundary.assign(uiVerts, 0);
    arPose.bHasBoundary = true;
    if (vKeptTris.empty())
        return;

    // Canonicalize coincident bind-space vertices so internal UV seams count as 2-face edges, not open rims.
    const UInt32 uiNextCanon = SeamCanonicalizeAndBuildEdges(pBindVerts, arScratch);
    const std::vector<SeamEdgeEntry>& vEdges = arScratch.vEdges;

    std::vector<UInt8>& vCanonBnd = arScratch.vCanonBnd;
    vCanonBnd.assign(uiNextCanon, 0);
    for (size_t e = 0; e < vEdges.size(); e++)
    {
        if (vEdges[e].ucCount == 1)
        {
            vCanonBnd[vEdges[e].uiA] = 1;
            vCanonBnd[vEdges[e].uiB] = 1;
        }
    }

    for (size_t i = 0; i < vKeptTris.size(); i++)
    {
        UInt32 v = vKeptTris[i];
        if (!arPose.vIsBoundary[v] && vCanon[v] >= 0 && vCanonBnd[vCanon[v]] &&
            SeamPointInAnyBox(arPose.vPos[v], arPose.vOverlapBoxes))
            arPose.vIsBoundary[v] = 1;
    }
}

static void SeamMarkOverlapBoxes(std::vector<SeamMeshPose>& arSrcTier, std::vector<SeamMeshPose>& arDstTier,
                                 float afTol)
{
    if (arSrcTier.empty() || arDstTier.empty() || afTol <= 0.0f)
        return;
    const float fInsertMargin = afTol + 1e-3f;
    const NiPoint3 kTolPad(afTol, afTol, afTol);
    const NiPoint3 kInsPad(fInsertMargin, fInsertMargin, fInsertMargin);
    for (size_t d = 0; d < arDstTier.size(); d++)
    {
        SeamMeshPose& rDst = arDstTier[d];
        for (size_t s = 0; s < arSrcTier.size(); s++)
        {
            SeamMeshPose& rSrc = arSrcTier[s];
            if (!SeamBoxesOverlap(rSrc, rDst, afTol))
                continue;
            SeamBox kDstBox = {SeamMaxPt(rDst.kMin, rSrc.kMin - kTolPad), SeamMinPt(rDst.kMax, rSrc.kMax + kTolPad)};
            SeamBox kSrcBox = {kDstBox.kMin - kInsPad, kDstBox.kMax + kInsPad};
            rSrc.vOverlapBoxes.push_back(kSrcBox);
            rDst.vOverlapBoxes.push_back(kDstBox);
        }
    }
}

static void SeamPropagateTier(std::vector<SeamMeshPose>& arSrcTier, std::vector<SeamMeshPose>& arDstTier, float afTol,
                              SeamScratch& arScratch)
{
    if (arSrcTier.empty() || arDstTier.empty() || afTol <= 0.0f)
        return;
    const float fTolSqr = afTol * afTol;
    const float fCoincSqr = 1e-8f;
    // Extra margin so coincident UV-split twins within 1e-4 of a matched source vertex are still indexed.
    const float fInsertMargin = afTol + 1e-3f;
    const NiPoint3 kTolPad(afTol, afTol, afTol);
    const NiPoint3 kInsPad(fInsertMargin, fInsertMargin, fInsertMargin);
    const float fInvCell = 1.0f / afTol;

    std::vector<SeamGridEntry>& vEntries = arScratch.vEntries;
    std::vector<int>& vHeads = arScratch.vHeads;
    std::vector<int>& vHits = arScratch.vHits;

    for (size_t d = 0; d < arDstTier.size(); d++)
    {
        SeamMeshPose& rDst = arDstTier[d];
        if (rDst.vOverlapBoxes.empty())
            continue;
        bool bHasQueryBox = false;
        NiPoint3 kQueryMin = NiPoint3::ZERO;
        NiPoint3 kQueryMax = NiPoint3::ZERO;

        vEntries.clear();
        for (size_t s = 0; s < arSrcTier.size(); s++)
        {
            const SeamMeshPose& rSrc = arSrcTier[s];
            if (!SeamBoxesOverlap(rSrc, rDst, afTol))
                continue;

            const NiPoint3 kDstBoxMin = SeamMaxPt(rDst.kMin, rSrc.kMin - kTolPad);
            const NiPoint3 kDstBoxMax = SeamMinPt(rDst.kMax, rSrc.kMax + kTolPad);
            if (!bHasQueryBox)
            {
                kQueryMin = kDstBoxMin;
                kQueryMax = kDstBoxMax;
                bHasQueryBox = true;
            }
            else
            {
                kQueryMin = SeamMinPt(kQueryMin, kDstBoxMin);
                kQueryMax = SeamMaxPt(kQueryMax, kDstBoxMax);
            }

            const NiPoint3 kSrcBoxMin = kDstBoxMin - kInsPad;
            const NiPoint3 kSrcBoxMax = kDstBoxMax + kInsPad;
            const UInt32 uiSrcVerts = (UInt32)rSrc.vPos.size();
            for (UInt32 v = 0; v < uiSrcVerts; v++)
            {
                const NiPoint3& kSP = rSrc.vPos[v];
                if (!SeamPointInBox(kSP, kSrcBoxMin, kSrcBoxMax))
                    continue;
                int ix, iy, iz;
                if (!SeamGridCoord(kSP.x, fInvCell, ix) || !SeamGridCoord(kSP.y, fInvCell, iy) ||
                    !SeamGridCoord(kSP.z, fInvCell, iz))
                    continue;
                SeamGridEntry kEntry = {ix, iy, iz, (int)s, v, -1};
                vEntries.push_back(kEntry);
            }
        }
        if (!bHasQueryBox || vEntries.empty())
            continue;

        const size_t uiBuckets = SeamNextPow2(vEntries.size() * 2);
        const UInt32 uiMask = (UInt32)(uiBuckets - 1);
        vHeads.assign(uiBuckets, -1);
        for (size_t e = 0; e < vEntries.size(); e++)
        {
            UInt32 uiH = SeamHashCell(vEntries[e].ix, vEntries[e].iy, vEntries[e].iz) & uiMask;
            vEntries[e].iNext = vHeads[uiH];
            vHeads[uiH] = (int)e;
        }

        const UInt32 uiDstVerts = (UInt32)rDst.vPos.size();
        for (UInt32 u = 0; u < uiDstVerts; u++)
        {
            const NiPoint3& kP = rDst.vPos[u];
            if (!SeamPointInBox(kP, kQueryMin, kQueryMax))
                continue;
            if (rDst.bHasBoundary && !rDst.vIsBoundary[u])
                continue;

            float fBestBndSqr = fTolSqr;
            int iBestBndMesh = -1;
            UInt32 uiBestBndVert = 0;
            float fBestAnySqr = fTolSqr;
            int iBestAnyMesh = -1;
            UInt32 uiBestAnyVert = 0;
            SeamGatherCellHits(vEntries, vHeads, uiMask, kP, fInvCell, vHits);
            for (size_t h = 0; h < vHits.size(); h++)
            {
                const SeamGridEntry& rE = vEntries[vHits[h]];
                const SeamMeshPose& rSrc = arSrcTier[rE.iMesh];
                float fDistSqr = (kP - rSrc.vPos[rE.uiVert]).SqrLength();
                if (fDistSqr < fBestAnySqr)
                {
                    fBestAnySqr = fDistSqr;
                    iBestAnyMesh = rE.iMesh;
                    uiBestAnyVert = rE.uiVert;
                }
                if (rSrc.bHasBoundary && rSrc.vIsBoundary[rE.uiVert] && fDistSqr < fBestBndSqr)
                {
                    fBestBndSqr = fDistSqr;
                    iBestBndMesh = rE.iMesh;
                    uiBestBndVert = rE.uiVert;
                }
            }
            int iBestMesh = iBestBndMesh >= 0 ? iBestBndMesh : iBestAnyMesh;
            UInt32 uiBestVert = iBestBndMesh >= 0 ? uiBestBndVert : uiBestAnyVert;
            if (iBestMesh < 0)
                continue;

            // Average only coincident parent vertices (parent UV splits); never pull from child back to parent.
            SeamMeshPose& rBestSrc = arSrcTier[iBestMesh];
            const NiPoint3& kRefPos = rBestSrc.vPos[uiBestVert];
            NiPoint3 kSrcNorm;
            if (!SeamGetPosedNormal(rBestSrc, uiBestVert, kSrcNorm))
                continue;
            SeamGatherCellHits(vEntries, vHeads, uiMask, kRefPos, fInvCell, vHits);
            for (size_t h = 0; h < vHits.size(); h++)
            {
                const SeamGridEntry& rE = vEntries[vHits[h]];
                if (rE.iMesh != iBestMesh || rE.uiVert == uiBestVert)
                    continue;
                NiPoint3 kTwinNorm;
                if ((rBestSrc.vPos[rE.uiVert] - kRefPos).SqrLength() <= fCoincSqr &&
                    SeamGetPosedNormal(rBestSrc, rE.uiVert, kTwinNorm))
                    kSrcNorm += kTwinNorm;
            }
            if (kSrcNorm.Unitize() == 0.0f || !SeamIsFinite(kSrcNorm))
                continue;

            int iDstSlot = -1;
            const NiMatrix3* pDstMat = 0;
            if (!SeamGetLinearMatrix(rDst, u, iDstSlot, pDstMat))
                continue;
            NiMatrix3 kDstInv;
            if (!pDstMat->Inverse(kDstInv))
                continue;

            NiPoint3 kDstNorm;
            if (SeamGetPosedNormal(rDst, u, kDstNorm))
            {
                float fDot = kSrcNorm.Dot(kDstNorm);
                if (fDot >= 0.9999f || fDot < 0.25f)
                    continue;
            }

            // Normal matrix forward is (M^-1)^T, so its exact inverse back to bind space is M^T.
            NiPoint3 kNewBind = pDstMat->Transpose() * kSrcNorm;
            if (kNewBind.Unitize() == 0.0f || !SeamIsFinite(kNewBind))
                continue;

            rDst.vNorm[iDstSlot] = kSrcNorm;
            rDst.vHasNorm[iDstSlot] = 1;
            SeamWriteEntry kWrite = {u, kNewBind};
            rDst.vDirtyWrites.push_back(kWrite);
        }
    }
}

// Blend damped bind-space normal deltas from welded rim vertices to 1-ring edge neighbors across UV splits.
static void SeamFeatherOneRing(SeamMeshPose& arPose, float afBlend, SeamScratch& arScratch)
{
    const size_t uiOrigWrites = arPose.vDirtyWrites.size();
    if (!uiOrigWrites || !arPose.pGeom || afBlend <= 0.0f)
        return;
    NiGeometryData* pData = arPose.pGeom->GetModelData();
    if (!pData)
        return;
    const UInt32 uiVerts = pData->GetVertexCount();
    const NiPoint3* pBindVerts = pData->GetVertices();
    const NiPoint3* pBindNorms = pData->GetNormals();
    if (!uiVerts || !pBindVerts || !pBindNorms)
        return;

    const float fInvCell = 1000.0f;
    const float fCoincSqr = 1e-8f;
    const size_t uiRimBuckets = SeamNextPow2(uiOrigWrites * 2);
    const UInt32 uiRimMask = (UInt32)(uiRimBuckets - 1);
    std::vector<SeamGridEntry>& vEntries = arScratch.vEntries;
    std::vector<int>& vHeads = arScratch.vHeads;
    std::vector<int>& vHits = arScratch.vHits;
    std::vector<int>& vCanon = arScratch.vCanon;
    vEntries.clear();
    vHeads.assign(uiRimBuckets, -1);
    vCanon.assign(uiVerts, -1);

    std::vector<NiPoint3> vWriteDelta(uiOrigWrites, NiPoint3::ZERO);
    std::vector<UInt8> vWriteValid(uiOrigWrites, 0);
    bool bHasBox = false;
    NiPoint3 kRimMin = NiPoint3::ZERO;
    NiPoint3 kRimMax = NiPoint3::ZERO;

    for (size_t w = 0; w < uiOrigWrites; w++)
    {
        const UInt32 u = arPose.vDirtyWrites[w].uiVert;
        if (u >= uiVerts)
            continue;
        vCanon[u] = -2;
        const NiPoint3& kBP = pBindVerts[u];
        if (!bHasBox)
        {
            kRimMin = kBP;
            kRimMax = kBP;
            bHasBox = true;
        }
        else
        {
            kRimMin = SeamMinPt(kRimMin, kBP);
            kRimMax = SeamMaxPt(kRimMax, kBP);
        }
        int ix, iy, iz;
        if (SeamGridCoord(kBP.x, fInvCell, ix) && SeamGridCoord(kBP.y, fInvCell, iy) &&
            SeamGridCoord(kBP.z, fInvCell, iz))
            SeamPushGridEntry(vEntries, vHeads, uiRimMask, ix, iy, iz, (int)w, u);
        NiPoint3 kOld = pBindNorms[u];
        if (kOld.Unitize() > 0.0f && SeamIsFinite(kOld))
        {
            vWriteDelta[w] = arPose.vDirtyWrites[w].kNewBind - kOld;
            vWriteValid[w] = 1;
        }
    }
    if (!bHasBox)
        return;

    // Include coincident UV-split rim twins so edges on either side of a split see the rim.
    const NiPoint3 kRimPad(1e-3f, 1e-3f, 1e-3f);
    const NiPoint3 kBoxMin = kRimMin - kRimPad;
    const NiPoint3 kBoxMax = kRimMax + kRimPad;
    for (UInt32 v = 0; v < uiVerts; v++)
    {
        if (vCanon[v] != -1)
            continue;
        const NiPoint3& kBP = pBindVerts[v];
        if (!SeamPointInBox(kBP, kBoxMin, kBoxMax))
            continue;
        SeamGatherCellHits(vEntries, vHeads, uiRimMask, kBP, fInvCell, vHits);
        for (size_t h = 0; h < vHits.size(); h++)
        {
            if ((pBindVerts[vEntries[vHits[h]].uiVert] - kBP).SqrLength() <= fCoincSqr)
            {
                vCanon[v] = -2;
                break;
            }
        }
    }

    std::vector<UInt32>& vKeptTris = arScratch.vKeptTris;
    if (!SeamCollectKeptTris(pData, uiVerts, vCanon, vKeptTris) || vKeptTris.empty())
        return;

    // Track which triangle corners started as rim (-2) before replacing vCanon with canonical IDs.
    std::vector<UInt8> vWasRim(vKeptTris.size(), 0);
    for (size_t i = 0; i < vKeptTris.size(); i++)
        if (vCanon[vKeptTris[i]] == -2)
            vWasRim[i] = 1;

    const UInt32 uiNextCanon = SeamCanonicalizeAndBuildEdges(pBindVerts, arScratch);

    std::vector<UInt8>& vCanonRim = arScratch.vCanonBnd;
    vCanonRim.assign(uiNextCanon, 0);
    for (size_t i = 0; i < vKeptTris.size(); i++)
        if (vWasRim[i])
            vCanonRim[vCanon[vKeptTris[i]]] = 1;

    std::vector<NiPoint3> vCanonSum(uiNextCanon, NiPoint3::ZERO);
    std::vector<UInt32> vCanonCnt(uiNextCanon, 0);
    for (size_t w = 0; w < uiOrigWrites; w++)
    {
        if (!vWriteValid[w])
            continue;
        const UInt32 u = arPose.vDirtyWrites[w].uiVert;
        if (u >= uiVerts)
            continue;
        int c = vCanon[u];
        if (c >= 0)
        {
            vCanonSum[c] += vWriteDelta[w];
            vCanonCnt[c]++;
        }
    }
    for (UInt32 c = 0; c < uiNextCanon; c++)
        if (vCanonRim[c] && vCanonCnt[c] > 1)
            vCanonSum[c] *= (1.0f / (float)vCanonCnt[c]);

    const std::vector<SeamEdgeEntry>& vEdges = arScratch.vEdges;

    for (size_t e = 0; e < vEdges.size(); e++)
    {
        UInt32 a = vEdges[e].uiA;
        UInt32 b = vEdges[e].uiB;
        if (vCanonRim[a] && !vCanonRim[b] && vCanonCnt[a] > 0)
        {
            vCanonSum[b] += vCanonSum[a];
            vCanonCnt[b]++;
        }
        else if (vCanonRim[b] && !vCanonRim[a] && vCanonCnt[b] > 0)
        {
            vCanonSum[a] += vCanonSum[b];
            vCanonCnt[a]++;
        }
    }

    for (size_t i = 0; i < vKeptTris.size(); i++)
    {
        UInt32 v = vKeptTris[i];
        int c = vCanon[v];
        if (c < 0 || vCanonRim[c] || vCanonCnt[c] == 0)
            continue;
        vCanon[v] = -1;
        NiPoint3 kOld = pBindNorms[v];
        if (kOld.Unitize() == 0.0f || !SeamIsFinite(kOld))
            continue;
        NiPoint3 kNew = kOld + vCanonSum[c] * (afBlend / (float)vCanonCnt[c]);
        if (kNew.Unitize() == 0.0f || !SeamIsFinite(kNew))
            continue;
        float fDot = kNew.Dot(kOld);
        if (fDot >= 0.9999f || fDot < 0.25f)
            continue;
        SeamWriteEntry kWrite = {v, kNew};
        arPose.vDirtyWrites.push_back(kWrite);
    }
}

static void SeamCloneVertexArrays(NiGeometryData* apSrc, NiPoint3*& apV, NiPoint3*& apN, NiColorA*& apC, NiPoint2*& apT)
{
    const UInt16 uiVerts = apSrc->GetVertexCount();
    const UInt32 uiUVCount = (UInt32)uiVerts * (UInt32)apSrc->GetTextureSets();
    apV = (uiVerts && apSrc->GetVertices()) ? new NiPoint3[uiVerts] : 0;
    apN = (uiVerts && apSrc->GetNormals()) ? new NiPoint3[uiVerts] : 0;
    apC = (uiVerts && apSrc->GetColors()) ? new NiColorA[uiVerts] : 0;
    apT = (uiUVCount && apSrc->GetTextures()) ? new NiPoint2[uiUVCount] : 0;
    if (apV)
        memcpy(apV, apSrc->GetVertices(), uiVerts * sizeof(NiPoint3));
    if (apN)
        memcpy(apN, apSrc->GetNormals(), uiVerts * sizeof(NiPoint3));
    if (apC)
        memcpy(apC, apSrc->GetColors(), uiVerts * sizeof(NiColorA));
    if (apT)
        memcpy(apT, apSrc->GetTextures(), uiUVCount * sizeof(NiPoint2));
}

static NiPointer<NiObject> SeamCloneGeometryData(NiGeometryData* apSrc)
{
    if (!apSrc)
        return 0;
    const bool bIsShape = apSrc->IsKindOf(&NiTriShapeData::ms_RTTI);
    const bool bIsStrips = !bIsShape && apSrc->IsKindOf(&NiTriStripsData::ms_RTTI);
    if (!bIsShape && !bIsStrips)
        return apSrc->CreateDeepCopy();

    const UInt16 uiVerts = apSrc->GetVertexCount();
    const UInt16 uiTexSets = apSrc->GetTextureSets();
    const NiGeometryData::DataFlags eNBT = apSrc->GetNormalBinormalTangentMethod();
    NiTriBasedGeomData* pTriSrc = (NiTriBasedGeomData*)apSrc;
    const UInt16 uiTris = pTriSrc->GetTriangleCount();
    NiPoint3* pV = 0;
    NiPoint3* pN = 0;
    NiColorA* pC = 0;
    NiPoint2* pT = 0;
    NiTriBasedGeomData* pCopy = 0;

    if (bIsShape)
    {
        NiTriShapeData* pShapeSrc = (NiTriShapeData*)apSrc;
        const UInt32 uiTriListLen = pShapeSrc->GetTriListLength();
        const UInt16* pSrcTris = pShapeSrc->GetTriList();
        if (!pSrcTris || !uiTriListLen)
            return apSrc->CreateDeepCopy();
        SeamCloneVertexArrays(apSrc, pV, pN, pC, pT);
        UInt16* pTris = new UInt16[uiTriListLen];
        memcpy(pTris, pSrcTris, uiTriListLen * sizeof(UInt16));
        pCopy = new NiTriShapeData(uiVerts, pV, pN, pC, pT, uiTexSets, eNBT, uiTris, pTris);
    }
    else
    {
        NiTriStripsData* pStripsSrc = (NiTriStripsData*)apSrc;
        const UInt16 uiStrips = pStripsSrc->GetStripCount();
        const UInt16* pSrcLens = pStripsSrc->GetStripLengths();
        const UInt16* pSrcLists = pStripsSrc->GetStripLists();
        UInt32 uiListSum = 0;
        if (pSrcLens)
            for (UInt16 s = 0; s < uiStrips; s++)
                uiListSum += pSrcLens[s];
        if (!uiStrips || !pSrcLens || !pSrcLists || !uiListSum)
            return apSrc->CreateDeepCopy();
        SeamCloneVertexArrays(apSrc, pV, pN, pC, pT);
        // NiTriStripsData::~NiTriStripsData releases strip lengths with NiFree and strip lists with delete[].
        UInt16* pLens = NiAlloc(UInt16, uiStrips);
        UInt16* pLists = new UInt16[uiListSum];
        memcpy(pLens, pSrcLens, uiStrips * sizeof(UInt16));
        memcpy(pLists, pSrcLists, uiListSum * sizeof(UInt16));
        pCopy = new NiTriStripsData(uiVerts, pV, pN, pC, pT, uiTexSets, eNBT, uiTris, uiStrips, pLens, pLists);
    }

    pCopy->SetBound(apSrc->GetBound());
    pCopy->SetKeepFlags(apSrc->GetKeepFlags());
    pCopy->SetCompressFlags(apSrc->GetCompressFlags());
    pCopy->SetAdditionalGeometryData(apSrc->GetAdditionalGeometryData());
    pCopy->SetActiveVertexCount(apSrc->GetActiveVertexCount());
    pCopy->SetActiveTriangleCount(pTriSrc->GetActiveTriangleCount());
    pCopy->SetConsistency(apSrc->GetConsistency());
    return pCopy;
}

enum
{
    kSeamStampCap = 128,
    kSeamCacheCap = 64,
    kSeamCacheMaxSrc = 4
};

struct SeamStampEntry
{
    const TESObjectREFR* pRef;
    UInt32 uiFormID;
    const NiNode* pRoot;
    UInt32 uiGeomCount;
    uint64_t uiHash;
};

struct SeamCacheKey
{
    int iTier;
    const NiGeometryData* pDstData;
    UInt32 uiDstVerts;
    const NiSkinPartition* pDstPart;
    const BSShaderPPLightingProperty::TangentSpaceData* pDstTan;
    bool bHasTBN;
    UInt32 uiSrcCount;
    const NiGeometryData* apSrcData[kSeamCacheMaxSrc];
    UInt32 auiSrcVerts[kSeamCacheMaxSrc];
};

struct SeamCacheEntry
{
    bool bUsed;
    bool bNoOp;
    bool bHasTBN;
    UInt32 uiLastUse;
    SeamCacheKey kKey;
    // Plain pointers avoid static NiPointer destructors running after Gamebryo heap teardown.
    NiGeometryData* pOutData;
    NiSkinPartition* pOutPart;
    BSShaderPPLightingProperty::TangentSpaceData* pOutTan;
};

struct SeamCacheHit
{
    bool bNoOp;
    bool bHasTBN;
    NiPointer<NiGeometryData> spOutData;
    NiPointer<NiSkinPartition> spOutPart;
    NiPointer<BSShaderPPLightingProperty::TangentSpaceData> spOutTan;

    SeamCacheHit() : bNoOp(false), bHasTBN(false) {}
};

struct SeamCachePlan
{
    bool bCanCache;
    bool bHit;
    SeamCacheKey kKey;
    SeamCacheHit kHit;

    SeamCachePlan() : bCanCache(false), bHit(false) { memset(&kKey, 0, sizeof(kKey)); }
};

static SeamStampEntry s_akWeldStamps[kSeamStampCap];
static SeamCacheEntry s_akWeldCache[kSeamCacheCap];
static UInt32 s_uiSeamCacheTick;

static inline uint64_t SeamHashMixU64(uint64_t auiHash, uint64_t auiVal)
{
    return (auiHash ^ auiVal) * 1099511628211ull;
}

static inline uint64_t SeamHashMixPtr(uint64_t auiHash, const void* apPtr)
{
    return SeamHashMixU64(auiHash, (uint64_t)(uintptr_t)apPtr);
}

static inline UInt32 SeamStampSlot(const NiNode* apRoot)
{
    uint64_t uiKey = (uint64_t)(uintptr_t)apRoot;
    return (UInt32)(((uiKey >> 4) * 0x9E3779B97F4A7C15ull) >> 57) & (kSeamStampCap - 1);
}

static inline void SeamSyncOnce(bool& arRtSynced)
{
    if (!arRtSynced)
    {
        // Wait for any in-flight render-thread frame before swapping live data, skin, buffers, or TBN arrays.
        RenderThreadTouch(RT_TOUCH_GENERAL);
        arRtSynced = true;
    }
}

static bool SeamGetTBNProp(NiTriBasedGeom* apGeom, BSShaderPPLightingProperty*& arpPP,
                           BSShaderPPLightingProperty::TangentSpaceData*& arpTan)
{
    BSShaderProperty* pShade = (BSShaderProperty*)apGeom->GetProperty(NiProperty::SHADE);
    arpPP = (pShade && (SInt32)pShade->GetShaderPropertyType() >= 5 && (SInt32)pShade->GetShaderPropertyType() <= 10)
                ? (BSShaderPPLightingProperty*)pShade
                : 0;
    if (!arpPP || arpPP->GetFlag(BSShaderPPLightingProperty::PPLSP_FLAG_MODELSPACENORMALS))
    {
        arpTan = 0;
        return false;
    }
    arpTan = arpPP->GetExtraDataPointers();
    if (!arpTan || !arpTan->pTangentExtraData || !arpTan->pBinormalExtraData)
    {
        arpTan = 0;
        return false;
    }
    return true;
}

static uint64_t SeamComputeTreeHash(const std::vector<NiTriBasedGeom*> aaRawGeoms[SEAM_TIER_COUNT], UInt32& auiCount)
{
    uint64_t uiHash = 14695981039346656037ull;
    UInt32 uiCount = 0;
    for (int t = 0; t < SEAM_TIER_COUNT; t++)
    {
        uiHash = SeamHashMixU64(uiHash, (uint64_t)t);
        for (size_t i = 0; i < aaRawGeoms[t].size(); i++)
        {
            NiTriBasedGeom* pGeom = aaRawGeoms[t][i];
            BSShaderPPLightingProperty* pPP = 0;
            BSShaderPPLightingProperty::TangentSpaceData* pTan = 0;
            SeamGetTBNProp(pGeom, pPP, pTan);
            uiHash = SeamHashMixPtr(uiHash, pGeom);
            uiHash = SeamHashMixPtr(uiHash, pGeom->GetModelData());
            uiHash = SeamHashMixPtr(uiHash, pGeom->GetSkinInstance());
            uiHash = SeamHashMixPtr(uiHash, pGeom->GetProperty(NiProperty::SHADE));
            uiHash = SeamHashMixPtr(uiHash, pTan);
            ++uiCount;
        }
    }
    auiCount = uiCount;
    return uiHash;
}

static bool SeamIsCachedOutput(const NiGeometryData* apData)
{
    for (int i = 0; i < kSeamCacheCap; i++)
    {
        if (s_akWeldCache[i].bUsed && !s_akWeldCache[i].bNoOp && s_akWeldCache[i].pOutData == apData)
            return true;
    }
    return false;
}

static bool SeamCacheKeysEqual(const SeamCacheKey& arA, const SeamCacheKey& arB)
{
    if (arA.iTier != arB.iTier || arA.pDstData != arB.pDstData || arA.uiDstVerts != arB.uiDstVerts ||
        arA.pDstPart != arB.pDstPart || arA.pDstTan != arB.pDstTan || arA.bHasTBN != arB.bHasTBN ||
        arA.uiSrcCount != arB.uiSrcCount)
        return false;
    for (UInt32 i = 0; i < arA.uiSrcCount; i++)
    {
        if (arA.apSrcData[i] != arB.apSrcData[i] || arA.auiSrcVerts[i] != arB.auiSrcVerts[i])
            return false;
    }
    return true;
}

static bool SeamBuildCacheKey(int aiTier, NiTriBasedGeom* apGeom, const std::vector<NiTriBasedGeom*>& arSrcGeoms,
                              SeamCacheKey& arKey)
{
    memset(&arKey, 0, sizeof(arKey));
    if (!apGeom || arSrcGeoms.empty() || arSrcGeoms.size() > kSeamCacheMaxSrc)
        return false;
    NiGeometryData* pDstData = apGeom->GetModelData();
    // Require shared unwelded meshes (refcount > 1) so freed unique meshes cannot alias cache keys.
    if (!pDstData || !pDstData->GetNormals() || pDstData->GetConsistency() == NiGeometryData::VOLATILE ||
        pDstData->GetRefCount() <= 1 || SeamIsCachedOutput(pDstData))
        return false;

    arKey.iTier = aiTier;
    arKey.pDstData = pDstData;
    arKey.uiDstVerts = pDstData->GetVertexCount();
    NiSkinInstance* pSkin = apGeom->GetSkinInstance();
    arKey.pDstPart = pSkin ? pSkin->GetSkinPartition() : 0;

    BSShaderPPLightingProperty* pPP = 0;
    BSShaderPPLightingProperty::TangentSpaceData* pTan = 0;
    arKey.bHasTBN = SeamGetTBNProp(apGeom, pPP, pTan);
    arKey.pDstTan = arKey.bHasTBN ? pTan : 0;

    arKey.uiSrcCount = (UInt32)arSrcGeoms.size();
    for (UInt32 i = 0; i < arKey.uiSrcCount; i++)
    {
        NiGeometryData* pSrcData = arSrcGeoms[i] ? arSrcGeoms[i]->GetModelData() : 0;
        if (!pSrcData || !pSrcData->GetNormals() || pSrcData->GetRefCount() <= 1)
            return false;
        arKey.apSrcData[i] = pSrcData;
        arKey.auiSrcVerts[i] = pSrcData->GetVertexCount();
    }
    // Sort source entries so differing child order shares one cache slot.
    for (UInt32 i = 1; i < arKey.uiSrcCount; i++)
    {
        const NiGeometryData* pData = arKey.apSrcData[i];
        UInt32 uiVerts = arKey.auiSrcVerts[i];
        UInt32 j = i;
        while (j > 0 && arKey.apSrcData[j - 1] > pData)
        {
            arKey.apSrcData[j] = arKey.apSrcData[j - 1];
            arKey.auiSrcVerts[j] = arKey.auiSrcVerts[j - 1];
            --j;
        }
        arKey.apSrcData[j] = pData;
        arKey.auiSrcVerts[j] = uiVerts;
    }
    return true;
}

static bool SeamCacheLookup(const SeamCacheKey& arKey, SeamCacheHit& arHit)
{
    for (int i = 0; i < kSeamCacheCap; i++)
    {
        SeamCacheEntry& rE = s_akWeldCache[i];
        if (!rE.bUsed || !SeamCacheKeysEqual(rE.kKey, arKey))
            continue;
        rE.uiLastUse = ++s_uiSeamCacheTick;
        arHit.bNoOp = rE.bNoOp;
        arHit.bHasTBN = rE.bHasTBN;
        arHit.spOutData = rE.pOutData;
        arHit.spOutPart = rE.pOutPart;
        arHit.spOutTan = rE.pOutTan;
        return true;
    }
    return false;
}

static void SeamCachePut(const SeamCacheKey& arKey, bool abNoOp, bool abHasTBN, NiGeometryData* apOutData,
                         NiSkinPartition* apOutPart, BSShaderPPLightingProperty::TangentSpaceData* apOutTan)
{
    int iVictim = -1;
    UInt32 uiOldestAge = 0;
    const UInt32 uiNow = ++s_uiSeamCacheTick;
    for (int i = 0; i < kSeamCacheCap; i++)
    {
        SeamCacheEntry& rE = s_akWeldCache[i];
        if (rE.bUsed && SeamCacheKeysEqual(rE.kKey, arKey))
        {
            iVictim = i;
            break;
        }
        if (!rE.bUsed)
        {
            iVictim = i;
            break;
        }
        UInt32 uiAge = uiNow - rE.uiLastUse;
        if (uiAge >= uiOldestAge)
        {
            uiOldestAge = uiAge;
            iVictim = i;
        }
    }
    if (iVictim < 0)
        return;

    if (!abNoOp)
    {
        if (apOutData)
            apOutData->IncRefCount();
        if (apOutPart)
            apOutPart->IncRefCount();
        if (apOutTan)
            apOutTan->IncRefCount();
    }
    SeamCacheEntry& rSlot = s_akWeldCache[iVictim];
    if (rSlot.bUsed)
    {
        if (rSlot.pOutData)
            rSlot.pOutData->DecRefCount();
        if (rSlot.pOutPart)
            rSlot.pOutPart->DecRefCount();
        if (rSlot.pOutTan)
            rSlot.pOutTan->DecRefCount();
    }
    rSlot.bUsed = true;
    rSlot.bNoOp = abNoOp;
    rSlot.bHasTBN = abHasTBN;
    rSlot.uiLastUse = uiNow;
    rSlot.kKey = arKey;
    rSlot.pOutData = abNoOp ? 0 : apOutData;
    rSlot.pOutPart = abNoOp ? 0 : apOutPart;
    rSlot.pOutTan = abNoOp ? 0 : apOutTan;
}

static bool SeamHasCacheMiss(const std::vector<SeamCachePlan>& arPlans)
{
    for (size_t i = 0; i < arPlans.size(); i++)
    {
        if (!arPlans[i].bHit)
            return true;
    }
    return false;
}

static NiPointer<BSShaderPPLightingProperty> SeamClonePP(BSShaderPPLightingProperty* apPP)
{
    NiCloningProcess kProc;
    NiPointer<BSShaderPPLightingProperty> spClone = (BSShaderPPLightingProperty*)apPP->Clone(kProc);
    if (!spClone)
        return 0;
    // BSShaderLightingProperty::CopyMembers omits lighting metadata; copy scalar fields here.
    spClone->fForcedDarkness = apPP->fForcedDarkness;
    spClone->uiReferenceID = apPP->uiReferenceID;
    return spClone;
}

static BSShaderPPLightingProperty* SeamSwapPP(NiTriBasedGeom* apGeom, BSShaderPPLightingProperty* apOldPP,
                                              BSShaderPPLightingProperty* apNewPP)
{
    bool bRelight = !apOldPP->kLights.IsEmpty() && apGeom->GetParent();
    ShadowSceneNode* pSSN = bRelight ? BSShaderManager::GetShadowSceneNode(0) : 0;
    if (pSSN)
        pSSN->RemoveObject(apGeom->GetParent());
    apGeom->DetachProperty(apOldPP);
    apGeom->AttachProperty(apNewPP);
    apGeom->UpdateProperties();
    if (pSSN)
        pSSN->AddObject(apGeom->GetParent());
    return apNewPP;
}

static void SeamAttachSkinPartition(NiTriBasedGeom* apGeom, NiSkinInstance* apSkin, NiSkinData* apSkinData,
                                    NiSkinPartition* apPartition)
{
    UInt32 uiBones = apSkinData->GetBoneCount();
    NiAVObject** ppBones = uiBones ? new NiAVObject*[uiBones] : 0;
    if (uiBones)
        memcpy(ppBones, apSkin->GetBones(), uiBones * sizeof(NiAVObject*));
    NiPointer<NiSkinInstance> spNewSkin = new NiSkinInstance(apSkinData, apSkin->GetRootParent(), ppBones);
    spNewSkin->SetSkinPartition(apPartition);
    apGeom->SetSkinInstance(spNewSkin);
}

static bool SeamApplyCachedMesh(NiTriBasedGeom* apGeom, const SeamCacheHit& arHit, bool& arRtSynced)
{
    if (arHit.bNoOp)
        return true;
    if (!apGeom || !arHit.spOutData)
        return false;

    NiSkinInstance* pSkin = apGeom->GetSkinInstance();
    NiSkinData* pSkinData = (pSkin && arHit.spOutPart) ? pSkin->GetSkinData() : 0;

    BSShaderPPLightingProperty* pPP = 0;
    BSShaderPPLightingProperty::TangentSpaceData* pTan = 0;
    bool bApplyTBN = arHit.bHasTBN && arHit.spOutTan && SeamGetTBNProp(apGeom, pPP, pTan) && pTan != arHit.spOutTan;

    NiPointer<BSShaderPPLightingProperty> spPPClone;
    if (bApplyTBN && pPP->GetRefCount() > 1)
    {
        spPPClone = SeamClonePP(pPP);
        if (!spPPClone)
            return false;
    }

    SeamSyncOnce(arRtSynced);
    apGeom->SetModelData(arHit.spOutData);
    if (pSkin && pSkinData && arHit.spOutPart)
        SeamAttachSkinPartition(apGeom, pSkin, pSkinData, arHit.spOutPart);
    if (bApplyTBN)
    {
        if (spPPClone)
            pPP = SeamSwapPP(apGeom, pPP, spPPClone);
        pPP->StoreExtraDataPointers(arHit.spOutTan);
    }
    return true;
}

static bool SeamCommitMeshPose(SeamMeshPose& arPose, bool& arRtSynced, const SeamCachePlan* apPlan)
{
    if (!arPose.pGeom)
        return true;
    if (arPose.vDirtyWrites.empty())
    {
        if (apPlan && apPlan->bCanCache)
            SeamCachePut(apPlan->kKey, true, false, 0, 0, 0);
        return true;
    }
    NiTriBasedGeom* pGeom = arPose.pGeom;
    NiGeometryData* pData = pGeom->GetModelData();
    if (!pData || !pData->GetNormals())
        return true;
    const UInt32 uiVerts = pData->GetVertexCount();

    // Clone all shared mesh/skin/TBN state up front so a failed allocation leaves pGeom untouched.
    NiPointer<NiObject> spDataCopy;
    NiGeometryData* pTargetData = pData;
    if (pData->GetRefCount() > 1)
    {
        spDataCopy = SeamCloneGeometryData(pData);
        if (!spDataCopy)
            return false;
        pTargetData = (NiGeometryData*)(NiObject*)spDataCopy;
        if (!pTargetData->GetNormals())
            return false;
    }

    NiSkinInstance* pSkin = pGeom->GetSkinInstance();
    NiSkinData* pSkinData = 0;
    NiPointer<NiObject> spPartCopy;
    bool bCloneSkin = pSkin && pSkin->GetSkinPartition() &&
                      (pSkin->GetRefCount() > 1 || pSkin->GetSkinPartition()->GetRefCount() > 1);
    if (bCloneSkin)
    {
        pSkinData = pSkin->GetSkinData();
        if (pSkinData)
        {
            spPartCopy = pSkin->GetSkinPartition()->CloneFast();
            if (!spPartCopy)
                return false;
        }
        else
            bCloneSkin = false;
    }

    BSShaderPPLightingProperty* pPP = 0;
    BSShaderPPLightingProperty::TangentSpaceData* pTan = 0;
    bool bUpdateTBN = SeamGetTBNProp(pGeom, pPP, pTan);

    NiPointer<BSShaderPPLightingProperty> spPPClone;
    if (bUpdateTBN && pPP->GetRefCount() > 1)
    {
        spPPClone = SeamClonePP(pPP);
        if (!spPPClone)
            return false;
    }

    SeamSyncOnce(arRtSynced);

    if (spDataCopy)
    {
        pGeom->SetModelData(pTargetData);
        pData = pTargetData;
    }
    NiSkinPartition* pOutPart = 0;
    if (bCloneSkin)
    {
        pOutPart = (NiSkinPartition*)(NiObject*)spPartCopy;
        SeamAttachSkinPartition(pGeom, pSkin, pSkinData, pOutPart);
    }
    else if (pSkin && pSkin->GetSkinPartition())
    {
        NiSkinPartition* pPart = pSkin->GetSkinPartition();
        pOutPart = pPart;
        const NiSkinPartition::Partition* pParts = pPart->GetPartitions();
        bool bHasBuffData = false;
        if (pParts)
        {
            for (UInt32 uiP = 0; uiP < pPart->GetPartitionCount(); uiP++)
            {
                if (pParts[uiP].m_pkBuffData)
                {
                    bHasBuffData = true;
                    break;
                }
            }
        }
        if (bHasBuffData)
        {
            // Drop the old static VB chip so the welded normals repack once instead of forcing MUTABLE every frame.
            NiRenderer::RemoveSkinPartitionRendererData(pPart);
        }
    }

    if (bUpdateTBN)
    {
        if (spPPClone)
            pPP = SeamSwapPP(pGeom, pPP, spPPClone);
        pTan = pPP->GetExtraDataPointers();
        if (!pTan || !pTan->pTangentExtraData || !pTan->pBinormalExtraData)
            bUpdateTBN = false;
        else if (pTan->GetRefCount() > 1)
        {
            BSShaderPPLightingProperty::TangentSpaceData* pNewTan =
                new BSShaderPPLightingProperty::TangentSpaceData(true);
            pNewTan->pTangentExtraData = new NiPoint3[uiVerts];
            pNewTan->pBinormalExtraData = new NiPoint3[uiVerts];
            memcpy(pNewTan->pTangentExtraData, pTan->pTangentExtraData, uiVerts * sizeof(NiPoint3));
            memcpy(pNewTan->pBinormalExtraData, pTan->pBinormalExtraData, uiVerts * sizeof(NiPoint3));
            pPP->StoreExtraDataPointers(pNewTan);
            pTan = pNewTan;
        }
    }

    NiPoint3* pNorms = pData->GetNormals();
    for (size_t w = 0; w < arPose.vDirtyWrites.size(); w++)
    {
        const UInt32 u = arPose.vDirtyWrites[w].uiVert;
        if (u >= uiVerts)
            continue;
        NiPoint3 kOldNorm = pNorms[u];
        const NiPoint3 kNewNorm = arPose.vDirtyWrites[w].kNewBind;
        pNorms[u] = kNewNorm;
        if (bUpdateTBN && pTan)
        {
            if (kOldNorm.Unitize() > 0.0f && SeamIsFinite(kOldNorm))
            {
                NiPoint3 kT = SeamRotateMinimalArc(kOldNorm, kNewNorm, pTan->pTangentExtraData[u]);
                if (kT.Unitize() > 0.0f && SeamIsFinite(kT))
                    pTan->pTangentExtraData[u] = kT;
                NiPoint3 kB = SeamRotateMinimalArc(kOldNorm, kNewNorm, pTan->pBinormalExtraData[u]);
                if (kB.Unitize() > 0.0f && SeamIsFinite(kB))
                    pTan->pBinormalExtraData[u] = kB;
            }
            else
            {
                NiPoint3 kT = pTan->pTangentExtraData[u] - kNewNorm * kNewNorm.Dot(pTan->pTangentExtraData[u]);
                if (kT.Unitize() == 0.0f || !SeamIsFinite(kT))
                {
                    kT = (fabsf(kNewNorm.x) < 0.9f ? NiPoint3::UNIT_X : NiPoint3::UNIT_Y).Cross(kNewNorm);
                    kT.Unitize();
                }
                NiPoint3 kB = pTan->pBinormalExtraData[u] - kNewNorm * kNewNorm.Dot(pTan->pBinormalExtraData[u]);
                kB -= kT * kT.Dot(kB);
                if (kB.Unitize() <= 1e-4f || !SeamIsFinite(kB))
                {
                    kB = kNewNorm.Cross(kT);
                    kB.Unitize();
                }
                pTan->pTangentExtraData[u] = kT;
                pTan->pBinormalExtraData[u] = kB;
            }
        }
    }

    if (bUpdateTBN)
        pData->SetAdditionalGeometryData(pPP->CreateRendererSpecificProperty(pGeom));
    // Keep STATIC (unless VOLATILE) with KEEP_ALL so the next draw repacks once under the active skin decl.
    if (pData->GetConsistency() != NiGeometryData::VOLATILE)
        pData->SetConsistency(NiGeometryData::STATIC);
    pData->AddKeepFlags(NiGeometryData::KEEP_ALL);
    pData->MarkAsChanged(NiGeometryData::NORMAL_MASK);

    // Cache only fully cloned outputs so cached entries never alias unwelded source pointers.
    if (apPlan && apPlan->bCanCache && spDataCopy && (!pSkin || !pSkin->GetSkinPartition() || spPartCopy) &&
        (!bUpdateTBN || pTan != apPlan->kKey.pDstTan))
        SeamCachePut(apPlan->kKey, false, bUpdateTBN, pData, pOutPart, bUpdateTBN ? pTan : 0);
    return true;
}

static void SeamPrepareTierCache(int aiTier, const std::vector<NiTriBasedGeom*>& arDstGeoms,
                                 const std::vector<NiTriBasedGeom*>& arSrcGeoms, std::vector<SeamCachePlan>& arPlans)
{
    arPlans.assign(arDstGeoms.size(), SeamCachePlan());
    for (size_t i = 0; i < arDstGeoms.size(); i++)
    {
        if (SeamBuildCacheKey(aiTier, arDstGeoms[i], arSrcGeoms, arPlans[i].kKey))
        {
            arPlans[i].bCanCache = true;
            arPlans[i].bHit = SeamCacheLookup(arPlans[i].kKey, arPlans[i].kHit);
        }
    }
}

static void SeamFixTree(NiNode* apRoot, const TESObjectREFR* apRef, UInt32 auiFormID)
{
    if (!apRoot)
        return;
    std::vector<NiTriBasedGeom*> aRawGeoms[SEAM_TIER_COUNT];
    SeamCollectGeoms(apRoot, apRoot, aRawGeoms, 0);

    const bool bPairHeadUpper = !aRawGeoms[SEAM_HEAD].empty() && !aRawGeoms[SEAM_UPPER_BODY].empty();
    const bool bPairUpperArms = !aRawGeoms[SEAM_UPPER_BODY].empty() && !aRawGeoms[SEAM_ARMS].empty();
    const bool bPairArmsHand = !aRawGeoms[SEAM_ARMS].empty() && !aRawGeoms[SEAM_HAND].empty();
    const bool bPairUpperHand =
        aRawGeoms[SEAM_ARMS].empty() && !aRawGeoms[SEAM_UPPER_BODY].empty() && !aRawGeoms[SEAM_HAND].empty();
    const bool bPairLowerFoot = !aRawGeoms[SEAM_LOWER_BODY].empty() && !aRawGeoms[SEAM_FOOT].empty();

    if (!bPairHeadUpper && !bPairUpperArms && !bPairArmsHand && !bPairUpperHand && !bPairLowerFoot)
        return;

    UInt32 uiGeomCount = 0;
    const uint64_t uiPreHash = SeamComputeTreeHash(aRawGeoms, uiGeomCount);
    const UInt32 uiStampSlot = SeamStampSlot(apRoot);
    const SeamStampEntry& rStamp = s_akWeldStamps[uiStampSlot];
    if (rStamp.pRef == apRef && rStamp.uiFormID == auiFormID && rStamp.pRoot == apRoot &&
        rStamp.uiGeomCount == uiGeomCount && rStamp.uiHash == uiPreHash)
        return;

    std::vector<SeamCachePlan> aPlans[SEAM_TIER_COUNT];
    if (bPairUpperArms)
        SeamPrepareTierCache(SEAM_ARMS, aRawGeoms[SEAM_ARMS], aRawGeoms[SEAM_UPPER_BODY], aPlans[SEAM_ARMS]);
    if (bPairArmsHand)
        SeamPrepareTierCache(SEAM_HAND, aRawGeoms[SEAM_HAND], aRawGeoms[SEAM_ARMS], aPlans[SEAM_HAND]);
    else if (bPairUpperHand)
        SeamPrepareTierCache(SEAM_HAND, aRawGeoms[SEAM_HAND], aRawGeoms[SEAM_UPPER_BODY], aPlans[SEAM_HAND]);
    if (bPairLowerFoot)
        SeamPrepareTierCache(SEAM_FOOT, aRawGeoms[SEAM_FOOT], aRawGeoms[SEAM_LOWER_BODY], aPlans[SEAM_FOOT]);

    const bool bMissUpperArms = bPairUpperArms && SeamHasCacheMiss(aPlans[SEAM_ARMS]);
    const bool bMissArmsHand = bPairArmsHand && SeamHasCacheMiss(aPlans[SEAM_HAND]);
    const bool bMissUpperHand = bPairUpperHand && SeamHasCacheMiss(aPlans[SEAM_HAND]);
    const bool bMissLowerFoot = bPairLowerFoot && SeamHasCacheMiss(aPlans[SEAM_FOOT]);
    // Keep UpperBody -> Arms active if Hand missed so Hand sees identical Arms normals.
    const bool bRunUpperArms = bMissUpperArms || (bPairUpperArms && bMissArmsHand);

    const bool bNeedTier[SEAM_TIER_COUNT] = {bPairHeadUpper,
                                             bPairHeadUpper || bRunUpperArms || bMissUpperHand,
                                             bRunUpperArms || bMissArmsHand,
                                             bMissArmsHand || bMissUpperHand,
                                             bMissLowerFoot,
                                             bMissLowerFoot};
    SeamScratch kScratch;
    std::vector<SeamMeshPose> aTiers[SEAM_TIER_COUNT];
    std::vector<size_t> aPoseIdx[SEAM_TIER_COUNT];
    for (int t = 0; t < SEAM_TIER_COUNT; t++)
    {
        if (!bNeedTier[t])
            continue;
        aTiers[t].reserve(aRawGeoms[t].size());
        aPoseIdx[t].assign(aRawGeoms[t].size(), (size_t)-1);
        for (size_t i = 0; i < aRawGeoms[t].size(); i++)
        {
            aTiers[t].push_back(SeamMeshPose());
            if (!SeamBuildMeshPositions(aRawGeoms[t][i], apRoot, aTiers[t].back(), kScratch))
                aTiers[t].pop_back();
            else
                aPoseIdx[t][i] = aTiers[t].size() - 1;
        }
    }

    // Mark per-pair overlap boxes first so bone normal matrices are built only for seam-vicinity vertices.
    if (bPairHeadUpper)
        SeamMarkOverlapBoxes(aTiers[SEAM_HEAD], aTiers[SEAM_UPPER_BODY], 0.5f);
    if (bRunUpperArms)
        SeamMarkOverlapBoxes(aTiers[SEAM_UPPER_BODY], aTiers[SEAM_ARMS], 0.5f);
    if (bMissArmsHand)
        SeamMarkOverlapBoxes(aTiers[SEAM_ARMS], aTiers[SEAM_HAND], 0.5f);
    else if (bMissUpperHand)
        SeamMarkOverlapBoxes(aTiers[SEAM_UPPER_BODY], aTiers[SEAM_HAND], 0.5f);
    if (bMissLowerFoot)
        SeamMarkOverlapBoxes(aTiers[SEAM_LOWER_BODY], aTiers[SEAM_FOOT], 0.5f);

    for (int t = 0; t < SEAM_TIER_COUNT; t++)
    {
        for (size_t i = 0; i < aTiers[t].size(); i++)
        {
            SeamBuildMeshLinear(aTiers[t][i], kScratch);
            SeamBuildMeshBoundary(aTiers[t][i], kScratch);
        }
    }

    // One-way descending weld (Head -> UpperBody -> Arms -> Hand, LowerBody -> Foot); Head/Ears/LowerBody stay
    // read-only.
    if (bPairHeadUpper)
        SeamPropagateTier(aTiers[SEAM_HEAD], aTiers[SEAM_UPPER_BODY], 0.5f, kScratch);
    if (bRunUpperArms)
        SeamPropagateTier(aTiers[SEAM_UPPER_BODY], aTiers[SEAM_ARMS], 0.5f, kScratch);
    if (bMissArmsHand)
        SeamPropagateTier(aTiers[SEAM_ARMS], aTiers[SEAM_HAND], 0.5f, kScratch);
    else if (bMissUpperHand)
        SeamPropagateTier(aTiers[SEAM_UPPER_BODY], aTiers[SEAM_HAND], 0.5f, kScratch);
    if (bMissLowerFoot)
        SeamPropagateTier(aTiers[SEAM_LOWER_BODY], aTiers[SEAM_FOOT], 0.5f, kScratch);

    bool bRtSynced = false;
    bool bAllOk = true;
    static const int s_aiWriteTiers[] = {SEAM_UPPER_BODY, SEAM_ARMS, SEAM_HAND, SEAM_FOOT};
    for (size_t w = 0; w < sizeof(s_aiWriteTiers) / sizeof(s_aiWriteTiers[0]); w++)
    {
        int t = s_aiWriteTiers[w];
        if (t == SEAM_UPPER_BODY)
        {
            for (size_t i = 0; i < aTiers[t].size(); i++)
            {
                if (bPairHeadUpper)
                    SeamFeatherOneRing(aTiers[t][i], 0.5f, kScratch);
                if (!SeamCommitMeshPose(aTiers[t][i], bRtSynced, 0))
                    bAllOk = false;
            }
            continue;
        }
        if (aPlans[t].empty())
            continue;
        for (size_t i = 0; i < aRawGeoms[t].size(); i++)
        {
            if (aPlans[t][i].bHit)
            {
                if (!SeamApplyCachedMesh(aRawGeoms[t][i], aPlans[t][i].kHit, bRtSynced))
                    bAllOk = false;
            }
            else if (!aPoseIdx[t].empty() && aPoseIdx[t][i] != (size_t)-1)
            {
                if (!SeamCommitMeshPose(aTiers[t][aPoseIdx[t][i]], bRtSynced, &aPlans[t][i]))
                    bAllOk = false;
            }
        }
    }

    if (bAllOk)
    {
        UInt32 uiPostCount = 0;
        uint64_t uiPostHash = SeamComputeTreeHash(aRawGeoms, uiPostCount);
        SeamStampEntry kEntry = {apRef, auiFormID, apRoot, uiPostCount, uiPostHash};
        s_akWeldStamps[uiStampSlot] = kEntry;
    }
}
}  // namespace

void SeamWeld::FixNPCNormals(TESObjectREFR* apRef)
{
    if (!apRef)
        return;
    const UInt32 uiFormID = apRef->GetFormID();
    if (apRef == pPlayer)
    {
        NiNode* p3D = (NiNode*)pPlayer->Get3D(false);
        SeamFixTree(p3D, apRef, uiFormID);
        // First-person uses a separate scene graph and skeleton (sp1stPerson3D); weld it independently.
        NiNode* p1st = (NiNode*)pPlayer->Get3D(true);
        if (p1st && p1st != p3D)
            SeamFixTree(p1st, apRef, uiFormID);
        return;
    }
    SeamFixTree((NiNode*)apRef->Get3D(), apRef, uiFormID);
}

void SeamWeld::ClearCache()
{
    memset(s_akWeldStamps, 0, sizeof(s_akWeldStamps));
    for (int i = 0; i < kSeamCacheCap; i++)
    {
        SeamCacheEntry& rSlot = s_akWeldCache[i];
        if (!rSlot.bUsed)
            continue;
        if (rSlot.pOutData)
            rSlot.pOutData->DecRefCount();
        if (rSlot.pOutPart)
            rSlot.pOutPart->DecRefCount();
        if (rSlot.pOutTan)
            rSlot.pOutTan->DecRefCount();
        memset(&rSlot, 0, sizeof(rSlot));
    }
    s_uiSeamCacheTick = 0;
}

#endif
