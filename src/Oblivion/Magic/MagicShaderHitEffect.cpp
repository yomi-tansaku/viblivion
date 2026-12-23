// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicShaderHitEffect.cpp).
#include "BSShader/ParticleShaderProperty.h"
#include "OblivionVersion.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/DisintegrateArmorEffect.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include <stdio.h>
#include "TESShared/BSFadeNode.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/TES.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectACTI.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/BSTimer.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/ModelLoader.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x006A0700 XB1.2.1 0x8245C2F0 PC1.2 0x006A02E0 PC1.1 0x00688B30 PC1.0 0x00688E60 XB1.0 ?.
MagicShaderHitEffect::MagicShaderHitEffect()
{
    pEffectData = 0;
    spTexEffectData = 0;
    fAlphaTimer = 0.0f;
    spParticleProperty = 0;
    spParticleNode = 0;
    bWeaponEnchantment = 0;
    eActiveEffectID = MagicSystem::NO_EFFECT;
    pWornObject = 0;
    b3rdPerson = 0;
}

// FUNCTION PC1.2.1 0x006A0980 XB1.2.1 0x8245C568 PC1.2 0x006A0560 PC1.1 0x00688D80 PC1.0 0x006890B0 XB1.0 ?.
MagicShaderHitEffect::MagicShaderHitEffect(TESObjectREFR* apTarget, TESEffectShader* apEffectData, float afTime) : MagicHitEffect(apTarget, 0)
{
    this->pEffectData = apEffectData;
    fAlphaTimer = 0.0f;
    spTexEffectData = 0;
    spParticleProperty = 0;
    spParticleNode = 0;
    bWeaponEnchantment = 0;
    eActiveEffectID = MagicSystem::NO_EFFECT;
    pWornObject = 0;
    if ((TESObjectREFR*)pTarget == pPlayer)
        b3rdPerson = (pPlayer->Get3D(0) && !(pPlayer->Get3D(0)->GetFlags() & 1)) ? 1 : 0;
    else
        this->b3rdPerson = 0;
    if (afTime < 0.0f)
        this->fLifetime = 3.402823466e+38f;
    else
        fLifetime = afTime;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006A0800 XB1.2.1 0x8245C408 PC1.2 0x006A03E0 PC1.1 0x00688C10 PC1.0 0x00688F40 XB1.0 ?.
MagicShaderHitEffect::MagicShaderHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect) : MagicHitEffect(apTarget, apEffect)
{
    pEffectData = 0;
    this->pEffectData = apEffect->GetSpell()->GetAVEffect((MagicSystem::Range)0)->GetEffectShader();
    fAlphaTimer = 0.0f;
    spTexEffectData = 0;
    spParticleProperty = 0;
    spParticleNode = 0;
    bWeaponEnchantment = 0;
    eActiveEffectID = (MagicSystem::EffectID)pEffect->GetEffectItem()->GetEffectSetting()->GetEffectID();
    pWornObject = 0;
    if ((TESObjectREFR*)pTarget == pPlayer)
        b3rdPerson = (pPlayer->Get3D(0) && !pPlayer->Get3D(0)->GetAppCulled()) ? 1 : 0;
    else
        this->b3rdPerson = 0;
    if (this->eActiveEffectID == 'RAID')
    {
        ActiveEffect* active = pEffect;
        DisintegrateArmorEffect* peffect = dynamic_cast<DisintegrateArmorEffect*>(active);
        if (peffect)
        {
            ItemChange* parmor = peffect->GetAffectedArmor();
            if (parmor)
                this->pWornObject = parmor->GetContainerObject();
        }
    }
}

// INIT PC1.2.1 0x009FECC0 XB1.2.1 0x82A0A9F8 PC1.2 0x009FE9E0 PC1.1 0x009D5C90 PC1.0 0x009C5280 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3C0D4 XB1.2.1 0x82AF3730 PC1.2 0x00B3C0D4 PC1.1 0x00AFF7C0 PC1.0 0x00AE5E38 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(MagicShaderHitEffect, MagicHitEffect);

// Returns a global effect shader.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A0300 XB1.2.1 0x8245E028 PC1.2 0x0069FEE0 PC1.1 0x006889B0 PC1.0 0x00688CE0 XB1.0 ?.
bool MagicShaderHitEffect::CheckShouldSave()
{
    if (!pEffect && pTarget && pEffectData && !bWeaponEnchantment && pEffectData != MagicSystem::GetDetectLifeShaderEffect())
        return true;
    return false;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006889F0 PC1.0 0x00688D20 XB1.0 ?.
UInt16 MagicShaderHitEffect::GetSaveSize()
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A0330 XB1.2.1 0x8245E078 PC1.2 0x0069FF10 PC1.1 - PC1.0 - XB1.0 -.
UInt32 MagicShaderHitEffect::GetSaveSize()
#endif
{
    MagicHitEffect* effect = this;
    return effect->GetSaveSize(0, pTarget) + 8;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A0400 XB1.2.1 0x8245DDA0 PC1.2 0x0069FFE0 PC1.1 0x00688800 PC1.0 0x00688B20 XB1.0 ?.
UInt16 MagicShaderHitEffect::GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    UInt16 isize = MagicHitEffect::GetSaveSize(apEffect, apTarget);
    isize += 4;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
        isize += 9;
    return isize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A05B0 XB1.2.1 0x8245E0B8 PC1.2 0x006A0190 PC1.1 0x00688A00 PC1.0 0x00688D30 XB1.0 ?.
void MagicShaderHitEffect::SaveGame()
{
    UInt32 itargetID = ((TESForm*)pTarget)->GetFormID();
    pSaveLoadGame->SaveNumericID(&itargetID, 4);
    UInt32 ieffectShaderID = ((TESForm*)pEffectData)->GetFormID();
    pSaveLoadGame->SaveNumericID(&ieffectShaderID, 4);
    SaveGame(0, pTarget);
}

// FUNCTION PC1.2.1 0x006A0AC0 XB1.2.1 0x8245C690 PC1.2 0x006A06A0 PC1.1 0x00688EB0 PC1.0 0x006891E0 XB1.0 ?.
MagicShaderHitEffect::~MagicShaderHitEffect()
{
    if (this->spTexEffectData)
    {
        NiNode* node = 0;
        if ((PlayerCharacter*)pTarget == pPlayer)
        {
            node = (NiNode*)pPlayer->Get3D(true);
            if (node)
                pEffectData->StopTextureShader(node, this->spTexEffectData);
            node = (NiNode*)pPlayer->Get3D(false);
        }
        else if (pTarget)
        {
            node = (NiNode*)((TESObjectREFR*)pTarget)->Get3D();
        }
        if (node)
            this->pEffectData->StopTextureShader(node, this->spTexEffectData);
    }
    if (this->spParticleNode)
        pEffectData->StopParticleShader(this->spParticleNode, this->spParticleProperty);
    this->spParticleProperty = 0;
    if (this->spParticleNode)
        ((NiAVObject*)(NiObject*)this->spParticleNode)->AttachParent(0);
    this->spParticleNode = 0;
    this->spTexEffectData = 0;

    if (pEffectData)
    {
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (pTarget && paudioManager && (pEffectData->GetFormID() == 0x852FE || pEffectData->GetFormID() == 0x84A51))
            paudioManager->StopMovingSounds((TESObjectREFR*)pTarget, 1.0f);

        char path[260];
        sprintf(path, "%s\\%s", "Textures", pEffectData->particleTexture.GetTextureName() ? pEffectData->particleTexture.GetTextureName() : "");
        tes->RemoveTextureImage(path, 0);

        if (pEffectData->fillTexture.GetTextureNameLength() > 0)
        {
            const char* name = pEffectData->fillTexture.GetTextureName();
            sprintf(path, "%s\\%s", "Textures", name ? name : "");
            tes->RemoveTextureImage(path, 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A16F0 XB1.2.1 0x8245C8F8 PC1.2 0x006A12D0 PC1.1 0x00689B30 PC1.0 0x00689E60 XB1.0 ?.
bool MagicShaderHitEffect::Init()
{
    char path[260];
    NiAVObject* pparticleRoot;
    NiAVObject* pmembraneRoot;
    float fswordLength;
    if (pEffect)
    {
        fAge = pEffect->GetElapsedTime();
        bFinished = !pEffect->GetEffectSetting()->IsFlagSet(EffectSetting::PERSIST);
        if (pEffect->IsFlagSet(ActiveEffect::NO_INTIAL_FLARE))
            fAlphaTimer = 100.0f;
    }
    fswordLength = 0.0f;
    bool bsword = false;
    bool bactorRoot = false;
    bool reset = false;
    if ((PlayerCharacter*)pTarget == pPlayer && pPlayer->Get3D(false))
    {
        bool b3rd = !pPlayer->Get3D(false)->GetAppCulled();
        if (fAge > 0.0f && b3rd != b3rdPerson)
            reset = true;
        else
            reset = false;
#ifdef VIBLIVION
        if (b3rd != b3rdPerson && this->spTexEffectData && this->pEffectData)
        {
            NiAVObject* pOldRoot = pPlayer->Get3D(!this->b3rdPerson);
            if (pOldRoot)
                this->pEffectData->StopTextureShader(pOldRoot, this->spTexEffectData);
        }
#endif
        this->b3rdPerson = b3rd;
    }
    pmembraneRoot = 0;
    pparticleRoot = 0;
    GetAffectedScenegraph(bactorRoot, bsword, fswordLength, pmembraneRoot, pparticleRoot);
    if (!pmembraneRoot || !pparticleRoot || !pEffectData)
        return false;
    AudioManager* paudioManager = appMain->GetAudioManager();
    if (paudioManager && (this->pEffectData->GetFormID() == 0x852FE || this->pEffectData->GetFormID() == 0x84A51))
    {
        TESGameSoundHandle* phandle = paudioManager->GetSoundHandleByEditorName("AMBFireMediumLP", 0x12, true);
        if (phandle)
        {
            NiPoint3 loc = ((TESObjectREFR*)pTarget)->GetLocationOnReference();
            phandle->SetPosition(loc.x, loc.y, loc.z);
            phandle->SetVolume(1.0f);
            phandle->Play(true);
            paudioManager->RegisterMovingSound(phandle->GetID(), (TESObjectREFR*)pTarget);
            delete phandle;
        }
    }
    bool bdoParticles = true;
    if (bWeaponEnchantment && ((TESObjectREFR*)pTarget)->IsActor())
    {
        BaseProcess* process = ((Actor*)pTarget)->GetCurrentAIProcess();
        if (process)
        {
            if (process->IsCurrentWeaponBow())
                bdoParticles = false;
            if (!((Actor*)pTarget)->GetCurrentAIProcess()->GetWeaponDrawn() && pPlayer->GetInventoryWeaponEffect() != this)
                bdoParticles = false;
        }
    }
    if (bdoParticles && !pEffectData->IsFlagSet(TESEffectShader::DISABLE_PARTICLE_SHADER))
    {
        if (spParticleNode == 0)
        {
            this->spParticleNode = new NiNode(0);
            ((NiNode*)(NiObject*)this->spParticleNode)->SetName("ParticleShader Geometry");
            ((NiNode*)(NiObject*)this->spParticleNode)->SetRotate(NiMatrix3::IDENTITY);
        }
        if (spParticleProperty == 0)
        {
            NiPointer<NiSourceTexture> texture = 0;
            TESTexture* pTexture = &pEffectData->particleTexture;
            if (pTexture->GetPathLength() > 0)
            {
                const char* name = pTexture->GetTextureName();
                sprintf(path, "%s\\%s", "Textures", name);
                texture = tes->CreateTextureImage(path, 0, 0);
                this->spParticleProperty = pEffectData->StartParticleShader(this->spParticleNode, pparticleRoot, texture, this->fAlphaTimer);
            }
        }
        ParticleShaderProperty* property = (ParticleShaderProperty*)(NiObject*)this->spParticleProperty;
        if (property)
        {
            if (bsword)
            {
                property->eEmitterType = 2;
                property->fRayLength = fswordLength;
            }
            if (this->bWeaponEnchantment)
                ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->bWorldspace = 0;
            if (pTarget)
            {
                TESObjectACTI* activator = dynamic_cast<TESObjectACTI*>((TESBoundObject*)((TESObjectREFR*)pTarget)->GetObjectReference());
                if (bactorRoot || activator)
                {
                    if ((PlayerCharacter*)pTarget == pPlayer && !this->b3rdPerson)
                        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->eEmitterType = 0;
                    else
                        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->eEmitterType = 1;
                }
            }
            ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->CollectTargets(pparticleRoot);
            if (reset)
            {
                ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->InitParticleData(0.0f);
                ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->UpdateParticles((float)(this->fAlphaTimer - 0.166f), 0, 1);
                ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->UpdateParticles(this->fAlphaTimer, 0, 1);
            }
        }
        UpdatePosition();
    }
    else if (this->spParticleProperty && this->spParticleNode)
    {
        pEffectData->StopParticleShader(this->spParticleNode, this->spParticleProperty);
        this->spParticleProperty = 0;
        if (this->spParticleNode)
            ((NiAVObject*)(NiObject*)this->spParticleNode)->AttachParent(0);
        this->spParticleNode = 0;
    }
    if (!pEffectData->IsFlagSet(TESEffectShader::DISABLE_TEXTURE_SHADER))
    {
        if (spTexEffectData == 0)
        {
            TESTexture* pTexture = &pEffectData->fillTexture;
            NiPointer<NiSourceTexture> texture = 0;
            if (pTexture->GetPathLength() > 0)
            {
                const char* name = pTexture->GetTextureName();
                sprintf(path, "%s\\%s", "Textures", name);
                texture = tes->CreateTextureImage(path, 0, 0);
            }
            this->spTexEffectData = pEffectData->CreateTextureShaderData(pmembraneRoot, texture);
        }
        pEffectData->StartTextureShader(pmembraneRoot, this->spTexEffectData);
#ifdef VIBLIVION
        pEffectData->AnimateTextureEffect(this->spTexEffectData, 0.0f, this->fAlphaTimer, fAge, bFinished);
#endif
    }
    return this->spParticleProperty || this->spTexEffectData ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A10B0 XB1.2.1 0x8245D518 PC1.2 0x006A0C90 PC1.1 0x00689480 PC1.0 0x006897B0 XB1.0 ?.
bool MagicShaderHitEffect::Update(float afTimeDelta)
{
    if (!MagicHitEffect::Update(afTimeDelta) || !pTarget || !((TESObjectREFR*)pTarget)->Get3D())
        return false;
#ifdef VIBLIVION
    if ((PlayerCharacter*)pTarget == pPlayer && !bWeaponEnchantment && eActiveEffectID != 'RAID')
    {
        bool bNow3rd = pPlayer->Get3D(false) && !pPlayer->Get3D(false)->GetAppCulled();
        if (bNow3rd != b3rdPerson)
        {
            NiAVObject* pOldRoot = pPlayer->Get3D(!b3rdPerson);
            NiAVObject* pNewRoot = pPlayer->Get3D(!bNow3rd);
            if (pOldRoot && spTexEffectData && pEffectData)
                pEffectData->StopTextureShader(pOldRoot, spTexEffectData);
            b3rdPerson = bNow3rd;
            if (pNewRoot)
            {
                if (spTexEffectData && pEffectData)
                    pEffectData->StartTextureShader(pNewRoot, spTexEffectData);
                if (spParticleProperty)
                {
                    ParticleShaderProperty* pParticleProp = (ParticleShaderProperty*)(NiObject*)spParticleProperty;
                    pParticleProp->eEmitterType = bNow3rd ? 1 : 0;
                    pParticleProp->CollectTargets(pNewRoot);
                }
            }
        }
    }
#endif
    fAlphaTimer += afTimeDelta;
    bool bdone = bFinished;
    UpdatePosition();
    float fmult = 1.0f;
    if (((TESObjectREFR*)pTarget)->IsActor() && pEffectData != MagicSystem::GetDetectLifeShaderEffect())
    {
        NiAVObject* pref3D = ((TESObjectREFR*)pTarget)->Get3D();
        if (NiRTTI::IsKindOf(&BSFadeNode::ms_RTTI, pref3D))
            fmult = ((BSFadeNode*)pref3D)->GetLastFadePercent();
        else
            fmult = ((Actor*)pTarget)->GetAlpha();
        float base = ((Actor*)pTarget)->GetAlphaMult();
        if (base > 0.0f)
        {
            fmult = 1.0f < fmult / base ? 1.0f : fmult / base;
        }
    }
    if (spParticleProperty && spParticleNode)
    {
        TESEffectShader* pShader = this->pEffectData;
        float falpha = ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->fMaxParticleRatio;
        falpha = pShader->AnimateParticleEffectBirthrate(falpha, afTimeDelta, this->fAlphaTimer, bFinished);
        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->fMaxParticleRatio = falpha;
        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->fAlpha = fmult;
        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->UpdateParticles(this->fAlphaTimer, 0, 1);
        if (((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->iParticleCount > 0)
            bdone = false;
    }
    if (spTexEffectData)
    {
        pEffectData->AnimateTextureEffect(this->spTexEffectData, afTimeDelta, this->fAlphaTimer, fAge, bFinished);
        float& rFill = ((BSShaderPPLightingProperty::TextureEffectData*)this->spTexEffectData)->CurrentFillColor.a;
        rFill = rFill * fmult;
        ((BSShaderPPLightingProperty::TextureEffectData*)this->spTexEffectData)->CurrentRimColor.a *= fmult;
        if (((BSShaderPPLightingProperty::TextureEffectData*)this->spTexEffectData)->RimColor.a > 0.0f || ((BSShaderPPLightingProperty::TextureEffectData*)this->spTexEffectData)->FillColor.a > 0.0f)
            bdone = false;
    }
    if (bFinished && bdone)
    {
        if (((TESObjectREFR*)pTarget)->IsActor())
        {
            if (((Actor*)pTarget)->GetCurrentAIProcess())
                ((Actor*)pTarget)->GetCurrentAIProcess()->SetShouldRefreshMagicShadersEffects(true);
        }
        return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A0350 XB1.2.1 ? PC1.2 0x0069FF30 PC1.1 0x00689650 PC1.0 0x00689980 XB1.0 ?.
void MagicShaderHitEffect::ResetAlphaTimer()
{
    if (pEffect && pEffect->GetMagnitude() >= 100.0f && eActiveEffectID == MagicSystem::RESIST_NORMAL_WEAPONS)
        return;
    float fTime = 0.0f;
    BSShaderPPLightingProperty::TextureEffectData* pParticles = (BSShaderPPLightingProperty::TextureEffectData*)spTexEffectData;
    if (pParticles)
    {
        fTime = NiMax(pParticles->FillColor.a, pParticles->RimColor.a);
    }
    if (bWeaponEnchantment)
    {
        fTime = 0.0f;
        pParticles->FillColor.a = 0.0f;
        ((BSShaderPPLightingProperty::TextureEffectData*)this->spTexEffectData)->RimColor.a = 0.0f;
    }
    if (fTime < pEffectData->GetData()->fFillAlphaFullPercent)
        fAlphaTimer = (fTime / this->pEffectData->GetData()->fFillAlphaFullPercent) * this->pEffectData->GetData()->fFillAlphaFadeInTime;
    else
        this->fAlphaTimer = pEffectData->GetData()->fFillAlphaFadeInTime;
    if (spParticleProperty)
        ((ParticleShaderProperty*)(NiObject*)this->spParticleProperty)->RewindTimer(this->fAlphaTimer);
}

// Places the shader effect node at the target.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A12D0 XB1.2.1 0x8245D898 PC1.2 0x006A0EB0 PC1.1 0x006896F0 PC1.0 0x00689A20 XB1.0 ?.
void MagicShaderHitEffect::UpdatePosition()
{
    bool bplayer = (PlayerCharacter*)pTarget == pPlayer;
    bool binventory;
    bool b1stPerson = bplayer && pPlayer && pPlayer->GetInventoryWeaponEffect() == this;
    binventory = bplayer && pPlayer && pPlayer->Get3D(false) && (pPlayer->Get3D(false)->m_uFlags & 1);
    NiNode* pnode;
    if (!bWeaponEnchantment)
    {
        if (bplayer)
            pnode = (NiNode*)pPlayer->Get3D(false);
        else
            pnode = (NiNode*)((TESObjectREFR*)pTarget)->Get3D();
    }
    else
    {
        bool bunused;
        float funused;
        NiAVObject* pmembraneTarget;
        NiAVObject* ptarget;
        GetAffectedScenegraph(bunused, bunused, funused, pmembraneTarget, ptarget);
        pnode = (NiNode*)ptarget;
    }
    NiAVObject* pparticleTarget = (NiAVObject*)(NiObject*)spParticleNode;
    if (spParticleNode && pnode)
    {
        NiMatrix3 targetRot = this->bWeaponEnchantment ? pnode->GetWorldRotate() : NiMatrix3::IDENTITY;
        if (b1stPerson)
        {
            NiNode* pEffectParent = pparticleTarget->GetParent();
            if (pEffectParent != InterfaceManager::Instance(false, true)->GetPlayer3D())
                InterfaceManager::Instance(false, true)->GetPlayer3D()->GetParent()->AttachChild((NiAVObject*)(NiObject*)this->spParticleNode, true);
            NiAVObject* object = (NiAVObject*)(NiObject*)this->spParticleNode;
            NiNode* parent = object->GetParent();
            object->SetTranslate(parent->GetWorldRotate() * pnode->GetWorldTranslate());
            object = (NiAVObject*)(NiObject*)this->spParticleNode;
            parent = object->GetParent();
            object->SetRotate(parent->GetWorldRotate() * targetRot);
        }
        else if (binventory && pPlayer->Get3D(true))
        {
            NiNode* pmembraneTarget = (NiNode*)NiObject::DynamicCast(&NiNode::ms_RTTI, pPlayer->Get3D(true));
            if (pmembraneTarget && pmembraneTarget != ((NiAVObject*)(NiObject*)this->spParticleNode)->GetParent())
                pmembraneTarget->AttachChild((NiAVObject*)(NiObject*)this->spParticleNode, true);
            ((NiAVObject*)(NiObject*)this->spParticleNode)->SetRotate(((NiAVObject*)(NiObject*)this->spParticleNode)->GetParent()->GetWorldRotate().Inverse() * targetRot);
            ((NiAVObject*)(NiObject*)this->spParticleNode)->m_kLocal.m_Translate = ((NiAVObject*)(NiObject*)this->spParticleNode)->GetParent()->GetWorldRotate().Inverse()
                * (pnode->GetWorldTranslate() - ((NiAVObject*)(NiObject*)this->spParticleNode)->GetParent()->GetWorldTranslate());
            ((NiAVObject*)(NiObject*)this->spParticleNode)->Update(0.0f, false);
        }
        else
        {
            ((NiAVObject*)(NiObject*)this->spParticleNode)->SetTranslate(pnode->GetWorldTranslate());
            ((NiAVObject*)(NiObject*)this->spParticleNode)->SetRotate(targetRot);
        }
    }
    if (!binventory && !b1stPerson)
        UpdateParentCell((NiAVObject*)(NiObject*)this->spParticleNode);
    else
        UpdateParentCell(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A1590 XB1.2.1 0x8245DC20 PC1.2 0x006A1170 PC1.1 0x006899E0 PC1.0 0x00689D10 XB1.0 ?.
void MagicShaderHitEffect::ClearTarget()
{
    if (pTarget && pEffectData && (pEffectData->GetFormID() == 0x852FE || pEffectData->GetFormID() == 0x84A51))
    {
        AudioManager* paudioManager = appMain->GetAudioManager();
        if (paudioManager)
            paudioManager->StopMovingSounds((TESObjectREFR*)pTarget, 1.0f);
    }
    if (spTexEffectData)
    {
        if ((PlayerCharacter*)pTarget == pPlayer)
        {
            NiNode* node = (NiNode*)pPlayer->Get3D(true);
            if (node)
                this->pEffectData->StopTextureShader(node, this->spTexEffectData);
            node = (NiNode*)pPlayer->Get3D(false);
            if (node)
                pEffectData->StopTextureShader(node, this->spTexEffectData);
        }
        else if (pTarget)
        {
            NiNode* node = (NiNode*)((TESObjectREFR*)pTarget)->Get3D();
            if (node)
                pEffectData->StopTextureShader(node, this->spTexEffectData);
        }
    }
    if (spParticleNode)
        pEffectData->StopParticleShader(this->spParticleNode, spParticleProperty);
    this->spParticleProperty = 0;
    if (this->spParticleNode)
        ((NiAVObject*)(NiObject*)this->spParticleNode)->AttachParent(0);
    this->spParticleNode = 0;
    this->spTexEffectData = 0;
    pTarget = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> static inline T MagicShaderHitEffect_Min(T a, T b) { return a > b ? b : a; }

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A0540 XB1.2.1 0x8245DF88 PC1.2 0x006A0120 PC1.1 0x00688950 PC1.0 0x00688C80 XB1.0 ?.
void MagicShaderHitEffect::FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData)
{
    MagicHitEffect::FinishInitLoadGame(apEffect, apTarget, 0);
    if (apEffect)
        pEffectData = apEffect->GetSpell()->GetAVEffect((MagicSystem::Range)0)->GetEffectShader();
    else
        this->pEffectData = (TESEffectShader*)apData;
    float ftempAge = fAge;
    bool btempFinished = bFinished;
    Init();
    fAge = ftempAge;
    bFinished = btempFinished;
    Update(0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A0430 XB1.2.1 0x8245DDE0 PC1.2 0x006A0010 PC1.1 0x00688830 PC1.0 0x00688B50 XB1.0 ?.
void MagicShaderHitEffect::SaveGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::SaveGame(apEffect, apTarget);
    pSaveLoadGame->SaveGameData(&fAlphaTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
    {
        pSaveLoadGame->SaveGameData(&bWeaponEnchantment, 1);
        pSaveLoadGame->SaveGameData(&eActiveEffectID, 4);
        UInt32 iwornObjectID = 0;
        if (pWornObject)
            iwornObjectID = this->pWornObject->GetFormID();
        pSaveLoadGame->SaveNumericID(&iwornObjectID, 4);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006A04B0 XB1.2.1 0x8245DE88 PC1.2 0x006A0090 PC1.1 0x006888B0 PC1.0 0x00688BD0 XB1.0 ?.
void MagicShaderHitEffect::LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::LoadGame(apEffect, apTarget);
    pSaveLoadGame->LoadGameData(&fAlphaTimer, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x37)
    {
        pSaveLoadGame->LoadGameData(&bWeaponEnchantment, 1);
        pSaveLoadGame->LoadGameData(&eActiveEffectID, 4);
        UInt32 iwornObjectID;
        pSaveLoadGame->LoadNumericID(&iwornObjectID, 4);
        if (iwornObjectID)
            pWornObject = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(iwornObjectID));
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006A0610 XB1.2.1 0x8245E140 PC1.2 0x006A01F0 PC1.1 0x00688A50 PC1.0 0x00688D80 XB1.0 ?.
bool MagicShaderHitEffect::LoadGame()
{
    bool bvalid = true;
    UInt32 itargetID;
    pSaveLoadGame->LoadNumericID(&itargetID, 4);
    TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(itargetID));
    pTarget = (TESObjectREFR*)ref;
    if (!ref || !ref->GetParentCell() || !((TESObjectREFR*)pTarget)->GetParentCell()->GetAttached())
        bvalid = false;
    UInt32 ieffectShaderID;
    pSaveLoadGame->LoadNumericID(&ieffectShaderID, 4);
    TESEffectShader* peffectShader = dynamic_cast<TESEffectShader*>(TESForm::GetFormByNumericID(ieffectShaderID));
    if (!peffectShader)
        bvalid = false;
    LoadGame(0, pTarget);
    if (bvalid)
    {
        InitLoadGame(0, pTarget);
        FinishInitLoadGame(0, pTarget, peffectShader);
    }
    return bvalid;
}




// Finds the node the shader follows: the worn armor for disintegrate armor, the weapon (or torch) node for weapon
// shaders and disintegrate weapon, else the reference's 3D. For a blade or blunt weapon also reports its reach.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00689160 PC1.0 0x00689490 XB1.0 ?.
void MagicShaderHitEffect::GetAffectedScenegraph(bool& abActorRoot, bool& abSword, float& afSwordLength, NiAVObject*& apMembraneRoot, NiAVObject*& apParticleRoot)
{
#define pRef ((TESObjectREFR*)pTarget)
    bool bDisintegrateWeapon = eActiveEffectID == 'EWID';
    bool bDisintegrateArmor = this->eActiveEffectID == 'RAID';
    bool binventoryEnchantment = false;
    NiAVObject* p3d = 0;
    Actor* pTargetActor = dynamic_cast<Actor*>((TESObjectREFR*)pTarget);
    BipedAnim* pbiped = 0;
    if (pTargetActor)
    {
        if (pTargetActor != pPlayer)
            pbiped = pTargetActor->GetBiped();
        else if (pPlayer->spInventoryPC && pPlayer->GetInventoryWeaponEffect() == this)
            binventoryEnchantment = true;
        else
            pbiped = (BipedAnim*)pPlayer->GetBiped(!b3rdPerson);
    }
    TESObjectWEAP* pweapon;
    if (!bWeaponEnchantment && !bDisintegrateWeapon)
    {
        if (bDisintegrateArmor)
        {
            ActiveEffect* pActiveEffect = pEffect;
            DisintegrateArmorEffect* peffect = dynamic_cast<DisintegrateArmorEffect*>(pActiveEffect);
            if (peffect && peffect->GetAffectedArmor())
                pWornObject = peffect->GetAffectedArmor()->GetContainerObject();
            if (pRef && pRef->IsActor() && this->pWornObject && pbiped)
            {
                BIPOBJECT* pbipObj = pbiped->FindBipObject(this->pWornObject);
                if (pbipObj)
                {
                    p3d = pbipObj->pPartClone;
                    apMembraneRoot = p3d;
                    apParticleRoot = p3d;
                    return;
                }
            }
            pweapon = 0;
        }
        else if (pRef)
        {
            p3d = pRef->Get3D();
            if (pRef->IsActor())
            {
                if (pRef == pPlayer)
                    p3d = pPlayer->Get3D(!this->b3rdPerson);
                abActorRoot = true;
                apMembraneRoot = p3d;
                apParticleRoot = p3d;
                return;
            }
            pweapon = dynamic_cast<TESObjectWEAP*>(pRef->GetObjectReference());
        }
        else
            pweapon = 0;
    }
    else
    {
        pweapon = 0;
        if (pRef && pRef->IsActor())
        {
            BaseProcess* pprocess = ((Actor*)pRef)->GetCurrentAIProcess();
            if (pprocess && pprocess->GetCurrentWeapon(true) && (bDisintegrateWeapon || !pprocess->IsCurrentWeaponStaff()))
            {
                if (binventoryEnchantment)
                {
                    NiNode* pnode = pPlayer->spInventoryPC;
                    if (pprocess->IsCurrentWeaponBow())
                        p3d = pnode->GetObjectByName("Torch");
                    else
                        p3d = pnode->GetObjectByName("Weapon");
                }
                else if (pprocess->GetWeaponDrawn())
                    p3d = pprocess->GetWeaponBone(pbiped);
                else
                {
                    NiAVObject* pav = pprocess->GetSheathedWeaponBone(pbiped);
                    p3d = pav ? ((NiNode*)pav)->GetAt(0) : 0;
                }
                pweapon = dynamic_cast<TESObjectWEAP*>(pprocess->GetCurrentWeapon(true)->GetContainerObject());
                if (!p3d)
                    pweapon = 0;
            }
        }
    }
    if (pweapon)
    {
        UInt8 ucType = (UInt8)pweapon->GetWeaponType();
        if (ucType == 1 || ucType == 0)
        {
            abSword = true;
            if (p3d->GetWorldBound().m_fRadius <= 0.0f)
                p3d->Update(0.0f, false);
            NiPoint3 diff = (p3d->GetWorldBound().m_kCenter - p3d->GetWorldTranslate());
            afSwordLength = diff.Length() + p3d->GetWorldBound().m_fRadius;
        }
    }
    apMembraneRoot = p3d;
    apParticleRoot = p3d;
#undef pRef
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006A0D90 XB1.2.1 0x8245D040 PC1.2 0x006A0970 PC1.1 - PC1.0 - XB1.0 -.
void MagicShaderHitEffect::GetAffectedScenegraph(bool& abActorRoot, bool& abSword, float& afSwordLength, NiAVObject*& apMembraneRoot, NiAVObject*& apParticleRoot)
{
#define pRef ((TESObjectREFR*)pTarget)
    bool bDisintegrateWeapon = eActiveEffectID == 'EWID';
    bool bDisintegrateArmor = this->eActiveEffectID == 'RAID';
    bool binventoryEnchantment = false;
    NiAVObject* p3d = 0;
    Actor* pTargetActor = dynamic_cast<Actor*>((TESObjectREFR*)pTarget);
    BipedAnim* pbiped = 0;
    if (pTargetActor)
    {
        if (pTargetActor != pPlayer)
            pbiped = pTargetActor->GetBiped();
        else if (pPlayer->spInventoryPC && pPlayer->GetInventoryWeaponEffect() == this)
            binventoryEnchantment = true;
        else
            pbiped = (BipedAnim*)pPlayer->GetBiped(!b3rdPerson);
    }
    if (bWeaponEnchantment || bDisintegrateWeapon)
    {
        if (pRef && pRef->IsActor())
        {
            BaseProcess* pprocess = ((Actor*)pRef)->GetCurrentAIProcess();
            if (pprocess && pprocess->GetCurrentWeapon(true) && (bDisintegrateWeapon || !pprocess->IsCurrentWeaponStaff()))
            {
                if (binventoryEnchantment)
                {
                    NiNode* pnode = pPlayer->spInventoryPC;
                    if (pprocess->IsCurrentWeaponBow())
                        p3d = pnode->GetObjectByName("Torch");
                    else
                        p3d = pnode->GetObjectByName("Weapon");
                }
                else if (pprocess->GetWeaponDrawn())
                    p3d = pprocess->GetWeaponBone(pbiped);
                else
                {
                    NiAVObject* pav = pprocess->GetSheathedWeaponBone(pbiped);
                    p3d = pav ? ((NiNode*)pav)->GetAt(0) : 0;
                }
                TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pprocess->GetCurrentWeapon(true)->GetContainerObject());
                if (p3d && pweapon)
                {
                    UInt8 ucType = (UInt8)pweapon->GetWeaponType();
                    if (ucType == 1 || ucType == 0)
                    {
                        abSword = true;
                        if (p3d->GetWorldBound().m_fRadius <= 0.0f)
                            p3d->Update(0.0f, false);
                        NiPoint3 diff = (p3d->GetWorldBound().m_kCenter - p3d->GetWorldTranslate());
                        afSwordLength = diff.Length() + p3d->GetWorldBound().m_fRadius;
                    }
                }
            }
        }
    }
    else if (bDisintegrateArmor)
    {
        ActiveEffect* pActiveEffect = pEffect;
        DisintegrateArmorEffect* peffect = dynamic_cast<DisintegrateArmorEffect*>(pActiveEffect);
        if (peffect && peffect->GetAffectedArmor())
            pWornObject = peffect->GetAffectedArmor()->GetContainerObject();
        if (pRef && pRef->IsActor() && this->pWornObject && pbiped)
        {
            BIPOBJECT* pbipObj = pbiped->FindBipObject(this->pWornObject);
            if (pbipObj)
            {
                p3d = pbipObj->pPartClone;
            }
        }
    }
    else if (pRef)
    {
        p3d = pRef->Get3D();
        if (pRef->IsActor())
        {
            if (pRef == pPlayer)
                p3d = pPlayer->Get3D(!this->b3rdPerson);
            abActorRoot = true;
        }
        else
        {
            TESObjectWEAP* pweapon = dynamic_cast<TESObjectWEAP*>(pRef->GetObjectReference());
            if (pweapon)
            {
                UInt8 ucType = (UInt8)pweapon->GetWeaponType();
                if (ucType == 1 || ucType == 0)
                {
                    abSword = true;
                    if (p3d->GetWorldBound().m_fRadius <= 0.0f)
                        p3d->Update(0.0f, false);
                    NiPoint3 diff = (p3d->GetWorldBound().m_kCenter - p3d->GetWorldTranslate());
                    afSwordLength = diff.Length() + p3d->GetWorldBound().m_fRadius;
                }
            }
        }
    }
    apMembraneRoot = p3d;
    apParticleRoot = p3d;
#undef pRef
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0069E2F0 XB1.2.1 ? PC1.2 F0x0069FED0 PC1.1 F0x006869D0 PC1.0 F0x00688C70 XB1.0 ?.
void MagicShaderHitEffect::InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::InitLoadGame(apEffect, apTarget);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0069E2F0 XB1.2.1 ? PC1.2 0x0069FED0 PC1.1 0x006869D0 PC1.0 0x00688C70 XB1.0 ?.
void MagicModelHitEffect::InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget)
{
    MagicHitEffect::InitLoadGame(apEffect, apTarget);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float BSFadeNode::GetLastFadePercent()
{
    return fLastFade;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ItemChange* DisintegrateArmorEffect::GetAffectedArmor()
{
    return pArmor;
}
