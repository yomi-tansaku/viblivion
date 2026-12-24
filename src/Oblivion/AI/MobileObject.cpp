// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/MobileObject.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#ifdef VIBLIVION
#include "BSHavok/bhkCharacterMovement.h"
#endif
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSBound.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <intrin.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/Creature.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/LowProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MiddleLowProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Pathfinding/PathHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/Animation.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Package.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TES.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESMagicTargetForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWaterForm.h"
#include <time.h>
#include <xmmintrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065A970 XB1.2.1 0x82407E50 PC1.2 0x0065A4A0 PC1.1 0x00645B90 PC1.0 0x00645DD0 XB1.0 ?.
TESGameSoundHandle* Actor::PlaySoundByEditorName(const char* editorID, bool abLoop, UInt32 flags, bool abAllowCopy)
{
    AudioManager* soundManager = appMain->GetAudioManager();
    TESGameSoundHandle* sound = 0;
    if (soundManager && Get3D())
    {
        TESSound* form = pDataHandler->GetSound(editorID);
        if (form)
        {
            UInt32 formID = form->GetFormID();
            sound = soundManager->GetSoundHandle(formID, flags, abAllowCopy);
            if (sound)
            {
                if (flags & 2)
                {
                    NiPoint3 pos = GetLocationOnReference();
                    sound->SetPosition(pos.x, pos.y, pos.z);
                    soundManager->RegisterMovingSound(sound->GetID(), this);
                }
                sound->SetVolume(1.0f);
                sound->Play((bool)abLoop);
            }
        }
    }
    return sound;
}

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FD9A0 XB1.2.1 ? PC1.2 0x009FD6C0 PC1.1 0x009D0F00 PC1.0 0x009C0E90 XB1.0 ?.
// DEST PC1.2.1 0x00A257B0 XB1.2.1 ? PC1.2 0x00A254D0 PC1.1 0x009F9E30 PC1.0 0x009E87B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E34 XB1.2.1 ? PC1.2 0x00B14E34 PC1.1 0x00AFDDE4 PC1.0 0x00AE46E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 1.0f);
// INIT PC1.2.1 0x009FDA00 XB1.2.1 ? PC1.2 0x009FD720 PC1.1 0x009D0F20 PC1.0 0x009C0EB0 XB1.0 ?.
// DEST PC1.2.1 0x00A257E0 XB1.2.1 ? PC1.2 0x00A25500 PC1.1 0x009F9E40 PC1.0 0x009E87C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E3C XB1.2.1 ? PC1.2 0x00B14E3C PC1.1 0x00AFDDFC PC1.0 0x00AE46FC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fHorseRunGravity("fHorseRunGravity:HAVOK", 3.0f);
// INIT PC1.2.1 0x009FDA60 XB1.2.1 ? PC1.2 0x009FD780 PC1.1 0x009D0F40 PC1.0 0x009C0ED0 XB1.0 ?.
// DEST PC1.2.1 0x00A25810 XB1.2.1 ? PC1.2 0x00A25530 PC1.1 0x009F9E50 PC1.0 0x009E87D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B14E44 XB1.2.1 ? PC1.2 0x00B14E44 PC1.1 0x00AFDDCC PC1.0 0x00AE46CC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iHavokSkipFrameCount("iHavokSkipFrameCountTEST:Havok", 0);

extern SettingT<GameSettingCollection> fJumpHeightMin;
extern SettingT<GameSettingCollection> fJumpHeightMax;

// FUNCTION PC1.2.1 0x00659990 XB1.2.1 ? PC1.2 0x006594C0 PC1.1 0x00645150 PC1.0 0x00645390 XB1.0 ?.
MobileObject::MobileObject()
{
}

// FUNCTION PC1.2.1 0x00659F90 XB1.2.1 0x82405510 PC1.2 0x00659AC0 PC1.1 0x00645170 PC1.0 0x006453B0 XB1.0 ?.
MobileObject::~MobileObject()
{
    if (!GetTemporary())
    {
        g_processManager.RemoveActorFromTempChangeList(this);
        if (!pDataHandler->GetClearingData())
            CleanUpTraps();
        if (pCurrentProcess)
            g_processManager.RemoveReference(this, (PROCESS_TYPE)this->pCurrentProcess->GetProcessLevel());
    }
    delete pCurrentProcess;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006599D0 XB1.2.1 0x82405948 PC1.2 0x00659500 PC1.1 0x00645240 PC1.0 0x00645480 XB1.0 ?.
float MobileObject::GetLastDateProcessed()
{
    if (pCurrentProcess)
        return (float)this->pCurrentProcess->GetLastDateProcessed();
    return -1.0f;
}

// FUNCTION PC1.2.1 0x0065AB20 XB1.2.1 0x824054B0 PC1.2 0x0065A650 PC1.1 0x00645CA0 PC1.0 0x00645EE0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00659A40 XB1.2.1 0x824059B0 PC1.2 0x00659570 PC1.1 0x006452A0 PC1.0 0x006454E0 XB1.0 ?.
void MobileObject::Process(float afDelta)
{
    if (pCurrentProcess)
        this->pCurrentProcess->Update(static_cast<Actor*>(this));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00659B30 XB1.2.1 0x82406C20 PC1.2 0x00659660 PC1.1 0x00645380 PC1.0 0x006455C0 XB1.0 ?.
bool MobileObject::ChangeProcessLevel()
{
    bool result = true;
    if (Get3D() && tes->IsCellLoaded(GetParentCell(), true))
    {
        if (pCurrentProcess->GetProcessLevel())
            MovetoHigh();
        else
        {
            delete this;
            result = false;
        }
    }
    return result;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00659BE0 XB1.2.1 0x824072F8 PC1.2 0x00659710 PC1.1 0x006456E0 PC1.0 0x00645920 XB1.0 ?.
UInt16 MobileObject::GetSaveSize(UInt32 aiFlags)
{
    UInt16 isize = TESObjectREFR::GetSaveSize(aiFlags) + 1;
    if (pCurrentProcess)
        isize += this->pCurrentProcess->GetSaveSize(aiFlags, static_cast<Actor*>(this));
    return isize;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00659C30 XB1.2.1 0x82407368 PC1.2 0x00659760 PC1.1 0x00645720 PC1.0 0x00645960 XB1.0 ?.
void MobileObject::SaveGame(UInt32 aiFlags)
{
    char cprocesslevel = -1;
    if (pCurrentProcess)
        cprocesslevel = this->pCurrentProcess->GetProcessLevel();
    SaveGameData(&cprocesslevel, 1);
    TESObjectREFR::SaveGame(aiFlags);
    if (pCurrentProcess)
        pCurrentProcess->SaveGame(aiFlags, this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A780 XB1.2.1 0x82407808 PC1.2 0x0065A2B0 PC1.1 0x006459F0 PC1.0 0x00645C30 XB1.0 ?.
void MobileObject::InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    TESObjectREFR::InitLoadGame(aiFlags, aiOldFlags);
    if (pCurrentProcess)
        this->pCurrentProcess->InitLoadGame(aiFlags, aiOldFlags, static_cast<Actor*>(this));
    if ((aiFlags & CHANGE_REFR_DISABLE_STATE) || (aiOldFlags & CHANGE_REFR_DISABLE_STATE))
    {
        if (((GetFormFlags() & kFlags_Disabled) ? true : false) || ((GetFormFlags() & kFormFlags_Deleted) ? true : false))
            Set3D(0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AA60 XB1.2.1 0x82407F88 PC1.2 0x0065A590 PC1.1 0x006462B0 PC1.0 0x006464C0 XB1.0 ?.
void MobileObject::SetDelete(bool abDeleted)
{
    TESObjectREFR::SetDelete(abDeleted);
    g_processManager.AddActorToTempChangeList(this);
    if (abDeleted)
    {
        bool bcaster = dynamic_cast<MagicCaster*>(this) || TESMagicCasterForm::CanBeMagicCaster((TESForm*)this);
        CleanUpOtherMobileObjects(bcaster);
    }
}

// Results of Unk_56 and Unk_57.
// GLOBAL PC1.2.1 0x00B3BAAC XB1.2.1 ? PC1.2 0x00B3BAAC PC1.1 0x00AFDD98 PC1.0 0x00AE4698 XB1.0 ?. Name src: OR PDB
static NiPoint3 boundMin;
// GLOBAL PC1.2.1 0x00B3BAB8 XB1.2.1 ? PC1.2 0x00B3BAB8 PC1.1 0x00AFDDBC PC1.0 0x00AE46BC XB1.0 ?. Name src: OR PDB
static NiPoint3 boundMax;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AB80 XB1.2.1 0x82406428 PC1.2 0x0065A6B0 PC1.1 0x00645FF0 PC1.0 0x00646220 XB1.0 ?.
bool MobileObject::DetachHavok()
{
    bool bres = DetachCharController();
    NiAVObject* pav = m_spData3D;
    if (pav)
    {
        bhkWorld::RemoveObjects(pav, true, false);
        bres |= true;
    }
    return bres;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00659A60 XB1.2.1 0x82406B28 PC1.2 0x00659590 PC1.1 0x006452C0 PC1.0 0x00645500 XB1.0 ?.
bool MobileObject::MovetoHigh()
{
    PROCESS_TYPE aeCurrentList = (PROCESS_TYPE)pCurrentProcess->GetProcessLevel();
    g_processManager.RemoveReference(this, aeCurrentList);
    HighProcess* pNewProcess = new HighProcess;
    pNewProcess->Copy(this->pCurrentProcess);
    if (pCurrentProcess)
        delete pCurrentProcess;
    pCurrentProcess = pNewProcess;
    g_processManager.AddReference(this, PROCESS_TYPE_HIGH, 0, 0, 0);
    MoveHavok(0);
    pCurrentProcess->SetLastSeenLocation();
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00659C90 XB1.2.1 0x82407410 PC1.2 0x006597C0 PC1.1 0x00645770 PC1.0 0x006459B0 XB1.0 ?.
void MobileObject::LoadGame(UInt32 aiFlags, UInt32 aiCurrentFlags)
{
    char cprocesslevel;
    LoadGameData(&cprocesslevel, 1);
    switch (cprocesslevel)
    {
    case -1:
        if (pCurrentProcess)
        {
            g_processManager.RemoveReference(this, (PROCESS_TYPE)this->pCurrentProcess->GetProcessLevel());
            delete pCurrentProcess;
            pCurrentProcess = 0;
        }
        break;
    case 0:
        if (pCurrentProcess)
        {
            if (pCurrentProcess->GetProcessLevel() != PROCESS_TYPE_HIGH)
                MovetoHigh();
        }
        else
        {
            pCurrentProcess = new HighProcess;
            g_processManager.AddReference(this, PROCESS_TYPE_HIGH, 0, 0, 0);
        }
        break;
    case 1:
        if (pCurrentProcess)
        {
            if (pCurrentProcess->GetProcessLevel() != PROCESS_TYPE_MIDDLE_HIGH)
                MovetoMiddleHigh();
        }
        else
        {
            pCurrentProcess = new MiddleHighProcess;
            g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_HIGH, 0, 0, 0);
        }
        break;
    case 2:
        if (pCurrentProcess)
        {
            if (pCurrentProcess->GetProcessLevel() != PROCESS_TYPE_MIDDLE_LOW)
                MovetoMiddleLow();
        }
        else
        {
            pCurrentProcess = new MiddleLowProcess;
            g_processManager.AddReference(this, PROCESS_TYPE_MIDDLE_LOW, 0, 0, 0);
        }
        break;
    case 3:
        if (pCurrentProcess)
        {
            if (pCurrentProcess->GetProcessLevel() != PROCESS_TYPE_LOW)
                MovetoLow();
        }
        else
        {
            pCurrentProcess = new LowProcess;
            g_processManager.AddReference(this, PROCESS_TYPE_LOW, 0, 0, 0);
        }
        break;
    }
    if (Get3D() && (!tes->IsCellLoaded(GetParentCell(), false) || cprocesslevel))
        Set3D(0);
    TESObjectREFR::LoadGame(aiFlags, aiCurrentFlags);
    if (pCurrentProcess)
        pCurrentProcess->LoadGame(aiFlags, aiCurrentFlags, this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065AC50 XB1.2.1 0x82407D70 PC1.2 0x0065A780 PC1.1 0x00646230 PC1.0 0x00646440 XB1.0 ?.
TESGameSoundHandle* MobileObject::PlaySoundA(UInt32 aiSoundFormID, bool abLoop, UInt32 aiSoundType, bool abAllowCopy)
{
    TESGameSoundHandle* sound = 0;
    AudioManager* soundManager = appMain->GetAudioManager();
    if (soundManager && m_spData3D)
        sound = soundManager->GetSoundHandle(aiSoundFormID, aiSoundType, abAllowCopy);
    if (sound)
    {
        if (aiSoundType & 2)
        {
            NiPoint3 pos = GetLocationOnReference();
            sound->SetPosition(pos.x, pos.y, pos.z);
            soundManager->RegisterMovingSound(sound->GetID(), this);
        }
        sound->Play((bool)abLoop);
    }
    return sound;
}

// Plays a sound file at this object.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0065A8B0 XB1.2.1 0x82407C78 PC1.2 0x0065A3E0 PC1.1 0x00645B00 PC1.0 0x00645D40 XB1.0 ?.
TESGameSoundHandle* MobileObject::PlaySound(char* apPath, bool abLoop, UInt32 flags)
{
    AudioManager* soundManager = appMain->GetAudioManager();
    TESGameSoundHandle* sound = 0;
    if (soundManager && Get3D())
        sound = soundManager->GetSoundHandle(apPath, flags, 0, 0.0f);
    if (sound)
    {
        if (flags & 2)
        {
            NiPoint3 loc = GetLocationOnReference();
            sound->SetPosition(loc.x, loc.y, loc.z);
            soundManager->RegisterMovingSound(sound->GetID(), this);
        }
        sound->Play((bool)abLoop);
    }
    return sound;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A7F0 XB1.2.1 0x82407B28 PC1.2 0x0065A320 PC1.1 0x00645A50 PC1.0 0x00645C90 XB1.0 ?.
void MobileObject::Revert(UInt32 aiFlags)
{
    if (aiFlags & CHANGE_REFR_INVENTORY)
    {
        RemoveWeapon();
        RemoveAmmo();
        RemoveShield(0);
        RemoveTorch();
    }
    TESObjectREFR::Revert(aiFlags);
    if (pCurrentProcess)
        // BaseProcess::Unk_101
        this->pCurrentProcess->Revert(aiFlags, this);
    if (pSaveLoadGame->GetRevertAfter() && pSaveLoadGame->GetRevertingCurrentChanges()
        && pCurrentProcess && (GetDisabled() || GetDelete()))
    {
        g_processManager.RemoveReference(this, (PROCESS_TYPE)pCurrentProcess->GetProcessLevel());
        delete pCurrentProcess;
        pCurrentProcess = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A560 XB1.2.1 0x82406E60 PC1.2 0x0065A090 PC1.1 0x006454E0 PC1.0 0x00645720 XB1.0 ?.
void MobileObject::SetHeading(TESObjectREFR* apTargetReference)
{
    NiPoint3 movedir;
    if (apTargetReference->IsActor() && ((Actor*)apTargetReference)->GetHorse())
    {
        NiAVObject* phead = (NiAVObject*)BSUtilities::GetObjectByName(apTargetReference->Get3D(), "Bip01 Head");
        movedir = phead->GetWorldTransform().m_Translate - GetLocationOnReference();
    }
    else
        movedir = apTargetReference->GetLocationOnReference() - GetLocationOnReference();
    float ftargetangle = PathHigh::GetZAngleFromVector(movedir);
    SetHeading(ftargetangle);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A450 XB1.2.1 0x82406CD8 PC1.2 0x00659F80 PC1.1 0x006453E0 PC1.0 0x00645620 XB1.0 ?.
void MobileObject::SetHeading(float afAngle)
{
    if (pCurrentProcess)
    {
        if (IsKnockedOut())
            return;
        switch (this->pCurrentProcess->GetSitSleepState())
        {
        case SIT_SLEEP_IS_SITTING:
        case SIT_SLEEP_WANT_TO_STAND:
        case SIT_SLEEP_IS_SLEEPING:
        case SIT_SLEEP_WANT_TO_WAKE:
            if (pCurrentProcess->GetCurrentFurniture())
            {
                Actor* pact = dynamic_cast<Actor*>(this);
                if (pact && !pact->GetHorse())
                    return;
            }
            break;
        }
    }
    if (afAngle < 0)
    {
        afAngle += 6.2831855f;
        SetAngleOnReferenceZ(fmod((double)afAngle, 6.2831854820251465));
    }
    else if (afAngle > 6.2831855f)
        SetAngleOnReferenceZ(fmod((double)afAngle, 6.2831854820251465));
    else
        SetAngleOnReferenceZ(afAngle);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00659F30 XB1.2.1 0x82408228 PC1.2 0x00659A60 PC1.1 0x00645C40 PC1.0 0x00645E80 XB1.0 ?.
NiAVObject* MobileObject::Load3D()
{
    NiNode* p3D = (NiNode*)TESObjectREFR::Load3D();
    if (p3D && pCurrentProcess)
    {
        NiExtraData* pextraData = p3D->GetExtraData(BSBound::pTag);
        if (pextraData)
            this->pCurrentProcess->SetBSBound((BSBound*)pextraData);
    }
    if (IsActor())
        BSShaderManager::GetShadowSceneNode(0)->AddShadowLight(p3D);
    return p3D;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065ADD0 XB1.2.1 0x824082D8 PC1.2 0x0065A900 PC1.1 0x006463F0 PC1.0 0x00646600 XB1.0 ?.
NiPoint3 MobileObject::GetBoundMin()
{
    if (pCurrentProcess && pCurrentProcess->GetBSBound())
    {
        BSBound* pbsBound = this->pCurrentProcess->GetBSBound();
        boundMin.x = -pbsBound->GetExtents().x;
        boundMin.y = -pbsBound->GetExtents().y;
        boundMin.z = -pbsBound->GetExtents().z;
        boundMin += pbsBound->GetCenter();
        return boundMin;
    }
    return TESObjectREFR::GetBoundMin();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AE80 XB1.2.1 0x824083D0 PC1.2 0x0065A9B0 PC1.1 0x006464A0 PC1.0 0x006466B0 XB1.0 ?.
NiPoint3 MobileObject::GetBoundMax()
{
    if (pCurrentProcess && pCurrentProcess->GetBSBound())
    {
        BSBound* pbsBound = this->pCurrentProcess->GetBSBound();
        boundMax.x = pbsBound->GetExtents().x;
        boundMax.y = pbsBound->GetExtents().y;
        boundMax.z = pbsBound->GetExtents().z;
        boundMax += pbsBound->GetCenter();
        return boundMax;
    }
    return TESObjectREFR::GetBoundMax();
}

// Maximum turn angles in degrees while mounted and while sitting or sleeping.
// GLOBAL PC1.2.1 0x00B36C20 XB1.2.1 ? PC1.2 0x00B36C20 PC1.1 0x00AF5EB4 PC1.0 0x00ADCD58 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fMountedMaxLookingDown;
// GLOBAL PC1.2.1 0x00B36C28 XB1.2.1 ? PC1.2 0x00B36C28 PC1.1 0x00AF5D18 PC1.0 0x00ADCEC0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00659A00 XB1.2.1 ? PC1.2 0x00659530 PC1.1 0x00645270 PC1.0 0x006454B0 XB1.0 ?.
PROCESS_TYPE MobileObject::GetCurrentProccesType()
{
    if (pCurrentProcess)
        return (PROCESS_TYPE)this->pCurrentProcess->GetProcessLevel();
    return PROCESS_TYPE_NONE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A650 XB1.2.1 0x82407018 PC1.2 0x0065A180 PC1.1 0x00645600 PC1.0 0x00645840 XB1.0 ?.
void MobileObject::SetLooking(float afAngle)
{
    float fmaxLookingDown = 1.5533431f;
    if (IsActor())
    {
        Actor* pactor = dynamic_cast<Actor*>(this);
        if (pactor->GetHorse())
            fmaxLookingDown = fMountedMaxLookingDown.uValue.f * 0.01745329238474369f;
        else
        {
            SIT_SLEEP_STATE state = pactor->GetSitSleepState();
            if (state > 0 && state <= 5)
                fmaxLookingDown = fSittingMaxLookingDown.uValue.f * 0.01745329238474369f;
        }
    }
    if (afAngle < -1.5533431f)
        SetAngleOnReferenceX(-1.5533431f);
    else if (afAngle > fmaxLookingDown)
        SetAngleOnReferenceX(fmaxLookingDown);
    else
        SetAngleOnReferenceX(afAngle);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AD00 XB1.2.1 0x82408080 PC1.2 0x0065A830 PC1.1 0x00646320 PC1.0 0x00646530 XB1.0 ?.
PROCESS_TYPE MobileObject::GetDesiredProcessLevel()
{
    if (!pSaveLoadGame->GetLoading() && pPlayer->IsSleepingorResting())
    {
        return (PROCESS_TYPE)(pCurrentProcess ? pCurrentProcess->GetProcessLevel() : -1);
    }
    TESObjectCELL* pparentCell = GetParentCell();
    if (pSaveLoadGame->GetLoading() || m_spData3D || pModelLoader->IsReferenceQueued(this))
    {
        if (tes->IsCellLoaded(pparentCell, true))
            return PROCESS_TYPE_HIGH;
        if (tes->IsCellLoaded(pparentCell, false))
            return PROCESS_TYPE_MIDDLE_HIGH;
    }
    if ((pparentCell && pparentCell->GetLowestProcessMiddleLow()) || tes->IsCellLoaded(pparentCell, false))
        return PROCESS_TYPE_MIDDLE_LOW;
    return PROCESS_TYPE_LOW;
}



// Names unknown.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AB40 XB1.2.1 0x82406240 PC1.2 0x0065A670 PC1.1 0x00646C50 PC1.0 0x00646E60 XB1.0 ?.
bhkCharacterController* MobileObject::Jump()
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        float fjumpHeight = fJumpHeightMin.uValue.f + (fJumpHeightMax.uValue.f - fJumpHeightMin.uValue.f) * pcon->fAcrobatics;
        pcon->Jump(fjumpHeight);
    }
    return pcon;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065A2C0 XB1.2.1 0x82406298 PC1.2 0x00659DF0 PC1.1 0x00645F00 PC1.0 0x00646130 XB1.0 ?.
bhkCharacterController* MobileObject::GetCharController()
{
    if (pCurrentProcess)
        return this->pCurrentProcess->GetCharController();
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A310 XB1.2.1 0x82406318 PC1.2 0x00659E40 PC1.1 0x00645F50 PC1.0 0x00646180 XB1.0 ?.
void MobileObject::SetAvoidanceDisabled(bool abTF)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
        pcon->SetAvoidBoxEnabled(!abTF);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A330 XB1.2.1 0x82406360 PC1.2 0x00659E60 PC1.1 0x00645F70 PC1.0 0x006461A0 XB1.0 ?.
void MobileObject::SetParentCell(TESObjectCELL* apCell)
{
    if (apCell != GetParentCell())
    {
        if (apCell)
        {
            bhkCharacterController* pcon = GetCharController();
            if (pcon)
                pcon->fWaterHeight = NI2HK(apCell->GetWaterHeight());
        }
        TESObjectREFR::SetParentCell(apCell);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065A380 XB1.2.1 0x824063C8 PC1.2 0x00659EB0 PC1.1 0x00645FC0 PC1.0 0x006461F0 XB1.0 ?.
bool MobileObject::DetachCharController()
{
    bool result = false;
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        pcon->KillDisplayGeometry();
        pcon->SetWorld(0);
        result = true;
    }
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065B5C0 XB1.2.1 0x824064A0 PC1.2 0x0065B0F0 PC1.1 0x00646C90 PC1.0 0x00646EA0 XB1.0 ?.
void MobileObject::MoveHavok(bool abForceRec)
{
    bhkCharacterController* pcon = GetCharController();
    if (!pcon)
        return;
    Actor* pactor = IsActor() ? (Actor*)this : 0;
    bool bdead;
    if (pactor && pactor->GetLifeState() == ACTOR_LIFE_STATE_DEAD)
        bdead = true;
    else
        bdead = false;
    TESObjectCELL* pcell = GetParentCell();
    bhkWorld* pw;
    if (pcell)
    {
        if (pcell->GetInterior())
            pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
        else
            pw = TESObjectCELL::ExteriorWorld();
    }
    else
        pw = 0;
    hkCharacterProxy* hkObject = (hkCharacterProxy*)pcon->GethkObject();
    ahkWorld* worldObject = (ahkWorld*)(hkObject ? hkObject->getShapePhantom() : 0)->getWorld();
    bhkWorld* poldW;
    if (worldObject)
        poldW = (bhkWorld*)worldObject->getUserData();
    else
        poldW = 0;
    if (pw != poldW)
    {
        pcon->eWantState = HK_CHARACTER_ON_GROUND;
        float fwaterHeight;
        if (pcell)
            fwaterHeight = pcell->GetWaterHeight();
        else
            fwaterHeight = 0.0f;
        pcon->fWaterHeight = NI2HK(fwaterHeight);
        if (!bdead)
            pcon->SetWorld(pw);
        pcon->SetPosition(data.Location);
    }
    bool badd = false;
    NiAVObject* pav = pcon->GetNiObject();
    NiAVObject* poldAV = (NiAVObject*)m_spData3D;
    NiNode* root = (NiNode*)poldAV;
    if (pav != root)
        pcon->SetNiObject(root);
    if (poldW != pw)
    {
        if (poldW)
            bhkWorld::RemoveObjects(root, true, false);
        badd = true;
    }
    if (pw)
    {
        if (badd)
        {
            CFilter kFilter = pcon->GetCollisionFilter();
            pw->AddObjects(root, 1, 0, kFilter.GetGroup(), 0);
        }
        else
            bhkWorld::UpdatePosition(root, true, 0);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A3B0 XB1.2.1 0x824069F0 PC1.2 0x00659EE0 PC1.1 0x00646020 PC1.0 0x00646250 XB1.0 ?.
void MobileObject::SetDisplayGeometry(bool abTF)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        if (abTF)
            pcon->BuildDisplayGeometry(0);
        else
            pcon->KillDisplayGeometry();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A3E0 XB1.2.1 0x82406A60 PC1.2 0x00659F10 PC1.1 0x00646050 PC1.0 0x00646280 XB1.0 ?.
void MobileObject::SetPosition(const NiPoint3& arPos)
{
    TESObjectREFR::SetLocationOnReference(arPos);
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        pcon->SetPosition(arPos);
#ifdef VIBLIVION
        bhkCharacterMovement::ResetCameraStepOffset(pcon);
#endif
        hkCharacterProxy* object = (hkCharacterProxy*)pcon->GethkObject();
        if (object)
            object->setLinearVelocity(hkVector4Zero);
        pcon->fDamageTime = 0.0f;
        if (((pcon->iFlags >> 7) & 1) ? true : false)
        {
            UInt32* flags = &pcon->iFlags;
            *flags &= ~0x80;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A710 XB1.2.1 0x824071F0 PC1.2 0x0065A240 PC1.1 0x00646180 PC1.0 0x00646390 XB1.0 ?.
void MobileObject::GetLinearVelocity(NiPoint3& arVel)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
    {
        hkCharacterProxy* object = (hkCharacterProxy*)pcon->GethkObject();
        if (object)
            HK2NI(&arVel, &object->getLinearVelocity());
    }
    else
        arVel = NiPoint3::ZERO;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065A760 XB1.2.1 0x82407260 PC1.2 0x0065A290 PC1.1 0x006461D0 PC1.0 0x006463E0 XB1.0 ?.
void MobileObject::SetSize(float afRadius)
{
    bhkCharacterController* pcon = GetCharController();
    if (pcon)
        pcon->SetRadius(afRadius);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065BA90 XB1.2.1 0x824078A8 PC1.2 0x0065B5C0 PC1.1 0x00647130 PC1.0 0x00647340 XB1.0 ?.
void MobileObject::FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags)
{
    TESObjectREFR::FinishInitLoadGame(aiFlags, aiOldFlags);
    Actor* pactor = dynamic_cast<Actor*>(this);
    if (pactor && (pactor->GetLifeState() == ACTOR_LIFE_STATE_DEAD || pactor->GetLifeState() == ACTOR_LIFE_STATE_DYING))
        DetachCharController();
    else if (aiFlags & (CHANGE_CREATED_NEW_REFERENCE | CHANGE_REFR_MOVE | CHANGE_REFR_HAVOK_MOVE))
    {
        bhkCharacterController* pcon = GetCharController();
        if (pcon)
        {
            if (GetParentCell())
            {
                TESObjectCELL* cell = GetParentCell();
                bhkWorld* world;
                if (cell->GetInterior())
                    world = (bhkWorld*)cell->GetExtra()->GetBHKWorld();
                else
                    world = TESObjectCELL::ExteriorWorld();
                pcon->SetWorld(world);
            }
                    if (pcon->getState() != 4)
            {
                NiPoint3 pos = data.Location;
                pcon->SetPosition(pos);
            }
        }
    }
    if (!pCurrentProcess)
        return;
    if (((GetFormFlags() & kFormFlags_Deleted) ? true : false) || ((GetFormFlags() & kFlags_Disabled) ? true : false))
    {
        g_processManager.RemoveReference(this, (PROCESS_TYPE)this->pCurrentProcess->GetProcessLevel());
        delete pCurrentProcess;
        pCurrentProcess = 0;
    }
    else if (m_spData3D == 0 && this != pPlayer)
    {
        if (!pCurrentProcess->GetProcessLevel() || pCurrentProcess->GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH)
        {
            MovetoMiddleLow();
            pCurrentProcess->SetLastTimeProcessed(appCalendar.GetHour() - 0.5f);
            g_processManager.RemoveActorFromTempChangeList(this);
        }
    }
    if (pCurrentProcess)
        pCurrentProcess->FinishInitLoadGame(aiFlags, aiOldFlags, this);
}

// GLOBAL PC1.2.1 0x00B14E34 XB1.2.1 ? PC1.2 0x00B14E34 PC1.1 0x00AFDDE4 PC1.0 0x00AE46E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fQuadrupedPitchMult;
// GLOBAL PC1.2.1 0x00B14E3C XB1.2.1 ? PC1.2 0x00B14E3C PC1.1 0x00AFDDFC PC1.0 0x00AE46FC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fHorseRunGravity;
// GLOBAL PC1.2.1 0x00B14E44 XB1.2.1 ? PC1.2 0x00B14E44 PC1.1 0x00AFDDCC PC1.0 0x00AE46CC XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iHavokSkipFrameCount;

// GLOBAL PC1.2.1 0x00B3BAA4 XB1.2.1 ? PC1.2 0x00B3BAA4 PC1.1 0x00AFDD84 PC1.0 0x00AE4684 XB1.0 ?. Name src: OR PDB
UInt32 iLastFrameCounter;
// GLOBAL PC1.2.1 0x00B3BAA8 XB1.2.1 ? PC1.2 0x00B3BAA8 PC1.1 0x00AFDD88 PC1.0 0x00AE4688 XB1.0 ?. Name src: OR PDB
bool bSkipHavokThisFrame;

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0065AF30 XB1.2.1 0x824059E0 PC1.2 0x0065AA60 PC1.1 0x006465A0 PC1.0 0x006467B0 XB1.0 ?.
bhkCharacterController* MobileObject::Move(float afDeltaTime, NiPoint3& arDeltaMove, UInt32 aiMoveDir)
{
    bhkCharacterController* pcon = GetCharController();
    bool bisProjectile = IsProjectile();
    float rx = data.Angle.x;
    float rz = data.Angle.z;
    float ry = data.Angle.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (rx != 3.4028234663852886e+38f && !_isnan(rx) && _finite(rx)
        && ry != 3.4028234663852886e+38f && !_isnan(ry) && _finite(ry)
        && rz != 3.4028234663852886e+38f && !_isnan(rz) && _finite(rz))
#else
    if (rx != 3.4028234663852886e+38 && !_isnan(rx) && _finite(rx)
        && ry != 3.4028234663852886e+38 && !_isnan(ry) && _finite(ry)
        && rz != 3.4028234663852886e+38 && !_isnan(rz) && _finite(rz))
#endif
    {
    }
    else
    {
        Warning("MobileObject::Move called on '%s' (%08X) with invalid angle.", GetFormEditorID(), GetFormID());
        NiPoint3 zero;
        zero.z = zero.y = zero.x = 0.0f;
        SetAngleOnReference(zero);
    }
    NiPoint3 newPos;
    NiPoint3 current;
    if (iHavokSkipFrameCount.uValue.u)
    {
        if (iLastFrameCounter != Main::iFrameCounter)
        {
            UInt32 iFrameCounter = Main::iFrameCounter % (iHavokSkipFrameCount.uValue.u + 1);
            iLastFrameCounter = Main::iFrameCounter;
            bSkipHavokThisFrame = iFrameCounter != 0;
        }
        if (bSkipHavokThisFrame && pcon->QSupported())
        {
            NiMatrix3 rot;
            rot.MakeZRotation(data.Angle.z);
            arDeltaMove = rot * arDeltaMove;
            NiPoint3 translate = arDeltaMove + Get3D()->GetLocalTransform().m_Translate;
            Get3D()->SetTranslate(translate);
            return pcon;
        }
        NiNode* node = (NiNode*)Get3D();
        NiPoint3* refPos = (NiPoint3*)&GetLocationOnReference();
        NiPoint3 offset = node->GetLocalTransform().m_Translate - *refPos;
        NiMatrix3 rot;
        rot.MakeZRotation(data.Angle.z);
        arDeltaMove += rot.Inverse() * offset;
    }
    if (pcon && !static_cast<TESObjectREFR*>(this)->IsDead(true))
    {
        float fgravity = 0.0f;
        bool bresetGravity = false;
        if (!bisProjectile)
        {
            pcon->fAcrobatics = GetAcrobatics();
            if (IsHorse() && ((Actor*)this)->QDoubleGravity())
            {
                fgravity = pcon->fGravity;
                bresetGravity = true;
                pcon->fGravity = *fHorseRunGravity.GetFloatPtr();
            }
        }
        MoveData md;
        md.fTime = afDeltaTime;
        md.Angle = data.Angle;
        md.Displacement = arDeltaMove;
        md.iMoveDirection = aiMoveDir;
        if (pcon->QChaseBip())
        {
            if (IsActor() && ((Actor*)this)->GetHorse() && pCurrentProcess && pCurrentProcess->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
            {
                NiPoint3 horsePos = *(NiPoint3*)&((Actor*)this)->GetHorse()->data.Location.x;
                newPos = horsePos;   // retail keeps both in one stack slot: a seated rider stays at the horse
                pcon->SetPosition(horsePos);
                arDeltaMove = NiPoint3::ZERO;
                md.Displacement = arDeltaMove;
            }
            else
            {
                NiMatrix3 rot;
                rot.MakeZRotation(data.Angle.z);
                arDeltaMove = rot * arDeltaMove;
                NiPoint3 target = data.Location + arDeltaMove;
                newPos = target;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                pcon->GetPosition(current);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
                {
                    hkVector4 kPosition;
                    pcon->GetPosition(kPosition);
                    HK2NI(&current, &kPosition);
                }
#endif
                arDeltaMove = target - current;
                md.Displacement = rot.Inverse() * arDeltaMove;
            }
        }
        if (pcon->QQuadruped())
        {
            pcon->ClearFlag(bhkCharacterListener::STUCKQUAD);
#ifdef VIBLIVION
            const float fPitchDt = appTimer.GetSeconds();
            const float fRefPitchStep = 1.0f / 60.0f;
            const float fPitchGain60 = fQuadrupedPitchMult.uValue.f * fRefPitchStep;
            if (fPitchDt > 0.0f && fRefPitchStep - fPitchDt > 1e-3f && fPitchGain60 > 0.0f && fPitchGain60 < 1.0f)
                pcon->fPitchMult = 1.0f - powf(1.0f - fPitchGain60, fPitchDt / fRefPitchStep);
            else
                pcon->fPitchMult = fQuadrupedPitchMult.uValue.f * fPitchDt;
#else
            pcon->fPitchMult = fQuadrupedPitchMult.uValue.f * appTimer.GetSeconds();
#endif
        }
        pcon->Move(md);
        if (pcon->QStuckQuadriped())
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            pcon->GetPosition(current);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
            {
                hkVector4 kPosition;
                pcon->GetPosition(kPosition);
                HK2NI(&current, &kPosition);
            }
#endif
            float flift = pcon->GetRadius();
            flift = flift * 6.999040126800537f;
            flift = flift + flift;
            current.z = flift + current.z;
            SetPosition(current);
        }
        if (bresetGravity)
            pcon->fGravity = fgravity;
        if (!pcon->QChaseBip())
        {
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
            pcon->GetPosition(newPos);
#else // 1.2 change: the position goes through the NiPoint3 GetPosition wrapper.
            {
                hkVector4 kPosition;
                pcon->GetPosition(kPosition);
                HK2NI(&newPos, &kPosition);
            }
#endif
            if (pcon->QQuadruped())
            {
                if (!((Actor*)this)->GetRider() || ((Actor*)this)->GetRider()->GetSitSleepState() == SIT_SLEEP_IS_SITTING)
                    SetHeading(md.Angle.z);
            }
        }
    }
    else
    {
        NiMatrix3 rot;
        rot.MakeZRotation(data.Angle.z);
        arDeltaMove = rot * arDeltaMove;
        newPos = data.Location + arDeltaMove;
    }
    TESObjectREFR::SetLocationOnReference(newPos);
    return pcon;
}

// Scales the Havok objects of a node.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065A050 XB1.2.1 0x82405608 PC1.2 0x00659B80 PC1.1 0x00645CC0 PC1.0 0x00645F00 XB1.0 ?.
void MobileObject::CleanUpOtherMobileObjects(bool abMagicCaster)
{
    // High-process actors also drop this object as a head-track target.
    ReferenceProcessList* pRefItem = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
    for (BSSimpleList<MobileObject*>* pmobList = pRefItem->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        MobileObject* pmob = (MobileObject*)pmobList->m_item;
        if (pmob == this)
            continue;
        Actor* pactor = dynamic_cast<Actor*>(pmob);
        if (pactor)
        {
            if (pactor->GetHeadingTarget() == this)
                pactor->pCurrentProcess->ClearAllHeadTrackTargets();
            if (abMagicCaster)
                pactor->CheckDeletedCaster(GetMagicCaster());
            if (pactor->pCurrentProcess->GetDesiredTarget() == GetMagicTarget())
                pactor->pCurrentProcess->SetDesiredTarget(0);
        }
        else if (abMagicCaster)
        {
            MagicProjectile* pprojectile = dynamic_cast<MagicProjectile*>(pmob);
            if (pprojectile)
                pprojectile->CheckDeletedCaster(GetMagicCaster());
        }
    }
    for (BSSimpleList<MobileObject*>* pmobList = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH)->GetHead(); pmobList; pmobList = pmobList->m_pkNext)
    {
        MobileObject* pmob = (MobileObject*)pmobList->m_item;
        if (pmob == this)
            continue;
        Actor* pactor = dynamic_cast<Actor*>(pmob);
        if (pactor)
        {
            if (abMagicCaster)
                pactor->CheckDeletedCaster(GetMagicCaster());
            if (pactor->pCurrentProcess->GetDesiredTarget() == GetMagicTarget())
                pactor->pCurrentProcess->SetDesiredTarget(0);
        }
        else if (abMagicCaster)
        {
            MagicProjectile* pprojectile = dynamic_cast<MagicProjectile*>(pmob);
            if (pprojectile)
                pprojectile->CheckDeletedCaster(GetMagicCaster());
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_1_425
    // Added in 1.1: also clear this object from the temp-change list.
    g_processManager.CleanupMobileObjectsInTempChangeList(this, abMagicCaster);
#endif
    if (!pPlayer)
        return;
    if (pPlayer->GetCurrentAIProcess())
        pPlayer->GetCurrentAIProcess()->RemoveHeadTrackTarget(this);
    if (abMagicCaster)
        pPlayer->CheckDeletedCaster(GetMagicCaster());
    BaseProcess* pProcess = pPlayer->pCurrentProcess;
    MagicTarget* pTarget = GetMagicTarget();
    if (pProcess->GetDesiredTarget() == pTarget)
        pPlayer->pCurrentProcess->SetDesiredTarget(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006599B0 XB1.2.1 ? PC1.2 0x006594E0 PC1.1 0x00645220 PC1.0 0x00645460 XB1.0 ?.
float MobileObject::GetLastTimeProcessed()
{
    if (pCurrentProcess)
        return this->pCurrentProcess->GetLastTimeProcessed();
    return -1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00659A20 XB1.2.1 ? PC1.2 0x00659550 PC1.1 0x00645290 PC1.0 0x006454D0 XB1.0 ?.
void MobileObject::InitLastTimeProcessed()
{
    if (pCurrentProcess)
        this->pCurrentProcess->ComputeLastTimeProcessed();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065B750 XB1.2.1 0x82406658 PC1.2 0x0065B280 PC1.1 0x00646E20 PC1.0 0x00647030 XB1.0 ?.
void MobileObject::InitHavok()
{
    if (!pCurrentProcess)
        return;
    if (this->pCurrentProcess->GetProcessLevel() && this->pCurrentProcess->GetProcessLevel() != PROCESS_TYPE_MIDDLE_HIGH)
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (GetParentCell() && GetParentCell()->GetState() != 6 && GetParentCell()->GetState() != 5)
        return;
#endif
    Actor* pactor = dynamic_cast<Actor*>(this);
    bool bragdoll;
    if (pactor && (pactor->GetLifeState() == ACTOR_LIFE_STATE_DEAD || pactor->CheckShouldSaveHavokData(0xFFFFFFFF)))
        bragdoll = true;
    else
        bragdoll = false;
    bhkCharacterController* pcon = GetCharController();
    if (!pcon)
    {
        bhkCharacterControllerCinfo info(true);
        info.SetPosition(data.Location);
        info.SetObject((NiNode*)(NiAVObject*)m_spData3D);
        info.pWorld = 0;
        info.SetAcrobatics(GetAcrobatics());
        if (pactor && GetObjectReference() && pactor->IsCreature())
            info.SetScale(TESObjectREFR::GetScale());
        else
            info.bUseDefaultShape = true;
        pcon = new bhkCharacterController(&info);
        pCurrentProcess->SetCharController(pcon);
        pcon->SetMOBObject(this);
        float fScale = GetScale();
        pcon->fScale = fScale;
        pcon->SetQuickSimulate(Main::GetSceneIsComplex());
        if (pCurrentProcess->GetSitSleepState())
        {
            SetSize(0.1f);
            SetChaseBip(true);
        }
    }
    NiAVObject* poldAV = pcon->GetNiObject();
    NiNode* pav = (NiNode*)(NiAVObject*)m_spData3D;
    if (poldAV != pav)
    {
        pcon->SetNiObject(pav);
        TESObjectCELL* pcell = GetParentCell();
        if (pcell)
        {
            bhkWorld* pw;
            if (pcell->GetInterior())
                pw = (bhkWorld*)pcell->GetExtra()->GetBHKWorld();
            else
                pw = TESObjectCELL::ExteriorWorld();
            if (pw && pw->bDebugDisplay)
                pcon->BuildDisplayGeometry(0);
        }
        if (!bragdoll)
            bhkWorld::SetMotion(pav, hkMotion::MOTION_KEYFRAMED, true, false);
    }
    MoveHavok(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool MobileObject::GetRunsInLow()
{
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065ABB0 XB1.2.1 ? PC1.2 F0x00629080 PC1.1 F0x00646100 PC1.0 F0x0061BB90 XB1.0 ?.
float MobileObject::GetHeading()
{
    return data.Angle.z;
}

// Ray end from the ray length, when one is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0043F450 XB1.2.1 ? PC1.2 0x0043F6F0 PC1.1 0x0043A400 PC1.0 0x0043A420 XB1.0 ?.
void bhkPickData::CalcTo()
{
    if (QLength())
        m_to.setAdd4(m_from, hkLength);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkPickData::QLength()
{
    return !hkLength.equals3(hkVector4::getZero());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00659B90 XB1.2.1 0x82406FB8 PC1.2 0x006596C0 PC1.1 0x006455D0 PC1.0 0x00645810 XB1.0 ?.
void MobileObject::ModHeading(float afModAngle)
{
    SetHeading(GetHeading() + afModAngle);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0065ABC0 XB1.2.1 ? PC1.2 0x0065A6F0 PC1.1 0x00646120 PC1.0 0x00646330 XB1.0 ?.
void MobileObject::ModLooking(float afModAngle)
{
    afModAngle += data.Angle.x;
    SetLooking(afModAngle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00659BC0 XB1.2.1 0x82407140 PC1.2 0x006596F0 PC1.1 0x006456C0 PC1.0 0x00645900 XB1.0 ?.
void MobileObject::DeleteCurrentProcess()
{
    if (pCurrentProcess)
        delete this->pCurrentProcess;
    pCurrentProcess = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0065ABE0 XB1.2.1 0x82407190 PC1.2 0x0065A710 PC1.1 0x00646140 PC1.0 0x00646350 XB1.0 ?.
CFilter MobileObject::GetCollisionFilter()
{
    CFilter info;
    bhkCharacterController* pcon = GetCharController();
    info.iFilter = (pcon ? pcon->GetCollisionFilter() : CFilter(0)).iFilter;
    return info;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AC20 XB1.2.1 0x824072A0 PC1.2 0x0065A750 PC1.1 0x006461F0 PC1.0 0x00646400 XB1.0 ?.
void MobileObject::SetChaseBip(bool abTF)
{
    bhkCharacterController* pcon = GetCharController();
    if (!pcon)
        return;
    if (abTF)
        pcon->iFlags |= 0x800;
    else
        pcon->iFlags &= ~0x800;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0065AAD0 XB1.2.1 0x824084B8 PC1.2 0x0065A600 PC1.1 0x00646550 PC1.0 0x00646760 XB1.0 ?.
bool MobileObject::IsInAir()
{
    bool bresult = false;
    bhkCharacterController* pcon = GetCharController();
    if (pcon && pcon->GetCurrentState())
        bresult = pcon->GetCurrentState()->getType() == 2 ? true : bresult;
    return bresult;
}
