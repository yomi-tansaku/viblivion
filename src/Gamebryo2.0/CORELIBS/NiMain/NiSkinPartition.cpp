// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTAllocSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <limits.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include <string.h>

// INIT PC1.2.1 0x00A0A1E0 XB1.2.1 ? PC1.2 0x00A061F0 PC1.1 0x009DEE70 PC1.0 0x009CD840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF24 XB1.2.1 ? PC1.2 0x00BA4E24 PC1.1 0x00B63964 PC1.0 0x00B49CEC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSkinPartition, NiObject);

// FUNCTION PC1.2.1 0x0072D260 XB1.2.1 ? PC1.2 0x008F8C80 PC1.1 0x00768B90 PC1.0 0x00768E80 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, float >::~NiTMapBase();

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072C420 XB1.2.1 ? PC1.2 0x008F7E20 PC1.1 0x007682B0 PC1.0 0x007685A0 XB1.0 ?.
NiSkinPartition::Partition::Partition()
{
    m_pusBones = NULL;
    m_pfWeights = NULL;
    m_pusVertexMap = NULL;
    m_pucBonePalette = NULL;
    m_pusTriList = NULL;
    m_pusStripLengths = NULL;
    m_usStrips = 0;
    m_pkBuffData = NULL;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072C450 XB1.2.1 0x826244B8 PC1.2 0x008F7E50 PC1.1 0x007682E0 PC1.0 0x007685D0 XB1.0 ?.
NiSkinPartition::Partition::~Partition()
{
    NiFree(m_pusBones);
    NiFree(m_pfWeights);
    NiFree(m_pusVertexMap);
    NiFree(m_pucBonePalette);
    NiFree(m_pusTriList);
    NiFree(m_pusStripLengths);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C4A0 XB1.2.1 ? PC1.2 0x008F7EA0 PC1.1 0x00768330 PC1.0 0x00768620 XB1.0 ?.
UInt32 NiSkinPartition::Partition::GetStripLengthSum() const
{
    unsigned int uiStripLengthSum = 0;

    for (unsigned int i = 0; i < m_usStrips; i++)
    {
        uiStripLengthSum += m_pusStripLengths[i];
    }

    return uiStripLengthSum;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0072D860 XB1.2.1 0x82625F20 PC1.2 0x008F9280 PC1.1 0x00769190 PC1.0 0x00769480 XB1.0 ?.
void NiSkinPartition::Partition::LoadBinary(NiStream& kStream)
{
    NiStreamLoadBinary(kStream, m_usVertices);
    NiStreamLoadBinary(kStream, m_usTriangles);
    NiStreamLoadBinary(kStream, m_usBones);
    NiStreamLoadBinary(kStream, m_usStrips);
    NiStreamLoadBinary(kStream, m_usBonesPerVertex);
    
    m_pusBones = new unsigned short[m_usBones];
    NiStreamLoadBinary(kStream, m_pusBones, m_usBones);
    
    NiBool bHasMap;

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 18))
    {
        NiStreamLoadBinary(kStream, bHasMap);
    }
    else
    {
        bHasMap = true;
    }
    
    if (bHasMap)
    {
        m_pusVertexMap = new unsigned short[m_usVertices];
        NiStreamLoadBinary(kStream, m_pusVertexMap, m_usVertices);
    }
    
    unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;

    NiBool bHasWeights;
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 18))
    {
        NiStreamLoadBinary(kStream, bHasWeights);
    }
    else
    {
        bHasWeights = true;
    }

    if (bHasWeights)
    {
        m_pfWeights = new float[uiInteractions];
        NiStreamLoadBinary(kStream, m_pfWeights, uiInteractions);
    }

    unsigned int uiListLen;

    if (m_usStrips == 0)
    {
        uiListLen = 3 * m_usTriangles;
    }
    else
    {
        m_pusStripLengths = new unsigned short[m_usStrips];
        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);
        uiListLen = GetStripLengthSum();
    }

    NiBool bHasList;
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 18))
    {
        NiStreamLoadBinary(kStream, bHasList);
    }
    else
    {
        bHasList = true;
    }

    if (bHasList)
    {
        m_pusTriList = new unsigned short[uiListLen];
        NiStreamLoadBinary(kStream, m_pusTriList, uiListLen);
    }

    NiBool bHasPalette;    
    NiStreamLoadBinary(kStream, bHasPalette);
    if (bHasPalette)
    {
        m_pucBonePalette = NiAlloc(unsigned char, uiInteractions);
        NiStreamLoadBinary(kStream, m_pucBonePalette, uiInteractions);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072DBC0 XB1.2.1 0x826262D0 PC1.2 0x008F95E0 PC1.1 0x00769480 PC1.0 0x00769770 XB1.0 ?.
void NiSkinPartition::Partition::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, m_usVertices);
    NiStreamSaveBinary(kStream, m_usTriangles);
    NiStreamSaveBinary(kStream, m_usBones);
    NiStreamSaveBinary(kStream, m_usStrips);
    NiStreamSaveBinary(kStream, m_usBonesPerVertex);
    
    NiStreamSaveBinary(kStream, m_pusBones, m_usBones);

    NiBool bHasMap = (m_pusVertexMap != NULL);
    NiStreamSaveBinary(kStream, bHasMap);
    if (bHasMap)
    {
        NiStreamSaveBinary(kStream, m_pusVertexMap, m_usVertices);
    }

    unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;

    NiBool bHasWeights = (m_pfWeights != NULL);
    NiStreamSaveBinary(kStream, bHasWeights);
    if (bHasWeights)
    {
        NiStreamSaveBinary(kStream, m_pfWeights, uiInteractions);
    }

    unsigned int uiListLen;
    
    if (m_usStrips == 0)
    {
        uiListLen = 3 * m_usTriangles;
    }
    else
    {
        NiStreamSaveBinary(kStream, m_pusStripLengths, m_usStrips);
        unsigned int uiStripLengthSum = GetStripLengthSum();
        uiListLen = uiStripLengthSum;
    }

    NiBool bHasList = (m_pusTriList != NULL);
    NiStreamSaveBinary(kStream, bHasList);
    if (bHasList)
    {
        NiStreamSaveBinary(kStream, m_pusTriList, uiListLen);
    }

    NiBool bHasPalette = (m_pucBonePalette != NULL);
    NiStreamSaveBinary(kStream, bHasPalette);
    if (bHasPalette)
    {
        NiStreamSaveBinary(kStream, m_pucBonePalette, uiInteractions);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C4C0 XB1.2.1 0x82624520 PC1.2 0x008F7EC0 PC1.1 0x00768350 PC1.0 0x00768640 XB1.0 ?.
bool NiSkinPartition::Partition::IsEqual(const Partition& kPartition)
{
    if (m_usVertices != kPartition.m_usVertices)
        return false;
    if (m_usTriangles != kPartition.m_usTriangles)
        return false;
    if (m_usBones != kPartition.m_usBones)
        return false;
    if (m_usStrips != kPartition.m_usStrips)
        return false;
    if (m_usBonesPerVertex != kPartition.m_usBonesPerVertex)
        return false;
    
    if (memcmp(m_pusBones, kPartition.m_pusBones,
        sizeof(m_pusBones[0]) * m_usBones))
    {
        return false;
    }

    if (memcmp(m_pusVertexMap, kPartition.m_pusVertexMap,
        sizeof(m_pusVertexMap[0]) * m_usVertices))
    {
        return false;
    }

    unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;

    if (memcmp(m_pfWeights, kPartition.m_pfWeights,
        sizeof(m_pfWeights[0]) * uiInteractions))
    {
        return false;
    }

    if (m_usStrips == 0)
    {
        if (memcmp(m_pusTriList, kPartition.m_pusTriList,
            sizeof(m_pusTriList[0]) * 3 * m_usTriangles))
        {
            return false;
        }
    }
    else
    {
        if (memcmp(m_pusStripLengths, kPartition.m_pusStripLengths,
            sizeof(m_pusStripLengths[0]) * m_usStrips))
        {
            return false;
        }

        unsigned int uiStripLengthSum = GetStripLengthSum();
        if (memcmp(m_pusTriList, kPartition.m_pusTriList,
            sizeof(m_pusTriList[0]) * uiStripLengthSum))
        {
            return false;
        }
    }

    if ((m_pucBonePalette == NULL) != (kPartition.m_pucBonePalette == NULL))
        return false;

    if (m_pucBonePalette != NULL)
    {
        if (memcmp(m_pucBonePalette, kPartition.m_pucBonePalette,
            sizeof(m_pucBonePalette[0]) * uiInteractions))
        {
            return false;
        }
    }

    return true;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072C980 XB1.2.1 0x826247D8 PC1.2 0x008F8380 PC1.1 0x00768460 PC1.0 0x00768750 XB1.0 ?.
NiSkinPartition::NiSkinPartition()
{
    m_pkPartitions = NULL;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C9B0 XB1.2.1 0x82624820 PC1.2 0x008F83B0 PC1.1 0x00768490 PC1.0 0x00768780 XB1.0 ?.
NiSkinPartition::~NiSkinPartition()
{
    NiRenderer::RemoveSkinPartitionRendererData(this);
    delete[] m_pkPartitions;
}

#ifdef VIBLIVION
NiSkinPartition* NiSkinPartition::CloneFast() const
{
    NiSkinPartition* pkCopy = new NiSkinPartition;
    if (!pkCopy)
        return NULL;
    pkCopy->m_uiPartitions = m_uiPartitions;
    if (!m_uiPartitions || !m_pkPartitions)
        return pkCopy;
    pkCopy->m_pkPartitions = new Partition[m_uiPartitions];
    for (UInt32 i = 0; i < m_uiPartitions; i++)
    {
        const Partition& rSrc = m_pkPartitions[i];
        Partition& rDst = pkCopy->m_pkPartitions[i];
        rDst.m_usVertices = rSrc.m_usVertices;
        rDst.m_usTriangles = rSrc.m_usTriangles;
        rDst.m_usBones = rSrc.m_usBones;
        rDst.m_usStrips = rSrc.m_usStrips;
        rDst.m_usBonesPerVertex = rSrc.m_usBonesPerVertex;
        rDst.m_pkBuffData = NULL;

        if (rSrc.m_pusBones && rSrc.m_usBones)
        {
            rDst.m_pusBones = NiAlloc(unsigned short, rSrc.m_usBones);
            memcpy(rDst.m_pusBones, rSrc.m_pusBones, rSrc.m_usBones * sizeof(unsigned short));
        }
        if (rSrc.m_pusVertexMap && rSrc.m_usVertices)
        {
            rDst.m_pusVertexMap = NiAlloc(unsigned short, rSrc.m_usVertices);
            memcpy(rDst.m_pusVertexMap, rSrc.m_pusVertexMap, rSrc.m_usVertices * sizeof(unsigned short));
        }
        UInt32 uiInteractions = (UInt32)rSrc.m_usBonesPerVertex * (UInt32)rSrc.m_usVertices;
        if (rSrc.m_pfWeights && uiInteractions)
        {
            rDst.m_pfWeights = NiAlloc(float, uiInteractions);
            memcpy(rDst.m_pfWeights, rSrc.m_pfWeights, uiInteractions * sizeof(float));
        }
        if (rSrc.m_pucBonePalette && uiInteractions)
        {
            rDst.m_pucBonePalette = NiAlloc(unsigned char, uiInteractions);
            memcpy(rDst.m_pucBonePalette, rSrc.m_pucBonePalette, uiInteractions * sizeof(unsigned char));
        }
        UInt32 uiListLen = 0;
        if (rSrc.m_usStrips == 0)
            uiListLen = 3u * rSrc.m_usTriangles;
        else if (rSrc.m_pusStripLengths)
        {
            rDst.m_pusStripLengths = NiAlloc(unsigned short, rSrc.m_usStrips);
            memcpy(rDst.m_pusStripLengths, rSrc.m_pusStripLengths, rSrc.m_usStrips * sizeof(unsigned short));
            for (UInt16 s = 0; s < rSrc.m_usStrips; s++)
                uiListLen += rSrc.m_pusStripLengths[s];
        }
        if (rSrc.m_pusTriList && uiListLen)
        {
            rDst.m_pusTriList = NiAlloc(unsigned short, uiListLen);
            memcpy(rDst.m_pusTriList, rSrc.m_pusTriList, uiListLen * sizeof(unsigned short));
        }
    }
    return pkCopy;
}
#endif

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072E010 XB1.2.1 0x82627500 PC1.2 0x008F9A30 PC1.1 0x007698C0 PC1.0 0x00769BB0 XB1.0 ?.
void NiSkinPartition::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiPartitions);

    m_pkPartitions = new Partition[m_uiPartitions];

    for (unsigned int i = 0; i < m_uiPartitions; i++)
    {
        m_pkPartitions[i].LoadBinary(kStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiSkinPartition::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072E100 XB1.2.1 0x82627628 PC1.2 0x008F9B20 PC1.1 0x00769990 PC1.0 0x00769C80 XB1.0 ?.
void NiSkinPartition::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiPartitions);

    for (unsigned int i = 0; i < m_uiPartitions; i++)
    {
        m_pkPartitions[i].SaveBinary(kStream);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CB20 XB1.2.1 0x82624910 PC1.2 0x008F8520 PC1.1 0x007685E0 PC1.0 0x007688D0 XB1.0 ?.
bool NiSkinPartition::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiSkinPartition* pkSkinPartition = (NiSkinPartition*) pkObject;

    if (m_uiPartitions != pkSkinPartition->m_uiPartitions)
    {
        return false;
    }

    for (unsigned int i = 0; i < m_uiPartitions; i++)
    {
        if (!m_pkPartitions[i].IsEqual(pkSkinPartition->m_pkPartitions[i]))
        {
            return false;
        }
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiSkinPartition::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x0072D160 XB1.2.1 0x82625358 PC1.2 0x008F8B80 PC1.1 0x00768AA0 PC1.0 0x00768D90 XB1.0 ?.

// FUNCTION PC1.2.1 0x0072CA40 XB1.2.1 0x82625468 PC1.2 0x008F8440 PC1.1 0x00768510 PC1.0 0x00768800 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CAA0 XB1.2.1 0x826248A0 PC1.2 0x008F84A0 PC1.1 0x00768570 PC1.0 0x00768860 XB1.0 ?.
NiObject* NiSkinPartition::CreateObject()
{
    return new NiSkinPartition;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0072CC30 XB1.2.1 ? PC1.2 0x008F8650 PC1.1 F0x00415D30 PC1.0 F0x0042F720 XB1.0 ?.

// Gamebryo 2.0 SetAt: an existing item is cleared and set again.
template <>
// Name src: EXE. Args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0072CB90 XB1.2.1 0x826249A0 PC1.2 0x008F85A0 PC1.1 0x00676DF0 PC1.0 0x006E3B90 XB1.0 ?.
void NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, float>::SetAt(unsigned int key, float val)
{
    const UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<unsigned int, float>* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, val);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0072E170 XB1.2.1 ? PC1.2 0x008F9B90 PC1.1 0x00456CE0 PC1.0 0x00494390 XB1.0 ?.
template class NiTPointerMap<unsigned int,float>;

// Skin partitioning algorithm (CreateVertexInteractions ..

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline int MaxU(int a, int b) { return a > b ? a : b; }

//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool Degenerate(const unsigned short* pusIndices)
{
    // Do the indices define a degenerate triangle?
    return
        pusIndices[0] == pusIndices[1] ||
        pusIndices[1] == pusIndices[2] ||
        pusIndices[2] == pusIndices[0];
}

//---------------------------------------------------------------------------
class NiSkinPartition::Interaction
{
public:
    unsigned int m_uiBone;  // Name src: Gamebryo 1.2.2.6
    float m_fWeight;  // Name src: Gamebryo 1.2.2.6
};

//---------------------------------------------------------------------------
class NiSkinPartition::VertexInteractions : 
    public NiTPrimitiveSet<NiSkinPartition::Interaction>
{
public:
    unsigned int GetBone(unsigned int i) const;
    float GetWeight(unsigned int i) const;
    float FindWeight(unsigned int uiBone) const;
    bool RemoveBone(unsigned int uiBone);
    void Unitize();
    void SortByWeight();
    void Truncate(unsigned int uiBones);
    bool SameBones(const VertexInteractions& kI) const;
protected:
    static int CompareWeights(const void* pv0, const void* pv1);
};

//---------------------------------------------------------------------------
class NiSkinPartition::BoneSet : public NiUnsignedShortSet
{
public:
    bool Contains(const BoneSet& kThat) const;
    unsigned int MergedSize(const BoneSet& kThat) const;
    void Merge(const BoneSet& kThat);
    bool ContainsTriangle(const unsigned short* pusTriangle,
        const VertexInteractions* pkVertex) const;
    bool ContainsVertex(const VertexInteractions& kVertex) const;
    void Sort();
protected:
    static int CompareBones(const void* pv0, const void* pv1);
};

//---------------------------------------------------------------------------
class NiSkinPartition::BoneSetMerger
{
public:
    BoneSetMerger(const BoneSet& kSet0, const BoneSet& kSet1);
    bool Done() const;
    unsigned short GetNext();
protected:
    unsigned int m_uiIndex[2];  // Name src: Gamebryo 1.2.2.6
    unsigned short m_usEl[2];  // Name src: Gamebryo 1.2.2.6
    const BoneSet& m_kSet0;  // Name src: Gamebryo 1.2.2.6
    const BoneSet& m_kSet1;  // Name src: Gamebryo 1.2.2.6
};

//---------------------------------------------------------------------------
class NiSkinPartition::TriangleSet : public NiUnsignedShortSet
{
public:
    void AddTriangles(unsigned int uiPartition,
        const unsigned int* puiTriangleToPartition, unsigned int uiTriangles);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x0072CC50 XB1.2.1 0x82624C20 PC1.2 0x008F8670 PC1.1 0x00768650 PC1.0 0x00768940 XB1.0 ?.
template void NiTAllocSet<NiSkinPartition::Interaction, NiTMallocInterface<NiSkinPartition::Interaction> >::Realloc(unsigned int);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0072CCC0 XB1.2.1 0x82624CD0 PC1.2 0x008F86E0 PC1.1 0x007686C0 PC1.0 0x007689B0 XB1.0 ?.
template void NiTAllocSet<unsigned short, NiTMallocInterface<unsigned short> >::Realloc(unsigned int);

//---------------------------------------------------------------------------
// NiSkinPartition::VertexInteractions member functions

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiSkinPartition::VertexInteractions::GetBone(
    unsigned int i) const
{
    return GetAt(i).m_uiBone;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiSkinPartition::VertexInteractions::GetWeight(unsigned int i) 
    const
{
    return GetAt(i).m_fWeight;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float NiSkinPartition::VertexInteractions::FindWeight(unsigned int uiBone)
    const
{
    unsigned int b;

    for (b = 0; b < m_uiUsed; b++)
    {
        if (GetAt(b).m_uiBone == uiBone)
            return GetAt(b).m_fWeight;
    }

    return 0.0f;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CD30 XB1.2.1 0x82624D80 PC1.2 0x008F8750 PC1.1 0x00768720 PC1.0 0x00768A10 XB1.0 ?.
void NiSkinPartition::VertexInteractions::Unitize()
{
    unsigned int b;
    float fWeightSum = 0.0f;
    
    for (b = 0; b < m_uiUsed; b++)
    {
        fWeightSum += GetAt(b).m_fWeight;
    }

    assert(fWeightSum != 0.0f);
    
    float fScale = 1.0f / fWeightSum;
    
    for (b = 0; b < m_uiUsed; b++)
    {
        m_pBase[b].m_fWeight *= fScale;
    }
}

//---------------------------------------------------------------------------
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiSkinPartition::VertexInteractions::RemoveBone(unsigned int uiBone)
{
    unsigned int b;

    for (b = 0; b < m_uiUsed; b++)
    {
        if (GetAt(b).m_uiBone == uiBone)
        {
            // Bones are sorted. Do an ordered remove so that they stay sorted.
            OrderedRemoveAt(b);
            return true;
        }
    }

    return false;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiSkinPartition::VertexInteractions::SortByWeight()
{
    qsort(m_pBase, GetSize(), sizeof(m_pBase[0]), CompareWeights);
}

//---------------------------------------------------------------------------
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C3B0 XB1.2.1 ? PC1.2 0x008F7DB0 PC1.1 0x00768250 PC1.0 0x00768540 XB1.0 ?.
int NiSkinPartition::VertexInteractions::CompareWeights(const void* pv0,
    const void* pv1)
{
    // compare function used by qsort

    float fWeight0, fWeight1;

    fWeight0 = ((Interaction*) pv0)->m_fWeight;
    fWeight1 = ((Interaction*) pv1)->m_fWeight;

    // Compare such that larger weights will be first:

    if (fWeight0 > fWeight1)
        return -1;
    if (fWeight0 < fWeight1)
        return 1;
    return 0;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiSkinPartition::VertexInteractions::Truncate(unsigned int uiBones)
{
    m_uiUsed = uiBones;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiSkinPartition::VertexInteractions::SameBones(
    const VertexInteractions& kI) const
{
    if (m_uiUsed != kI.m_uiUsed)
        return false;

    for (unsigned int b = 0; b < m_uiUsed; b++)
    {

        if (m_pBase[b].m_uiBone != kI.m_pBase[b].m_uiBone)
            return false;
    }

    return true;
}

//---------------------------------------------------------------------------
// NiSkinPartition::BoneSet member functions

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CDF0 XB1.2.1 0x82624EF8 PC1.2 0x008F8810 PC1.1 0x007687A0 PC1.0 0x00768A90 XB1.0 ?.
bool NiSkinPartition::BoneSet::Contains(const BoneSet& kThat) const
{
    // This function returns true if kThat is a subset of "this".
    // Assumes "this" and kThat have been sorted.

    unsigned int uiThis = 0, uiThat = 0;

    while (uiThat < kThat.GetSize())
    {
        while (uiThis < GetSize() && GetAt(uiThis) < kThat.GetAt(uiThat))
        {
            uiThis++;
        }

        if (uiThis == GetSize() || GetAt(uiThis) != kThat.GetAt(uiThat))
        {
            return false;
        }

        uiThis++;
        uiThat++;
    }

    return true;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072D2B0 XB1.2.1 0x826255A0 PC1.2 0x008F8CD0 PC1.1 0x00768C60 PC1.0 0x00768F50 XB1.0 ?.
unsigned int NiSkinPartition::BoneSet::MergedSize(const BoneSet& kThat) const
{
    BoneSetMerger kMerger(*this, kThat);
    unsigned int uiMergeSize = 0;

    while (!kMerger.Done())
    {
        kMerger.GetNext();
        uiMergeSize++;
    }

    return uiMergeSize;
}

//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0072D330 XB1.2.1 0x82625630 PC1.2 0x008F8D50 PC1.1 0x00768CC0 PC1.0 0x00768FB0 XB1.0 ?.
void NiSkinPartition::BoneSet::Merge(const BoneSet& kThat)
{
    // Add all elements of kThat to "this".

    BoneSetMerger kMerger(*this, kThat);
    unsigned int uiMergeSize = 0;
    unsigned int uiNewAlloced = GetSize() + kThat.GetSize();
    unsigned short* pusNewBase = new unsigned short[uiNewAlloced];
    assert(pusNewBase != NULL);

    while (!kMerger.Done())
    {
        pusNewBase[uiMergeSize++] = kMerger.GetNext();
    }

    NiFree(m_pBase);
    m_pBase = pusNewBase;
    m_uiAlloced = uiNewAlloced;
    m_uiUsed = uiMergeSize;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072D3E0 XB1.2.1 0x82625700 PC1.2 0x008F8E00 PC1.1 0x00768D60 PC1.0 0x00769050 XB1.0 ?.
bool NiSkinPartition::BoneSet::ContainsTriangle(
    const unsigned short* pusTriangle, const VertexInteractions* pkVertex)
    const
{
    unsigned int v;

    for (v = 0; v < 3; v++)
    {
        if (!ContainsVertex(pkVertex[pusTriangle[v]]))
            return false;
    }

    return true;
}

//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072CE60 XB1.2.1 0x82624FA0 PC1.2 0x008F8880 PC1.1 0x00768810 PC1.0 0x00768B00 XB1.0 ?.
bool NiSkinPartition::BoneSet::ContainsVertex(const VertexInteractions& kVertex) const
{
    // "this" is assumed to be sorted.

    // In order to "contain" a vertex, the boneset must include every bone
    // that influences the vertex.

    unsigned int b, uiVertexBones = kVertex.GetSize();
    
    for (b = 0; b < uiVertexBones; b++)
    {
        unsigned short usBone = kVertex.GetBone(b);
        
        if (bsearch(&usBone, m_pBase, GetSize(), sizeof(m_pBase[0]),
            CompareBones) == NULL)
        {
            return false;
        }
    }

    return true;
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiSkinPartition::BoneSet::Sort()
{
    qsort(m_pBase, GetSize(), sizeof(m_pBase[0]), CompareBones);
}

//---------------------------------------------------------------------------
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072C400 XB1.2.1 ? PC1.2 0x008F7E00 PC1.1 0x00768290 PC1.0 0x00768580 XB1.0 ?.
int NiSkinPartition::BoneSet::CompareBones(const void* pv0, const void* pv1)
{
    // compare function used by qsort and bsearch

    unsigned short usBone0, usBone1;

    usBone0 = *((unsigned short*) pv0);
    usBone1 = *((unsigned short*) pv1);

    if (usBone0 < usBone1)
        return -1;
    if (usBone0 > usBone1)
        return 1;
    return 0;
}

//---------------------------------------------------------------------------
// NiSkinPartition::BoneSetMerger member functions

//---------------------------------------------------------------------------
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiSkinPartition::BoneSetMerger::BoneSetMerger(const BoneSet& kSet0,
    const BoneSet& kSet1)
    : m_kSet0(kSet0), m_kSet1(kSet1)
{
    m_uiIndex[0] = m_uiIndex[1] = 0;
    m_usEl[0] = kSet0.GetAt(0);
    m_usEl[1] = kSet1.GetAt(0);

    // Both sets are assumed to have been sorted.
}

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiSkinPartition::BoneSetMerger::Done() const
{
    return m_usEl[0] == USHRT_MAX && m_usEl[1] == USHRT_MAX;
}

//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CEC0 XB1.2.1 0x82625020 PC1.2 0x008F88E0 PC1.1 0x00768870 PC1.0 0x00768B60 XB1.0 ?.
unsigned short NiSkinPartition::BoneSetMerger::GetNext()
{
    unsigned short usNext;

    if (m_usEl[1] < m_usEl[0])
    {
        usNext = m_usEl[1];

        m_usEl[1] = ++m_uiIndex[1] < m_kSet1.GetSize() ? 
            m_kSet1.GetAt(m_uiIndex[1]) : USHRT_MAX;

        assert(usNext < m_usEl[1]);
    }
    else 
    {
        usNext = m_usEl[0];

        if (m_usEl[1] == m_usEl[0])
        {
            m_usEl[1] = ++m_uiIndex[1] < m_kSet1.GetSize() ? 
                m_kSet1.GetAt(m_uiIndex[1]) : USHRT_MAX;
            
            assert(usNext < m_usEl[1]);
        }
        
        m_usEl[0] = (++m_uiIndex[0] < m_kSet0.GetSize()) ? 
            m_kSet0.GetAt(m_uiIndex[0]) : USHRT_MAX;

        assert(usNext < m_usEl[0]);
    }

    return usNext;
}

//---------------------------------------------------------------------------
// NiSkinPartition::TriangleSet member functions

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072D420 XB1.2.1 0x82625770 PC1.2 0x008F8E40 PC1.1 0x00768DA0 PC1.0 0x00769090 XB1.0 ?.
void NiSkinPartition::TriangleSet::AddTriangles(unsigned int uiPartition,
    const unsigned int* puiTriangleToPartition, unsigned int uiTriangles)
{
    for (unsigned int t = 0; t < uiTriangles; t++)
    {
        if (puiTriangleToPartition[t] == uiPartition)
        {
            Add(t);
        }
    }
}

//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiSkinPartition::Partition::PostPrecache(bool bKeepTriList)
{
    // Delete everything except strip lengths and bone indices.

    operator delete(m_pfWeights);
    m_pfWeights = 0;
    operator delete(m_pusVertexMap);
    m_pusVertexMap = 0;
    operator delete(m_pucBonePalette);
    m_pucBonePalette = 0;
    if (!bKeepTriList)
    {
        operator delete(m_pusTriList);
        m_pusTriList = 0;
    }
}

//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0072D480 XB1.2.1 0x82625808 PC1.2 0x008F8EA0 PC1.1 0x00768E00 PC1.0 0x007690F0 XB1.0 ?.
void NiSkinPartition::Partition::Create(const TriangleSet& kTriangles, const BoneSet& kBones, const NiTriBasedGeomData* pkTriData, const VertexInteractions* pkVertexInteraction, bool bNeedPalette, bool bForcePalette, unsigned char ucBonesPerVertex, unsigned int uiMaxBones)
{
    unsigned int v, b;

    m_usBones = NiMax(kBones.GetSize(), ucBonesPerVertex);
    m_usTriangles = kTriangles.GetSize();

    m_pusBones = new unsigned short[m_usBones];
    assert(m_pusBones != NULL);

    for (b = 0; b < m_usBones; b++)
    {
        m_pusBones[b] = (b < kBones.GetSize()) ? kBones.GetAt(b) : 0;
    }

    unsigned short* pusVertexPartitionIndex = 
        CreateVertexMap(kTriangles, pkTriData);
    CreateTriangleList(kTriangles, pkTriData, pusVertexPartitionIndex);
    NiFree(pusVertexPartitionIndex);

    if (bNeedPalette)
    {
        m_usBonesPerVertex = ucBonesPerVertex;
        unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;
        m_pfWeights = new float[uiInteractions];
        assert(m_pfWeights != NULL);
        m_pucBonePalette = NiAlloc(unsigned char,uiInteractions);
        assert(m_pucBonePalette != NULL);

        // puiBonePartitionIndex maps skindata bone indices to partition
        // indices.
        unsigned int* puiBonePartitionIndex = new unsigned int[uiMaxBones];

        for (b = 0; b < kBones.GetSize(); b++)
        {
            puiBonePartitionIndex[m_pusBones[b]] = b;
        }

        float* pfWeight = m_pfWeights;
        unsigned char* pucBonePalette = m_pucBonePalette;

        float* pfTempWeightArray = new float[m_usBonesPerVertex];
        unsigned char* pucTempIndexArray = 
            NiAlloc(unsigned char,m_usBonesPerVertex);
        for (v = 0; v < m_usVertices; v++)
        {
            const VertexInteractions* pkVertex =
                &pkVertexInteraction[m_pusVertexMap[v]];
            
            float* pfTempWeight = pfTempWeightArray;
            unsigned char* pucTempIndex = pucTempIndexArray;
            for (b = 0; b < pkVertex->GetSize(); b++)
            {
                const Interaction& kInteraction = pkVertex->GetAt(b);
                *pfTempWeight++ = kInteraction.m_fWeight;
                *pucTempIndex++ = 
                    puiBonePartitionIndex[kInteraction.m_uiBone];
            }
            
            for ( ; b < m_usBonesPerVertex; b++)
            {
                *pfTempWeight++ = 0.0f;
                *pucTempIndex++ = 0;
            }

            // Sort bone weights using an insertion sort
            float fTemp;
            unsigned int uiIndex, j;
            for (b = 0; b < m_usBonesPerVertex; b++)
            {
                fTemp = pfTempWeightArray[0];
                uiIndex = 0;
                for (j = 1; j < m_usBonesPerVertex; j++)
                {
                    if (pfTempWeightArray[j] > fTemp)
                    {
                        fTemp = pfTempWeightArray[j];
                        uiIndex = j;
                    }
                }
                *pfWeight++ = pfTempWeightArray[uiIndex];
                *pucBonePalette++ = pucTempIndexArray[uiIndex];
                pfTempWeightArray[uiIndex] = -FLT_MAX;
            }
        }

        NiFree(pfTempWeightArray);
        NiFree(pucTempIndexArray);
        NiFree(puiBonePartitionIndex);
    }
    else
    {
        m_usBonesPerVertex = m_usBones;
        unsigned int uiInteractions = m_usBonesPerVertex * m_usVertices;
        m_pfWeights = new float[uiInteractions];
        assert(m_pfWeights != NULL);
        
        float* pfWeight = m_pfWeights;

        for (v = 0; v < m_usVertices; v++)
        {
            const VertexInteractions* pkVertex =
                &pkVertexInteraction[m_pusVertexMap[v]];
            
            for (b = 0; b < kBones.GetSize(); b++)
            {
                *pfWeight++ = pkVertex->FindWeight(kBones.GetAt(b));
            }

            for ( ; b < m_usBones; b++)
            {
                *pfWeight++ = 0.0f;
            }
        }

        if (bForcePalette)
        {
            m_pucBonePalette = NiAlloc(unsigned char,uiInteractions);
            assert(m_pucBonePalette != NULL);
            unsigned char* pucBonePalette = m_pucBonePalette;

            for (v = 0; v < m_usVertices; v++)
            {
                for (b = 0; b < m_usBones; b++)
                {
                    *pucBonePalette++ = b;
                }
            }
        }
    }
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072CF50 XB1.2.1 0x82625100 PC1.2 0x008F8970 PC1.1 0x00768900 PC1.0 0x00768BF0 XB1.0 ?.
unsigned short* NiSkinPartition::Partition::CreateVertexMap(const TriangleSet& kTriangles, const NiTriBasedGeomData* pkTriData)
{
    // pusPartitionIndex maps original TriShape indices to partition indices.
    // m_pusVertexMap maps partition indices to original TriShape indices.

    unsigned int uiVertices = pkTriData->GetVertexCount();
    unsigned short* pusVertexPartitionIndex = new unsigned short[uiVertices];
    assert(pusVertexPartitionIndex != NULL);
    unsigned int v;

    // Vertices not in the partition will map to USHRT_MAX, so initialize all
    // entries to that value.
    for (v = 0; v < uiVertices; v++)
    {
        pusVertexPartitionIndex[v] = USHRT_MAX;
    }

    unsigned int uiPartitionVertices = 0;

    // Assign partition indices to vertices in the partition triangles.
    for (unsigned int t = 0; t < m_usTriangles; t++)
    {
        unsigned short usTriangle = kTriangles.GetAt(t);
        unsigned short ausTriangle[3];

        pkTriData->GetTriangleIndices(usTriangle, ausTriangle[0], 
            ausTriangle[1], ausTriangle[2]);

        for (v = 0; v < 3; v++)
        {
            unsigned int uiVert = ausTriangle[v];
            if (pusVertexPartitionIndex[uiVert] == USHRT_MAX)
            {
                pusVertexPartitionIndex[uiVert] = uiPartitionVertices++;
            }
        }
    }

    m_pusVertexMap = new unsigned short[uiPartitionVertices];
    assert(m_pusVertexMap != NULL);

    m_usVertices = uiPartitionVertices;

    for (v = 0; v < uiVertices; v++)
    {
        unsigned short usPartitionVert = pusVertexPartitionIndex[v];
        if (usPartitionVert != USHRT_MAX)
        {
            m_pusVertexMap[usPartitionVert] = v;
        }
    }
    
    return pusVertexPartitionIndex;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072D090 XB1.2.1 0x82625278 PC1.2 0x008F8AB0 PC1.1 0x00768A00 PC1.0 0x00768CF0 XB1.0 ?.
void NiSkinPartition::Partition::CreateTriangleList(const TriangleSet& kTriangles, const NiTriBasedGeomData* pkTriData, const unsigned short* pusVertexPartitionIndex)
{
    // pusVertexPartitionIndex maps TriShape indices to partition indices.
    // Use it to create a TriList for the partition that refers to partition
    // indices.

    m_pusTriList = new unsigned short[3 * m_usTriangles];
    assert(m_pusTriList != NULL);

    for (unsigned int t = 0; t < m_usTriangles; t++)
    {
        unsigned short usTriangle = kTriangles.GetAt(t);
        unsigned short ausTriangle[3];

        pkTriData->GetTriangleIndices(usTriangle, ausTriangle[0], 
            ausTriangle[1], ausTriangle[2]);

        unsigned short* pusPartitionTriangle = &m_pusTriList[3 * t];

        for (unsigned int v = 0; v < 3; v++)
        {
            pusPartitionTriangle[v] =
                pusVertexPartitionIndex[ausTriangle[v]];
        }
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0072E200 XB1.2.1 0x82626608 PC1.2 0x008F9C20 PC1.1 0x00769A20 PC1.0 0x00769D10 XB1.0 ?.
NiSkinPartition::VertexInteractions* 
NiSkinPartition::CreateVertexInteractions(unsigned int uiVertices,
    const NiSkinData* pkSkinData)
{
    // NiSkinData stores a list of vertices influenced by each bone. Shuffle 
    // the data so that we have a list of bones that influences each vertex.

    VertexInteractions* pkVertexInteraction = 
        new VertexInteractions[uiVertices];
    assert(pkVertexInteraction != NULL);

    unsigned int i, uiBones = pkSkinData->GetBoneCount();

    for (i = 0; i < uiBones; i++)
    {
        NiSkinData::BoneData* pkBoneData = &pkSkinData->GetBoneData()[i];
        Interaction kInteraction;

        kInteraction.m_uiBone = i;

        for (unsigned int j = 0; j < pkBoneData->m_usVerts; j++)
        {
            unsigned int uiVert = pkBoneData->m_pkBoneVertData[j].m_usVert;
            kInteraction.m_fWeight =
                pkBoneData->m_pkBoneVertData[j].m_fWeight;

            pkVertexInteraction[uiVert].Add(kInteraction);
        }
    }

    for (i = 0; i < uiVertices; i++)
    {
        if (pkVertexInteraction[i].GetSize() == 0)
        {
            delete[] pkVertexInteraction;
            return 0;
        }
        pkVertexInteraction[i].Unitize();
    }

    return pkVertexInteraction;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072D190 XB1.2.1 0x826253A8 PC1.2 0x008F8BB0 PC1.1 0x00768AD0 PC1.0 0x00768DC0 XB1.0 ?.
void NiSkinPartition::MakeBoneMap(NiTPointerMap<unsigned int, float>& kMap,
    const unsigned short* pusTriangle,
    const VertexInteractions* pkVertexInteraction)
{
    // Creates a hash table that maps bone indices to the maximum weight that
    // bone exerts on any vertex in the triangle.

    for (unsigned int v = 0; v < 3; v++)
    {
        unsigned int uiVert = pusTriangle[v];
        const VertexInteractions* pkI = &pkVertexInteraction[uiVert];
        unsigned int uiVertexBones = pkI->GetSize();
        
        for (unsigned int b = 0; b < uiVertexBones; b++)
        {
            float fWeight;
            unsigned int uiBone = pkI->GetBone(b);
            
            bool bMapped = kMap.GetAt(uiBone, fWeight);
            if (!bMapped || fWeight < pkI->GetWeight(b))
            {
                kMap.SetAt(uiBone, pkI->GetWeight(b));
            }
        }
    }
}

//---------------------------------------------------------------------------

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (+=0).
// FUNCTION PC1.2.1 0x0072E390 XB1.2.1 0x826267F8 PC1.2 0x008F9DB0 PC1.1 0x00769BA0 PC1.0 0x00769E90 XB1.0 ?.
bool NiSkinPartition::RemoveExcessInteractions(const NiTriBasedGeomData* pkTriData, unsigned char ucBonesPerPartition, unsigned char ucBonesPerVertex, VertexInteractions* pkVertexInteraction)
{
    unsigned int uiVertices = pkTriData->GetVertexCount();
    unsigned int uiTriangles = pkTriData->GetTriangleCount();

    // Assumption made by this code: The sum of the weights of a vertex's 
    // interactions is one. This allows us to pitch the interaction with the
    // smallest weight without checking to see if that interaction is a
    // vertex's only interaction.

    // kMap maps bone indices to weights. It could be declared inside the
    // loop, but declaring it hear and calling RemoveAll at the end of the
    // loop prevents some deletion and reallocation work that would be done 
    // if the map went out of scope after every loop iteration.

    NiTPointerMap<unsigned int, float> kMap;
    unsigned int t, v;

    // Ditto remarks about kMap's declaration outside the loop.
    NiTSet<unsigned int> kCoincidentVerts;

    unsigned short* pusIndex0;
    unsigned short* pusIndex1;
    pkTriData->IndexSort(pusIndex0, pusIndex1, NiGeometryData::VERTEX_MASK);

    // This loop identifies triangles that are influenced by more than the
    // allowed number of bones. For each such triangle, the least significant
    // vertex-bone interactions are thrown out until the number of bones
    // influencing the triangle reaches the allowed number.
    
    for (t = 0; t < uiTriangles; t++)
    {
        // Create a list of bones that influence this triangle. For each 
        // bone, save the maximum weight of that bone in any of the 
        // triangle's verts.

        unsigned short ausTriangle[3];

        pkTriData->GetTriangleIndices(t, ausTriangle[0], ausTriangle[1],
            ausTriangle[2]);

        if (Degenerate(ausTriangle))
            continue;

        MakeBoneMap(kMap, ausTriangle, pkVertexInteraction);

        // If the triangle is influenced by more than the maximum allowed
        // number of bones, toss out the least influential interactions until
        // the maximum allowed number is reached.

        unsigned int uiBones = kMap.GetCount();
        if (uiBones > ucBonesPerPartition)
        {
            for (;;)
            {
                NiTMapIterator pos = kMap.GetFirstPos();
                float fMinWeight = FLT_MAX;
                unsigned int uiMinBone = 0;
                
                do
                {
                    unsigned int uiBone;
                    float fWeight;
                    
                    kMap.GetNext(pos, uiBone, fWeight);
                    if (fWeight < fMinWeight)
                    {
                        fMinWeight = fWeight;
                        uiMinBone = uiBone;
                    }
                } while (pos);
                
                for (v = 0; v < 3; v++)
                {
                    unsigned int uiVert = ausTriangle[v];

                    // Identify all vertices coincident with vertex uiVert
                    // and remove the interaction of bone uiMinBone with
                    // those vertices.
                    unsigned int uiStart, uiEnd, uiCoincidentVert;

                    kCoincidentVerts.Add(uiVert);
                    VertexInteractions* pkI = &pkVertexInteraction[uiVert];

                    uiStart = uiEnd = pusIndex1[uiVert];
                    while (uiStart > 0 && pkTriData->VertexCompare(
                        uiCoincidentVert = pusIndex0[uiStart - 1], uiVert,
                        NiGeometryData::VERTEX_MASK) == 0)
                    {
                        if (pkI->SameBones(pkVertexInteraction[
                            uiCoincidentVert]))
                        {
                            kCoincidentVerts.Add(uiCoincidentVert);
                        }
                        uiStart--;
                    }

                    while (uiEnd < uiVertices - 1 && pkTriData->VertexCompare(
                        uiCoincidentVert = pusIndex0[uiEnd + 1], uiVert,
                        NiGeometryData::VERTEX_MASK) == 0)
                    {
                        if (pkI->SameBones(pkVertexInteraction[
                            uiCoincidentVert]))
                        {
                            kCoincidentVerts.Add(uiCoincidentVert);
                        }
                        uiEnd++;
                    }

                    for (unsigned int j = 0; j < kCoincidentVerts.GetSize();
                        j++)
                    {
                        uiCoincidentVert = kCoincidentVerts.GetAt(j);
                        pkI = &pkVertexInteraction[uiCoincidentVert];

                        if (pkI->RemoveBone(uiMinBone))
                        {
                            if (pkI->GetSize() == 0)
                            {
                                // Deleted bone was vertex's only bone, so
                                // return failure. This should only happen if
                                // the number of bones per partition is less
                                // than 3.
                                
                                assert(ucBonesPerPartition < 3);
                                delete[] pusIndex0;
                                delete[] pusIndex1;
                                return false;
                            }
                            
                            pkI->Unitize();
                        }
                    }

                    kCoincidentVerts.RemoveAll();
                }

                if (--uiBones == ucBonesPerPartition)
                    break;

                kMap.RemoveAll();
                MakeBoneMap(kMap, ausTriangle, pkVertexInteraction);
            }
        }
        
        kMap.RemoveAll();
    }

    for (v = 0; v < uiVertices; v++)
    {
        VertexInteractions* pkI = &pkVertexInteraction[v];

        // We've insured that no triangle is influenced by more than 
        // ucBonesPerPartition bones. Now make sure no vertex is influenced
        // by more tham ucBonesPerVertex bones.

        if (pkI->GetSize() > ucBonesPerVertex)
        {
            pkI->SortByWeight();
            pkI->Truncate(ucBonesPerVertex);
            pkI->Unitize();
        }
    }

    delete[] pusIndex0;
    delete[] pusIndex1;

    return true;
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072E960 XB1.2.1 0x82626DD8 PC1.2 0x008FA380 PC1.1 0x0076A1F0 PC1.0 0x0076A4E0 XB1.0 ?.
void NiSkinPartition::CreateInitialBoneSets(const NiTriBasedGeomData* pkTriData, VertexInteractions* pkVertexInteraction, NiBoneSetCollection& kBoneSets)
{
    assert(kBoneSets.GetSize() == 0);
    unsigned int uiTriangles = pkTriData->GetTriangleCount();

    for (unsigned int t = 0; t < uiTriangles; t++)
    {
        unsigned short ausTriangle[3];
        pkTriData->GetTriangleIndices(t, ausTriangle[0], ausTriangle[1],
            ausTriangle[2]);

        if (Degenerate(ausTriangle))
            continue;

        BoneSet* pkNewSet = new BoneSet;
        assert(pkNewSet != NULL);

        // Create a set that contains all the vertices that influence the
        // triangle.

        for (unsigned int v = 0; v < 3; v++)
        {
            unsigned int uiVert = ausTriangle[v];
            VertexInteractions* pkI = &pkVertexInteraction[uiVert];
            unsigned int uiVertexBones = pkI->GetSize();
            
            for (unsigned int b = 0; b < uiVertexBones; b++)
            {
                unsigned int uiBone = pkI->GetBone(b);
                pkNewSet->AddUnique(uiBone);
            }
        }
        
        pkNewSet->Sort();
        
        // Check existing sets.

        unsigned int s;

        for (s = 0; s < kBoneSets.GetSize(); /**/)
        {
            BoneSet* pkExistingSet = kBoneSets.GetAt(s);

            if (pkExistingSet->Contains(*pkNewSet))
            {
                // If there is already a boneset that contains this
                // triangle's boneset, we can stop.
                delete pkNewSet;
                break;
            }
            
            if (pkNewSet->Contains(*pkExistingSet))
            {
                // If this triangle's bone set contains an existing
                // boneset, remove the existing boneset.
                delete pkExistingSet;
                kBoneSets.RemoveAt(s);
            }
            else
            {
                s++;
            }
        }
        
        if (s == kBoneSets.GetSize())
        {
            // No boneset was found that contains this triangle's boneset, so
            // add the new boneset to the boneset set.
            kBoneSets.Add(pkNewSet);
        }
    }
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072DE70 XB1.2.1 0x82625CB8 PC1.2 0x008F9890 PC1.1 0x00769720 PC1.0 0x00769A10 XB1.0 ?.
void NiSkinPartition::MergeBoneSets(unsigned char ucBonesPerPartition, NiBoneSetCollection& kBoneSets)
{
    // Partition merging algorithm. Time required is O(p^3), where p is the 
    // number of partitions. p is O(t), where t is the number of triangles.

    for (;;)
    {
        // Find best merge candidates. Currently, best merge candidates
        // are considered those which share the most bones.
        
        unsigned int auiMergeSets[2];
        int iMaxShare = -1;
        
        for (unsigned int p0 = 0; p0 < kBoneSets.GetSize(); p0++)
        {
            BoneSet& kBoneSet0 = *kBoneSets.GetAt(p0);
            
            for (unsigned int p1 = p0 + 1; p1 < kBoneSets.GetSize(); p1++)
            {
                BoneSet& kBoneSet1 = *kBoneSets.GetAt(p1);                
                unsigned int uiMergeSize = kBoneSet0.MergedSize(kBoneSet1);
                
                if (uiMergeSize <= ucBonesPerPartition)
                {
                    int iShare = kBoneSet0.GetSize() +
                        kBoneSet1.GetSize() - uiMergeSize;
                    
                    if (iShare > iMaxShare)
                    {
                        auiMergeSets[0] = p0;
                        auiMergeSets[1] = p1;
                        iMaxShare = iShare;
                    }
                }
            }
        }
        
        if (iMaxShare < 0)
            break;
        
        // Merge
        
        kBoneSets.GetAt(auiMergeSets[0])->Merge(
            *kBoneSets.GetAt(auiMergeSets[1]));
        assert(kBoneSets.GetAt(auiMergeSets[0])->GetSize() <=
            ucBonesPerPartition);
        delete kBoneSets.GetAt(auiMergeSets[1]);
        kBoneSets.RemoveAt(auiMergeSets[1]);
        
        // See if any sets are now a subset of the newly merged set.

        BoneSet* pkNewSet = kBoneSets.GetAt(auiMergeSets[0]);

        for (unsigned int p = 0; p < kBoneSets.GetSize(); /**/)
        {
            BoneSet* pkSet = kBoneSets.GetAt(p);

            if (pkSet != pkNewSet && pkNewSet->Contains(*pkSet))
            {
                delete pkSet;
                kBoneSets.RemoveAt(p);
            }
            else
            {
                p++;
            }
        }
    }
}

//---------------------------------------------------------------------------
// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072DFB0 XB1.2.1 0x82625E70 PC1.2 0x008F99D0 PC1.1 0x00769860 PC1.0 0x00769B50 XB1.0 ?.
int NiSkinPartition::AssignTriangle(NiBoneSetCollection& kBoneSets,
    const unsigned short* pusTriangle,
    VertexInteractions* pkVertexInteraction, bool* pbAssigned, bool bAssign)
{
    for (unsigned int p = 0; p < kBoneSets.GetSize(); p++)
    {
        if (pbAssigned[p] == bAssign && kBoneSets.GetAt(p)->ContainsTriangle(
            pusTriangle, pkVertexInteraction))
        {
            pbAssigned[p] = true;
            return p;
        }
    }

    return -1;
}

//---------------------------------------------------------------------------
// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0072EBA0 XB1.2.1 0x82627090 PC1.2 0x008FA5C0 PC1.1 0x0076A410 PC1.0 0x0076A700 XB1.0 ?.
void NiSkinPartition::MakeBoneSets(const NiTriBasedGeomData* pkTriData, const NiSkinData* pkSkinData, unsigned char ucBonesPerPartition, VertexInteractions* pkVertexInteraction, NiBoneSetCollection& kBoneSets, unsigned int*& puiTriangleToPartition)
{
    unsigned int uiTriangles = pkTriData->GetTriangleCount();

    CreateInitialBoneSets(pkTriData, pkVertexInteraction, kBoneSets);

    MergeBoneSets(ucBonesPerPartition, kBoneSets);
    
    // Assign each triangle to a partition. It is possible that a partition
    // will have no triangles assigned. For example, suppose these partitions
    // exist after the call to CreateInitialBoneSets:

    // 0.0: A B C
    // 0.1: A B D
    // 0.2: A B Z
    // 0.3: A C Z
    // 0.4: B D Y
    // 0.5: A D Y

    // Then, during MergeBoneSets, the following mergings occur. 0.0 merges
    // with 0.1:

    // 1.0: A B C D
    // 1.1: A B Z
    // 1.2: A C Z
    // 1.3: B D Y
    // 1.4: A D Y

    // 1.1 merges with 1.2:

    // 2.0: A B C D
    // 2.1: A B C Z
    // 2.2: B D Y
    // 2.3: A D Y

    // 2.2 merges with 2.3:

    // 3.0: A B C D
    // 3.1: A B C Z
    // 3.2: A B D Y

    // Set 3.0 was created from the merging of sets 0.0 and 0.1. But all the
    // bones from set 0.0 appear not only in 3.0, but also in 3.1.
    // Likewise, all the bones from set 0.1 appear not only in 3.0, but also
    // in 3.2. So all the triangles that led to the creation of set 3.0 can be
    // assigned to some other set. The following code attempts to take 
    // advantage of this possibility by first checking to see if a triangle 
    // can be assigned to a partition that already has triangles assigned to
    // it before checking partitions that as of yet have no triangles
    // assigned.
    
    puiTriangleToPartition = new unsigned int[uiTriangles];
    bool* pbAssigned = new bool[kBoneSets.GetSize()];
    unsigned int p;

    for (p = 0; p < kBoneSets.GetSize(); p++)
    {
        pbAssigned[p] = false;
    }
    
    for (unsigned int t = 0; t < uiTriangles; t++)
    {
        unsigned short ausTriangle[3];
        
        pkTriData->GetTriangleIndices(t, ausTriangle[0], ausTriangle[1],
            ausTriangle[2]);

        if (Degenerate(ausTriangle))
        {
            puiTriangleToPartition[t] = UINT_MAX;
        }
        else
        {
            int iPart;

            if ((iPart = AssignTriangle(kBoneSets, ausTriangle,
                pkVertexInteraction, pbAssigned, true)) < 0)
            {
                iPart = AssignTriangle(kBoneSets, ausTriangle,
                    pkVertexInteraction, pbAssigned, false);
                assert(iPart >= 0);
            }

            puiTriangleToPartition[t] = iPart;
        }
    }

    // Delete partitions to which no triangle was assigned. 
    for (p = 0; p < kBoneSets.GetSize(); )
    {
        if (pbAssigned[p])
        {
            p++;
        }
        else
        {
            kBoneSets.RemoveAt(p);

            // Do partition reassignment necessitated by compacting
            // of kBoneSets when element p is removed:

            unsigned int uiOldIndex = kBoneSets.GetSize();

            for (unsigned int t = 0; t < uiTriangles; t++)
            {
                if (puiTriangleToPartition[t] == uiOldIndex)
                {
                    puiTriangleToPartition[t] = p;
                }
            }
        }
    }

    m_uiPartitions = kBoneSets.GetSize();

    NiFree(pbAssigned);
}

//---------------------------------------------------------------------------
// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0072ED50 XB1.2.1 0x82627298 PC1.2 0x008FA770 PC1.1 0x0076A5A0 PC1.0 0x0076A890 XB1.0 ?.
bool NiSkinPartition::MakePartitions(const NiTriBasedGeomData* pkTriData, const NiSkinData* pkSkinData, unsigned char ucBonesPerPartition, unsigned char ucBonesPerVertex, bool bForcePalette)
{
    assert(ucBonesPerPartition >= ucBonesPerVertex);

    VertexInteractions* pkVertexInteraction;
    NiBoneSetCollection kBoneSets;
    unsigned int* puiTriangleToPartition;
    unsigned int uiVertices = pkTriData->GetVertexCount();

    pkVertexInteraction = CreateVertexInteractions(uiVertices, pkSkinData);
    if (!pkVertexInteraction)
    {
        delete[] pkVertexInteraction;
        return false;
    }

    bool bPartition = RemoveExcessInteractions(pkTriData, 
        ucBonesPerPartition, ucBonesPerVertex, pkVertexInteraction);

    if (bPartition)
    {
        MakeBoneSets(pkTriData, pkSkinData, ucBonesPerPartition,
            pkVertexInteraction, kBoneSets, puiTriangleToPartition);

        Partition* pkPartitions = new Partition[m_uiPartitions];
        assert(pkPartitions != NULL);

        bool bNeedPalette = (ucBonesPerPartition != ucBonesPerVertex);

        TriangleSet kTriangles;
        for (unsigned int p = 0; p < m_uiPartitions; p++)
        {
            kTriangles.AddTriangles(p, puiTriangleToPartition,
                pkTriData->GetTriangleCount());

            BoneSet* pkBoneSet = kBoneSets.GetAt(p);

            pkPartitions[p].Create(kTriangles, *pkBoneSet, pkTriData,
                pkVertexInteraction, bNeedPalette, bForcePalette,
                ucBonesPerVertex, pkSkinData->GetBoneCount());

            kTriangles.RemoveAll();
            delete pkBoneSet;
        }

        NiFree(puiTriangleToPartition);
        m_pkPartitions = pkPartitions;
    }

    delete[] pkVertexInteraction;

    return bPartition;
}

// FUNCTION PC1.2.1 0x0072D280 XB1.2.1 0x82625538 PC1.2 0x008F8CA0 PC1.1 0x00768C20 PC1.0 0x00768F10 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, float >;
// FUNCTION PC1.2.1 0x006C4890 XB1.2.1 ? PC1.2 0x008E1D20 PC1.1 0x00781060 PC1.0 0x00781240 XB1.0 ?.
template class NiTStringPointerMap<NiAVObject * >;

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00768BB0 PC1.0 0x00768EA0 XB1.0 ?.

// 1.0/1.1 unfolded template copies.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00788920 PC1.0 0x0076AC10 XB1.0 ?.
