// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Sky.cpp).
#include "BSShader/ShadowLightShader.h"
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
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/HDRShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/SkyShader.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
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
#include "Oblivion/Misc/calendar.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HUDMainMenu.h"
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
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "TESShared/GlobalFunc.h"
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
#include "TESShared/ExtraDataObjects.h"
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
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/Renderer.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Skybox.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESCreature.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLevItem.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectMISC.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSigilStone.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWeightForm.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "BSShared/BSStream.h"
#include "BSShader/SkyShaderProperty.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Misc/Main.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E5C20 XB1.2.1 0x829E6FB8 PC1.2 0x009E5940 PC1.1 0x009B3F20 PC1.0 0x009A6140 XB1.0 ?.
// DEST PC1.2.1 0x00A1D260 XB1.2.1 0x82A19F10 PC1.2 0x00A1CF80 PC1.1 0x009F2910 PC1.0 0x009E1290 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365C8 XB1.2.1 ? PC1.2 0x00B365C8 PC1.1 0x00AF5738 PC1.0 0x00ADC970 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMasserAngleFadeStart("fMasserAngleFadeStart", 55.0f);
// INIT PC1.2.1 0x009E5C50 XB1.2.1 0x829E6FF8 PC1.2 0x009E5970 PC1.1 0x009B3F40 PC1.0 0x009A6160 XB1.0 ?.
// DEST PC1.2.1 0x00A1D270 XB1.2.1 0x82A19F20 PC1.2 0x00A1CF90 PC1.1 0x009F2920 PC1.0 0x009E12A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365D0 XB1.2.1 ? PC1.2 0x00B365D0 PC1.1 0x00AF56F8 PC1.0 0x00ADC930 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMasserAngleFadeEnd("fMasserAngleFadeEnd", 45.0f);
// INIT PC1.2.1 0x009E5C80 XB1.2.1 0x829E7038 PC1.2 0x009E59A0 PC1.1 0x009B3F60 PC1.0 0x009A6180 XB1.0 ?.
// DEST PC1.2.1 0x00A1D280 XB1.2.1 0x82A19F30 PC1.2 0x00A1CFA0 PC1.1 0x009F2930 PC1.0 0x009E12B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365D8 XB1.2.1 ? PC1.2 0x00B365D8 PC1.1 0x00AF56F0 PC1.0 0x00ADC928 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMasserAngleShadowEarlyFade("fMasserAngleShadowEarlyFade", 0.5f);
// INIT PC1.2.1 0x009E5CB0 XB1.2.1 0x829E7078 PC1.2 0x009E59D0 PC1.1 0x009B3F80 PC1.0 0x009A61A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D290 XB1.2.1 0x82A19F40 PC1.2 0x00A1CFB0 PC1.1 0x009F2940 PC1.0 0x009E12C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365E0 XB1.2.1 ? PC1.2 0x00B365E0 PC1.1 0x00AF56D0 PC1.0 0x00ADC908 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMasserSpeed("fMasserSpeed", 0.25f);
// INIT PC1.2.1 0x009E5CE0 XB1.2.1 0x829E70B8 PC1.2 0x009E5A00 PC1.1 0x009B3FA0 PC1.0 0x009A61C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2A0 XB1.2.1 0x82A19F50 PC1.2 0x00A1CFC0 PC1.1 0x009F2950 PC1.0 0x009E12D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365E8 XB1.2.1 ? PC1.2 0x00B365E8 PC1.1 0x00AF5740 PC1.0 0x00ADC978 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fMasserZOffset("fMasserZOffset", 35.0f);
// INIT PC1.2.1 0x009E5D10 XB1.2.1 0x829E70F8 PC1.2 0x009E5A30 PC1.1 0x009B3FC0 PC1.0 0x009A61E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2B0 XB1.2.1 0x82A19F60 PC1.2 0x00A1CFD0 PC1.1 0x009F2960 PC1.0 0x009E12E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365F0 XB1.2.1 ? PC1.2 0x00B365F0 PC1.1 0x00AF5700 PC1.0 0x00ADC938 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iMasserSize("iMasserSize", 94);
// INIT PC1.2.1 0x009E5D30 XB1.2.1 0x829E7138 PC1.2 0x009E5A50 PC1.1 0x009B3FE0 PC1.0 0x009A6200 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2C0 XB1.2.1 0x82A19F70 PC1.2 0x00A1CFE0 PC1.1 0x009F2970 PC1.0 0x009E12F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B365F8 XB1.2.1 ? PC1.2 0x00B365F8 PC1.1 0x00AF56A4 PC1.0 0x00ADC8DC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecundaAngleFadeStart("fSecundaAngleFadeStart", 55.0f);
// INIT PC1.2.1 0x009E5D60 XB1.2.1 0x829E7178 PC1.2 0x009E5A80 PC1.1 0x009B4000 PC1.0 0x009A6220 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2D0 XB1.2.1 0x82A19F80 PC1.2 0x00A1CFF0 PC1.1 0x009F2980 PC1.0 0x009E1300 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36600 XB1.2.1 ? PC1.2 0x00B36600 PC1.1 0x00AF5728 PC1.0 0x00ADC960 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecundaAngleFadeEnd("fSecundaAngleFadeEnd", 4e+01f);
// INIT PC1.2.1 0x009E5D90 XB1.2.1 0x829E71B8 PC1.2 0x009E5AB0 PC1.1 0x009B4020 PC1.0 0x009A6240 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2E0 XB1.2.1 0x82A19F90 PC1.2 0x00A1D000 PC1.1 0x009F2990 PC1.0 0x009E1310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36608 XB1.2.1 ? PC1.2 0x00B36608 PC1.1 0x00AF574C PC1.0 0x00ADC984 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecundaAngleShadowEarlyFade("fSecundaAngleShadowEarlyFade", 0.5f);
// INIT PC1.2.1 0x009E5DC0 XB1.2.1 0x829E71F8 PC1.2 0x009E5AE0 PC1.1 0x009B4040 PC1.0 0x009A6260 XB1.0 ?.
// DEST PC1.2.1 0x00A1D2F0 XB1.2.1 0x82A19FA0 PC1.2 0x00A1D010 PC1.1 0x009F29A0 PC1.0 0x009E1320 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36610 XB1.2.1 ? PC1.2 0x00B36610 PC1.1 0x00AF56DC PC1.0 0x00ADC914 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecundaSpeed("fSecundaSpeed", 0.3f);
// INIT PC1.2.1 0x009E5DF0 XB1.2.1 0x829E7238 PC1.2 0x009E5B10 PC1.1 0x009B4060 PC1.0 0x009A6280 XB1.0 ?.
// DEST PC1.2.1 0x00A1D300 XB1.2.1 0x82A19FB0 PC1.2 0x00A1D020 PC1.1 0x009F29B0 PC1.0 0x009E1330 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36618 XB1.2.1 ? PC1.2 0x00B36618 PC1.1 0x00AF5754 PC1.0 0x00ADC98C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecundaZOffset("fSecundaZOffset", 5e+01f);
// INIT PC1.2.1 0x009E5E20 XB1.2.1 0x829E7278 PC1.2 0x009E5B40 PC1.1 0x009B4080 PC1.0 0x009A62A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D310 XB1.2.1 0x82A19FC0 PC1.2 0x00A1D030 PC1.1 0x009F29C0 PC1.0 0x009E1340 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36620 XB1.2.1 ? PC1.2 0x00B36620 PC1.1 0x00AF5788 PC1.0 0x00ADC9C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iSecundaSize("iSecundaSize", 40);
// INIT PC1.2.1 0x009E5E40 XB1.2.1 0x829E72B8 PC1.2 0x009E5B60 PC1.1 0x009B40A0 PC1.0 0x009A62C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D320 XB1.2.1 0x82A19FD0 PC1.2 0x00A1D040 PC1.1 0x009F29D0 PC1.0 0x009E1350 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36628 XB1.2.1 ? PC1.2 0x00B36628 PC1.1 0x00AF56B4 PC1.0 0x00ADC8EC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherTransMax("fWeatherTransMax", 0.25f);
// INIT PC1.2.1 0x009E5E70 XB1.2.1 0x829E72F8 PC1.2 0x009E5B90 PC1.1 0x009B40C0 PC1.0 0x009A62E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D330 XB1.2.1 0x82A19FE0 PC1.2 0x00A1D050 PC1.1 0x009F29E0 PC1.0 0x009E1360 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36630 XB1.2.1 ? PC1.2 0x00B36630 PC1.1 0x00AF56E8 PC1.0 0x00ADC920 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherTransMin("fWeatherTransMin", 0.01f);
// INIT PC1.2.1 0x009E5EA0 XB1.2.1 0x829E7338 PC1.2 0x009E5BC0 PC1.1 0x009B40E0 PC1.0 0x009A6300 XB1.0 ?.
// DEST PC1.2.1 0x00A1D340 XB1.2.1 0x82A19FF0 PC1.2 0x00A1D060 PC1.1 0x009F29F0 PC1.0 0x009E1370 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36638 XB1.2.1 ? PC1.2 0x00B36638 PC1.1 0x00AF5698 PC1.0 0x00ADC8D0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherTransAccel("fWeatherTransAccel", 4.0f);
// INIT PC1.2.1 0x009E5ED0 XB1.2.1 0x829E7378 PC1.2 0x009E5BF0 PC1.1 0x009B4100 PC1.0 0x009A6320 XB1.0 ?.
// DEST PC1.2.1 0x00A1D350 XB1.2.1 0x82A1A000 PC1.2 0x00A1D070 PC1.1 0x009F2A00 PC1.0 0x009E1380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36640 XB1.2.1 ? PC1.2 0x00B36640 PC1.1 0x00AF575C PC1.0 0x00ADC994 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherFlashDuration("fWeatherFlashDuration", 0.25f);
// INIT PC1.2.1 0x009E5F00 XB1.2.1 0x829E73B8 PC1.2 0x009E5C20 PC1.1 0x009B4120 PC1.0 0x009A6340 XB1.0 ?.
// DEST PC1.2.1 0x00A1D360 XB1.2.1 0x82A1A010 PC1.2 0x00A1D080 PC1.1 0x009F2A10 PC1.0 0x009E1390 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36648 XB1.2.1 ? PC1.2 0x00B36648 PC1.1 0x00AF5688 PC1.0 0x00ADC8C0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherFlashDirectional("fWeatherFlashDirectional", 1.0f);
// INIT PC1.2.1 0x009E5F30 XB1.2.1 0x829E73F8 PC1.2 0x009E5C50 PC1.1 0x009B4140 PC1.0 0x009A6360 XB1.0 ?.
// DEST PC1.2.1 0x00A1D370 XB1.2.1 0x82A1A020 PC1.2 0x00A1D090 PC1.1 0x009F2A20 PC1.0 0x009E13A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36650 XB1.2.1 ? PC1.2 0x00B36650 PC1.1 0x00AF571C PC1.0 0x00ADC954 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fWeatherFlashAmbient("fWeatherFlashAmbient", 0.3f);
// INIT PC1.2.1 0x009E5F60 XB1.2.1 0x829E7438 PC1.2 0x009E5C80 PC1.1 0x009B4160 PC1.0 0x009A6380 XB1.0 ?.
// DEST PC1.2.1 0x00A1D380 XB1.2.1 0x82A1A030 PC1.2 0x00A1D0A0 PC1.1 0x009F2A30 PC1.0 0x009E13B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36658 XB1.2.1 ? PC1.2 0x00B36658 PC1.1 0x00AF5774 PC1.0 0x00ADC9AC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate("fSecondsBetweenWindowUpdate", 1e+01f);
// INIT PC1.2.1 0x009E5F90 XB1.2.1 0x829E7478 PC1.2 0x009E5CB0 PC1.1 0x009B4180 PC1.0 0x009A63A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D390 XB1.2.1 0x82A1A040 PC1.2 0x00A1D0B0 PC1.1 0x009F2A40 PC1.0 0x009E13C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36660 XB1.2.1 ? PC1.2 0x00B36660 PC1.1 0x00AF5708 PC1.0 0x00ADC940 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fUnderwaterFullDepth("fUnderwaterFullDepth", 1e+03f);
// INIT PC1.2.1 0x009E5FC0 XB1.2.1 0x829E74B8 PC1.2 0x009E5CE0 PC1.1 0x009B41A0 PC1.0 0x009A63C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D3A0 XB1.2.1 0x82A1A050 PC1.2 0x00A1D0C0 PC1.1 0x009F2A50 PC1.0 0x009E13D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36668 XB1.2.1 ? PC1.2 0x00B36668 PC1.1 0x00AF5690 PC1.0 0x00ADC8C8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> Sky::fDaytimeColorExtension("fDaytimeColorExtension", 0.5f);
// INIT PC1.2.1 0x009E5FF0 XB1.2.1 0x829E74F8 PC1.2 0x009E5D10 PC1.1 0x009B41C0 PC1.0 0x009A63E0 XB1.0 ?.
// DEST PC1.2.1 0x00A1D3B0 XB1.2.1 0x82A1A060 PC1.2 0x00A1D0D0 PC1.1 0x009F2A60 PC1.0 0x009E13E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11DE4 XB1.2.1 ? PC1.2 0x00B11DE4 PC1.1 0x00AF5710 PC1.0 0x00ADC948 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bPrecipitation("bPrecipitation:Weather", true);

// Globals the code reaches by their executable address.
// GLOBAL PC1.2.1 0x00B36648 XB1.2.1 ? PC1.2 0x00B36648 PC1.1 0x00AF5688 PC1.0 0x00ADC8C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fWeatherFlashDirectional;
// GLOBAL PC1.2.1 0x00B36650 XB1.2.1 ? PC1.2 0x00B36650 PC1.1 0x00AF571C PC1.0 0x00ADC954 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fWeatherFlashAmbient;

// Reciprocal of fUnderwaterFullDepth, taken once at startup.
// INIT PC1.2.1 0x009E6050 XB1.2.1 0x829E7538 PC1.2 0x009E5D70 PC1.1 0x009B41E0 PC1.0 0x009A6400 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B36670 XB1.2.1 ? PC1.2 0x00B36670 PC1.1 0x00AF5748 PC1.0 0x00ADC980 XB1.0 ?. Name src: OR PDB
float fFullDepthReciprocal = 1.0f / fUnderwaterFullDepth.uValue.f;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053FF90 XB1.2.1 0x82295C30 PC1.2 0x00540000 PC1.1 0x00534460 PC1.0 0x00534B30 XB1.0 ?.
void Sky::UpdateWind()
{
    if (pCurrentWeather && (eMode == 3 || eMode == 2))
    {
        fWindSpeed = pCurrentWeather->GetWeatherData(TESWeather::WD_WIND_SPEED, 1.0f, 0.0f);
        if (pLastWeather)
        {
            fWindSpeed = fWindSpeed * fCurrentWeatherPct;
            fWindSpeed = fWindSpeed + (1.0f - this->fCurrentWeatherPct) * pLastWeather->GetWeatherData(TESWeather::WD_WIND_SPEED, 1.0f, 0.0f);
        }
        BSShaderManager::WindDirection = NiPoint2::UNIT_Y;
        g_fShadowSceneFogScale = fWindSpeed;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        float fTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0) : 0.0f;
#else
        float fTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0, 1) : 0.0f;
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214 && !defined(XENON)
        float fHours = fTime / 3600.0f;
        float fAngle = fHours * 94.2477f;
        NiPoint2 kDirection;
        kDirection.x = sin(fAngle) * 15.0f;
        kDirection.y = cos(fAngle * 0.7f) * 15.0f;
        NiPoint2 kCopy = kDirection;
        ShadowLightShader::ShadowProjTransform.x = kCopy.x;
        ShadowLightShader::ShadowProjTransform.y = kCopy.y;
#elif defined(XENON) // Xbox: pre-1.2 float path
        float fAngle = fTime / 3600.0f * 94.2477f;
        float afDirection[2];
        afDirection[0] = sin(fAngle) * 15.0f;
        afDirection[1] = cos(fAngle * 0.7f) * 15.0f;
        ShadowLightShader::ShadowProjTransform.x = afDirection[0];
        ShadowLightShader::ShadowProjTransform.y = afDirection[1];
#else
        float fAngle = (float)(fTime / 3600.0f * 6.28318f * 15.0f);
        float afDirection[2];
        afDirection[0] = (float)(sin(fAngle) * 15.0f);
        float fAngle2 = (float)(fAngle * 0.7f);
        afDirection[1] = (float)(cos(fAngle2) * 15.0f);
        ShadowLightShader::ShadowProjTransform.x = afDirection[0];
        ShadowLightShader::ShadowProjTransform.y = afDirection[1];
#endif
    }
}

// Tints the vertex colours of every geometry under a node, adding to them or replacing them.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00541630 XB1.2.1 0x82294CA8 PC1.2 0x005416A0 PC1.1 0x00535060 PC1.0 0x005356F0 XB1.0 ?.
void Sky::ChangeObjectColor(NiNode* apNode, NiColor akColor, bool abAdd)
{
    if (!apNode)
        return;
    for (UInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (!pChild)
            continue;
        if (pChild->IsTriBasedGeom())
        {
            NiGeometry* pGeom = (NiGeometry*)pChild;
            UInt16 sverts = pGeom->GetVertexCount();
            NiColorA* pcolorArray = pGeom->GetColors();
            if (!pcolorArray)
            {
                pGeom->CreateColors(false);
                pcolorArray = pGeom->GetColors();
                for (UInt16 j = 0; j < sverts; j++)
                    pcolorArray[j] = NiColorA::WHITE;
            }
            for (UInt16 j = 0; j < sverts; j++)
            {
                if (abAdd)
                {
                    pcolorArray[j].r += akColor.r;
                    pcolorArray[j].g += akColor.g;
                    pcolorArray[j].b += akColor.b;
                }
                else
                {
                    pcolorArray[j].r = akColor.r;
                    pcolorArray[j].g = akColor.g;
                    pcolorArray[j].b = akColor.b;
                }
            }
            if (pGeom->GetModelData())
                pGeom->GetModelData()->MarkAsChanged(4);
        }
        else
        {
            NiNode* pnode = pChild->IsNode();
            if (pnode)
                ChangeObjectColor(pnode, akColor, abAdd);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005411C0 XB1.2.1 ? PC1.2 0x00541230 PC1.1 0x00535050 PC1.0 0x005356E0 XB1.0 ?.
NiDirectionalLight* Sky::GetLight() const
{
    if (pSun)
        return pSun->GetSunLight();
    return 0;
}

// Tints the vertex colours of every geometry under a node with a colour per child, adding to them or replacing them.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00541790 XB1.2.1 0x82294E88 PC1.2 0x00541800 PC1.1 0x005351C0 PC1.0 0x00535850 XB1.0 ?.
void Sky::ChangeObjectColor(NiNode* apNode, NiColor* aColor, bool abTint)
{
    if (!apNode)
        return;
    for (UInt32 i = 0; i < apNode->GetArrayCount(); i++)
    {
        NiAVObject* pnode = apNode->GetAt(i);
        if (!pnode)
            continue;
        if (pnode->IsTriBasedGeom())
        {
            NiGeometry* pGeom = (NiGeometry*)pnode;
            UInt16 sverts = pGeom->GetVertexCount();
            NiColorA* pcolorArray = pGeom->GetColors();
            if (!pcolorArray)
            {
                pGeom->CreateColors(false);
                pcolorArray = pGeom->GetColors();
                for (UInt16 j = 0; j < sverts; j++)
                    pcolorArray[j] = NiColorA::WHITE;
            }
            for (UInt16 j = 0; j < sverts; j++)
            {
                if (abTint)
                {
                    pcolorArray[j].r += aColor[i].r;
                    pcolorArray[j].g += aColor[i].g;
                    pcolorArray[j].b += aColor[i].b;
                }
                else
                {
                    pcolorArray[j].r = aColor[i].r;
                    pcolorArray[j].g = aColor[i].g;
                    pcolorArray[j].b = aColor[i].b;
                }
            }
            if (pGeom->GetModelData())
                pGeom->GetModelData()->MarkAsChanged(4);
        }
        else
        {
            NiNode* pnodeNode = pnode->IsNode();
            if (pnodeNode)
                Sky::ChangeObjectColor(pnodeNode, aColor, abTint);
        }
    }
}

// GLOBAL PC1.2.1 0x00B365C4 XB1.2.1 0x82AF1514 PC1.2 0x00B365C4 PC1.1 0x00AF5684 PC1.0 0x00ADC8BC XB1.0 ?. Name src: OR PDB
Sky* Sky::pInstance;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00542EA0 XB1.2.1 0x82293CD8 PC1.2 0x00542F10 PC1.1 0x00537420 PC1.0 0x00537AB0 XB1.0 ?.
Sky* Sky::GetInstance()
{
    if (!pInstance)
        pInstance = new Sky;
    return pInstance;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053FB30 XB1.2.1 ? PC1.2 0x0053FBA0 PC1.1 0x00534430 PC1.0 0x00534B00 XB1.0 ?.
void Sky::DeleteInstance()
{
    if (pInstance)
        delete pInstance;
    pInstance = 0;
}

// Seconds between weather updates, initial value of the accumulator.
// GLOBAL PC1.2.1 0x00B36658 XB1.2.1 ? PC1.2 0x00B36658 PC1.1 0x00AF5774 PC1.0 0x00ADC9AC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate;

// FUNCTION PC1.2.1 0x00540FD0 XB1.2.1 0x82293D38 PC1.2 0x00541040 PC1.1 0x00535E90 PC1.0 0x00536520 XB1.0 ?.
Sky::Sky()
{
    pAtmosphere = 0;
    pStars = 0;
    pClouds = 0;
    pSun = 0;
    pMasser = 0;
    pSecunda = 0;
    pPrecip = 0;
    spRoot = 0;
    spMoonsRoot = 0;
    pCurrentClimate = 0;
    pCurrentWeather = 0;
    pLastWeather = 0;
    pDefaultWeather = 0;
    pOverrideWeather = 0;
    eMode = Sky::SM_COUNT;
    fCurrentGameHour = 10.0f;
    fLastWeatherUpdate = 0.0f;
    NiColor* pColor = SkyColor;
    for (int i = 10; i != 0; i--, pColor++)
        *pColor = NiColor::WHITE;
    SunSpecularColor = NiColor::WHITE;
    fWindSpeed = 0.0f;
    fWindAngle = 1.0f;
    fCurrentWeatherPct = 1.0f;
    fAccelBeginPct = 0.0f;
    pSkySoundList = new BSSimpleList<SkySound*>;
    fFlash = 0.0f;
    uiLastMoonPhaseUpdate = 0;
    fWindowReflectionTimer = fSecondsBetweenWindowUpdate.uValue.f;
    uiFlags = 0x20;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    bQueuedFullWindowUpdate = 0;
#endif
}

// FUNCTION PC1.2.1 0x0053FD70 XB1.2.1 0x82293F40 PC1.2 0x0053FDE0 PC1.1 0x00534E50 PC1.0 0x005354E0 XB1.0 ?.
Sky::~Sky()
{
    Skybox::Shutdown();
    if (pAtmosphere)
        delete pAtmosphere;
    if (pStars)
        delete pStars;
    if (pClouds)
        delete pClouds;
    if (pSun)
        delete pSun;
    if (pMasser)
        delete pMasser;
    if (pSecunda)
        delete pSecunda;
    if (pPrecip)
        delete pPrecip;
    spMoonsRoot = 0;
    if (spRoot && spRoot->GetParent())
        spRoot->GetParent()->DetachChild(spRoot);
    spRoot = 0;
    for (BSSimpleList<SkySound*>* pCurrentNode = pSkySoundList; pCurrentNode && pCurrentNode->GetItem(); pCurrentNode = pCurrentNode->m_pkNext)
    {
        delete pCurrentNode->m_item->pHandle;
        delete pCurrentNode->m_item;
    }
    BSSimpleList<SkySound*>* list = pSkySoundList;
    while (list->m_pkNext)
    {
        BSSimpleList<SkySound*>* next = list->m_pkNext->m_pkNext;
        delete list->m_pkNext;
        list->m_pkNext = next;
    }
    list->m_item = 0;
    delete pSkySoundList;
}

// FUNCTION PC1.2.1 0x005411A0 XB1.2.1 0x82293EE0 PC1.2 0x00541210 PC1.1 0x00536050 PC1.0 0x005366E0 XB1.0 ?.

// Hours the sunset colours last after the sunset ends.
// End of the sunset colours cache of GetEndSunsetColors.
// GLOBAL PC1.2.1 0x00B36678 XB1.2.1 ? PC1.2 0x00B36678 PC1.1 0x00AF5798 PC1.0 0x00ADC9D0 XB1.0 ?. Name src: inferred
float g_fSunsetColorsEnd;

// Start of the sunrise colours cache of GetBeginSunriseColors.
// GLOBAL PC1.2.1 0x00B36674 XB1.2.1 ? PC1.2 0x00B36674 PC1.1 0x00AF5794 PC1.0 0x00ADC9CC XB1.0 ?. Name src: inferred
float g_fSunriseColorsBegin;

// Blends the weather colour rows (sunrise, day, sunset, night) for the time of day.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005418F0 XB1.2.1 0x82295050 PC1.2 0x00541960 PC1.1 0x00536550 PC1.0 0x00536BE0 XB1.0 ?.
void Sky::UpdateColors()
{
    if (eMode == 0)
    {
        SkyColor[4] = NiColor(0.95f, 0.85f, 0.85f);
        SkyColor[3] = NiColor(0.35f, 0.35f, 0.43f);
        NiColor kGrey(0.1f, 0.1f, 0.1f);
        SkyColor[9] = kGrey;
        SkyColor[2] = kGrey;
        SunSpecularColor = NiColor::BLACK;
        SkyColor[8] = SunSpecularColor;
        SkyColor[5] = SunSpecularColor;
        SkyColor[0] = SunSpecularColor;
        SkyColor[1] = SunSpecularColor;
        SkyColor[7] = SunSpecularColor;
        return;
    }
    TESObjectCELL* pCell;
    if (this->eMode == 1 && tes && (pCell = tes->GetInterior()) != 0)
    {
        pCell->GetDataDirectionalColor(SkyColor[4]);
        tes->GetInterior()->GetDataAmbientColor(SkyColor[3]);
        tes->GetInterior()->GetDataFogColor(SkyColor[1]);
        SunSpecularColor = SkyColor[1];
        SkyColor[8] = SkyColor[1];
        SkyColor[5] = SkyColor[1];
        SkyColor[9] = SkyColor[1];
        SkyColor[2] = SkyColor[1];
        SkyColor[0] = SkyColor[1];
        SkyColor[7] = SkyColor[1];
        return;
    }
    if (!pCurrentWeather)
        return;
    float fSunriseBegin = GetBeginSunriseColors();
    float fSunriseEnd = GetSunriseEnd();
    float fSunsetBegin = GetSunsetBegin();
    float fSunsetEnd = GetEndSunsetColors();
    UInt32 uiFirst;
    UInt32 uiSecond;
    COLOR_BLEND cb;
    if (fSunriseBegin < fCurrentGameHour && fCurrentGameHour < fSunriseEnd)
    {
        float fSunriseHalfDuration = (fSunriseEnd - fSunriseBegin) * 0.5f;
        float fSunriseFull = fSunriseBegin + fSunriseHalfDuration;
        uiFirst = 0;
        if (fCurrentGameHour < fSunriseFull)
        {
            cb.fBlend[0] = 1.0f - (fSunriseFull - fCurrentGameHour) / fSunriseHalfDuration;
            uiSecond = 3;
        }
        else
        {
            cb.fBlend[0] = 1.0f - (fCurrentGameHour - fSunriseFull) / fSunriseHalfDuration;
            uiSecond = 1;
        }
    }
    else if (fSunriseEnd <= fCurrentGameHour && fCurrentGameHour <= fSunsetBegin)
    {
        uiFirst = uiSecond = 1;
        cb.fBlend[0] = 1.0f;
    }
    else if (fSunsetBegin < fCurrentGameHour && fCurrentGameHour < fSunsetEnd)
    {
        float fSunriseHalfDuration = (fSunsetEnd - fSunsetBegin) * 0.5f;
        float fSunriseFull = fSunsetBegin + fSunriseHalfDuration;
        uiFirst = 2;
        if (fCurrentGameHour < fSunriseFull)
        {
            cb.fBlend[0] = 1.0f - (fSunriseFull - fCurrentGameHour) / fSunriseHalfDuration;
            uiSecond = 1;
        }
        else
        {
            cb.fBlend[0] = 1.0f - (fCurrentGameHour - fSunriseFull) / fSunriseHalfDuration;
            uiSecond = 3;
        }
    }
    else if (fSunsetEnd <= fCurrentGameHour || fCurrentGameHour <= fSunriseBegin)
    {
        uiFirst = uiSecond = 3;
        cb.fBlend[0] = 1.0f;
    }
    else
    {
        Warning("Data error detected--Transition times stored in climate data are invalid.");
        uiFirst = uiSecond = 1;
        cb.fBlend[0] = 1.0f;
    }
    cb.fBlend[1] = 1.0f - cb.fBlend[0];
    cb.fBlend[2] = cb.fBlend[0];
    cb.fBlend[3] = cb.fBlend[1];
    cb.fBlend[0] *= fCurrentWeatherPct;
    cb.fBlend[1] *= fCurrentWeatherPct;
    cb.fBlend[2] *= 1.0f - fCurrentWeatherPct;
    cb.fBlend[3] *= 1.0f - fCurrentWeatherPct;
    for (SInt32 i = 0; i < 10; i++)
    {
        cb.uiRGBVal[0] = this->pCurrentWeather->GetColor((TESWeather::ColorType)i, (TESWeather::ColorTime)uiFirst);
        cb.uiRGBVal[1] = pCurrentWeather->GetColor((TESWeather::ColorType)i, (TESWeather::ColorTime)uiSecond);
        if (fCurrentWeatherPct < 1.0f)
        {
            cb.uiRGBVal[2] = pLastWeather->GetColor((TESWeather::ColorType)i, (TESWeather::ColorTime)uiFirst);
            cb.uiRGBVal[3] = this->pLastWeather->GetColor((TESWeather::ColorType)i, (TESWeather::ColorTime)uiSecond);
        }
        else
        {
            cb.uiRGBVal[3] = 0;
            cb.uiRGBVal[2] = 0;
        }
        float fCurrentFlash = 0.0f;
        if (!pLastWeather)
        {
            if (i == 4)
                fCurrentFlash = fFlash * fWeatherFlashDirectional.uValue.f;
            else if (i == 3)
                fCurrentFlash = fFlash * fWeatherFlashAmbient.uValue.f;
            else if (i == 2)
                fCurrentFlash = fFlash;
        }
        SetColor(SkyColor[i], &cb, fCurrentFlash);
    }
    SunSpecularColor = SkyColor[4];
}

// Traced from the x87 stack; the weather limit is scaled by two locals that are 1.0 and 0.0 in the executable.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005400E0 XB1.2.1 0x82295D90 PC1.2 0x00540150 PC1.1 0x00535320 PC1.0 0x005359B0 XB1.0 ?.
void Sky::SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const
{
    float fComponent = 0.0f;
    for (SInt32 i = 0; i < 4; i++)
        fComponent += GetRValue(apColorBlend->uiRGBVal[i]) * apColorBlend->fBlend[i];
    aColor.r = fComponent * (double)(1.0f / 255.0f);
    fComponent = 0.0f;
    for (SInt32 i = 0; i < 4; i++)
        fComponent += GetGValue(apColorBlend->uiRGBVal[i]) * apColorBlend->fBlend[i];
    aColor.g = fComponent * (double)(1.0f / 255.0f);
    fComponent = 0.0f;
    for (SInt32 i = 0; i < 4; i++)
        fComponent += GetBValue(apColorBlend->uiRGBVal[i]) * apColorBlend->fBlend[i];
    aColor.b = fComponent * (double)(1.0f / 255.0f);
    afAddFlash = (1.0f < afAddFlash) ? 1.0f : afAddFlash;
    if (afAddFlash > 0.0f)
    {
        aColor += NiColor(afAddFlash, afAddFlash, afAddFlash);
        if (pCurrentWeather)
        {
            float fLimitr = pCurrentWeather->GetWeatherData(TESWeather::WD_LIGHTNING_R, 1.0f, 0.0f);
            if (fLimitr < aColor.r)
                aColor.r = fLimitr;
            else if (aColor.r < 0.0f)
                aColor.r = 0.0f;
            float fLimitg = pCurrentWeather->GetWeatherData(TESWeather::WD_LIGHTNING_G, 1.0f, 0.0f);
            if (fLimitg < aColor.g)
                aColor.g = fLimitg;
            else if (aColor.g < 0.0f)
                aColor.g = 0.0f;
            float fLimitb = pCurrentWeather->GetWeatherData(TESWeather::WD_LIGHTNING_B, 1.0f, 0.0f);
            if (fLimitb < aColor.b)
                aColor.b = fLimitb;
            else if (aColor.b < 0.0f)
                aColor.b = 0.0f;
        }
        else
            aColor.Clamp();
    }
    else
        aColor.Clamp();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00540380 XB1.2.1 0x82296428 PC1.2 0x005403F0 PC1.1 0x00535520 PC1.0 0x00535BB0 XB1.0 ?.
void Sky::ResetWeather()
{
    UInt32 uiNewFlags = (uiFlags & ~8) | 1;
    pOverrideWeather = 0;
    pLastWeather = 0;
    pCurrentWeather = 0;
    uiFlags = uiNewFlags;
    fAccelBeginPct = 0.0f;
    if (pClouds)
        pClouds->ClearTransTextures();
    if (pPrecip)
        pPrecip->FlushAll();
}

// Forces a weather, as the current or the override weather.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00542260 XB1.2.1 0x82296498 PC1.2 0x005422D0 PC1.1 0x00535570 PC1.0 0x00535C00 XB1.0 ?.
void Sky::ForceWeather(TESWeather* apWeather, bool abOverride)
{
    if (abOverride)
    {
        pCurrentWeather = apWeather;
        pOverrideWeather = apWeather;
        pDefaultWeather = 0;
    }
    else
    {
        pCurrentWeather = apWeather;
        this->pDefaultWeather = apWeather;
        this->pOverrideWeather = 0;
    }
    uiFlags &= ~8;
    pLastWeather = 0;
    fAccelBeginPct = 0.0f;
    fCurrentWeatherPct = 1.0f;
    fLastWeatherUpdate = fCurrentGameHour;
    pPlayer->SetOccupiedRegion(0);
    uiFlags = (uiFlags & ~1) | 2;
    UpdateHDRValues();
    if (pClouds)
        pClouds->ClearTransTextures();
    if (pPrecip)
        pPrecip->FlushAll();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00540590 XB1.2.1 ? PC1.2 0x00540600 PC1.1 0x00535A70 PC1.0 0x00536100 XB1.0 ?.
void Sky::StopPlayingAllWeatherSounds()
{
    for (BSSimpleList<SkySound*>* pCurrentNode = pSkySoundList; pCurrentNode && pCurrentNode->m_item; pCurrentNode = pCurrentNode->m_pkNext)
        pCurrentNode->m_item->pHandle->Stop();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005405C0 XB1.2.1 ? PC1.2 0x00540630 PC1.1 0x00535AA0 PC1.0 0x00536130 XB1.0 ?.
bool Sky::FindSkySound(UInt32 auiFormID, const TESWeather* apWeather) const
{
    for (BSSimpleList<SkySound*>* pNode = pSkySoundList; pNode && pNode->m_item; pNode = pNode->m_pkNext)
    {
        SkySound* pSound = pNode->m_item;
        if (pSound->pHandle->GetID() == auiFormID && pSound->pWeather == apWeather)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0053FBE0 XB1.2.1 0x82298688 PC1.2 0x0053FC50 PC1.1 0x00534D70 PC1.0 0x00535440 XB1.0 ?.
void Sky::BuildTexProperty(NiAVObject* apObject, const char* apFilename, SkyTaskCallback apCallback, bool abCullUntilLoaded)
{
    pInstance->textureManager.LoadTextureInBackground(apObject, apFilename, apCallback, abCullUntilLoaded);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0053FB60 XB1.2.1 ? PC1.2 0x0053FBD0 PC1.1 0x00534630 PC1.0 0x00534D00 XB1.0 ?.
void Sky::SetAcceleration(bool abOn)
{
    if (abOn && pLastWeather)
    {
        if (!(uiFlags & 8))
        {
            uiFlags |= 8;
            fAccelBeginPct = fCurrentWeatherPct;
            return;
        }
    }
    if (!abOn || !this->pLastWeather)
    {
        uiFlags &= ~8;
        fAccelBeginPct = 0.0f;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0053FBB0 XB1.2.1 ? PC1.2 0x0053FC20 PC1.1 0x00534680 PC1.0 0x00534D50 XB1.0 ?.
void Sky::SetFastTravel(bool abOn)
{
    if (abOn)
    {
        pOverrideWeather = 0;
        uiFlags |= 0x10;
    }
    else
        uiFlags &= ~0x10;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005406F0 XB1.2.1 ? PC1.2 0x00540760 PC1.1 0x005346B0 PC1.0 0x00534D80 XB1.0 ?.
UInt16 Sky::GetSaveSize()
{
    UInt32 uiSize = 0xC;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
        uiSize += 4;
    uiSize += 0x10;
    if (pSaveLoadGame->GetCurrentVersion() >= 0x69)
        uiSize += 8;
    return uiSize;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00540720 XB1.2.1 0x82297B68 PC1.2 0x00540790 PC1.1 0x005346E0 PC1.0 0x00534DB0 XB1.0 ?.
void Sky::SaveGame()
{
    UInt32 icurrentWeatherID = 0;
    if (pCurrentWeather)
        icurrentWeatherID = this->pCurrentWeather->GetFormID();
    pSaveLoadGame->SaveNumericID(&icurrentWeatherID, 4);
    UInt32 ilastWeatherID = 0;
    if (pLastWeather)
        ilastWeatherID = this->pLastWeather->GetFormID();
    pSaveLoadGame->SaveNumericID(&ilastWeatherID, 4);
    UInt32 idefaultWeatherID = 0;
    if (pDefaultWeather)
        idefaultWeatherID = this->pDefaultWeather->GetFormID();
    pSaveLoadGame->SaveNumericID(&idefaultWeatherID, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
    {
        UInt32 ioverrideWeatherID = 0;
        if (pOverrideWeather)
            ioverrideWeatherID = this->pOverrideWeather->GetFormID();
        pSaveLoadGame->SaveNumericID(&ioverrideWeatherID, 4);
    }
    pSaveLoadGame->SaveGameData(&fCurrentGameHour, 4);
    pSaveLoadGame->SaveGameData(&fLastWeatherUpdate, 4);
    pSaveLoadGame->SaveGameData(&fCurrentWeatherPct, 4);
    pSaveLoadGame->SaveGameData(&eMode, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x69)
    {
        pSaveLoadGame->SaveGameData(&uiFlags, 4);
        pSaveLoadGame->SaveGameData(&fAccelBeginPct, 4);
    }
}

// Linear blend from afFrom to afTo.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Sky_Lerp(float afFrom, float afTo, double adT)
{
    return afFrom + (afTo - afFrom) * adT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5ED0 XB1.2.1 ? PC1.2 0x004F5F60 PC1.1 0x004E9DF0 PC1.0 0x004EA2B0 XB1.0 ?.
SInt32 Sky::IsRaining() const
{
    if ((pCurrentWeather && pCurrentWeather->IsRain()
            && fCurrentWeatherPct > pCurrentWeather->GetWeatherData(TESWeather::WD_BEGIN_PRECIP, 0.999f, 0.0f))
        || (pLastWeather && pLastWeather->IsRain()
            && fCurrentWeatherPct < pLastWeather->GetWeatherData(TESWeather::WD_END_PRECIP, 1.0f, 0.001f)))
        return 1;
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F5F70 XB1.2.1 ? PC1.2 0x004F6000 PC1.1 0x004E9E60 PC1.0 0x004EA320 XB1.0 ?.
SInt32 Sky::IsSnowing() const
{
    if ((pCurrentWeather && pCurrentWeather->IsSnow()
            && fCurrentWeatherPct > pCurrentWeather->GetWeatherData(TESWeather::WD_BEGIN_PRECIP, 0.999f, 0.0f))
        || (pLastWeather && pLastWeather->IsSnow()
            && fCurrentWeatherPct < pLastWeather->GetWeatherData(TESWeather::WD_END_PRECIP, 1.0f, 0.001f)))
        return 1;
    return 0;
}

// Reads the weathers, the blend values and the flags from the save.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005437C0 XB1.2.1 0x82297CB8 PC1.2 0x00543830 PC1.1 0x00537760 PC1.0 0x00537DF0 XB1.0 ?.
void Sky::LoadGame()
{
    pCurrentWeather = 0;
    pLastWeather = 0;
    pDefaultWeather = 0;
    pOverrideWeather = 0;
    if (pPrecip)
        pPrecip->FlushAll();
    if (pClouds)
        pClouds->ClearTransTextures();
    UInt32 icurrentWeatherID;
    pSaveLoadGame->LoadNumericID(&icurrentWeatherID, 4);
    if (icurrentWeatherID)
        this->pCurrentWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(icurrentWeatherID));
    UInt32 ilastWeatherID;
    pSaveLoadGame->LoadNumericID(&ilastWeatherID, 4);
    if (ilastWeatherID)
        this->pLastWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(ilastWeatherID));
    UInt32 idefaultWeatherID;
    pSaveLoadGame->LoadNumericID(&idefaultWeatherID, 4);
    if (idefaultWeatherID)
        this->pDefaultWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(idefaultWeatherID));
    if (pSaveLoadGame->GetCurrentVersion() >= 0x5D)
    {
        UInt32 ioverrideWeatherID;
        pSaveLoadGame->LoadNumericID(&ioverrideWeatherID, 4);
        if (ioverrideWeatherID)
            this->pOverrideWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(ioverrideWeatherID));
    }
    pSaveLoadGame->LoadGameData(&fCurrentGameHour, 4);
    if (_isnan(fCurrentGameHour) || !_finite(fCurrentGameHour))
        fCurrentGameHour = 0.0f;
    pSaveLoadGame->LoadGameData(&fLastWeatherUpdate, 4);
    if (_isnan(this->fLastWeatherUpdate) || !_finite(this->fLastWeatherUpdate))
        this->fLastWeatherUpdate = fCurrentGameHour;
    pSaveLoadGame->LoadGameData(&fCurrentWeatherPct, 4);
    pSaveLoadGame->LoadGameData(&eMode, 4);
    if (pSaveLoadGame->GetCurrentVersion() >= 0x69)
    {
        UInt32 uitempFlags;
        pSaveLoadGame->LoadGameData(&uitempFlags, 4);
        this->uiFlags ^= (this->uiFlags ^ uitempFlags) & 8;
        pSaveLoadGame->LoadGameData(&fAccelBeginPct, 4);
    }
    pSaveLoadGame->SetSkyLoading(true);
    Update(0.0f);
    pSaveLoadGame->SetSkyLoading(false);
    UpdateHDRValues();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00540EF0 XB1.2.1 ? PC1.2 0x00540F60 PC1.1 0x00535DD0 PC1.0 0x00536460 XB1.0 ?.
void Sky::SetDisplayMasserShadow(NiTexturingProperty* apTexturingProperty)
{
    if (pInstance && pInstance->pMasser)
    {
        NiAVObject* pGeom = pInstance->pMasser->spShadowMesh;
        if (pGeom)
        {
            pGeom->SetDisplayObject(apTexturingProperty != 0);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00540F20 XB1.2.1 ? PC1.2 0x00540F90 PC1.1 0x00535E00 PC1.0 0x00536490 XB1.0 ?.
void Sky::SetDisplaySecundaShadow(NiTexturingProperty* apTexturingProperty)
{
    if (pInstance && pInstance->pSecunda)
    {
        NiAVObject* pGeom = pInstance->pSecunda->spShadowMesh;
        if (pGeom)
        {
            pGeom->SetDisplayObject(apTexturingProperty != 0);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00542E70 XB1.2.1 ? PC1.2 0x00542EE0 PC1.1 0x00535E60 PC1.0 0x005364F0 XB1.0 ?.
void Sky::SetDisplaySunGlare(NiTexturingProperty* apTexturingProperty)
{
    if (pInstance && pInstance->pSun)
    {
        NiAVObject* pGlare = pInstance->pSun->GetSunGlareNode();
        if (pGlare)
        {
            pGlare->SetDisplayObject(apTexturingProperty != 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00540E90 XB1.2.1 ? PC1.2 0x00540F00 PC1.1 0x00535D70 PC1.0 0x00536400 XB1.0 ?.
void Sky::SetDisplayMasser(NiTexturingProperty* abShow)
{
    if (pInstance && pInstance->pMasser)
    {
        NiAVObject* pGeom = pInstance->pMasser->spMoonMesh;
        if (pGeom)
        {
            pGeom->SetDisplayObject(abShow != 0);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00540EC0 XB1.2.1 ? PC1.2 0x00540F30 PC1.1 0x00535DA0 PC1.0 0x00536430 XB1.0 ?.
void Sky::SetDisplaySecunda(NiTexturingProperty* abShow)
{
    if (pInstance && pInstance->pSecunda)
    {
        NiAVObject* pGeom = pInstance->pSecunda->spMoonMesh;
        if (pGeom)
        {
            pGeom->SetDisplayObject(abShow != 0);
        }
    }
}

// Sets the fog distances: from the fog of the current cell (blended toward its far colour), else from the weather for
// the time of day blended into the transition weather, else from the interior cell, then fits them to the view distance.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00541DD0 XB1.2.1 0x82295740 PC1.2 0x00541E40 PC1.1 0x00536A60 PC1.0 0x005370F0 XB1.0 ?.
void Sky::UpdateFog()
{
    if (GetIsUnderwater())
    {
        TESWaterForm* pWater = TESWaterSystem::GetActiveWaterType();
        if (pWater)
        {
            fFogDistances[FOG_NEAR] = pWater->GetData()->fFogDistNear;
            fFogDistances[FOG_FAR] = pWater->GetData()->fFogDistFar;
            NiNode* pFirst = Main::spWorldRoot->GetCameraRoot();
            float fDepth = (pPlayer->GetParentCell()->GetWaterHeight() - pFirst->GetWorldTranslate().z) * fFullDepthReciprocal;
            if (fDepth > 1.0f)
                fDepth = 1.0f;
            COLOR_BLEND cb;
            cb.uiRGBVal[0] = pWater->GetData()->iShallowWaterColor;
            cb.uiRGBVal[1] = pWater->GetData()->iDeepWaterColor;
            cb.uiRGBVal[2] = 0;
            cb.uiRGBVal[3] = 0;
            cb.fBlend[0] = 1.0f - fDepth;
            cb.fBlend[1] = fDepth;
            cb.fBlend[2] = 0.0f;
            cb.fBlend[3] = 0.0f;
            SetColor(SkyColor[1], &cb, 0.0f);
            if (eMode == 3 || eMode == 2)
            {
                NiColor& kSky = SkyColor[1];
                kSky *= SkyColor[4];
                bool bcull = fDepth > 0.5f;
                pClouds->spClouds[1]->SetAppCulled(bcull);
                pClouds->spClouds[0]->SetAppCulled(bcull);
                ((NiAVObject*)pAtmosphere->GetAthmosphereGeo())->SetAppCulled(bcull);
                pSun->GetSunBaseNode()->SetAppCulled(bcull);
                pSun->GetSunGlareNode()->SetAppCulled(bcull);
                spRoot->SetAppCulled(bcull);
            }
            return;
        }
    }
    if (pCurrentWeather && (this->eMode == 3 || this->eMode == 2))
    {
        float fSunriseBegin = GetBeginSunriseColors();
        float fSunriseEnd = GetSunriseEnd();
        float fSunsetBegin = GetSunsetBegin();
        float fSunsetEnd = GetEndSunsetColors();
        float fDayBasis;
        if (fSunriseBegin < fCurrentGameHour && fCurrentGameHour < fSunriseEnd)
            fDayBasis = (fCurrentGameHour - fSunriseBegin) / (fSunriseEnd - fSunriseBegin);
        else if (fSunriseEnd <= fCurrentGameHour && fCurrentGameHour <= fSunsetBegin)
            fDayBasis = 1.0f;
        else if (fSunsetBegin < fCurrentGameHour && fCurrentGameHour < fSunsetEnd)
            fDayBasis = (fSunsetEnd - fCurrentGameHour) / (fSunsetEnd - fSunsetBegin);
        else
            fDayBasis = 0.0f;
        float fNightBasis = 1.0f - fDayBasis;
        fFogDistances[FOG_NEAR] = this->pCurrentWeather->GetFogData(TESWeather::NEAR_DIST_NIGHT) * fNightBasis + this->pCurrentWeather->GetFogData(TESWeather::NEAR_DIST_DAY) * fDayBasis;
        fFogDistances[FOG_FAR] = pCurrentWeather->GetFogData(TESWeather::FAR_DIST_NIGHT) * fNightBasis + pCurrentWeather->GetFogData(TESWeather::FAR_DIST_DAY) * fDayBasis;
        if (pLastWeather)
        {
            fFogDistances[FOG_NEAR] = fCurrentWeatherPct * fFogDistances[FOG_NEAR];
            fFogDistances[FOG_NEAR] = (this->pLastWeather->GetFogData(TESWeather::NEAR_DIST_NIGHT) * fNightBasis + this->pLastWeather->GetFogData(TESWeather::NEAR_DIST_DAY) * fDayBasis) * (1.0f - this->fCurrentWeatherPct) + fFogDistances[FOG_NEAR];
            fFogDistances[FOG_FAR] = fCurrentWeatherPct * fFogDistances[FOG_FAR];
            fFogDistances[FOG_FAR] = (pLastWeather->GetFogData(TESWeather::FAR_DIST_NIGHT) * fNightBasis + pLastWeather->GetFogData(TESWeather::FAR_DIST_DAY) * fDayBasis) * (1.0f - this->fCurrentWeatherPct) + fFogDistances[FOG_FAR];
        }
    }
    else if (this->eMode == 1 && tes && tes->GetInterior())
    {
        float ffar = tes->GetInterior()->GetDataFogFarPlane();
        if (ffar <= 0.0f || ffar > 163840.0f)
            ffar = 163840.0f;
        float fnear = tes->GetInterior()->GetDataFogNearPlane();
        if (fnear <= 0.0f || fnear > ffar)
            fnear = (float)(0.17000001f * ffar);
        fFogDistances[FOG_NEAR] = fnear;
        fFogDistances[FOG_FAR] = ffar;
    }
    else
    {
        fFogDistances[FOG_NEAR] = 163840.0f;
        fFogDistances[FOG_FAR] = 163840.0f;
    }
    if (TESTerrainLODManager::IsLandLODEnabled())
        return;
    float fclipFar = Main::spWorldRoot->GetFarDistance();
    float fCellNear = SceneGraph::fNearDistance.uValue.f;
    float fRatio = (fFogDistances[FOG_FAR] - fclipFar) / (fFogDistances[FOG_FAR] - fCellNear);
    fFogDistances[FOG_NEAR] = fFogDistances[FOG_NEAR] - (fFogDistances[FOG_NEAR] - fCellNear) * fRatio;
    fFogDistances[FOG_FAR] = fclipFar;
}

// Switches the sky mode, building or tearing down the full sky as needed.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00543BB0 XB1.2.1 0x8215EE10 PC1.2 0x00543C20 PC1.1 0x00538170 PC1.0 0x00538800 XB1.0 ?.
void Sky::SetMode(Sky::SKY_MODE aeNewMode)
{
    UInt32 uiCurrent = eMode;
    if ((uiCurrent == SM_NONE || uiCurrent == SM_INTERIOR || uiCurrent == SM_COUNT)
        && (aeNewMode == SM_FULL || aeNewMode == SM_FAKEEXTERIOR))
        ReloadAllTextures();
    else if ((uiCurrent == SM_FULL || uiCurrent == SM_FAKEEXTERIOR) && (aeNewMode == SM_NONE || aeNewMode == SM_INTERIOR))
    {
        UnloadAllTextures();
        this->eMode = aeNewMode;
        return;
    }
    this->eMode = aeNewMode;
}

// GLOBAL PC1.2.1 0x00B3523C XB1.2.1 ? PC1.2 0x00B3523C PC1.1 0x00AF0A60 PC1.0 0x00AD98A8 XB1.0 ?. Name src: inferred
float g_fSunriseEnd;
// GLOBAL PC1.2.1 0x00B35240 XB1.2.1 ? PC1.2 0x00B35240 PC1.1 0x00AF0A64 PC1.0 0x00AD98AC XB1.0 ?. Name src: inferred
float g_fSunsetBegin;

// GLOBAL PC1.2.1 0x00B365C0 XB1.2.1 ? PC1.2 0x00B365C0 PC1.1 0x00AF5680 PC1.0 0x00ADC8B8 XB1.0 ?. Name src: OR PDB
UInt8 SkySound::ucThunderCount;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00499180 XB1.2.1 0x821CD490 PC1.2 0x00499050 PC1.1 0x004918A0 PC1.0 0x00491BB0 XB1.0 ?.
float Sky::GetSunriseEnd()
{
    if ((uiFlags & 0x200) && pCurrentClimate)
    {
        g_fSunriseEnd = this->pCurrentClimate->ucData[1] / 6.0f;
        uiFlags &= ~0x200;
    }
    return g_fSunriseEnd;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004991C0 XB1.2.1 0x821CD5B0 PC1.2 0x00499090 PC1.1 0x004918F0 PC1.0 0x00491C00 XB1.0 ?.
float Sky::GetSunsetBegin()
{
    if ((uiFlags & 0x400) && pCurrentClimate)
    {
        g_fSunsetBegin = this->pCurrentClimate->ucData[2] / 6.0f;
        uiFlags &= ~0x400;
    }
    return g_fSunsetBegin;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0053FB50 XB1.2.1 ? PC1.2 0x0053FBC0 PC1.1 0x00534450 PC1.0 0x00534B20 XB1.0 ?.
NiFogProperty* Sky::GetFog() const
{
    if (pAtmosphere)
        return (NiFogProperty*)pAtmosphere->GetFog();
    return 0;
}

// GLOBAL PC1.2.1 0x00B3667D XB1.2.1 ? PC1.2 0x00B3667D PC1.1 0x00AF579D PC1.0 0x00ADC9D5 XB1.0 ?. Name src: inferred
static bool g_bWindowReflectionsVisible;

// Updates the sky objects. When the update interval has elapsed the sky is rebuilt with the moon and fog colors forced.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00543A00 XB1.2.1 0x82298030 PC1.2 0x00543A70 PC1.1 0x005379B0 PC1.0 0x00538040 XB1.0 ?.
void Sky::UpdateInterior(float afSecondsPassed)
{
    bool bFlag = false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (fWindowReflectionTimer < fSecondsBetweenWindowUpdate.uValue.f && g_bWindowReflectionsVisible)
#else
    if (fWindowReflectionTimer < fSecondsBetweenWindowUpdate.uValue.f && g_bWindowReflectionsVisible && !bQueuedFullWindowUpdate)
#endif
    {
        this->fWindowReflectionTimer += afSecondsPassed;
        return;
    }
    fWindowReflectionTimer = 0.0f;
    UInt32 uiMode = eMode;
    NiColor kSavedColor(0.0f, 0.0f, 0.0f);
    if (tes && tes->GetInterior())
    {
        this->eMode = Sky::SM_FAKEEXTERIOR;
        UpdateColors();
        UpdateFog();
        if (GetAtmosphere())
            pAtmosphere->Update(this, afSecondsPassed);
        if (GetClouds())
            pClouds->Update(this, afSecondsPassed);
        if (spMoonsRoot)
        {
            bFlag = spMoonsRoot->GetBit(1);
            spMoonsRoot->SetBit(true, 1);
        }
        kSavedColor = Renderer::GetBackgroundColor();
        NiColor kMoonColor = SkyColor[8];
        Renderer::SetBackgroundColor(kMoonColor);
    }
    ShadowSceneNode* pScene = BSShaderManager::GetShadowSceneNode(0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_bWindowReflectionsVisible = pScene->UpdateWindowReflections(spRoot, Main::spWorldRoot->GetCamera());
#else
    g_bWindowReflectionsVisible = pScene->UpdateWindowReflections(spRoot, Main::spWorldRoot->GetCamera(), this->bQueuedFullWindowUpdate);
    if (this->bQueuedFullWindowUpdate)
        this->bQueuedFullWindowUpdate = 0;
#endif
    if (tes && tes->GetInterior())
    {
        this->eMode = (Sky::SKY_MODE)uiMode;
        Update(0.0f);
        if (spMoonsRoot)
        {
            if (bFlag)
                spMoonsRoot->SetBit(true, 1);
            else
                spMoonsRoot->SetBit(false, 1);
        }
        Renderer::SetBackgroundColor(kSavedColor);
    }
}

// Reads an HDR value of a weather, falling back to its BlurShaderHDR setting when the weather leaves it at zero.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Sky_HDRValue(const TESWeather* apWeather, UInt32 auiIndex, float afDefault)
{
    return apWeather->GetHDRData((TESWeather::HDRDataType)auiIndex) > 0.0f ? apWeather->GetHDRData((TESWeather::HDRDataType)auiIndex) : afDefault;
}

// Lerps an HDR value across the weather transition.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Sky_HDRLerp(float afFrom, float afTo, float afMin, float afMax, float afPct)
{
    return afFrom + (afTo - afFrom) * ((afPct - afMin) / (afMax - afMin));
}

// Sets the HDR shader values from the current weather, blending from the transition weather while a weather
// change is in progress.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00540850 XB1.2.1 0x82298238 PC1.2 0x005408C0 PC1.1 0x00534810 PC1.0 0x00534EE0 XB1.0 ?.
void Sky::UpdateHDRValues()
{
    if (!BSShaderManager::bHDR)
        return;
    float fcurLUMRampNoTex = Sky_HDRValue(pCurrentWeather, 8, 1.1f);
    SInt32 icurBlurPasses = (SInt32)Sky_HDRValue(this->pCurrentWeather, 2, (float)Renderer::iIniBlurPassesHDR.uValue.i);
    float fBlurRadiusCurrent = Sky_HDRValue(pCurrentWeather, 1, Renderer::fIniBlurRadiusHDR.uValue.f);
    float fBrightClampCurrent = Sky_HDRValue(pCurrentWeather, 7, Renderer::fBrightClamp.uValue.f);
    float fcurBrightScale = Sky_HDRValue(pCurrentWeather, 6, Renderer::fBrightScale.uValue.f);
    float fcurEyeAdaptSpeed = Sky_HDRValue(pCurrentWeather, 0, Renderer::fEyeAdaptSpeed.uValue.f);
    float fEmissiveMultCurrent = Sky_HDRValue(pCurrentWeather, 3, Renderer::fEmissiveHDRMult.uValue.f);
    float fUpperLUMClampCurrent = Sky_HDRValue(pCurrentWeather, 5, Renderer::fUpperLUMClamp.uValue.f);
    float fTargetLUMCurrent = Sky_HDRValue(pCurrentWeather, 4, Renderer::fTargetLUM.uValue.f);
    float fSunlightDimmerCurrent = Sky_HDRValue(pCurrentWeather, 0xB, Renderer::GetSunlightDimmerHDR());
    float fTreeDimmerCurrent = Sky_HDRValue(pCurrentWeather, 0xD, Renderer::GetTreeDimmer());
    float fGrassDimmerCurrent = Sky_HDRValue(pCurrentWeather, 0xC, Renderer::GetGrassDimmer());
    if (pLastWeather && fCurrentWeatherPct < 1.0f)
    {
        float fprevLUMRampNoTex = Sky_HDRValue(this->pLastWeather, 8, 1.1f);
        SInt32 iprevBlurPasses = (SInt32)Sky_HDRValue(pLastWeather, 2, (float)Renderer::iIniBlurPassesHDR.uValue.i);
        float fprevBlurRadius = Sky_HDRValue(pLastWeather, 1, Renderer::fIniBlurRadiusHDR.uValue.f);
        float fprevBrightClamp = Sky_HDRValue(pLastWeather, 7, Renderer::fBrightClamp.uValue.f);
        float fprevBrightScale = Sky_HDRValue(pLastWeather, 6, Renderer::fBrightScale.uValue.f);
        float fprevEyeAdaptSpeed = Sky_HDRValue(pLastWeather, 0, Renderer::fEyeAdaptSpeed.uValue.f);
        float fprevEmissiveHDRMult = Sky_HDRValue(pLastWeather, 3, Renderer::fEmissiveHDRMult.uValue.f);
        float fprevUpperLUMClamp = Sky_HDRValue(pLastWeather, 5, Renderer::fUpperLUMClamp.uValue.f);
        float fTargetLUMPrevious = Sky_HDRValue(pLastWeather, 4, Renderer::fTargetLUM.uValue.f);
        float fSunlightDimmerPrevious = Sky_HDRValue(pLastWeather, 0xB, Renderer::GetSunlightDimmerHDR());
        float fTreeDimmerPrevious = Sky_HDRValue(pLastWeather, 0xD, Renderer::GetTreeDimmer());
        float fGrassDimmerPrevious = Sky_HDRValue(pLastWeather, 0xC, Renderer::GetGrassDimmer());
        SkyShader::pLUMRamp[0] = fprevLUMRampNoTex;
        SkyShader::pLUMRamp[1] = fcurLUMRampNoTex;
        HDRShader::iBlurPasses = (SInt32)Sky_HDRLerp((float)iprevBlurPasses, (float)icurBlurPasses, 0.0f, 1.0f, this->fCurrentWeatherPct);
        HDRShader::fBlurRadius = Sky_HDRLerp(fprevBlurRadius, fBlurRadiusCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fBrightClamp = Sky_HDRLerp(fprevBrightClamp, fBrightClampCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fBrightScale = Sky_HDRLerp(fprevBrightScale, fcurBrightScale, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fEyeAdaptSpeed = Sky_HDRLerp(fprevEyeAdaptSpeed, fcurEyeAdaptSpeed, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fEmissiveHDRMult = Sky_HDRLerp(fprevEmissiveHDRMult, fEmissiveMultCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fUpperLUMClamp = Sky_HDRLerp(fprevUpperLUMClamp, fUpperLUMClampCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        HDRShader::fTargetLUM = Sky_HDRLerp(fTargetLUMPrevious, fTargetLUMCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        BSShaderManager::fSunlightDimmer = Sky_HDRLerp(fSunlightDimmerPrevious, fSunlightDimmerCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        BSShaderManager::fTreeDimmer = Sky_HDRLerp(fTreeDimmerPrevious, fTreeDimmerCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        BSShaderManager::fGrassDimmer = Sky_HDRLerp(fGrassDimmerPrevious, fGrassDimmerCurrent, 0.0f, 1.0f, fCurrentWeatherPct);
        return;
    }
    HDRShader::iBlurPasses = icurBlurPasses;
    SkyShader::pLUMRamp[0] = fcurLUMRampNoTex;
    SkyShader::pLUMRamp[1] = 1.0f;
    HDRShader::fBlurRadius = fBlurRadiusCurrent;
    HDRShader::fBrightClamp = fBrightClampCurrent;
    HDRShader::fBrightScale = fcurBrightScale;
    HDRShader::fEyeAdaptSpeed = fcurEyeAdaptSpeed;
    HDRShader::fEmissiveHDRMult = fEmissiveMultCurrent;
    HDRShader::fUpperLUMClamp = fUpperLUMClampCurrent;
    HDRShader::fTargetLUM = fTargetLUMCurrent;
    BSShaderManager::fSunlightDimmer = fSunlightDimmerCurrent;
    BSShaderManager::fTreeDimmer = fTreeDimmerCurrent;
    BSShaderManager::fGrassDimmer = fGrassDimmerCurrent;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00497E10 XB1.2.1 ? PC1.2 0x00497CD0 PC1.1 0x004903E0 PC1.0 0x00490740 XB1.0 ?.
inline const D3DPRESENT_PARAMETERS* NiDX9Renderer::GetPresentParams() const
{
    NiDX92DBufferData* pkBuffer = (NiDX92DBufferData*)
        m_pkCurrOnscreenRenderTargetGroup->GetBuffer(0)->GetRendererData();
    NiDX9OnscreenBufferData* pkOnscreen = NiDynamicCast(NiDX9OnscreenBufferData, pkBuffer);
    return &pkOnscreen->m_kD3DPresentParams;
}

extern const D3DPRESENT_PARAMETERS* (NiDX9Renderer::* const g_pfnNiDX9RendererGetPresentParams)() const;
const D3DPRESENT_PARAMETERS* (NiDX9Renderer::* const g_pfnNiDX9RendererGetPresentParams)() const = &NiDX9Renderer::GetPresentParams;

#include "TESShared/BSTimer.h"
// GLOBAL PC1.2.1 0x00B36640 XB1.2.1 ? PC1.2 0x00B36640 PC1.1 0x00AF575C PC1.0 0x00ADC994 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fWeatherFlashDuration;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00542F20 XB1.2.1 0x822947A0 PC1.2 0x00542F90 PC1.1 0x00537490 PC1.0 0x00537B20 XB1.0 ?.
void Sky::Update(float afSecondsPassed)
{
    if (pSaveLoadGame->GetLoading() && !pSaveLoadGame->GetSkyLoading())
        return;
    SetDeviceThreadMode(3);
    fCurrentGameHour = appCalendar.GetHour();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (pPlayer && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetWaterHeight() > Main::spWorldRoot->GetAt(0)->GetWorldTranslate().z)
        uiFlags |= 4;
    else
        uiFlags &= ~4;
#else
    if (pPlayer && pPlayer->GetParentCell())
    {
        NiAVObject* pFirst = Main::spWorldRoot->GetAt(0);
        double dFirst = pFirst->GetWorldTranslate().z;
        if (pPlayer->GetParentCell()->GetWaterHeight() > dFirst)
            uiFlags |= 4;
        else
            uiFlags &= ~4;
    }
    else
        uiFlags &= ~4;
#endif
    TESObjectCELL* pInteriorCell = tes ? tes->GetInterior() : 0;
    Skybox::UpdateForCell(pInteriorCell, spRoot);
    bool bShowInteriorSkybox = (eMode == 1) && Skybox::IsActiveForCell(pInteriorCell);
    if (eMode == 1 || eMode == 0)
    {
        spRoot->SetAppCulled(!bShowInteriorSkybox);
        if (pAtmosphere && pAtmosphere->GetAthmosphereGeo())
            ((NiAVObject*)pAtmosphere->GetAthmosphereGeo())->SetAppCulled(bShowInteriorSkybox);
        if (pClouds)
        {
            if (pClouds->spClouds[0])
                pClouds->spClouds[0]->SetAppCulled(bShowInteriorSkybox);
            if (pClouds->spClouds[1])
                pClouds->spClouds[1]->SetAppCulled(bShowInteriorSkybox);
        }
        if (pSun && pSun->GetSunBaseNode())
            pSun->GetSunBaseNode()->SetAppCulled(bShowInteriorSkybox);
        if (spMoonsRoot)
            spMoonsRoot->SetAppCulled(bShowInteriorSkybox);
        if (pStars && pStars->GetRoot())
            pStars->GetRoot()->SetAppCulled(bShowInteriorSkybox);
        pSun->GetSunGlareNode()->SetAppCulled(true);
    }
    else
    {
        spRoot->SetAppCulled(false);
        if (pAtmosphere && pAtmosphere->GetAthmosphereGeo())
            ((NiAVObject*)pAtmosphere->GetAthmosphereGeo())->SetAppCulled(false);
        if (pClouds)
        {
            if (pClouds->spClouds[0])
                pClouds->spClouds[0]->SetAppCulled(false);
            if (pClouds->spClouds[1])
                pClouds->spClouds[1]->SetAppCulled(false);
        }
        if (pSun && pSun->GetSunBaseNode())
            pSun->GetSunBaseNode()->SetAppCulled(false);
        if (spMoonsRoot)
            spMoonsRoot->SetAppCulled(false);
        if (pStars && pStars->GetRoot())
            pStars->GetRoot()->SetAppCulled(false);
        pSun->GetSunGlareNode()->SetAppCulled(false);
    }
    UpdateWeather();
    if (pSaveLoadGame->GetLoading())
        uiFlags |= 1;
    UpdateColors();
    UpdateFog();
    UpdateWind();
    UpdateSound();
    if (pAtmosphere)
        pAtmosphere->Update(this, afSecondsPassed);
    if (pStars)
        pStars->Update(this, afSecondsPassed);
    if (pClouds)
        pClouds->Update(this, afSecondsPassed);
    if (pSun)
        pSun->Update(this, afSecondsPassed);
    if (((uiFlags & 0x20) && uiLastMoonPhaseUpdate < appCalendar.GetDaysPassed()) || pSaveLoadGame->GetLoading())
    {
        bool bnewPhase = Moon::UpdatePhase(this);
        if (pMasser && bnewPhase && !pMasser->eUpdateMoonTexture)
            pMasser->eUpdateMoonTexture = (Moon::UpdateStatus)(pSaveLoadGame->GetLoading() ? 2 : 1);
        if (pSecunda && bnewPhase && !pSecunda->eUpdateMoonTexture)
            pSecunda->eUpdateMoonTexture = (Moon::UpdateStatus)(pSaveLoadGame->GetLoading() ? 2 : 1);
        this->uiLastMoonPhaseUpdate = appCalendar.GetDaysPassed();
    }
    if (pMasser)
        pMasser->Update(this, afSecondsPassed);
    if (pSecunda)
        pSecunda->Update(this, afSecondsPassed);
    if (bShowInteriorSkybox)
    {
        // Re-apply culling after Atmosphere/Clouds/Sun/Moon Update() calls, which can un-cull them.
        if (pAtmosphere && pAtmosphere->GetAthmosphereGeo())
            ((NiAVObject*)pAtmosphere->GetAthmosphereGeo())->SetAppCulled(true);
        if (pClouds)
        {
            if (pClouds->spClouds[0])
                pClouds->spClouds[0]->SetAppCulled(true);
            if (pClouds->spClouds[1])
                pClouds->spClouds[1]->SetAppCulled(true);
        }
        if (pSun && pSun->GetSunBaseNode())
            pSun->GetSunBaseNode()->SetAppCulled(true);
        if (pSun && pSun->GetSunGlareNode())
            pSun->GetSunGlareNode()->SetAppCulled(true);
        if (spMoonsRoot)
            spMoonsRoot->SetAppCulled(true);
        if (pStars && pStars->GetRoot())
            pStars->GetRoot()->SetAppCulled(true);

        if (Main::spWorldRoot)
        {
            NiAVObject* pCam = Main::spWorldRoot->GetCamera()
                ? static_cast<NiAVObject*>(Main::spWorldRoot->GetCamera())
                : static_cast<NiAVObject*>(Main::spWorldRoot->GetCameraRoot());
            if (pCam)
                Skybox::UpdatePosition(pCam->GetWorldTranslate());
        }
    }
    if (pPrecip)
        pPrecip->Update(afSecondsPassed);
    if (fFlash > 0.0f)
        fFlash = 1.0f - (float)(appTimer.GetTime() - uiFlashTime) / (fWeatherFlashDuration.uValue.f * 1000.0f);
    if (fFlash < 0.0f)
        fFlash = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    textureManager.Update();
#endif
    Renderer::SetBackgroundColor(SkyColor[1]);
    SetDeviceThreadMode(2);
    uiFlags &= ~3;
}

// Sets the climate of the sky and rebuilds the climate-driven objects.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00543200 XB1.2.1 0x82296058 PC1.2 0x00543270 PC1.1 0x00537C00 PC1.0 0x00538290 XB1.0 ?.
void Sky::SetCurrentClimate(TESClimate* apClimate, bool abForce)
{
    if (!apClimate)
        apClimate = dynamic_cast<TESClimate*>(TESForm::GetFormByNumericID(0x15F));
    if (!apClimate)
        return;
    if (pCurrentClimate == apClimate && !abForce)
        return;
    uiFlags |= 0x3F00;
    this->pCurrentClimate = apClimate;
    ResetWeather();
    if (pStars && (eMode == 3 || eMode == 2))
    {
        pStars->LoadGeometry(pCurrentClimate->GetNightSkyModel());
        BSShaderManager::PrepareObject(((SkyObject*)pStars)->GetRoot(), 0xA, 0, 1);
    }
    if (pSun && (this->eMode == 3 || this->eMode == 2))
    {
        LoadSkyLayerTexture(pSun->GetSunBaseNode(), pCurrentClimate->GetTexture(TESClimate::TX_SUN), Sky::SetDisplaySunDisc, false);
        const TESTexture* psunGlareTex = pCurrentClimate->GetTexture(TESClimate::TX_GLARE);
        if (!BSShaderManager::bHDR && psunGlareTex
            && !_stricmp(psunGlareTex->GetTextureName(), "Sky\\SunGlare.dds"))
            BuildTexProperty(pSun->GetSunGlareNode(), "Textures\\Sky\\SunGlareNonHDR.dds",
                (SkyTaskCallback)SetDisplaySunGlare, false);
        else
            LoadSkyLayerTexture(pSun->GetSunGlareNode(), psunGlareTex, SetDisplaySunGlare, false);
    }
    SetDeviceThreadMode(3);
    UInt8 ucClimateHour = pCurrentClimate->ucData[5];
    if ((ucClimateHour >> 7) && !pMasser)
    {
        pMasser = new Moon("Masser", fMasserAngleFadeStart.uValue.f, fMasserAngleFadeEnd.uValue.f, fMasserAngleShadowEarlyFade.uValue.f,
            fMasserSpeed.uValue.f, fMasserZOffset.uValue.f, iMasserSize.uValue.i);
        pMasser->Initialize(spMoonsRoot, "Masser");
    }
    else if (!(ucClimateHour >> 7))
    {
        if (pMasser)
            delete pMasser;
        pMasser = 0;
    }
    if (((pCurrentClimate->ucData[5] >> 6) & 1) && !pSecunda)
    {
        pSecunda = new Moon("Secunda", fSecundaAngleFadeStart.uValue.f, fSecundaAngleFadeEnd.uValue.f,
            fSecundaAngleShadowEarlyFade.uValue.f, fSecundaSpeed.uValue.f, fSecundaZOffset.uValue.f, iSecundaSize.uValue.i);
        pSecunda->Initialize(spMoonsRoot, "Secunda");
    }
    else if (!((pCurrentClimate->ucData[5] >> 6) & 1))
    {
        if (pSecunda)
            delete pSecunda;
        pSecunda = 0;
    }
    SetDeviceThreadMode(2);
    spRoot->UpdateProperties();
    spRoot->UpdateEffects();
    spRoot->Update(0.0f, true);
}

#if !defined(XENON) && defined(_WIN32)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
#endif

// Number of random sky sounds.
#include "TESShared/BSTimer.h"

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Sky_Lerp(float afFrom, float afTo, float afT)
{
    return afFrom + (afTo - afFrom) * afT;
}

// Updates the sky sounds: drops the records of the old weathers (releasing their handles unless another record
// shares the sound), starts the sounds of a new weather, fades the rain and weather sounds of the current and
// transition weathers by the transition percent and plays the random sounds by their chance.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00542590 XB1.2.1 0x82296920 PC1.2 0x00542600 PC1.1 0x00536EC0 PC1.0 0x00537550 XB1.0 ?.
void Sky::UpdateSound()
{
    // Whether the sky sound list has records to remove.
    // GLOBAL PC1.2.1 0x00B3667C XB1.2.1 ? PC1.2 0x00B3667C PC1.1 0x00AF579C PC1.0 0x00ADC9D4 XB1.0 ?. Name src: inferred
    static bool g_bSkySoundsToKill;
    BSSimpleList<SkySound*>* pList = pSkySoundList;
    if (g_bSkySoundsToKill)
    {
        BSSimpleList<SkySound*>* pKept = new BSSimpleList<SkySound*>;
        BSSimpleList<TESGameSoundHandle*> oldHandleList;
        while (pList)
        {
            SkySound* pCurrentSound = pList->m_item;
            if (!pCurrentSound)
                break;
            if (pCurrentSound->IsFlaggedToBeKilled())
            {
                if (pCurrentSound->eSoundType == TESWeather::WST_THUNDER)
                    --SkySound::ucThunderCount;
                if (pCurrentSound->pHandle)
                    oldHandleList.AddHead(pCurrentSound->pHandle);
                delete pCurrentSound;
            }
            else
                pKept->AddHead(pCurrentSound);
            pList = pList->m_pkNext;
        }
        for (BSSimpleList<TESGameSoundHandle*>* pNode = &oldHandleList; pNode; )
        {
            TESGameSoundHandle* pHandle = pNode->m_item;
            if (!pHandle)
                break;
            pNode = pNode->m_pkNext;
            if (pHandle->IsValid())
            {
                bool bShared = false;
                BSSimpleList<SkySound*>* pKeptNode = pKept;
                while (!bShared && pKeptNode && pKeptNode->m_item)
                {
                    if (pKeptNode->m_item->pHandle->GetID() == pHandle->GetID())
                        bShared = true;
                    pKeptNode = pKeptNode->m_pkNext;
                }
                if (!bShared)
                    pHandle->Release();
            }
            delete pHandle;
        }
        oldHandleList.RemoveAll();
        (pSkySoundList)->RemoveAll();
        delete pSkySoundList;
        pSkySoundList = pKept;
        pList = pKept;
        g_bSkySoundsToKill = false;
    }
    if ((uiFlags & 3) > 0)
        ActivateWeatherSounds(pCurrentWeather);
#ifdef XENON
    // Every 16th update retries the weather sounds whose audio was not loaded yet.
    if (eMode == SM_FULL)
    {
        // GLOBAL PC1.2.1 - XB1.2.1 0x82AF3961 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
        static UInt8 ucRetryCounter;
        if (!(++ucRetryCounter & 0xF))
            RetryWeatherSounds();
    }
#endif
    if (pList)
    {
        for (; pList; pList = pList->m_pkNext)
        {
            SkySound* pCurrentSound = pList->m_item;
            if (!pCurrentSound)
                break;
            if (!pCurrentSound->pHandle)
                continue;
            if ((eMode != 3 && eMode != 2)
                || (pCurrentSound->pWeather != this->pCurrentWeather && pCurrentSound->pWeather != pLastWeather))
            {
                if (pCurrentSound->pHandle->IsPlaying())
                {
                    TESWeather* pOther = pCurrentSound->pWeather == pCurrentWeather ? this->pLastWeather : pCurrentWeather;
                    TESGameSoundHandle* pHandle = pCurrentSound->pHandle;
                    if (!FindSkySound(pHandle->GetID(), pOther))
                        pHandle->Stop();
                }
                pCurrentSound->FlagToKill();
                g_bSkySoundsToKill = true;
                continue;
            }
            if (pCurrentSound->eSoundType == TESWeather::WST_THUNDER)
            {
                if (pCurrentSound->pHandle->IsPlaying())
                    continue;
                UInt32 uiNow = GetTickCount();
                UInt32 uiNext = pCurrentSound->GetNextCheck();
                if (uiNext > 0x80000000)
                    uiNext = 0x80000000;
                if (uiNow <= uiNext)
                    continue;
                pCurrentSound->SetNextCheck(uiNow + 30);
                UInt8 ucChance = pCurrentSound->pWeather->GetWeatherDataRaw(TESWeather::WD_THUNDER_FREQ);
                if ((SInt32)Random() % (ucChance * SkySound::ucThunderCount))
                    continue;
                float fVolume;
                if (pCurrentSound->pWeather == pCurrentWeather)
                {
                    float fBegin = Sky_Lerp(0.0f, 0.999f, pCurrentWeather->GetWeatherDataRaw(TESWeather::WD_BEGIN_THUNDER) * 0.003921568859368563);
                    fVolume = fCurrentWeatherPct < fBegin ? 0.0f : (fCurrentWeatherPct - fBegin) / (1.0f - fBegin);
                }
                else
                {
                    float fEnd = Sky_Lerp(0.001f, 1.0f, pLastWeather->GetWeatherDataRaw(TESWeather::WD_END_THUNDER) * 0.003921568859368563);
                    fVolume = this->fCurrentWeatherPct < fEnd ? 1.0f - this->fCurrentWeatherPct / fEnd : 0.0f;
                }
                if (fVolume != 0.0f)
                {
                    if (!appMain->GetAudioManager()->IsUnderwater())
                        pCurrentSound->Play(fVolume);
                    fFlash = fVolume;
                    uiFlashTime = appTimer.GetTime();
                }
                continue;
            }
            if (appMain->GetAudioManager()->IsUnderwater())
                continue;
            float fVolume;
            float fOther;
            if (pCurrentSound->eSoundType == TESWeather::WST_PRECIP)
            {
                float fBegin = Sky_Lerp(0.0f, 0.999f, pCurrentWeather->GetWeatherDataRaw(TESWeather::WD_BEGIN_PRECIP) * 0.003921568859368563);
                float fEnd = pLastWeather
                    ? Sky_Lerp(0.001f, 1.0f, pLastWeather->GetWeatherDataRaw(TESWeather::WD_END_PRECIP) * 0.003921568859368563) : 0.0;
                if (pCurrentSound->pWeather == pCurrentWeather)
                {
                    fVolume = fCurrentWeatherPct < fBegin ? 0.0f : (fCurrentWeatherPct - fBegin) / (1.0f - fBegin);
                    fOther = fCurrentWeatherPct < fEnd ? 1.0f - fCurrentWeatherPct / fEnd : 0.0f;
                }
                else
                {
                    fVolume = fCurrentWeatherPct < fEnd ? 1.0f - fCurrentWeatherPct / fEnd : 0.0f;
                    fOther = fCurrentWeatherPct < fBegin ? 0.0f : (fCurrentWeatherPct - fBegin) / (1.0f - fBegin);
                }
            }
            else if (pCurrentSound->pWeather == pCurrentWeather)
            {
                fVolume = fCurrentWeatherPct;
                fOther = 1.0f - fCurrentWeatherPct;
            }
            else
            {
                fVolume = 1.0f - fCurrentWeatherPct;
                fOther = fCurrentWeatherPct;
            }
            TESWeather* pOther = pCurrentSound->pWeather == pCurrentWeather ? pLastWeather : pCurrentWeather;
            if (!FindSkySound(pCurrentSound->pHandle->GetID(), pOther) || fOther <= fVolume)
                pCurrentSound->Play(fVolume);
        }
    }
    if (appMain->GetAudioManager()->IsUnderwater())
    {
        for (BSSimpleList<SkySound*>* pNode = pSkySoundList; pNode && pNode->m_item; pNode = pNode->m_pkNext)
            pNode->m_item->pHandle->Stop();
    }
}

// Sky::Initialize: builds the sky scene graph.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x005411D0 XB1.2.1 0x822941C8 PC1.2 0x00541240 PC1.1 0x00536070 PC1.0 0x00536700 XB1.0 ?.
void Sky::Initialize(NiNode* apRoot, BSFogProperty* apFog)
{
    if (spRoot)
    {
        if (spRoot->GetParent())
            spRoot->GetParent()->DetachChild(spRoot);
        spRoot = 0;
    }
    if (apRoot)
        spRoot = apRoot;
    else
    {
        spRoot = new NiNode(0);
        spRoot->SetName("Sky Root");
        spRoot->SetSelectiveUpdate(true);
    }
    spRoot->SetTranslate(NiPoint3::ZERO);

    delete pAtmosphere;
    pAtmosphere = new Atmosphere;
    pAtmosphere->Initialize(spRoot, apFog);
    delete pStars;
    pStars = new Stars;
    pStars->Initialize(spRoot);
    delete pSun;
    pSun = new Sun;
    pSun->Initialize(spRoot);

    spMoonsRoot = new NiNode(0);
    spRoot->AttachChild(spMoonsRoot, false);
    spMoonsRoot->SetName("Moons Root");

    delete pPrecip;
    if (bPrecipitation.uValue.b)
    {
        pPrecip = new Precipitation;
        pPrecip->Initialize();
    }
    else
        pPrecip = 0;

    delete pClouds;
    pClouds = new Clouds;
    pClouds->Initialize(spRoot);

    {
        NiPointer<NiAlphaProperty> spalpha = new NiAlphaProperty;
        spalpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
        spalpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
        spalpha->SetAlphaBlending(true);
        spalpha->SetNoSorter(true);
        spRoot->AttachProperty(spalpha);
        spalpha = 0;
    }

    {
        NiPointer<NiVertexColorProperty> spvertex = new NiVertexColorProperty;
        spvertex->SetSourceMode(NiVertexColorProperty::SOURCE_AMB_DIFF);
        spRoot->AttachProperty(spvertex);
        spvertex = 0;
    }

    if (BSShaderManager::bHDR)
    {
        SkyShader::pLUMRamp[0] = 1.0f;
        SkyShader::pLUMRamp[1] = 1.0f;
    }
}

__declspec(noreturn) void ThrowVectorLengthError();
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fPotionT3RetMagMult;
extern SettingT<GameSettingCollection> fPotionT3AleMagMult;
extern SettingT<GameSettingCollection> fPotionT3CalMagMult;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakBootWeightMult;
extern SettingT<GameSettingCollection> fSneakBootWeightBase;
extern SettingT<GameSettingCollection> fSneakTargetInCombatBonus;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakTargetAttackBonus;
extern SettingT<GameSettingCollection> fSneakSwimmingLightMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakBaseValue;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> bFileSkipIconChecks;
extern SettingT<INISettingCollection> bFileShowIcons;
extern SettingT<INISettingCollection> bFileShowTextures;
extern SettingT<GameSettingCollection> fDebrisMinExtent;
extern SettingT<GameSettingCollection> fCharacterControllerMultipleStepSpeed;
extern SettingT<INISettingCollection> iHavokUpdateType;
extern SettingT<INISettingCollection> bAddBipedWhenKeyframed;
extern SettingT<INISettingCollection> iMaxPicks;
extern SettingT<INISettingCollection> fChaseDeltaMult;
extern SettingT<INISettingCollection> iEntityBatchRemoveRate;
extern SettingT<INISettingCollection> fHavokMoveLimitMass;
extern SettingT<INISettingCollection> uGridsToLoad;
extern SettingT<INISettingCollection> iInteriorBufferSize;
extern SettingT<INISettingCollection> iExteriorBufferSize;
extern SettingT<INISettingCollection> sSurfaceTexture;
extern SettingT<GameSettingCollection> sPlural;
extern SettingT<GameSettingCollection> sRemoveItemfromInventory;
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
extern SettingT<GameSettingCollection> fPotionT1MagMult;
extern SettingT<GameSettingCollection> fPotionT1RetMagMult;
extern SettingT<GameSettingCollection> fPotionT1RetDurMult;
extern SettingT<GameSettingCollection> fPotionT1CalMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleMagMult;
extern SettingT<GameSettingCollection> fPotionT1AleDurMult;
extern SettingT<GameSettingCollection> fMagicCostScale;
extern SettingT<GameSettingCollection> fMagicDurMagBaseCostMult;

#include "TESShared/BSTimer.h"
#include "TESShared/TESTerrainLODManager.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

extern void (Error)(const char* format, ...);

class NiAVObject;
class TESObjectREFR;

// Bounding box of a mobile object's avoidance phantom (PathAvoider.cpp).

// A playing weather sound record. Names unknown.


void (Error)(const char* format, ...);

// Builds a box of the given extents in a colour.

#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Looping sound owner: the handle, the play mode and the retry timer.

// Declarations of code that stayed in its original file.
__declspec(noreturn) void ThrowVectorLengthError();

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0053FD20 XB1.2.1 0x82293C68 PC1.2 0x0053FD90 PC1.1 0x005343E0 PC1.0 0x00534AB0 XB1.0 ?.
bool SkySound::HandleCheckTime(SInt32 aiInterval)
{
    UInt32 uiNow = GetTickCount();
    UInt32 uiLimit = uiData & 0x7FFFFFFF;
    if (uiLimit > 0x80000000)
        uiLimit = 0x80000000;
    if (uiNow > uiLimit)
    {
        uiData = (uiData & 0x80000000) | ((uiNow + aiInterval) & 0x7FFFFFFF);
        return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005403D0 XB1.2.1 0x82297000 PC1.2 0x00540440 PC1.1 0x005358C0 PC1.0 0x00535F50 XB1.0 ?.
void Sky::ActivateWeatherSounds(const TESWeather* apWeather)
{
    if (!apWeather)
        return;
    for (BSSimpleList<TESWeather::WeatherSound*>* pNode = (BSSimpleList<TESWeather::WeatherSound*>*)apWeather->GetSoundList(); pNode; pNode = pNode->m_pkNext)
    {
        TESWeather::WeatherSound* pSoundData = pNode->m_item;
        if (!pSoundData)
            break;
        if (!bPrecipitation.uValue.b && pSoundData->eType == TESWeather::WST_PRECIP)
            continue;
        AudioManager* pAudio = appMain->GetAudioManager();
        TESGameSoundHandle* pHandle = pAudio->GetSoundHandle(pSoundData->uiSoundFormID, 0x21, 0);
        if (!pHandle && appMain->GetAudioManager()->IsValid(pSoundData->uiSoundFormID))
            pHandle = new TESGameSoundHandle(pSoundData->uiSoundFormID);
        if (pHandle)
        {
            bool bFound = false;
            BSSimpleList<SkySound*>* pIter = pSkySoundList;
            for (; !bFound && pIter && pIter->m_item; pIter = pIter->m_pkNext)
            {
                SkySound* pRec = pIter->m_item;
                bFound = pRec->pHandle->GetID() == pHandle->GetID() && pRec->pWeather == apWeather && pRec->eSoundType == pSoundData->eType;
            }
            if (!bFound)
            {
                SkySound* pRec = new SkySound(pHandle, apWeather, pSoundData->eType);
                pSkySoundList->AddHead(pRec);
                if (pSoundData->eType == TESWeather::WST_THUNDER)
                    ++SkySound::ucThunderCount;
            }
            else
            {
                delete pHandle;
            }
        }
    }
}

#ifdef XENON
// Activates the sounds of the weather again when one of its sounds is not loaded.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x822971C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void Sky::RetryWeatherSounds()
{
    if (pCurrentWeather)
    {
        for (BSSimpleList<TESWeather::WeatherSound*>* pNode = (BSSimpleList<TESWeather::WeatherSound*>*)pCurrentWeather->GetSoundList(); pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESWeather::WeatherSound* pSoundData = pNode->m_item;
            if (pSoundData->eType != TESWeather::WST_THUNDER && !appMain->GetAudioManager()->IsValid(pSoundData->uiSoundFormID))
            {
                ActivateWeatherSounds(pCurrentWeather);
                break;
            }
        }
    }
    if (pLastWeather)
    {
        for (BSSimpleList<TESWeather::WeatherSound*>* pNode = (BSSimpleList<TESWeather::WeatherSound*>*)pLastWeather->GetSoundList(); pNode && pNode->m_item; pNode = pNode->m_pkNext)
        {
            TESWeather::WeatherSound* pSoundData = pNode->m_item;
            if (pSoundData->eType != TESWeather::WST_THUNDER && !appMain->GetAudioManager()->IsValid(pSoundData->uiSoundFormID))
            {
                ActivateWeatherSounds(pLastWeather);
                break;
            }
        }
    }
}
#endif

// Reloads the sky textures: the cloud layers of the current weather, the moon shadows, the sun and its glare
// and the stars of the current climate.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00543510 XB1.2.1 0x82297750 PC1.2 0x00543580 PC1.1 0x00537ED0 PC1.0 0x00538560 XB1.0 ?.
void Sky::ReloadAllTextures()
{
    SetDeviceThreadMode(3);
    if (pClouds && pCurrentWeather && !pSaveLoadGame->GetLoading())
    {
        UInt32 i = 0;
        do
        {
            if (this->pCurrentWeather->GetCloudTexture((TESWeather::CloudLayer)i) && this->pCurrentWeather->GetCloudTexture((TESWeather::CloudLayer)i)->GetTextureNameLength())
            {
                BSStringT<char> kPath;
                kPath.SPrintF("%s%s", pCurrentWeather->GetCloudTexture((TESWeather::CloudLayer)i)->GetDefaultPath(), pCurrentWeather->GetCloudTexture((TESWeather::CloudLayer)i)->GetTextureName());
                if (FileFinder::pFinder && FileFinder::pFinder->Exist(kPath.m_data, 0, 0, -1) && pClouds->spClouds[i]->GetProperty(NiProperty::TEXTURING))
                {
                    NiAVObject* pLayer = pClouds->spClouds[i];
                    ((NiTexturingProperty*)pLayer->GetProperty(NiProperty::TEXTURING))->SetBaseTexture(
                        NiSourceTexture::Create(kPath.m_data, NiSourceTexture::ms_kDefaultPrefs, true));
                }
            }
            i = (i + 1) % 3;
        } while ((SInt32)i < 2);
    }
    if (pMasser)
    {
        Sky::pInstance->textureManager.LoadTextureInBackground(pMasser->spShadowMesh, "Textures\\Sky\\MoonShadow.dds",
            (SkyTaskCallback)Sky::SetDisplayMasserShadow, false);
        pMasser->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }
    if (pSecunda)
    {
        Sky::pInstance->textureManager.LoadTextureInBackground(pSecunda->spShadowMesh, "Textures\\Sky\\MoonShadow.dds",
            (SkyTaskCallback)Sky::SetDisplaySecundaShadow, false);
        pSecunda->eUpdateMoonTexture = Moon::US_INITIALIZE;
    }
    if (pSun && pCurrentClimate)
    {
        LoadSkyLayerTexture(pSun->GetSunBaseNode(), this->pCurrentClimate->GetTexture(TESClimate::TX_SUN), (void*)Sky::SetDisplaySunDisc, 0);
        const TESTexture* pGlare = pCurrentClimate->GetTexture(TESClimate::TX_GLARE);
        if (!BSShaderManager::bHDR && pGlare && !_stricmp(pGlare->GetTextureName(), "Sky\\SunGlare.dds"))
            Sky::BuildTexProperty(pSun->GetSunGlareNode(), "Textures\\Sky\\SunGlareNonHDR.dds", (SkyTaskCallback)Sky::SetDisplaySunGlare, false);
        else
            LoadSkyLayerTexture(pSun->GetSunGlareNode(), pGlare, (void*)Sky::SetDisplaySunGlare, 0);
    }
    if (pStars && pCurrentClimate)
    {
        pStars->LoadGeometry(pCurrentClimate->GetNightSkyModel());
        BSShaderManager::PrepareObject(pStars->GetRoot(), 0xA, 0, 1);
    }
    SetDeviceThreadMode(2);
}

// Keeps a looping sound alive: recreates a lost handle, restarts it (once, or at most every second when looping)
// and moves its volume to afVolume when it is off by more than 0.01.
// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00540600 XB1.2.1 0x822972B8 PC1.2 0x00540670 PC1.1 0x00534560 PC1.0 0x00534C30 XB1.0 ?.
void SkySound::Play(float afVol)
{
    if (Interface::GetMenuMode() || IsLoadingMenuOpen() || !pHandle)
        return;
    if (!pHandle->IsValid())
    {
        TESGameSoundHandle* tmpHandle = appMain->GetAudioManager()->GetSoundHandle(pHandle->GetID(), 0x21, 0);
        if (tmpHandle)
        {
            delete pHandle;
            pHandle = tmpHandle;
        }
    }
    if (!pHandle)
        return;
    if (eSoundType == TESWeather::WST_THUNDER)
    {
        if (!pHandle->IsPlaying())
            pHandle->Play(false);
    }
    else if (HandleCheckTime(1000) && !pHandle->IsPlaying())
        pHandle->Play(true);
    if (fabs(pHandle->GetVolume() - afVol) > 0.01f)
        pHandle->SetVolume(afVol);
}

// Hours since the weather last changed, wrapping at midnight.
// Picks a new default weather once the climate ucData[4] allows it, chooses the target weather (override,
// region or default) and starts the transition to it, then advances the transition percent.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005422F0 XB1.2.1 0x82296550 PC1.2 0x00542360 PC1.1 0x00535610 PC1.0 0x00535CA0 XB1.0 ?.
void Sky::UpdateWeather()
{
    TESClimate* pClimate = pCurrentClimate;
    if (!pClimate)
        return;
    if ((uiFlags & 1) || !pDefaultWeather
        || (((fCurrentGameHour < fLastWeatherUpdate ? 24 : 0) + fCurrentGameHour - fLastWeatherUpdate) > (255 - pClimate->ucData[4]) * 22 * 0.003921568859368563f + 1.0f
            && !pLastWeather))
    {
        this->pDefaultWeather = pClimate->GetRandomWeather();
        if (!pDefaultWeather)
            pDefaultWeather = dynamic_cast<TESWeather*>(TESForm::GetFormByNumericID(0x15E));
        TESRegionList* pRegions = pDataHandler->GetRegionList();
        if (pRegions)
        {
            for (BSSimpleList<TESRegion*>* pRegionList = pRegions; pRegionList && pRegionList->m_item; pRegionList = pRegionList->m_pkNext)
                pRegionList->m_item->UpdateWeather();
        }
    }
    bool bNoOverride = !pOverrideWeather;
    TESWeather* pNewWeather;
    if ((!pCurrentWeather || !pSaveLoadGame->GetLoading() || pSaveLoadGame->GetPositioning()) && bNoOverride)
    {
        pNewWeather = pDefaultWeather;
        TESRegion* pPlayerRegion = pPlayer->GetOccupiedRegion();
        if (pPlayerRegion && pPlayerRegion->GetCurrentWeather() && eMode != 2)
            pNewWeather = pPlayerRegion->GetCurrentWeather();
    }
    else
        pNewWeather = this->pOverrideWeather;
    if (pNewWeather && (!this->pLastWeather || (uiFlags & 0x10)) && pNewWeather != this->pCurrentWeather)
    {
        if (uiFlags & 0x10)
        {
            pLastWeather = 0;
            if (pPrecip)
                pPrecip->FlushAll();
        }
        else
            pLastWeather = pCurrentWeather;
        pCurrentWeather = pNewWeather;
        if (!pSaveLoadGame->GetLoading())
            fLastWeatherUpdate = fCurrentGameHour;
        UpdateHDRValues();
        uiFlags |= 1;
    }
    else
        uiFlags &= ~1u;
    if (!pCurrentWeather)
        fCurrentWeatherPct = 0.0f;
    else if (!pLastWeather)
        this->fCurrentWeatherPct = 1.0f;
    else
    {
        fCurrentWeatherPct = ((fCurrentGameHour < fLastWeatherUpdate ? 24 : 0) + fCurrentGameHour - fLastWeatherUpdate) / pCurrentWeather->GetWeatherData(TESWeather::WD_TRANS_DELTA, fWeatherTransMax.uValue.f, fWeatherTransMin.uValue.f);
    }
    if (uiFlags & 8)
        fCurrentWeatherPct = (fCurrentWeatherPct - fAccelBeginPct) * (fWeatherTransAccel.uValue.f + 1.0f) + fAccelBeginPct;
    if (pLastWeather)
        UpdateHDRValues();
    if (fCurrentWeatherPct > 1.0f)
    {
        pLastWeather = 0;
        fCurrentWeatherPct = 1.0f;
        uiFlags &= ~8u;
        fAccelBeginPct = 0.0f;
    }
}

// Drops property 6 (the texturing) from the moon and sun geometry so the textures can be released.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00542B50 XB1.2.1 0x822974D0 PC1.2 0x00542BC0 PC1.1 0x00535AE0 PC1.0 0x00536170 XB1.0 ?.
void Sky::UnloadAllTextures()
{
    SetDeviceThreadMode(3);
    if (pMasser)
    {
        pMasser->spMoonMesh->RemoveProperty(6);
        pMasser->spMoonMesh->UpdateProperties();
        pMasser->spShadowMesh->RemoveProperty(6);
        pMasser->spShadowMesh->UpdateProperties();
    }
    if (pSecunda)
    {
        pSecunda->spMoonMesh->RemoveProperty(6);
        pSecunda->spMoonMesh->UpdateProperties();
        pSecunda->spShadowMesh->RemoveProperty(6);
        pSecunda->spShadowMesh->UpdateProperties();
    }
    if (pSun)
    {
        pSun->GetSunBaseNode()->RemoveProperty(6);
        pSun->GetSunBaseNode()->UpdateProperties();
        pSun->GetSunBaseNode()->GetProperty(NiProperty::SHADE);
        pSun->GetSunGlareNode()->RemoveProperty(6);
        pSun->GetSunGlareNode()->UpdateProperties();
        pSun->GetSunGlareNode()->GetProperty(NiProperty::SHADE);
    }
    if (pStars)
        pStars->UnloadGeometry();
    SetDeviceThreadMode(2);
}

// Heap size in megabytes, read by MemoryHeap at run time.
// GLOBAL PC1.2.1 0x00A2FC24 XB1.2.1 ? PC1.2 0x00A2FC24 PC1.1 0x009FC7C0 PC1.0 0x009EB620 XB1.0 ?. Name src: inferred
#ifdef VIBLIVION
// 768 MB instead of 256 (retail runs out at high settings and with mods; the exe is large-address-aware).
// MemoryHeap::TryAndDefragment keeps merged blocks under the 28-bit size limit.
extern const UInt32 g_uiFormHeapSizeMB = 0x300;
#else
extern const UInt32 g_uiFormHeapSizeMB = 0x100;
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00542E40 XB1.2.1 ? PC1.2 0x00542EB0 PC1.1 0x00535E30 PC1.0 0x005364C0 XB1.0 ?.
void Sky::SetDisplaySunDisc(NiTexturingProperty* apTexturingProperty)
{
    if (Sky::pInstance && Sky::pInstance->pSun)
        Sky::pInstance->pSun->SetDisplayObject(apTexturingProperty != 0);
}

// Loads a cloud texture onto a layer.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00542D30 XB1.2.1 0x82298718 PC1.2 0x00542DA0 PC1.1 0x00537B40 PC1.0 0x005381D0 XB1.0 ?.
void LoadSkyLayerTexture(NiAVObject* apLayer, const TESTexture* apTexture, void* apCallback, bool abHide)
{
    BSStringT<char> kPath;
    if (apTexture && apTexture->GetTextureNameLength())
    {
        const char* pcDefaultPath = apTexture->GetDefaultPath();
        kPath.Set(pcDefaultPath, 0);
        kPath.operator+=(apTexture->GetTextureName());
    }
    Sky::pInstance->QTextureManager()->LoadTextureInBackground(apLayer, kPath.m_data, (SkyTaskCallback)apCallback, abHide);
}

// Sets the second cloud transition texture property.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00542E00 XB1.2.1 ? PC1.2 0x00542E70 PC1.1 0x00535CB0 PC1.0 0x00536340 XB1.0 ?.
void Sky::SetLowerTransTex(NiTexturingProperty* apTexture)
{
    if (Sky::pInstance && Sky::pInstance->pClouds)
        Sky::pInstance->pClouds->spTransTexture[1] = apTexture;
}

// Sets the first cloud transition texture property.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00542E20 XB1.2.1 ? PC1.2 0x00542E90 PC1.1 0x00535D10 PC1.0 0x005363A0 XB1.0 ?.
void Sky::SetUpperTransTex(NiTexturingProperty* apTexture)
{
    if (Sky::pInstance && Sky::pInstance->pClouds)
        Sky::pInstance->pClouds->spTransTexture[0] = apTexture;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESRegion* PlayerCharacter::GetOccupiedRegion()
{
    return pOccupiedRegion;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool Sky::GetIsUnderwater() const
{
    return (uiFlags & 4) > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SkySound::FlagToKill()
{
    bFlaggedToBeKilled = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 SkySound::GetNextCheck() const
{
    return uiNextCheck;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool SkySound::IsFlaggedToBeKilled() const
{
    return bFlaggedToBeKilled > 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SkySound::SetNextCheck(UInt32 auiTime)
{
    uiNextCheck = auiTime;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDirectionalLight* Sun::GetSunLight() const
{
    return spLight;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const char* TESClimate::GetNightSkyModel() const
{
    return mNightSky.GetModel();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESSaveLoadGame::GetSkyLoading()
{
    return ((m_iSaveLoadStates >> 10) & 1) ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESSaveLoadGame::SetSkyLoading(bool abSet)
{
    if (abSet) m_iSaveLoadStates |= 0x400;
    else m_iSaveLoadStates &= ~0x400;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESWeather::GetFogData(FogData aeData) const
{
    return this->fFogData[aeData];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float TESWeather::GetHDRData(HDRDataType aeType) const
{
    return this->fHDRData[aeType];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESWeather::IsSnow() const
{
    return (ucWeatherData[0xB] & 8) != 0;
}
