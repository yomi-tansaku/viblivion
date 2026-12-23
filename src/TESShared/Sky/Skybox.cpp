#include "TESShared/Sky/Skybox.h"

#include <stdio.h>
#include <string.h>

#include "BSShader/BSShaderManager.h"
#include "BSShader/SkyShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"

namespace
{
    // TES4 record flag marking a deleted form/reference.
    const UInt32 kFormFlagDeleted = 0x00000020u;

    // 'EDID' subrecord ID in little-endian layout (equivalent to 'DIDE' / 0x44494445,
    // constructed explicitly to avoid implementation-defined multichar literals).
    const UInt32 kChunkEDID = (UInt32)'E'
                            | ((UInt32)'D' << 8)
                            | ((UInt32)'I' << 16)
                            | ((UInt32)'D' << 24);

    // Half-width of the skybox cube (2048 -> 4096x4096x4096 box, corners at ~3547 units).
    // Clears the 3rd-person camera max zoom (600) while staying inside standard far clip planes.
    const float kHalfSize = 2048.0f;

    // Optional prefix stripped from the SkyboxMarker reference EditorID
    // (no underscore; Oblivion reference EditorIDs cannot contain '_').
    const char kPrefix[] = "Skybox";
    const size_t kPrefixLen = sizeof(kPrefix) - 1;

    // Fixed-size path buffer (avoids Windows-only MAX_PATH).
    const size_t kPathBufSize = 260;

    // Probed texture extensions in priority order.
    const char* const kExtensions[] = { ".dds", ".tga", ".bmp" };
    const size_t kExtensionCount = sizeof(kExtensions) / sizeof(kExtensions[0]);

    struct SkyboxFaceDef
    {
        const char* pcName;
        // Signed 1-based axis mapping from face-local { u, v, +1 } into Z-up world space
        // (+X East, +Y North, +Z Up), matching standard 6-sided skybox orientation.
        int aiAxis[3];
    };

    const SkyboxFaceDef kFaces[6] =
    {
        { "rt", {  3, -1,  2 } }, // +X
        { "bk", {  1,  3,  2 } }, // +Y
        { "lf", { -3,  1,  2 } }, // -X
        { "ft", { -1, -3,  2 } }, // -Y
        { "up", { -2, -1,  3 } }, // +Z
        { "dn", {  2, -1, -3 } }  // -Z
    };

    // Corner signs in [0] TL, [1] TR, [2] BR, [3] BL order as viewed from inside the cube.
    const float kFaceCorners[4][2] =
    {
        { -1.0f,  1.0f },
        {  1.0f,  1.0f },
        {  1.0f, -1.0f },
        { -1.0f, -1.0f }
    };

    const char kMarkerEditorID[] = "SkyboxMarker";

    // Bounded LRU cache of loaded face textures so revisiting rooms skips disk I/O and decoding.
    const size_t kMaxCachedSkyboxes = 4;

    struct SkyboxTextureCacheEntry
    {
        char acName[kPathBufSize];
        NiPointer<NiSourceTexture> aspTextures[6];
        UInt32 uiLastUse;
    };

    TESObjectCELL* s_pLastCheckedCell = 0;
    TESObjectCELL* s_pActiveCell = 0;
    TESForm* s_pMarkerForm = 0;
    NiPointer<NiNode> s_spSkyboxNode = 0;
    SkyboxTextureCacheEntry s_akTextureCache[kMaxCachedSkyboxes];
    UInt32 s_uiCacheClock = 0;

    char ToLowerASCII(char ac)
    {
        return (ac >= 'A' && ac <= 'Z') ? static_cast<char>(ac - 'A' + 'a') : ac;
    }

    bool EqualsCI(const char* apA, const char* apB)
    {
        if (!apA || !apB)
            return false;
        while (*apA && *apB)
        {
            if (ToLowerASCII(*apA) != ToLowerASCII(*apB))
                return false;
            ++apA;
            ++apB;
        }
        return *apA == *apB;
    }

    bool HasPrefixCI(const char* apStr, const char* apPrefix, size_t auiPrefixLen)
    {
        if (!apStr)
            return false;
        for (size_t i = 0; i < auiPrefixLen; ++i)
        {
            if (apStr[i] == '\0')
                return false;
            if (ToLowerASCII(apStr[i]) != ToLowerASCII(apPrefix[i]))
                return false;
        }
        return true;
    }

    bool StripTrailingDigits(const char* apName, char* apOut, size_t auiOutSize)
    {
        if (!apName || !apOut || auiOutSize == 0)
            return false;

        size_t uiLen = strlen(apName);
        size_t uiTrimmed = uiLen;
        while (uiTrimmed > 0 && apName[uiTrimmed - 1] >= '0' && apName[uiTrimmed - 1] <= '9')
            --uiTrimmed;

        if (uiTrimmed == uiLen || uiTrimmed == 0 || uiTrimmed >= auiOutSize)
            return false;

        memcpy(apOut, apName, uiTrimmed);
        apOut[uiTrimmed] = '\0';
        return true;
    }

    bool IsSafeSkyboxName(const char* apName)
    {
        if (!apName || !apName[0])
            return false;
        if (strcmp(apName, ".") == 0 || strstr(apName, "..") != 0)
            return false;
        for (const char* pc = apName; *pc; ++pc)
        {
            if (*pc == '/' || *pc == '\\' || *pc == ':')
                return false;
        }
        return true;
    }

    bool ReadFormEditorID(TESForm* apForm, char* apOutEditorID, size_t auiOutSize)
    {
        if (!apForm || !apOutEditorID || auiOutSize == 0)
            return false;

        apOutEditorID[0] = '\0';

        TESFile* pOwningFile = apForm->GetFile(-1);
        if (!pOwningFile)
            return false;

        TESFile* pFile = pOwningFile->GetThreadSafeFile();
        if (!pFile)
            return false;

        if (!pFile->OpenTES(NiFile::READ_ONLY, false))
            return false;

        bool bFound = false;
        if (pFile->FindForm(apForm))
        {
            for (UInt32 uiChunk = static_cast<UInt32>(pFile->GetTESChunk());
                 uiChunk != 0;
                 uiChunk = pFile->NextChunk() ? static_cast<UInt32>(pFile->GetTESChunk()) : 0)
            {
                if (uiChunk == kChunkEDID)
                {
                    UInt32 uiSize = pFile->GetChunkSize();
                    if (uiSize > 0 && uiSize < auiOutSize)
                    {
                        memset(apOutEditorID, 0, auiOutSize);
                        if (pFile->GetChunkData(apOutEditorID, uiSize))
                        {
                            apOutEditorID[uiSize] = '\0';
                            bFound = (apOutEditorID[0] != '\0');
                        }
                    }
                    break;
                }
            }
        }

        pFile->CloseTES();
        return bFound;
    }

    SkyboxTextureCacheEntry* FindCachedEntry(const char* apName)
    {
        for (size_t i = 0; i < kMaxCachedSkyboxes; ++i)
        {
            if (s_akTextureCache[i].acName[0] && EqualsCI(s_akTextureCache[i].acName, apName))
            {
                s_akTextureCache[i].uiLastUse = ++s_uiCacheClock;
                return &s_akTextureCache[i];
            }
        }
        return 0;
    }

    void StoreCachedEntry(const char* apName, const NiPointer<NiSourceTexture> (&aaspTextures)[6])
    {
        int iWritten = 0;
        SkyboxTextureCacheEntry* pSlot = 0;

        for (size_t i = 0; i < kMaxCachedSkyboxes; ++i)
        {
            if (s_akTextureCache[i].acName[0] && EqualsCI(s_akTextureCache[i].acName, apName))
            {
                pSlot = &s_akTextureCache[i];
                break;
            }
        }

        if (!pSlot)
        {
            for (size_t i = 0; i < kMaxCachedSkyboxes; ++i)
            {
                if (!s_akTextureCache[i].acName[0])
                {
                    pSlot = &s_akTextureCache[i];
                    break;
                }
            }
        }

        if (!pSlot)
        {
            pSlot = &s_akTextureCache[0];
            for (size_t i = 1; i < kMaxCachedSkyboxes; ++i)
            {
                if (s_akTextureCache[i].uiLastUse < pSlot->uiLastUse)
                    pSlot = &s_akTextureCache[i];
            }
        }

        iWritten = snprintf(pSlot->acName, sizeof(pSlot->acName), "%s", apName);
        if (iWritten < 0 || static_cast<size_t>(iWritten) >= sizeof(pSlot->acName))
        {
            pSlot->acName[0] = '\0';
            for (size_t i = 0; i < 6; ++i)
                pSlot->aspTextures[i] = 0;
            pSlot->uiLastUse = 0;
            return;
        }

        for (size_t i = 0; i < 6; ++i)
            pSlot->aspTextures[i] = aaspTextures[i];
        pSlot->uiLastUse = ++s_uiCacheClock;
    }

    void DeactivateActiveNode()
    {
        if (s_spSkyboxNode)
        {
            NiNode* pParent = s_spSkyboxNode->GetParent();
            if (pParent)
                pParent->DetachChild(s_spSkyboxNode);
            s_spSkyboxNode = 0;
        }
        s_pActiveCell = 0;
        s_pLastCheckedCell = 0;
    }

    NiPointer<NiSourceTexture> LoadFaceTexture(const char* apName, const char* apFace, int& riPreferredExt)
    {
        if (!FileFinder::pFinder || !apName || !apFace)
            return 0;

        char acPath[kPathBufSize];
        for (size_t uiStep = 0; uiStep < kExtensionCount; ++uiStep)
        {
            // Try the previously matched extension first so .tga/.bmp sets avoid repeated misses.
            size_t uiExtIndex = uiStep;
            if (riPreferredExt >= 0)
            {
                const size_t uiPref = static_cast<size_t>(riPreferredExt);
                if (uiStep == 0)
                    uiExtIndex = uiPref;
                else if (uiStep <= uiPref)
                    uiExtIndex = uiStep - 1;
            }

            int iWritten = snprintf(
                acPath,
                sizeof(acPath),
                "Textures\\Skyboxes\\%s\\%s%s",
                apName,
                apFace,
                kExtensions[uiExtIndex]);

            if (iWritten < 0 || static_cast<size_t>(iWritten) >= sizeof(acPath))
                continue;

            if (FileFinder::pFinder->Exist(acPath, 0, FileFinder::SKIP_NONE, 0xFFFFFFFFu) != FileFinder::NOTFOUND)
            {
                NiTexture::FormatPrefs kPrefs;
                NiPointer<NiSourceTexture> spTexture =
                    NiSourceTexture::Create(acPath, kPrefs, true);
                if (spTexture)
                {
                    riPreferredExt = static_cast<int>(uiExtIndex);
                    return spTexture;
                }
            }
        }

        return 0;
    }

    NiPointer<NiNode> BuildSkyboxNode(const char* apName)
    {
        SkyboxTextureCacheEntry* pCached = FindCachedEntry(apName);
        NiPointer<NiSourceTexture> aspLoadedTextures[6];
        int iPreferredExt = -1;
        NiPointer<NiNode> spRoot = 0;
        size_t uiLoadedFaces = 0;

        for (size_t i = 0; i < 6; ++i)
        {
            const SkyboxFaceDef& kFace = kFaces[i];
            NiPointer<NiSourceTexture> spTexture = pCached
                ? pCached->aspTextures[i]
                : LoadFaceTexture(apName, kFace.pcName, iPreferredExt);
            aspLoadedTextures[i] = spTexture;
            if (!spTexture)
                continue;

            // Create the node and shared properties only once at least one face exists,
            // so failed candidate probes (e.g. "Stormy01" before "Stormy") allocate nothing.
            if (!spRoot)
            {
                spRoot = new NiNode(0);
                spRoot->SetName("Interior Skybox");
                spRoot->SetSelectiveUpdate(true);

                // Disable depth testing and writing on the node properties (note: SkyShader's
                // base pass overrides D3DRS_ZENABLE to 1 / LESSEQUAL with ZWRITEENABLE = 0).
                NiPointer<NiZBufferProperty> spZBuffer = new NiZBufferProperty;
                spZBuffer->SetZBufferTest(false);
                spZBuffer->SetZBufferWrite(false);
                spRoot->AttachProperty(spZBuffer);

                // Ignore vertex colors and use emissive-only lighting so interior lights
                // do not darken or tint the skybox textures.
                NiPointer<NiVertexColorProperty> spVertexColor = new NiVertexColorProperty;
                spVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
                spVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
                spRoot->AttachProperty(spVertexColor);

                NiPointer<NiMaterialProperty> spMaterial = new NiMaterialProperty;
                spMaterial->SetAmbientColor(NiColor::BLACK);
                spMaterial->SetDiffuseColor(NiColor::BLACK);
                spMaterial->SetSpecularColor(NiColor::BLACK);
                spMaterial->SetEmittance(NiColor::WHITE);
                spMaterial->SetAlpha(1.0f);
                spRoot->AttachProperty(spMaterial);

                // Override the alpha blending enabled on Sky::spRoot so 32-bit textures
                // with empty alpha channels still draw opaque.
                NiPointer<NiAlphaProperty> spAlpha = new NiAlphaProperty;
                spAlpha->SetAlphaBlending(false);
                spAlpha->SetAlphaTesting(false);
                spRoot->AttachProperty(spAlpha);
            }

            NiPoint3* pkVertices = new NiPoint3[4];
            for (size_t v = 0; v < 4; ++v)
            {
                const float afBasis[3] =
                {
                    kFaceCorners[v][0] * kHalfSize,
                    kFaceCorners[v][1] * kHalfSize,
                    kHalfSize
                };
                float afOut[3];
                for (size_t c = 0; c < 3; ++c)
                {
                    const int iAxis = kFace.aiAxis[c];
                    afOut[c] = (iAxis < 0) ? -afBasis[-iAxis - 1] : afBasis[iAxis - 1];
                }
                pkVertices[v].x = afOut[0];
                pkVertices[v].y = afOut[1];
                pkVertices[v].z = afOut[2];
            }

            // OpenGL top-down UVs: (0,0) top-left, (1,1) bottom-right.
            NiPoint2* pkUVs = new NiPoint2[4];
            pkUVs[0] = NiPoint2(0.0f, 0.0f); // TL
            pkUVs[1] = NiPoint2(1.0f, 0.0f); // TR
            pkUVs[2] = NiPoint2(1.0f, 1.0f); // BR
            pkUVs[3] = NiPoint2(0.0f, 1.0f); // BL

            // Counter-clockwise inward-facing winding (TL->BR->TR, TL->BL->BR).
            // Matches Gamebryo/Oblivion's front-face convention (see SkyShader::CreateSkyQuad).
            UInt16* pusIndices = new UInt16[6];
            pusIndices[0] = 0;
            pusIndices[1] = 2;
            pusIndices[2] = 1;
            pusIndices[3] = 0;
            pusIndices[4] = 3;
            pusIndices[5] = 2;

            // SkyShader's vertex declaration expects POSITION, COLOR, and TEXCOORD0.
            NiColorA* pkColors = new NiColorA[4];
            for (size_t v = 0; v < 4; ++v)
                pkColors[v] = NiColorA::WHITE;

            NiTriShapeData* pData = new NiTriShapeData(
                4,
                pkVertices,
                0,
                pkColors,
                pkUVs,
                1,
                NiGeometryData::NBT_METHOD_NONE,
                2,
                pusIndices);

            NiPointer<NiTriShape> spFace = new NiTriShape(pData);
            spFace->SetName(kFace.pcName);

            NiPointer<NiTexturingProperty> spTexProp = new NiTexturingProperty;
            spTexProp->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);
            spTexProp->SetBaseTexture(spTexture);
            spTexProp->SetBaseFilterMode(NiTexturingProperty::FILTER_BILERP);
            spTexProp->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
            spFace->AttachProperty(spTexProp);

            spRoot->AttachChild(spFace, false);
            ++uiLoadedFaces;
        }

        if (uiLoadedFaces == 0)
            return 0;

        if (!pCached)
            StoreCachedEntry(apName, aspLoadedTextures);

        return spRoot;
    }

    NiPointer<NiNode> TryBuildForNameAndBase(const char* apName)
    {
        if (!IsSafeSkyboxName(apName))
            return 0;

        // Exact folder name wins first so e.g. "Stormy01" can still be its own skybox.
        NiPointer<NiNode> spNode = BuildSkyboxNode(apName);
        if (spNode)
            return spNode;

        // Fallback: strip trailing digits ("Stormy01", "Stormy02", ... -> "Stormy")
        // so multiple interior cells can reuse the same skybox with unique ref IDs.
        char acBase[kPathBufSize];
        if (StripTrailingDigits(apName, acBase, sizeof(acBase)) && IsSafeSkyboxName(acBase))
            return BuildSkyboxNode(acBase);

        return 0;
    }

    NiPointer<NiNode> TryBuildSkyboxForEditorID(const char* apEditorID)
    {
        if (!apEditorID || !apEditorID[0])
            return 0;

        // 1. Exact EditorID, then with trailing digits stripped.
        NiPointer<NiNode> spNode = TryBuildForNameAndBase(apEditorID);
        if (spNode)
            return spNode;

        // 2. Optional "Skybox" prefix (case-insensitive, e.g. "SkyboxStormy01" -> "Stormy").
        if (HasPrefixCI(apEditorID, kPrefix, kPrefixLen))
        {
            const char* pcAfter = apEditorID + kPrefixLen;
            if (pcAfter[0])
                return TryBuildForNameAndBase(pcAfter);
        }

        return 0;
    }
}

namespace Skybox
{
    void RegisterMarkerCandidate(TESForm* apForm, const char* apEditorID)
    {
        if (!apForm || !apEditorID)
            return;
        if (EqualsCI(apEditorID, kMarkerEditorID))
            s_pMarkerForm = apForm;
    }

    void UpdateForCell(TESObjectCELL* apInteriorCell, NiNode* apSkyRoot)
    {
        if (!apInteriorCell || !apInteriorCell->GetInterior())
        {
            DeactivateActiveNode();
            return;
        }

        if (apInteriorCell == s_pLastCheckedCell)
            return;

        DeactivateActiveNode();

        if (!apSkyRoot)
            return;

        s_pLastCheckedCell = apInteriorCell;

        if (!s_pMarkerForm)
            return;

        BSSimpleList<TESObjectREFR*>* pRefList = apInteriorCell->GetRefList();
        if (!pRefList)
            return;

        char acEditorID[kPathBufSize];
        NiPointer<NiNode> spNode = 0;

        for (BSSimpleList<TESObjectREFR*>* pNode = pRefList; pNode; pNode = pNode->m_pkNext)
        {
            TESObjectREFR* pRef = pNode->m_item;
            if (!pRef)
                continue;
            if ((pRef->GetFormFlags() & kFormFlagDeleted) != 0)
                continue;
            if (pRef->GetObjectReference() != s_pMarkerForm)
                continue;

            if (ReadFormEditorID(pRef, acEditorID, sizeof(acEditorID)))
            {
                spNode = TryBuildSkyboxForEditorID(acEditorID);
                if (spNode)
                    break;
            }
        }

        if (!spNode)
            return;

        apSkyRoot->AttachChild(spNode, false);
        spNode->UpdateProperties();
        (void)BSShaderManager::PrepareObject(
            spNode,
            BSShaderManager::BSSM_SHADER_SKY,
            false,
            true);
        // SkyShaderProperty defaults to SO_OTHER (8), which sets g_akSkyColors[0] to black.
        // SO_MOON_SHADOW (7) uses BSSM_SKYBASEPRE only, reads NiTexturingProperty::GetBaseMap(),
        // skips cloud scrolling / horizon fade / stage-1 blend maps, and passes VertexColor through.
        UInt32 uiChildCount = spNode->GetArrayCount();
        for (UInt32 i = 0; i < uiChildCount; ++i)
        {
            NiAVObject* pChild = spNode->GetAt(i);
            if (!pChild)
                continue;
            NiProperty* pProp = pChild->GetProperty(NiProperty::SHADE);
            if (pProp && pProp->IsKindOf(&SkyShaderProperty::ms_RTTI))
            {
                SkyShaderProperty* pSkyProp = static_cast<SkyShaderProperty*>(pProp);
                pSkyProp->soType = SkyShaderProperty::SO_MOON_SHADOW;
                pSkyProp->VertexColor = NiColorA::WHITE;
                pSkyProp->fBlendValue = 0.0f;
            }
        }
        spNode->UpdateProperties();
        spNode->UpdateEffects();
        spNode->Update(0.0f, true);

        s_spSkyboxNode = spNode;
        s_pActiveCell = apInteriorCell;
    }

    bool IsActiveForCell(TESObjectCELL* apCell)
    {
        return apCell && apCell == s_pActiveCell && s_spSkyboxNode != 0;
    }

    void Shutdown()
    {
        DeactivateActiveNode();
        for (size_t i = 0; i < kMaxCachedSkyboxes; ++i)
        {
            s_akTextureCache[i].acName[0] = '\0';
            for (size_t f = 0; f < 6; ++f)
                s_akTextureCache[i].aspTextures[f] = 0;
            s_akTextureCache[i].uiLastUse = 0;
        }
        s_uiCacheClock = 0;
    }
}
