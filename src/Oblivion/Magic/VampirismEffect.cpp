// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/VampirismEffect.cpp).
#include "OblivionVersion.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Magic/VampirismEffect.h"
#include "TESShared/TESObjectCELL.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "RenderThread.h"
#include "TESShared/Animation.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESRace.h"
void RecurseAndRemoveObjectsFromPalette(NiAVObject* apObject, NiAVObjectPalette* apPalette);
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8A00 XB1.2.1 0x82467278 PC1.2 0x006A85B0 PC1.1 0x00690220 PC1.0 0x00690450 XB1.0 ?.
ActiveEffect* VampirismEffect::Copy()
{
    VampirismEffect* presult = new VampirismEffect(pCaster, pSpell, pEffect);
    CopyData(presult);
    return presult;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8B40 XB1.2.1 0x82467308 PC1.2 0x006A86B0 PC1.1 0x006902D0 PC1.0 0x006904D0 XB1.0 ?.
void VampirismEffect::Start()
{
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor)
        {
#ifdef VIBLIVION
            FaceGenDebugScope fgScope((ptargetActor == pPlayer) ? dynamic_cast<TESNPC*>(ptargetActor->GetActorBase(false)) : 0, "VampirismEffect::Start", fMagnitude);
#endif
#if OBLIVION_VERSION >= OBLIVION_1_1_425
            if (ptargetActor == pPlayer)
#endif
                ptargetActor->ModActorBaseValue(ActorValue::VAMPIRISM, fMagnitude);
            static_cast<Character*>(ptargetActor)->ApplyVampirismEffect((float)ptargetActor->GetActorValue(ActorValue::VAMPIRISM));
            bBipedAnimUpdateSkins = true;
            ptargetActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
            ptargetActor->GetCurrentAIProcess()->Update3dModel(ptargetActor);
            bBipedAnimUpdateSkins = false;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8BD0 XB1.2.1 0x824673F8 PC1.2 0x006A8740 PC1.1 0x00690350 PC1.0 0x00690550 XB1.0 ?.
void VampirismEffect::Finish()
{
    if (GetTarget())
    {
        Actor* ptargetActor = this->pTarget->GetTargetAsActor();
        if (ptargetActor)
        {
#ifdef VIBLIVION
            FaceGenDebugScope fgScope((ptargetActor == pPlayer) ? dynamic_cast<TESNPC*>(ptargetActor->GetActorBase(false)) : 0, "VampirismEffect::Finish", fMagnitude);
#endif
#if OBLIVION_VERSION >= OBLIVION_1_1_425
            if (ptargetActor == pPlayer)
#endif
                ptargetActor->ModActorBaseValue(ActorValue::VAMPIRISM, -fMagnitude);
            TESObjectCELL* pcell = ptargetActor->GetParentCell();
            if (pcell && (pcell->GetState() == 6 || pcell->GetState() == 3 || pcell->GetState() == 5 || pcell->GetState() == 2))
            {
#ifdef VIBLIVION
                RenderThreadTouch(RT_TOUCH_GENERAL);  // the render thread reads the head/eye nodes this mutates and detaches
#endif
                static_cast<Character*>(ptargetActor)->ApplyVampirismEffect(0.0f);
#ifdef VIBLIVION
                // Rebuild the cured head from the unmodified RaceFaceOffsetCoord so leftover SetAge vertex drift is cleared.
                Character* pcharacter = static_cast<Character*>(ptargetActor);
                TESNPC* pnpc = ptargetActor->GetActorValue(ActorValue::VAMPIRISM) == 0
                    ? dynamic_cast<TESNPC*>(pcharacter->GetActorBase(false)) : 0;
                NiAVObject* p3D = (pcharacter == pPlayer) ? pPlayer->Get3D(false) : pcharacter->Get3D();
                if (pnpc && p3D && p3D->IsNode())
                {
                    NiAVObjectPalette* ptmpPal = 0;
                    if (pcharacter->TESObjectREFR::GetAnimation() && pcharacter->TESObjectREFR::GetAnimation()->GetControllerManager())
                        ptmpPal = pcharacter->TESObjectREFR::GetAnimation()->GetControllerManager()->GetObjectPalette();
                    NiAVObject* pFaceSkinned = (NiAVObject*)pcharacter->GetFaceNodeSkinned(0);
                    if (pFaceSkinned && pFaceSkinned->GetParent())
                    {
                        RecurseAndRemoveObjectsFromPalette(pFaceSkinned, ptmpPal);
                        NiPointer<NiAVObject> spOld = pFaceSkinned->GetParent()->DetachChild(pFaceSkinned);
                    }
                    NiAVObject* pFaceBiped = (NiAVObject*)pcharacter->GetFaceNodeBiped(0);
                    if (pFaceBiped && pFaceBiped->GetParent())
                    {
                        RecurseAndRemoveObjectsFromPalette(pFaceBiped, ptmpPal);
                        NiPointer<NiAVObject> spOld = pFaceBiped->GetParent()->DetachChild(pFaceBiped);
                    }
                    SetDeviceThreadMode(3);
                    pnpc->ClearHead();
                    SetDeviceThreadMode(2);
                    BipedAnim* pBiped = (pcharacter == pPlayer) ? pPlayer->GetBiped(false) : pcharacter->GetBiped();
                    if (pBiped)
                        pnpc->LinearFaceGenHeadLoad(pcharacter, pBiped);
                    if (pcharacter->GetFaceNodeBiped(0) && pcharacter->GetFaceNodeSkinned(0) && pnpc->GetFormRace())
                    {
                        FaceGenNpcData npcData;
                        pnpc->GetFormRace()->GetFaceGenData(pnpc, npcData);
                        BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pcharacter->GetFaceNodeBiped(0), npcData);
                        BSFaceGenManager::PrepareHeadForShaders((BSFaceGenNiNode*)pcharacter->GetFaceNodeSkinned(0), npcData);
                    }
                    if (pcharacter->GetCurrentAIProcess())
                        pcharacter->GetCurrentAIProcess()->ClearFaceAnimationData();
                }
#endif
                bBipedAnimUpdateSkins = true;
                ptargetActor->GetCurrentAIProcess()->Set3DUpdateFlag(1);
                ptargetActor->GetCurrentAIProcess()->Update3dModel(ptargetActor);
                bBipedAnimUpdateSkins = false;
            }
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A8AD0 XB1.2.1 0x824674F8 PC1.2 0x006A8640 PC1.1 0x006903E0 PC1.0 0x006905D0 XB1.0 ?.
ActiveEffect* VampirismEffect::Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    return new VampirismEffect(apCaster, apSpell, apEffect);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A8C70 XB1.2.1 0x82467568 PC1.2 0x006A87E0 PC1.1 0x00690440 PC1.0 0x00690630 XB1.0 ?.
void VampirismEffect::InitLoadGame(Actor* apActor)
{
    ActiveEffect::InitLoadGame(apActor);
    Character* pcharacter = dynamic_cast<Character*>(apActor);
    if (pcharacter)
    {
#ifdef VIBLIVION
        FaceGenDebugScope fgScope((apActor == pPlayer) ? dynamic_cast<TESNPC*>(apActor->GetActorBase(false)) : 0, "VampirismEffect::InitLoadGame", fMagnitude);
#endif
        if (pcharacter->GetCurrentAIProcess() && pcharacter->GetCurrentAIProcess()->Get3DUpdateFlag())
        {
            if (pcharacter->Get3D())
                pcharacter->ApplyVampirismEffect(fMagnitude);
            pcharacter->GetCurrentAIProcess()->ClearFaceAnimationData();
            bBipedAnimUpdateSkins = true;
            pcharacter->GetCurrentAIProcess()->Update3dModel(apActor);
            bBipedAnimUpdateSkins = false;
        }
    }
}

// Effect factory registration; defined by the effect registry.
typedef ActiveEffect* (*ActiveEffectCreateFn)(MagicCaster*, MagicItem*, EffectItem*);

// Static initializer registering the Vampirism effect factory.
// INIT PC1.2.1 0x009FEDE0 XB1.2.1 0x82A0AC58 PC1.2 0x009FEB00 PC1.1 0x009D7510 PC1.0 0x009C6840 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0EB XB1.2.1 ? PC1.2 0x00B3C0EB PC1.1 0x00AFFDEC PC1.0 0x00AE63B4 XB1.0 ?. Name src: inferred
bool g_bVampirismEffectRegistered = ActiveEffect::RegisterActiveEffect(MagicSystem::VAMPIRISM, VampirismEffect::Instantiate);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 F0x0068E620 PC1.0 F0x0068E880 XB1.0 ?.
void VampirismEffect::CopyData(ActiveEffect* apDestination)
{
    ActiveEffect::CopyData(apDestination);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void VampirismEffect::Revert(Actor* apActor)
{
    ActiveEffect::Revert(apActor);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
bool VampirismEffect::CheckTarget(MagicTarget* apTarget)
{
    return dynamic_cast<Character*>(apTarget) != 0;
}

// FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
VampirismEffect::~VampirismEffect()
{
}
