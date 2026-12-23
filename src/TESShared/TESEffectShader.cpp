// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEffectShader.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ParticleShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x004AC9C0 XB1.2.1 0x821DC8D0 PC1.2 0x004AC6D0 PC1.1 0x004A4D60 PC1.0 0x004A4ED0 XB1.0 ?.
void EffectShaderData::Initialize()
{
    *(UInt8*)this = 0;
    eTextureBlendModeSource = 5;
    eTextureBlendOperation = 1;
    eTextureZTestFunction = 3;
    iFillColor = 0;
    fFillAlphaFadeInTime = 0.0f;
    fFillAlphaFullTime = 0.0f;
    fFillAlphaFadeOutTime = 0.0f;
    fFillAlphaPersistentPercent = 0.0f;
    fFillAlphaPulseAmplitude = 0.0f;
    fFillAlphaPulseFrequency = 1.0f;
    fFillTextureUAnimSpeed = 0.0f;
    fFillTextureVAnimSpeed = 0.0f;
    fEdgeExponentValue = 1.0f;
    iEdgeColor = 0;
    fEdgeAlphaFadeInTime = 0.0f;
    fEdgeAlphaFullTime = 0.0f;
    fEdgeAlphaFadeOutTime = 0.0f;
    fEdgeAlphaPersistentPercent = 0.0f;
    fEdgeAlphaPulseAmplitude = 0.0f;
    fEdgeAlphaPulseFrequency = 1.0f;
    fFillAlphaFullPercent = 1.0f;
    fEdgeAlphaFullPercent = 1.0f;
    eTextureBlendModeDest = 6;
    eParticleBlendModeSource = 5;
    eParticleBlendOperation = 1;
    eParticleZTestFunction = 4;
    eParticleBlendModeDest = 6;
    fParticleFadeInTime = 0.0f;
    fParticleFullTime = 0.0f;
    fParticleFadeOutTime = 0.0f;
    fParticleFull = 1.0f;
    fParticlePersistent = 1.0f;
    fParticleLifetime = 1.0f;
    fParticleLifeVar = 0.0f;
    fParticleNormalSpeed = 0.0f;
    fParticleNormalAcc = 0.0f;
    *(NiColor*)ParticleVelocity = NiColor(0.0f, 0.0f, 0.0f);
    *(NiColor*)ParticleAcceleration = NiColor(0.0f, 0.0f, 0.0f);
    fParticleScale1 = 1.0f;
    fParticleScale2 = 1.0f;
    fParticleScale1Time = 0.0f;
    fParticleScale2Time = 1.0f;
    iParticleColor1 = 0xFFFFFF;
    iParticleColor2 = 0xFFFFFF;
    iParticleColor3 = 0xFFFFFF;
    fParticleColor1Alpha = 1.0f;
    fParticleColor2Alpha = 1.0f;
    fParticleColor3Alpha = 1.0f;
    fParticleColor1Time = 0.0f;
    fParticleColor2Time = 0.5f;
    fParticleColor3Time = 1.0f;
}

// FUNCTION PC1.2.1 0x004AC6B0 XB1.2.1 ? PC1.2 0x004AC3C0 PC1.1 0x004A4C80 PC1.0 0x004A4DF0 XB1.0 ?.
TESEffectShader::~TESEffectShader()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004AC820 XB1.2.1 0x821DBF70 PC1.2 0x004AC530 PC1.1 0x004A4FF0 PC1.0 0x004A5160 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ACFF0 XB1.2.1 0x821DC000 PC1.2 0x004ACD00 PC1.1 0x004A5010 PC1.0 0x004A5180 XB1.0 ?.
void TESEffectShader::InitializeData()
{
    Data.Initialize();
    TESForm::InitializeData();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AC940 XB1.2.1 0x821DC348 PC1.2 0x004AC650 PC1.1 0x004A4CF0 PC1.0 0x004A4E60 XB1.0 ?.
void TESEffectShader::Copy(TESForm* apCopy)
{
    TESEffectShader* pcopy = dynamic_cast<TESEffectShader*>(apCopy);
    if (pcopy)
    {
        CopyAllComponents(pcopy);
        memcpy(&Data, &pcopy->Data, sizeof(Data));
        fillTexture.CopyComponent(&pcopy->fillTexture);
        particleTexture.CopyComponent(&pcopy->particleTexture);
    }
}

// FUNCTION PC1.2.1 0x004ADC00 XB1.2.1 0x821DBEF8 PC1.2 0x004AD910 PC1.1 0x004A5E20 PC1.0 0x004A5F90 XB1.0 ?.
TESEffectShader::TESEffectShader()
{
    SetFormType(EFSH_ID);
    InitializeData();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AC730 XB1.2.1 ? PC1.2 0x004AC440 PC1.1 0x004A4EA0 PC1.0 0x004A5010 XB1.0 ?.
bool TESEffectShader::IsFlagSet(EffectShaderFlags aeFlag)
{
    return (Data.cFlags & aeFlag) ? true : false;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ACD90 XB1.2.1 ? PC1.2 0x004ACAA0 PC1.1 - PC1.0 - XB1.0 ?.
float TESEffectShader::CalculateEdgeEffectPulse(float afTime)
{
    if (Data.fEdgeAlphaPulseAmplitude > 0.0f)
    {
        float fArg = NI_TWO_PI * afTime * Data.fEdgeAlphaPulseFrequency;
        float fSin = sin(fArg);
        return fSin * Data.fEdgeAlphaPulseAmplitude;
    }
    return 1.0f;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ACDE0 XB1.2.1 ? PC1.2 0x004ACAF0 PC1.1 - PC1.0 - XB1.0 ?.
float TESEffectShader::CalculateFillEffectPulse(float afTime)
{
    if (Data.fFillAlphaPulseAmplitude > 0.0f)
    {
        float fArg = NI_TWO_PI * afTime * Data.fFillAlphaPulseFrequency;
        float fSin = sin(fArg);
        return fSin * Data.fFillAlphaPulseAmplitude;
    }
    return 1.0f;
}

#ifdef XENON
// Byte-swaps the little-endian file data; the flag byte needs no swap.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x821DCA30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void EffectShaderData::Endian()
{
    NiEndian::Swap32((char*)&eTextureBlendModeSource, 1);
    NiEndian::Swap32((char*)&eTextureBlendOperation, 1);
    NiEndian::Swap32((char*)&eTextureZTestFunction, 1);
    NiEndian::Swap32((char*)&iFillColor, 1);
    NiEndian::Swap32((char*)&fFillAlphaFadeInTime, 1);
    NiEndian::Swap32((char*)&fFillAlphaFullTime, 1);
    NiEndian::Swap32((char*)&fFillAlphaFadeOutTime, 1);
    NiEndian::Swap32((char*)&fFillAlphaPersistentPercent, 1);
    NiEndian::Swap32((char*)&fFillAlphaPulseAmplitude, 1);
    NiEndian::Swap32((char*)&fFillAlphaPulseFrequency, 1);
    NiEndian::Swap32((char*)&fFillTextureUAnimSpeed, 1);
    NiEndian::Swap32((char*)&fFillTextureVAnimSpeed, 1);
    NiEndian::Swap32((char*)&fEdgeExponentValue, 1);
    NiEndian::Swap32((char*)&iEdgeColor, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaFadeInTime, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaFullTime, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaFadeOutTime, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaPersistentPercent, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaPulseAmplitude, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaPulseFrequency, 1);
    NiEndian::Swap32((char*)&fFillAlphaFullPercent, 1);
    NiEndian::Swap32((char*)&fEdgeAlphaFullPercent, 1);
    NiEndian::Swap32((char*)&eTextureBlendModeDest, 1);
    NiEndian::Swap32((char*)&eParticleBlendModeSource, 1);
    NiEndian::Swap32((char*)&eParticleBlendOperation, 1);
    NiEndian::Swap32((char*)&eParticleZTestFunction, 1);
    NiEndian::Swap32((char*)&eParticleBlendModeDest, 1);
    NiEndian::Swap32((char*)&fParticleFadeInTime, 1);
    NiEndian::Swap32((char*)&fParticleFullTime, 1);
    NiEndian::Swap32((char*)&fParticleFadeOutTime, 1);
    NiEndian::Swap32((char*)&fParticleFull, 1);
    NiEndian::Swap32((char*)&fParticlePersistent, 1);
    NiEndian::Swap32((char*)&fParticleLifetime, 1);
    NiEndian::Swap32((char*)&fParticleLifeVar, 1);
    NiEndian::Swap32((char*)&fParticleNormalSpeed, 1);
    NiEndian::Swap32((char*)&fParticleNormalAcc, 1);
    NiEndian::Swap32((char*)&ParticleVelocity[0], 1);
    NiEndian::Swap32((char*)&ParticleVelocity[1], 1);
    NiEndian::Swap32((char*)&ParticleVelocity[2], 1);
    NiEndian::Swap32((char*)&ParticleAcceleration[0], 1);
    NiEndian::Swap32((char*)&ParticleAcceleration[1], 1);
    NiEndian::Swap32((char*)&ParticleAcceleration[2], 1);
    NiEndian::Swap32((char*)&fParticleScale1, 1);
    NiEndian::Swap32((char*)&fParticleScale2, 1);
    NiEndian::Swap32((char*)&fParticleScale1Time, 1);
    NiEndian::Swap32((char*)&fParticleScale2Time, 1);
    NiEndian::Swap32((char*)&iParticleColor1, 1);
    NiEndian::Swap32((char*)&iParticleColor2, 1);
    NiEndian::Swap32((char*)&iParticleColor3, 1);
    NiEndian::Swap32((char*)&fParticleColor1Alpha, 1);
    NiEndian::Swap32((char*)&fParticleColor2Alpha, 1);
    NiEndian::Swap32((char*)&fParticleColor3Alpha, 1);
    NiEndian::Swap32((char*)&fParticleColor1Time, 1);
    NiEndian::Swap32((char*)&fParticleColor2Time, 1);
    NiEndian::Swap32((char*)&fParticleColor3Time, 1);
}
#endif

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004AC840 XB1.2.1 0x821DC038 PC1.2 0x004AC550 PC1.1 0x004A5030 PC1.0 0x004A51A0 XB1.0 ?.
bool TESEffectShader::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != EFSH_ID)
        return false;
    ClearData();
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
    {
        switch (echunkid)
        {
        case 'ATAD':
            LoadData(apFile, &Data, 0xE0);
#ifdef XENON
            Data.Endian();
#endif
            break;
        case '2OCI':
            TESTexture::LoadTextureChunk(&particleTexture, apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'NOCI':
            TESTexture::LoadTextureChunk(&fillTexture, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004AD010 XB1.2.1 0x821DC1C0 PC1.2 0x004ACD20 PC1.1 0x004A5120 PC1.0 0x004A5290 XB1.0 ?.
void TESEffectShader::Save()
{
    StartForm();
    if (!fillTexture.GetTextureNameLength())
        AddChunk(ICON_ID, fillTexture.GetTextureName(), fillTexture.GetTextureNameLength() + 1);
    else
        fillTexture.Save(ICON_ID);
    // The empty particle texture is written from the fill texture's path.
    if (!particleTexture.GetTextureNameLength())
        AddChunk(ICO2_ID, fillTexture.GetTextureName(), fillTexture.GetTextureNameLength() + 1);
    else
        particleTexture.Save(ICO2_ID);
    SaveData(&Data, sizeof(Data));
    CloseForm();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AD150 XB1.2.1 0x821DC3F0 PC1.2 0x004ACE60 PC1.1 0x004A5250 PC1.0 0x004A53C0 XB1.0 ?.
bool TESEffectShader::Compare(TESForm* apCompare)
{
    TESEffectShader* pcomp = dynamic_cast<TESEffectShader*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else if (fillTexture.CompareComponent(&pcomp->fillTexture))
        return true;
    else if (particleTexture.CompareComponent(&pcomp->particleTexture))
        return true;
    else if (Data.eTextureBlendModeSource != pcomp->Data.eTextureBlendModeSource)
        return true;
    else if (Data.eTextureBlendOperation != pcomp->Data.eTextureBlendOperation)
        return true;
    else if (Data.eTextureZTestFunction != pcomp->Data.eTextureZTestFunction)
        return true;
    else if (Data.iFillColor != pcomp->Data.iFillColor)
        return true;
    else if (Data.fFillAlphaFadeInTime != pcomp->Data.fFillAlphaFadeInTime)
        return true;
    else if (Data.fFillAlphaFullTime != pcomp->Data.fFillAlphaFullTime)
        return true;
    else if (Data.fFillAlphaFadeOutTime != pcomp->Data.fFillAlphaFadeOutTime)
        return true;
    else if (Data.fFillAlphaPersistentPercent != pcomp->Data.fFillAlphaPersistentPercent)
        return true;
    else if (Data.fFillAlphaPulseAmplitude != pcomp->Data.fFillAlphaPulseAmplitude)
        return true;
    else if (Data.fFillAlphaPulseFrequency != pcomp->Data.fFillAlphaPulseFrequency)
        return true;
    else if (Data.fFillTextureUAnimSpeed != pcomp->Data.fFillTextureUAnimSpeed)
        return true;
    else if (Data.fFillTextureVAnimSpeed != pcomp->Data.fFillTextureVAnimSpeed)
        return true;
    else if (Data.fEdgeExponentValue != pcomp->Data.fEdgeExponentValue)
        return true;
    else if (Data.iEdgeColor != pcomp->Data.iEdgeColor)
        return true;
    else if (Data.fEdgeAlphaFadeInTime != pcomp->Data.fEdgeAlphaFadeInTime)
        return true;
    else if (Data.fEdgeAlphaFullTime != pcomp->Data.fEdgeAlphaFullTime)
        return true;
    else if (Data.fEdgeAlphaFadeOutTime != pcomp->Data.fEdgeAlphaFadeOutTime)
        return true;
    else if (Data.fEdgeAlphaPersistentPercent != pcomp->Data.fEdgeAlphaPersistentPercent)
        return true;
    else if (Data.fEdgeAlphaPulseAmplitude != pcomp->Data.fEdgeAlphaPulseAmplitude)
        return true;
    else if (Data.fEdgeAlphaPulseFrequency != pcomp->Data.fEdgeAlphaPulseFrequency)
        return true;
    else if (Data.eTextureBlendModeDest != pcomp->Data.eTextureBlendModeDest)
        return true;
    else if (Data.fFillAlphaFullPercent != pcomp->Data.fFillAlphaFullPercent)
        return true;
    else if (Data.fEdgeAlphaFullPercent != pcomp->Data.fEdgeAlphaFullPercent)
        return true;
    else if (Data.eParticleBlendModeSource != pcomp->Data.eParticleBlendModeSource)
        return true;
    else if (Data.eParticleBlendModeDest != pcomp->Data.eParticleBlendModeDest)
        return true;
    else if (Data.eParticleBlendOperation != pcomp->Data.eParticleBlendOperation)
        return true;
    else if (Data.eParticleZTestFunction != pcomp->Data.eParticleZTestFunction)
        return true;
    else if (Data.fParticleFadeInTime != pcomp->Data.fParticleFadeInTime)
        return true;
    else if (Data.fParticleFullTime != pcomp->Data.fParticleFullTime)
        return true;
    else if (Data.fParticleFadeOutTime != pcomp->Data.fParticleFadeOutTime)
        return true;
    else if (Data.fParticleFull != pcomp->Data.fParticleFull)
        return true;
    else if (Data.fParticlePersistent != pcomp->Data.fParticlePersistent)
        return true;
    else if (Data.fParticleLifetime != pcomp->Data.fParticleLifetime)
        return true;
    else if (Data.fParticleLifeVar != pcomp->Data.fParticleLifeVar)
        return true;
    else if (Data.fParticleNormalSpeed != pcomp->Data.fParticleNormalSpeed)
        return true;
    else if (Data.fParticleNormalAcc != pcomp->Data.fParticleNormalAcc)
        return true;
    else if (GetParticleVelocity() != pcomp->GetParticleVelocity())
        return true;
    else if (Data.fParticleNormalAcc != pcomp->Data.fParticleNormalAcc)
        return true;
    else if (GetParticleAcceleration() != pcomp->GetParticleAcceleration())
        return true;
    else if (Data.fParticleScale1 != pcomp->Data.fParticleScale1)
        return true;
    else if (Data.fParticleScale2 != pcomp->Data.fParticleScale2)
        return true;
    else if (Data.fParticleScale1Time != pcomp->Data.fParticleScale1Time)
        return true;
    else if (Data.fParticleScale2Time != pcomp->Data.fParticleScale2Time)
        return true;
    else if (Data.iParticleColor1 != pcomp->Data.iParticleColor1)
        return true;
    else if (Data.iParticleColor2 != pcomp->Data.iParticleColor2)
        return true;
    else if (Data.iParticleColor3 != pcomp->Data.iParticleColor3)
        return true;
    else if (Data.fParticleColor1Alpha != pcomp->Data.fParticleColor1Alpha)
        return true;
    else if (Data.fParticleColor2Alpha != pcomp->Data.fParticleColor2Alpha)
        return true;
    else if (Data.fParticleColor3Alpha != pcomp->Data.fParticleColor3Alpha)
        return true;
    else if (Data.fParticleColor1Time != pcomp->Data.fParticleColor1Time)
        return true;
    else if (Data.fParticleColor2Time != pcomp->Data.fParticleColor2Time)
        return true;
    else if (Data.fParticleColor3Time != pcomp->Data.fParticleColor3Time)
        return true;
    else if (((Data.cFlags & DISABLE_TEXTURE_SHADER) != 0) != ((pcomp->Data.cFlags & DISABLE_TEXTURE_SHADER) != 0))
        return true;
    else if (((Data.cFlags & DISABLE_PARTICLE_SHADER) != 0) != ((pcomp->Data.cFlags & DISABLE_PARTICLE_SHADER) != 0))
        return true;
    else if (((Data.cFlags & EDGECOLOR_SUBTRACTIVE) != 0) != ((pcomp->Data.cFlags & EDGECOLOR_SUBTRACTIVE) != 0))
        return true;
    else if (((Data.cFlags & SKIN_ONLY) != 0) != ((pcomp->Data.cFlags & SKIN_ONLY) != 0))
        return true;
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004AC7C0 XB1.2.1 ? PC1.2 0x004AC4D0 PC1.1 0x004A4C20 PC1.0 0x004A4D90 XB1.0 ?.
NiColor TESEffectShader::GetParticleVelocity()
{
    return *(NiColor*)Data.ParticleVelocity;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004AC7F0 XB1.2.1 ? PC1.2 0x004AC500 PC1.1 0x004A4C50 PC1.0 0x004A4DC0 XB1.0 ?.
NiColor TESEffectShader::GetParticleAcceleration()
{
    return *(NiColor*)Data.ParticleAcceleration;
}

class NiProperty;
void DetachChildrenWithProperty(NiObject* apObject, NiProperty* apProperty);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AC740 XB1.2.1 ? PC1.2 0x004AC450 PC1.1 0x004A4EB0 PC1.0 0x004A5020 XB1.0 ?.
void TESEffectShader::StopParticleShader(NiAVObject* apTargetObject, ParticleShaderProperty* apProp)
{
    DetachChildrenWithProperty(apTargetObject, (NiProperty*)apProp);
}

// Creates the particle system of a shader for a node.
ParticleShaderProperty* AttachParticleQuad(NiAVObject* apGeometry, NiAVObject* apTarget);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AD990 XB1.2.1 ? PC1.2 0x004AD6A0 PC1.1 0x004A59F0 PC1.0 0x004A5B60 XB1.0 ?.
ParticleShaderProperty* TESEffectShader::StartParticleShader(NiAVObject* apRootObject, NiAVObject* apTargetObject, NiSourceTexture* apTex, float afTime)
{
    if (apTex)
    {
        ParticleShaderProperty* pParticles = AttachParticleQuad(apRootObject, apTargetObject);
        SetupParticleShader(pParticles, apTex);
        pParticles->InitParticleData(afTime);
        return pParticles;
    }
    return 0;
}

// Fades a shader alpha in, holds it and fades it out.

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ACE30 XB1.2.1 0x821DD8D8 PC1.2 0x004ACB40 PC1.1 0x004A4ED0 PC1.0 0x004A5040 XB1.0 ?.
float TESEffectShader::AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, UInt8 abFade, float afFadeIn, float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue)
{
    if (abFade)
    {
        if (afFadeIn + afFullTime > afTime)
            abFade = false;
        else
        {
            float fRate = 0.0f;
            if (afFadeOut > 0.0f && afFullValue - afPersistentValue != 0.0f)
                fRate = 1.0f / afFadeOut * (float)fabs(afFullValue - afPersistentValue);
            if (fRate < 0.33f)
                fRate = 0.33f;
            fRate = fRate * afTimeDelta;
            afCurrentValue = NiMax(0.0f, afCurrentValue - fRate);
        }
    }
    if (!abFade)
    {
        if (afTime < afFadeIn)
        {
            afCurrentValue = NiMin(afFullValue, afCurrentValue + afTimeDelta / afFadeIn * afFullValue);
        }
        else if (afTime - afFadeIn < afFullTime)
            afCurrentValue = afFullValue;
        else if (afTime - afFadeIn - afFullTime < afFadeOut)
            afCurrentValue = NiMax(afPersistentValue, afCurrentValue - afTimeDelta / afFadeOut * (float)fabs(afFullValue - afPersistentValue));
        else
            afCurrentValue = afPersistentValue;
    }
    return afCurrentValue;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ADBA0 XB1.2.1 ? PC1.2 0x004AD8B0 PC1.1 0x004A5DE0 PC1.0 0x004A5F50 XB1.0 ?.
float TESEffectShader::AnimateParticleEffectBirthrate(float afCurrentBirthrate, float afTimeDelta, float afTime, bool abFade)
{
    return TESEffectShader::AnimateValue(afCurrentBirthrate, afTimeDelta, afTime, abFade, Data.fParticleFadeInTime, Data.fParticleFadeOutTime, Data.fParticleFullTime, Data.fParticleFull, Data.fParticlePersistent);
}

#define EFFECT_MAX(a, b) (((a) < (b)) ? (b) : (a))
#define EFFECT_MIN(a, b) (((a) > (b)) ? (b) : (a))
#define EFFECT_LOW(x) (0.0 > (x) ? 0.0f : (x))
#define EFFECT_CLAMP(x) (1.0 < EFFECT_LOW(x) ? 1.0f : EFFECT_LOW(x))

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ADC90 XB1.2.1 0x821DD6E0 PC1.2 0x004AD9A0 PC1.1 0x004A5EA0 PC1.0 0x004A6010 XB1.0 ?.
void TESEffectShader::AnimateTextureEffect(BSShaderPPLightingProperty::TextureEffectData* pData, float afTimeDelta, float afAlphaTime, float afTime, bool abFade)
{
    if (!pData)
        return;
    pData->FillColor.a = TESEffectShader::AnimateValue(pData->FillColor.a, afTimeDelta, afAlphaTime, abFade, Data.fFillAlphaFadeInTime, Data.fFillAlphaFadeOutTime, Data.fFillAlphaFullTime, Data.fFillAlphaFullPercent, Data.fFillAlphaPersistentPercent);
    pData->CurrentFillColor = pData->FillColor;
    float fFill = CalculateFillEffectPulse(afTime) * pData->CurrentFillColor.a + pData->CurrentFillColor.a;
    pData->CurrentFillColor.a = fFill;
    pData->CurrentFillColor.a = EFFECT_CLAMP(pData->CurrentFillColor.a);
    pData->RimColor.a = TESEffectShader::AnimateValue(pData->RimColor.a, afTimeDelta, afAlphaTime, abFade, Data.fEdgeAlphaFadeInTime, Data.fEdgeAlphaFadeOutTime, Data.fEdgeAlphaFullTime, Data.fEdgeAlphaFullPercent, Data.fEdgeAlphaPersistentPercent);
    pData->CurrentRimColor = pData->RimColor;
    float fEdge = CalculateEdgeEffectPulse(afTime) * pData->CurrentRimColor.a + pData->CurrentRimColor.a;
    pData->CurrentRimColor.a = fEdge;
    pData->CurrentRimColor.a = EFFECT_CLAMP(pData->CurrentRimColor.a);
    pData->fTextureUOffset += afTimeDelta * Data.fFillTextureUAnimSpeed;
    pData->fTextureVOffset += afTimeDelta * Data.fFillTextureVAnimSpeed;
}

// Whether a shade property is a lighting shader property.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int BSSM_ShaderPropertyIsLighting(NiShadeProperty* apProperty)
{
    if (!apProperty)
        return false;
    return (SInt32)apProperty->GetShaderPropertyType() >= 5 && (SInt32)apProperty->GetShaderPropertyType() <= 10;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AD9E0 XB1.2.1 0x821DD448 PC1.2 0x004AD6F0 PC1.1 0x004A5C40 PC1.0 0x004A5DB0 XB1.0 ?.
void TESEffectShader::StartTextureShader(NiAVObject* apObject, BSShaderPPLightingProperty::TextureEffectData* apTexEffectData)
{
    if (!apObject)
        return;
    if (apObject->IsGeometry())
    {
        NiShadeProperty* pProperty = (NiShadeProperty*)apObject->GetProperty(NiProperty::SHADE);
        BSShaderPPLightingProperty* pShader = BSSM_ShaderPropertyIsLighting(pProperty) ? (BSShaderPPLightingProperty*)pProperty : 0;
        if (!pShader)
            return;
        bool bApply = true;
        if (Data.cFlags & SKIN_ONLY)
        {
            NiProperty* pMaterial = apObject->GetProperty(NiProperty::MATERIAL);
#ifdef VIBLIVION
            if (!pMaterial || !pMaterial->GetName() || _stricmp(pMaterial->GetName(), "skin"))
                bApply = false;
#else
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            if (strcmp(pMaterial->GetName(), "skin")) // 1.0/1.1 do not null-test the name
#else
            if (pMaterial->GetName() && strcmp(pMaterial->GetName(), "skin"))
#endif
                bApply = false;
#endif
        }
        if (bApply)
            ((BSShaderPPLightingProperty*)pShader)->SetTextureEffectData(apTexEffectData);
        return;
    }
    NiNode* pNode = apObject->IsNode();
    if (!pNode)
        return;
    for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
        StartTextureShader(pNode->GetAt(i), apTexEffectData);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ADAD0 XB1.2.1 0x821DD5C8 PC1.2 0x004AD7E0 PC1.1 0x004A5D20 PC1.0 0x004A5E90 XB1.0 ?.
void TESEffectShader::StopTextureShader(NiAVObject* apObject, BSShaderPPLightingProperty::TextureEffectData* apTexEffectData)
{
    if (!apObject)
        return;
    if (apObject->IsGeometry())
    {
        NiShadeProperty* pProperty = (NiShadeProperty*)apObject->GetProperty(NiProperty::SHADE);
        BSShaderPPLightingProperty* pShader = BSSM_ShaderPropertyIsLighting(pProperty) ? (BSShaderPPLightingProperty*)pProperty : 0;
        if (pShader && pShader->spTexEffectData == apTexEffectData)
            ((BSShaderPPLightingProperty*)pShader)->SetTextureEffectData(0);
        return;
    }
    NiNode* pNode = apObject->IsNode();
    if (!pNode)
        return;
    for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
        StopTextureShader(pNode->GetAt(i), apTexEffectData);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004ACB20 XB1.2.1 0x821DD1A0 PC1.2 0x004AC830 PC1.1 0x004A5A40 PC1.0 0x004A5BB0 XB1.0 ?.
BSShaderPPLightingProperty::TextureEffectData* TESEffectShader::CreateTextureShaderData(NiAVObject* apObject, NiSourceTexture* apTex)
{
    BSShaderPPLightingProperty::TextureEffectData* pData = new BSShaderPPLightingProperty::TextureEffectData;
    UInt32 uiFill = Data.iFillColor;
    UInt32 uiRim = Data.iEdgeColor;
    pData->spTexture = 0;
    NiColorA kFill((float)(UInt8)uiFill, (float)((UInt8*)&uiFill)[1], (float)(UInt8)(uiFill >> 16), 0.0f);
    pData->FillColor = kFill / 255.0f;
    NiColorA kRim((float)(UInt8)uiRim, (float)((UInt8*)&uiRim)[1], (float)(UInt8)(uiRim >> 16), 0.0f);
    pData->RimColor = kRim / 255.0f;
    pData->fTextureUOffset = 0.0f;
    pData->fTextureVOffset = 0.0f;
    pData->fEdgeExponent = Data.fEdgeExponentValue;
    pData->fBoundDiameter = apObject->GetWorldBound().GetRadius() + apObject->GetWorldBound().GetRadius();
    pData->eSrcBlendMode = Data.eTextureBlendModeSource;
    pData->eDestBlendMode = Data.eTextureBlendModeDest;
    pData->eBlendOperation = Data.eTextureBlendOperation;
    pData->eZTestFunction = Data.eTextureZTestFunction;
    pData->spTexture = apTex;
    if (Data.cFlags & EDGECOLOR_SUBTRACTIVE)
    {
        pData->RimColor.r -= 1.0f;
        pData->RimColor.g -= 1.0f;
        pData->RimColor.b -= 1.0f;
    }
    return pData;
}

// Copies the fill and edge settings of the shader onto the particle shader data.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x004AD630 XB1.2.1 0x821DCE40 PC1.2 0x004AD340 PC1.1 0x004A5730 PC1.0 0x004A58A0 XB1.0 ?.
void TESEffectShader::SetupParticleShader(ParticleShaderProperty* apProperty, NiSourceTexture* apTex)
{
    apProperty->spBaseTexture = apTex;
    apProperty->fLifetime = Data.fParticleLifetime;
    apProperty->fLifeVar = Data.fParticleLifeVar;
    apProperty->fNormalSpeed = Data.fParticleNormalSpeed;
    apProperty->fNormalAcceleration = Data.fParticleNormalAcc;
    { NiPoint3 value = *(NiPoint3*)Data.ParticleVelocity; apProperty->Velocity = value; }
    { NiPoint3 value = *(NiPoint3*)Data.ParticleAcceleration; apProperty->Acceleration = value; }
    // three RGBA colours: the RGB bytes of iParticleColor1..3 normalised, the alphas from fParticleColor1..3Alpha
    const UInt8* pColors = (const UInt8*)&Data.iParticleColor1;
    NiColorA color3 = NiColorA(pColors[0 + 0], pColors[1 + 0], pColors[2 + 0], 0.0f) / 255.0f;
    NiColorA color1 = NiColorA(pColors[0 + 4], pColors[1 + 4], pColors[2 + 4], 0.0f) / 255.0f;
    NiColorA color2 = NiColorA(pColors[0 + 8], pColors[1 + 8], pColors[2 + 8], 0.0f) / 255.0f;
    color3.a = Data.fParticleColor1Alpha;
    color1.a = Data.fParticleColor2Alpha;
    color2.a = Data.fParticleColor3Alpha;
    apProperty->Color1 = color3;
    apProperty->Color2 = color1;
    apProperty->Color3 = color2;
    apProperty->ColorTime1 = Data.fParticleColor1Time;
    apProperty->ColorTime2 = Data.fParticleColor2Time;
    apProperty->ColorTime3 = Data.fParticleColor3Time;
    apProperty->Scale1 = Data.fParticleScale1;
    apProperty->Scale2 = Data.fParticleScale2;
    apProperty->ScaleTime1 = Data.fParticleScale1Time;
    apProperty->ScaleTime2 = Data.fParticleScale2Time;
    apProperty->eSrcBlendMode = Data.eParticleBlendModeSource;
    apProperty->eDestBlendMode = Data.eParticleBlendModeDest;
    apProperty->eBlendOperation = Data.eParticleBlendOperation;
    apProperty->eZTestFunction = Data.eParticleZTestFunction;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A9B70 XB1.2.1 ? PC1.2 F0x004AEFE0 PC1.1 F0x004A1E80 PC1.0 F0x004A7160 XB1.0 ?.
void TESEffectShader::InitItem()
{
    if (!GetInitialized())
        SetInitialized(1);
}
