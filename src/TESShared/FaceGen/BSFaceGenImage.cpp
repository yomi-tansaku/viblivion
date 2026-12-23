// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenImage.cpp).
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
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
#include "TESShared/GlobalFunc.h"
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenImage.h"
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
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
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
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQualityForm.h"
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
#include "Oblivion/Misc/Main.h"

// ---- settings this TU defines (initializer order) ----
// INIT PC1.2.1 0x009F88B0 XB1.2.1 ? PC1.2 0x009F85D0 PC1.1 0x009C4880 PC1.0 0x009B6260 XB1.0 ?.
// DEST PC1.2.1 0x00A232A0 XB1.2.1 ? PC1.2 0x00A22FC0 PC1.1 0x009F88C0 PC1.0 0x009E7240 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B11F8C XB1.2.1 ? PC1.2 0x00B11F8C PC1.1 0x00AF9008 PC1.0 0x00AE0050 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> BSFaceGenImage::bFaceMipMaps("bFaceMipMaps:General", true);

// Vector code this file instantiates.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006F14D0 XB1.2.1 0x822A3270 PC1.2 0x0094F150 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// FUNCTION PC1.2.1 0x0054E230 XB1.2.1 0x822A2D38 PC1.2 0x0054E370 PC1.1 0x005419D0 PC1.0 0x005420A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x0054DFD0 XB1.2.1 0x822A2E08 PC1.2 0x0054E110 PC1.1 0x00541750 PC1.0 0x00541E20 XB1.0 ?.
template void std::vector<BSFaceGenRGBA,FaceGenAlloc<BSFaceGenRGBA> >::assign(size_type, const BSFaceGenRGBA&);

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0054E2B0 XB1.2.1 0x822A2530 PC1.2 0x0054E3F0 PC1.1 0x00541A30 PC1.0 0x00542100 XB1.0 ?.
BSFaceGenImage::BSFaceGenImage(NiSourceTexture* apImage)
{
    spCompressedImage = apImage;
    if (spCompressedImage)
    {
        iWidth = spCompressedImage->GetWidth();
        iHeight = spCompressedImage->GetHeight();
    }
    else
    {
        iHeight = 0;
        iWidth = 0;
    }
}

// FUNCTION PC1.2.1 0x0054DEB0 XB1.2.1 0x822A2668 PC1.2 0x0054DFF0 PC1.1 0x00541610 PC1.0 0x00541CE0 XB1.0 ?.
BSFaceGenImage::~BSFaceGenImage()
{
    UncompressedImage.clear();
    spCompressedImage = 0;
}

// FUNCTION PC1.2.1 0x0054DFB0 XB1.2.1 0x822A2608 PC1.2 0x0054E0F0 PC1.1 0x005419B0 PC1.0 0x00542080 XB1.0 ?.

// Lazily decodes the source texture into float RGBA pixels.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054E390 XB1.2.1 0x822A2B30 PC1.2 0x0054E4D0 PC1.1 0x00541B00 PC1.0 0x005421D0 XB1.0 ?.
std::vector<BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> >* BSFaceGenImage::GetUncompressedImage()
{
    if (UncompressedImage.empty() && spCompressedImage)
    {
        NiPointer<NiSourceTexture> spUncompressedTex = ConvertTexture(spCompressedImage, NiPixelFormat::RGBA32);
        if (!spUncompressedTex)
            return &UncompressedImage;
        {
            NiPixelData* pPixels = spUncompressedTex->GetSourcePixelData();
            const UInt8* pucSrc = pPixels->GetPixels();
            UInt32 uiCount = pPixels->GetWidth() * pPixels->GetHeight();
            BSFaceGenRGBA emtpyRGBA;
            emtpyRGBA.pColor[0] = emtpyRGBA.pColor[1] = emtpyRGBA.pColor[2] = emtpyRGBA.pColor[3] = 0.0f;
            UncompressedImage.assign(uiCount, emtpyRGBA);
            for (UInt32 i = 0; i < uiCount; i++)
            {
                UncompressedImage[i].pColor[0] = (float)pucSrc[i * 4 + 0];
                UncompressedImage[i].pColor[1] = (float)pucSrc[i * 4 + 1];
                UncompressedImage[i].pColor[2] = (float)pucSrc[i * 4 + 2];
                UncompressedImage[i].pColor[3] = (float)pucSrc[i * 4 + 3];
            }
        }
    }
    return &UncompressedImage;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0054DA10 XB1.2.1 ? PC1.2 0x0054DB20 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Builds the texture of the image once: each float pixel channel is clamped to [afMin, afMax], mapped and scaled
// into a byte of an RGBA32 pixel data (mipmapped when face mipmaps are on), and the texture converted to arFormat
// unless that is RGBA.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0054DA40 XB1.2.1 0x822A2750 PC1.2 0x0054DB50 PC1.1 0x00541220 PC1.0 0x005418F0 XB1.0 ?.
NiSourceTexture* BSFaceGenImage::GetCompressedImage(float afUncompressedMin, float afUncompressedMax, float afScale, const NiPixelFormat& aFormat)
{
    if (!spCompressedImage && !UncompressedImage.empty() && iWidth && iHeight && afUncompressedMin < afUncompressedMax)
    {
        NiDevImageConverter imageConverter;
        NiPointer<NiSourceTexture> sptex;
        std::vector<BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> >::const_iterator kPixel = UncompressedImage.begin();
        UInt32 uiCount = iWidth * iHeight;
        NiPixelData* pData = new NiPixelData(iWidth, iHeight, NiPixelFormat::RGBA32, 1, 1);
        UInt8* pbuffer = pData->m_pucPixels + pData->m_puiOffsetInBytes[0];
        for (UInt32 i = 0; i < uiCount; i++)
        {
#ifdef VIBLIVION
            // Drop FloorValue and round to nearest so delta 0.0 maps to 128 (0x80, matching spDefaultBaseMod) instead of 127.
            for (UInt32 c = 0; c < 4; c++)
            {
                float fValue = kPixel->pColor[c];
                fValue = fValue >= afUncompressedMin ? (fValue <= afUncompressedMax ? fValue : afUncompressedMax) : afUncompressedMin;
                SInt32 iValue = (SInt32)((fValue - afUncompressedMin) * afScale + 0.5f);
                pbuffer[c] = (UInt8)(iValue < 0 ? 0 : (iValue > 255 ? 255 : iValue));
            }
#else
            float fValue = kPixel->pColor[0];
            pbuffer[0] = (UInt8)(SInt32)((FloorValue(fValue >= afUncompressedMin ? (fValue <= afUncompressedMax ? fValue : afUncompressedMax) : afUncompressedMin) - afUncompressedMin) * afScale);
            fValue = kPixel->pColor[1];
            pbuffer[1] = (UInt8)(SInt32)((FloorValue(fValue >= afUncompressedMin ? (fValue <= afUncompressedMax ? fValue : afUncompressedMax) : afUncompressedMin) - afUncompressedMin) * afScale);
            fValue = kPixel->pColor[2];
            pbuffer[2] = (UInt8)(SInt32)((FloorValue(fValue >= afUncompressedMin ? (fValue <= afUncompressedMax ? fValue : afUncompressedMax) : afUncompressedMin) - afUncompressedMin) * afScale);
            fValue = kPixel->pColor[3];
            pbuffer[3] = (UInt8)(SInt32)((FloorValue(fValue >= afUncompressedMin ? (fValue <= afUncompressedMax ? fValue : afUncompressedMax) : afUncompressedMin) - afUncompressedMin) * afScale);
#endif
            pbuffer += 4;
            ++kPixel;
        }
        if (BSFaceGenImage::bFaceMipMaps.uValue.b)
        {
            NiPixelData* pMipmapped = imageConverter.GenerateMipmapLevels(pData, 0);
            delete pData;
            if (TES::DoTintMipMaps())
                TintUncompressedPixelDataByMipMap(pMipmapped);
            sptex = NiSourceTexture::Create(pMipmapped, NiSourceTexture::ms_kDefaultPrefs);
        }
        else
        {
            if (TES::DoTintMipMaps())
                TintUncompressedPixelDataByMipMap(pData);
            sptex = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
        }
        if (aFormat.GetFormat() == NiPixelFormat::FORMAT_RGBA)
            spCompressedImage = sptex;
        else
            spCompressedImage = ConvertTexture(sptex, aFormat);
        if (!spCompressedImage)
            spCompressedImage = sptex;
    }
    return spCompressedImage;
}

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x0054D9A0 XB1.2.1 ? PC1.2 0x0094EF90 PC1.1 - PC1.0 - XB1.0 ?.
template void std::_Fill<BSFaceGenRGBA*, BSFaceGenRGBA>(BSFaceGenRGBA*, BSFaceGenRGBA*, const BSFaceGenRGBA&);
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x0054D9D0 XB1.2.1 ? PC1.2 0x0054DA60 PC1.1 - PC1.0 - XB1.0 ?.
template void std::_Uninit_fill_n<BSFaceGenRGBA*, size_t, BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> >(BSFaceGenRGBA*, size_t,
    const BSFaceGenRGBA&, FaceGenAlloc<BSFaceGenRGBA>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x0054D910 XB1.2.1 ? PC1.2 0x0054D9D0 PC1.1 - PC1.0 - XB1.0 ?.
template BSFaceGenRGBA* std::_Uninit_copy<BSFaceGenRGBA*, BSFaceGenRGBA*, FaceGenAlloc<BSFaceGenRGBA> >(BSFaceGenRGBA*,
    BSFaceGenRGBA*, BSFaceGenRGBA*, FaceGenAlloc<BSFaceGenRGBA>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
#endif

#if _MSC_VER >= 1400 && _MSC_VER < 1500  // VS2005 STL internals
// Name src: EXE.
// FUNCTION PC1.2.1 0x0054D950 XB1.2.1 ? PC1.2 0x0054DA10 PC1.1 - PC1.0 - XB1.0 ?.
template BSFaceGenRGBA* std::_Copy_opt<BSFaceGenRGBA*, BSFaceGenRGBA*>(BSFaceGenRGBA*, BSFaceGenRGBA*, BSFaceGenRGBA*,
    std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
#endif

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x005416E0 PC1.0 0x00541DB0 XB1.0 ?.
