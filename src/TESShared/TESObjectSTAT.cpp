// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectSTAT.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <malloc.h>
#include <math.h>
#include "TESShared/Sky/Skybox.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESSubSpace.h"
class TESTextureList;

// FUNCTION PC1.2.1 0x004B9970 XB1.2.1 ? PC1.2 0x004B96C0 PC1.1 0x004B0D20 PC1.0 0x004B0EC0 XB1.0 ?.
TESObjectSTAT::~TESObjectSTAT()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B9A90 XB1.2.1 0x821ED530 PC1.2 0x004B97E0 PC1.1 0x004B0EF0 PC1.0 0x004B1090 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B9B10 XB1.2.1 0x821ED1C0 PC1.2 0x004B9860 PC1.1 0x004B0F00 PC1.0 0x004B10A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BC1C0 XB1.2.1 0x821F0250 PC1.2 0x004BBF00 PC1.1 0x004B33A0 PC1.0 0x004B34E0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B99F0 XB1.2.1 0x821ED3A8 PC1.2 0x004B9740 PC1.1 0x004B0E50 PC1.0 0x004B0FF0 XB1.0 ?.
void TESObjectSTAT::Save()
{
    StartForm();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    SaveDistantModelTextureList();
#endif
    CloseForm();
}

// FUNCTION PC1.2.1 0x004B9AA0 XB1.2.1 0x821ED140 PC1.2 0x004B97F0 PC1.1 0x004B0CC0 PC1.0 0x004B0E60 XB1.0 ?.
TESObjectSTAT::TESObjectSTAT()
{
    SetFormType(STAT_ID);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B9B30 XB1.2.1 0x821ED250 PC1.2 0x004B9880 PC1.1 0x004B0D90 PC1.0 0x004B0F30 XB1.0 ?.
bool TESObjectSTAT::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != STAT_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'DIDE':
            {
                UInt32 uiSize = apFile->GetChunkSize();
                char* pMessage = (char*)_alloca(uiSize);
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
                if (uiSize > 0 && uiSize <= 0x200 && pMessage[uiSize - 1] == '\0')
                    Skybox::RegisterMarkerCandidate(this, pMessage);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        case 'LTMD':
            LoadDistantModelTextureList(apFile);
            break;
#endif
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// 1.2 change: distant model texture lists (LTMD chunk) were added.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B3460 XB1.2.1 0x821E42E0 PC1.2 0x004B31E0 PC1.1 - PC1.0 - XB1.0 ?.
void TESObjectSTAT::LoadDistantModelTextureList(TESFile* apFile)
{
    char path[0x104];
    TESTextureList* data = new TESTextureList;
    TESModel::GetDistantModelName(path, this);
    data->Load(apFile, this, path);
    AddDistantModelTextureList(data);
}

// Stores the model hash data of this form in the global map.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B3400 XB1.2.1 ? PC1.2 0x004B3180 PC1.1 - PC1.0 - XB1.0 ?.
void TESBoundObject::AddDistantModelTextureList(TESTextureList* data)
{
    TESTextureList* entry = 0;
    UInt32 id = GetFormID();
    if (TESBoundObject::DistantModelTextureListsMap.GetAt(id, entry))
    {
        if (entry)
            delete entry;
    }
    TESBoundObject::DistantModelTextureListsMap.SetAt(GetFormID(), data);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B9A20 XB1.2.1 0x821ED440 PC1.2 0x004B9770 PC1.1 0x004B0E80 PC1.0 0x004B1020 XB1.0 ?.
void TESObjectSTAT::Copy(TESForm* apCopy)
{
    TESObjectSTAT* stat = dynamic_cast<TESObjectSTAT*>(apCopy);
    if (stat)
        CopyAllComponents(apCopy);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B9A50 XB1.2.1 0x821ED4A8 PC1.2 0x004B97A0 PC1.1 0x004B0EB0 PC1.0 0x004B1050 XB1.0 ?.
bool TESObjectSTAT::Compare(TESForm* apCompare)
{
    TESObjectSTAT* pComp = dynamic_cast<TESObjectSTAT*>(apCompare);
    if (!pComp)
        return true;
    return CompareAllComponents(pComp) ? true : false;
}

// FUNCTION PC1.2.1 0x004B25B0 XB1.2.1 ? PC1.2 0x004B2310 PC1.1 0x004300B0 PC1.0 F0x004301A0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,TESTextureList *>;

// FUNCTION PC1.2.1 0x004B25F0 XB1.2.1 0x821E4EA8 PC1.2 0x004B2350 PC1.1 0x004B3EF0 PC1.0 0x004B4030 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, TESTextureList * >;

// FUNCTION PC1.2.1 0x004B2EF0 XB1.2.1 0x821E5138 PC1.2 0x004B2C30 PC1.1 ? PC1.0 ? XB1.0 ?.
template NiTPointerMap<unsigned int, TESTextureList * >::~NiTPointerMap();


// FUNCTION PC1.2.1 0x004B2FD0 XB1.2.1 0x821E4FE8 PC1.2 0x004B2D10 PC1.1 0x004B4B80 PC1.0 0x004B4380 XB1.0 ?.
template class NiTPointerMap<unsigned int, TESTextureList * >;


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0042F740 PC1.0 ? XB1.0 ?.
