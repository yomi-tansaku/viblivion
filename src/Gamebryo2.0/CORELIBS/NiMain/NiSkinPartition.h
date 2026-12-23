// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h).
#ifndef GAMEBRYO_NISKINPARTITION_H
#define GAMEBRYO_NISKINPARTITION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTAllocSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <stddef.h>

class NiStream;

class NiGeometryBufferData;

class NiTriBasedGeomData;
class NiSkinData;
// Type location src: OR PDB.
// CLASS NiSkinPartition. Name src: EXE
class NiSkinPartition : public NiObject
{
protected:
    class Interaction;
    class VertexInteractions;
    class BoneSet;
    class BoneSetMerger;
    class TriangleSet;

public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072CAA0 XB1.2.1 0x826248A0 PC1.2 0x008F84A0 PC1.1 0x00768570 PC1.0 0x00768860 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    // CLASS Partition. Name src: Gamebryo 1.2.2.6
    class Partition
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0072C420 XB1.2.1 ? PC1.2 0x008F7E20 PC1.1 0x007682B0 PC1.0 0x007685A0 XB1.0 ?.
        Partition();
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0072C450 XB1.2.1 0x826244B8 PC1.2 0x008F7E50 PC1.1 0x007682E0 PC1.0 0x007685D0 XB1.0 ?.
        virtual ~Partition();
        // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
        // FUNCTION PC1.2.1 0x0072D860 XB1.2.1 0x82625F20 PC1.2 0x008F9280 PC1.1 0x00769190 PC1.0 0x00769480 XB1.0 ?.
        void LoadBinary(NiStream& kStream);
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0072DBC0 XB1.2.1 0x826262D0 PC1.2 0x008F95E0 PC1.1 0x00769480 PC1.0 0x00769770 XB1.0 ?.
        void SaveBinary(NiStream& kStream);
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0072C4C0 XB1.2.1 0x82624520 PC1.2 0x008F7EC0 PC1.1 0x00768350 PC1.0 0x00768640 XB1.0 ?.
        bool IsEqual(const Partition& partition);
    protected:
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0072C4A0 XB1.2.1 ? PC1.2 0x008F7EA0 PC1.1 0x00768330 PC1.0 0x00768620 XB1.0 ?.
        UInt32 GetStripLengthSum() const;
    public:
        // Name & args & locals src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x0072D480 XB1.2.1 0x82625808 PC1.2 0x008F8EA0 PC1.1 0x00768E00 PC1.0 0x007690F0 XB1.0 ?.
        void Create(const TriangleSet& kTriangles, const BoneSet& kBones,
            const NiTriBasedGeomData* pkTriData, const VertexInteractions* pkVertexInteraction,
            bool bNeedPalette, bool bForcePalette, UInt8 ucBonesPerVertex, UInt32 uiMaxBones);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void PostPrecache(bool bKeepTriList);
    protected:
        // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0072CF50 XB1.2.1 0x82625100 PC1.2 0x008F8970 PC1.1 0x00768900 PC1.0 0x00768BF0 XB1.0 ?.
        UInt16* CreateVertexMap(const TriangleSet& kTriangles, const NiTriBasedGeomData* pkTriData);
        // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0072D090 XB1.2.1 0x82625278 PC1.2 0x008F8AB0 PC1.1 0x00768A00 PC1.0 0x00768CF0 XB1.0 ?.
        void CreateTriangleList(const TriangleSet& kTriangles, const NiTriBasedGeomData* pkTriData,
            const UInt16* pusVertexPartitionIndex);

    public:
        UInt16* m_pusBones;              // 04. Name src: Gamebryo 1.2.2.6
        float* m_pfWeights;              // 08. Name src: Gamebryo 1.2.2.6
        UInt16* m_pusVertexMap;          // 0C. Name src: Gamebryo 1.2.2.6
        UInt8* m_pucBonePalette;         // 10. Name src: Gamebryo 1.2.2.6
        UInt16* m_pusTriList;            // 14. Name src: Gamebryo 1.2.2.6
        UInt16* m_pusStripLengths;       // 18. Name src: Gamebryo 1.2.2.6
        UInt16 m_usVertices;             // 1C. Name src: Gamebryo 1.2.2.6
        UInt16 m_usTriangles;            // 1E. Name src: Gamebryo 1.2.2.6
        UInt16 m_usBones;                // 20. Name src: Gamebryo 1.2.2.6
        UInt16 m_usStrips;               // 22. Name src: Gamebryo 1.2.2.6
        UInt16 m_usBonesPerVertex;       // 24. Name src: Gamebryo 1.2.2.6
        NiGeometryBufferData* m_pkBuffData; // 28. Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0072C9A0 XB1.2.1 ? PC1.2 0x008F83A0 PC1.1 0x00768480 PC1.0 0x00768770 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072C980 XB1.2.1 0x826247D8 PC1.2 0x008F8380 PC1.1 0x00768460 PC1.0 0x00768750 XB1.0 ?.
    NiSkinPartition();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072E010 XB1.2.1 0x82627500 PC1.2 0x008F9A30 PC1.1 0x007698C0 PC1.0 0x00769BB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072E100 XB1.2.1 0x82627628 PC1.2 0x008F9B20 PC1.1 0x00769990 PC1.0 0x00769C80 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072CB20 XB1.2.1 0x82624910 PC1.2 0x008F8520 PC1.1 0x007685E0 PC1.0 0x007688D0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072C9B0 XB1.2.1 0x82624820 PC1.2 0x008F83B0 PC1.1 0x00768490 PC1.0 0x00768780 XB1.0 ?.
    virtual ~NiSkinPartition();

    // Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0072ED50 XB1.2.1 0x82627298 PC1.2 0x008FA770 PC1.1 0x0076A5A0 PC1.0 0x0076A890 XB1.0 ?.
    bool MakePartitions(const NiTriBasedGeomData* pkTriData, const NiSkinData* pkSkinData,
        UInt8 ucBonesPerPartition, UInt8 ucBonesPerVertex, bool bForcePalette);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPartitionCount() const { return m_uiPartitions; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Partition* GetPartitions() { return m_pkPartitions; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Partition* GetPartitions() const { return m_pkPartitions; }
#ifdef VIBLIVION
    NiSkinPartition* CloneFast() const;
#endif

protected:
    typedef NiTSet<BoneSet*> NiBoneSetCollection;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x0072EBA0 XB1.2.1 0x82627090 PC1.2 0x008FA5C0 PC1.1 0x0076A410 PC1.0 0x0076A700 XB1.0 ?.
    void MakeBoneSets(const NiTriBasedGeomData* pkTriData, const NiSkinData* pkSkinData,
        UInt8 ucBonesPerPartition, VertexInteractions* pkVertexInteraction,
        NiBoneSetCollection& kBoneSets, UInt32*& puiTriangleToPartition);
    VertexInteractions* CreateVertexInteractions(UInt32 uiVertices, const NiSkinData* pSkinData);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (+=0).
    // FUNCTION PC1.2.1 0x0072E390 XB1.2.1 0x826267F8 PC1.2 0x008F9DB0 PC1.1 0x00769BA0 PC1.0 0x00769E90 XB1.0 ?.
    bool RemoveExcessInteractions(const NiTriBasedGeomData* pkTriData, UInt8 ucBonesPerPartition,
        UInt8 ucBonesPerVertex, VertexInteractions* pkVertexInteraction);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072E960 XB1.2.1 0x82626DD8 PC1.2 0x008FA380 PC1.1 0x0076A1F0 PC1.0 0x0076A4E0 XB1.0 ?.
    void CreateInitialBoneSets(const NiTriBasedGeomData* pkTriData,
        VertexInteractions* pkVertexInteraction, NiBoneSetCollection& kBoneSets);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072DE70 XB1.2.1 0x82625CB8 PC1.2 0x008F9890 PC1.1 0x00769720 PC1.0 0x00769A10 XB1.0 ?.
    void MergeBoneSets(UInt8 ucBonesPerPartition, NiBoneSetCollection& kBoneSets);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072D190 XB1.2.1 0x826253A8 PC1.2 0x008F8BB0 PC1.1 0x00768AD0 PC1.0 0x00768DC0 XB1.0 ?.
    void MakeBoneMap(NiTPointerMap<UInt32, float>& kMap, const UInt16* pusTriangle,
        const VertexInteractions* pkVertexInteraction);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072DFB0 XB1.2.1 0x82625E70 PC1.2 0x008F99D0 PC1.1 0x00769860 PC1.0 0x00769B50 XB1.0 ?.
    static int AssignTriangle(NiBoneSetCollection& kBoneSets, const UInt16* pusTriangle,
        VertexInteractions* pkVertexInteraction, bool* pbAssigned, bool bAssign);

    UInt32 m_uiPartitions;               // 08. Name src: Gamebryo 1.2.2.6
    Partition* m_pkPartitions;           // 0C. Name src: Gamebryo 1.2.2.6
};

#endif
