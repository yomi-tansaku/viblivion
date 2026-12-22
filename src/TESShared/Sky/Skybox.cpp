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

    // Half-width of the skybox cube. Large enough to clear the camera near plane
    // (~10-15) and small enough to stay inside tight interior far clip planes.
    const float kHalfSize = 256.0f;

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
        // Corner order: [0] TL, [1] TR, [2] BR, [3] BL when viewed from inside the cube.
        // Follows Quake 2 st_to_vec / skytexorder {0, 2, 1, 3, 4, 5} mapped to Z-up
        // (+X East, +Y North, +Z Up) so existing Quake/Source skyboxes stitch seamlessly.
        float afVerts[4][3];
    };

    const SkyboxFaceDef kFaces[6] =
    {
        // rt (+X plane): axis 0 { 3, -1, 2 }
        {
            "rt",
            {
                {  kHalfSize,  kHalfSize,  kHalfSize },
                {  kHalfSize, -kHalfSize,  kHalfSize },
                {  kHalfSize, -kHalfSize, -kHalfSize },
                {  kHalfSize,  kHalfSize, -kHalfSize }
            }
        },
        // bk (+Y plane): axis 2 { 1, 3, 2 }
        {
            "bk",
            {
                { -kHalfSize,  kHalfSize,  kHalfSize },
                {  kHalfSize,  kHalfSize,  kHalfSize },
                {  kHalfSize,  kHalfSize, -kHalfSize },
                { -kHalfSize,  kHalfSize, -kHalfSize }
            }
        },
        // lf (-X plane): axis 1 { -3, 1, 2 }
        {
            "lf",
            {
                { -kHalfSize, -kHalfSize,  kHalfSize },
                { -kHalfSize,  kHalfSize,  kHalfSize },
                { -kHalfSize,  kHalfSize, -kHalfSize },
                { -kHalfSize, -kHalfSize, -kHalfSize }
            }
        },
        // ft (-Y plane): axis 3 { -1, -3, 2 }
        {
            "ft",
            {
                {  kHalfSize, -kHalfSize,  kHalfSize },
                { -kHalfSize, -kHalfSize,  kHalfSize },
                { -kHalfSize, -kHalfSize, -kHalfSize },
                {  kHalfSize, -kHalfSize, -kHalfSize }
            }
        },
        // up (+Z plane): axis 4 { -2, -1, 3 }
        {
            "up",
            {
                { -kHalfSize,  kHalfSize,  kHalfSize },
                { -kHalfSize, -kHalfSize,  kHalfSize },
                {  kHalfSize, -kHalfSize,  kHalfSize },
                {  kHalfSize,  kHalfSize,  kHalfSize }
            }
        },
        // dn (-Z plane): axis 5 { 2, -1, -3 }
        {
            "dn",
            {
                {  kHalfSize,  kHalfSize, -kHalfSize },
                {  kHalfSize, -kHalfSize, -kHalfSize },
                { -kHalfSize, -kHalfSize, -kHalfSize },
                { -kHalfSize,  kHalfSize, -kHalfSize }
            }
        }
    };

    const char kMarkerEditorID[] = "SkyboxMarker";

    TESObjectCELL* s_pLastCheckedCell = 0;
    TESObjectCELL* s_pActiveCell = 0;
    TESForm* s_pCachedMarkerForm = 0;
    NiPointer<NiNode> s_spSkyboxNode = 0;
    int s_iPosLogCount = 0;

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
        if (strstr(apName, "..") != 0)
            return false;
        for (const char* pc = apName; *pc; ++pc)
        {
            if (*pc == '/' || *pc == '\\' || *pc == ':')
                return false;
        }
        return true;
    }

    bool ReadFormEditorID(TESForm* apForm, char* apOutEditorID, size_t auiOutSize, bool abLogMissingEDID)
    {
        if (!apForm || !apOutEditorID || auiOutSize == 0)
            return false;

        apOutEditorID[0] = '\0';

        TESFile* pOwningFile = apForm->GetFile(-1);
        if (!pOwningFile)
        {
            if (abLogMissingEDID)
            {
                fprintf(stderr, "[Skybox] Form 0x%08X has no owning plugin file\n",
                    static_cast<unsigned int>(apForm->GetFormID()));
            }
            return false;
        }

        TESFile* pFile = pOwningFile->GetThreadSafeFile();
        if (!pFile)
        {
            if (abLogMissingEDID)
                fprintf(stderr, "[Skybox] GetThreadSafeFile failed for '%s'\n", pOwningFile->GetFilename());
            return false;
        }

        if (!pFile->OpenTES(NiFile::READ_ONLY, false))
        {
            if (abLogMissingEDID)
                fprintf(stderr, "[Skybox] OpenTES failed for '%s'\n", pOwningFile->GetFilename());
            return false;
        }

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
            if (!bFound && abLogMissingEDID)
            {
                fprintf(stderr, "[Skybox] EDID subrecord not found in '%s' for form 0x%08X\n",
                    pOwningFile->GetFilename(), static_cast<unsigned int>(apForm->GetFormID()));
            }
        }
        else if (abLogMissingEDID)
        {
            fprintf(stderr, "[Skybox] FindForm failed in '%s' for form 0x%08X\n",
                pOwningFile->GetFilename(), static_cast<unsigned int>(apForm->GetFormID()));
        }

        pFile->CloseTES();
        return bFound;
    }

    TESForm* FindMarkerBaseInCell(TESObjectCELL* apCell)
    {
        TESForm* pMarker = TESForm::GetFormByEditorID(kMarkerEditorID);
        if (pMarker)
            return pMarker;

        if (s_pCachedMarkerForm)
            return s_pCachedMarkerForm;

        // Retail Oblivion drops EditorIDs for static (STAT) base forms at runtime,
        // so GetFormByEditorID("SkyboxMarker") can return 0 even when the plugin is loaded.
        // Fall back to reading unique non-Oblivion.esm base forms' EDID subrecords directly.
        static bool s_bLoggedFallback = false;
        if (!s_bLoggedFallback)
        {
            fprintf(stderr,
                "[Skybox] GetFormByEditorID('%s') returned 0; falling back to plugin EDID lookup\n",
                kMarkerEditorID);
            s_bLoggedFallback = true;
        }

        BSSimpleList<TESObjectREFR*>* pRefList = apCell->GetRefList();
        if (!pRefList)
            return 0;

        const size_t kMaxSeenBases = 512;
        TESForm* apSeenBases[kMaxSeenBases];
        size_t uiSeenCount = 0;
        char acEditorID[kPathBufSize];

        for (BSSimpleList<TESObjectREFR*>* pNode = pRefList; pNode; pNode = pNode->m_pkNext)
        {
            TESObjectREFR* pRef = pNode->m_item;
            if (!pRef)
                continue;
            if ((pRef->GetFormFlags() & kFormFlagDeleted) != 0)
                continue;

            TESForm* pBase = pRef->GetObjectReference();
            if (!pBase)
                continue;

            bool bAlreadySeen = false;
            for (size_t i = 0; i < uiSeenCount; ++i)
            {
                if (apSeenBases[i] == pBase)
                {
                    bAlreadySeen = true;
                    break;
                }
            }
            if (bAlreadySeen)
                continue;
            if (uiSeenCount < kMaxSeenBases)
                apSeenBases[uiSeenCount++] = pBase;

            TESFile* pBaseFile = pBase->GetFile(-1);
            if (!pBaseFile || !pBaseFile->GetFilename() || EqualsCI(pBaseFile->GetFilename(), "Oblivion.esm"))
                continue;

            if (ReadFormEditorID(pBase, acEditorID, sizeof(acEditorID), false) &&
                EqualsCI(acEditorID, kMarkerEditorID))
            {
                fprintf(stderr, "[Skybox] Found base form '%s' (0x%08X) in '%s' via EDID fallback\n",
                    kMarkerEditorID,
                    static_cast<unsigned int>(pBase->GetFormID()),
                    pBaseFile->GetFilename());
                s_pCachedMarkerForm = pBase;
                return pBase;
            }
        }

        return 0;
    }

    NiPointer<NiSourceTexture> LoadFaceTexture(const char* apName, const char* apFace)
    {
        if (!FileFinder::pFinder || !apName || !apFace)
            return 0;

        char acPath[kPathBufSize];
        for (size_t i = 0; i < kExtensionCount; ++i)
        {
            int iWritten = snprintf(
                acPath,
                sizeof(acPath),
                "Textures\\Skyboxes\\%s\\%s%s",
                apName,
                apFace,
                kExtensions[i]);

            if (iWritten < 0 || static_cast<size_t>(iWritten) >= sizeof(acPath))
                continue;

            if (FileFinder::pFinder->Exist(acPath, 0, FileFinder::SKIP_NONE, 0xFFFFFFFFu) != FileFinder::NOTFOUND)
            {
                NiTexture::FormatPrefs kPrefs;
                NiPointer<NiSourceTexture> spTexture =
                    NiSourceTexture::Create(acPath, kPrefs, true);
                if (spTexture)
                    return spTexture;
            }
        }

        return 0;
    }

    NiPointer<NiNode> BuildSkyboxNode(const char* apName)
    {
        NiPointer<NiNode> spRoot = 0;
        size_t uiLoadedFaces = 0;

        for (size_t i = 0; i < 6; ++i)
        {
            const SkyboxFaceDef& kFace = kFaces[i];
            NiPointer<NiSourceTexture> spTexture = LoadFaceTexture(apName, kFace.pcName);
            if (!spTexture)
                continue;

            // Create the node and shared properties only once at least one face exists,
            // so failed candidate probes (e.g. "Stormy01" before "Stormy") allocate nothing.
            if (!spRoot)
            {
                spRoot = new NiNode(0);
                spRoot->SetName("Interior Skybox");
                spRoot->SetSelectiveUpdate(true);

                // Disable depth testing and writing so the skybox sits behind room geometry
                // regardless of actual world scale.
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
                pkVertices[v].x = kFace.afVerts[v][0];
                pkVertices[v].y = kFace.afVerts[v][1];
                pkVertices[v].z = kFace.afVerts[v][2];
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

        fprintf(stderr, "[Skybox] Loaded %u/6 faces from 'Textures\\Skyboxes\\%s\\'\n",
            static_cast<unsigned int>(uiLoadedFaces), apName);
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
    void UpdateForCell(TESObjectCELL* apInteriorCell, NiNode* apSkyRoot)
    {
        if (!apInteriorCell || !apInteriorCell->GetInterior())
        {
            Shutdown();
            return;
        }

        if (apInteriorCell == s_pLastCheckedCell)
            return;

        Shutdown();

        if (!apSkyRoot)
            return;

        s_pLastCheckedCell = apInteriorCell;

        TESForm* pMarkerForm = FindMarkerBaseInCell(apInteriorCell);
        if (!pMarkerForm)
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
            if (pRef->GetObjectReference() != pMarkerForm)
                continue;

            if (ReadFormEditorID(pRef, acEditorID, sizeof(acEditorID), true))
            {
                fprintf(stderr, "[Skybox] Found SkyboxMarker ref 0x%08X -> EDID='%s'\n",
                    static_cast<unsigned int>(pRef->GetFormID()), acEditorID);
                spNode = TryBuildSkyboxForEditorID(acEditorID);
                if (spNode)
                    break;
                fprintf(stderr, "[Skybox] No matching textures found for EDID='%s'\n", acEditorID);
            }
        }

        if (!spNode)
            return;

        apSkyRoot->AttachChild(spNode, false);
        spNode->UpdateProperties();
        bool bPrepared = BSShaderManager::PrepareObject(
            spNode,
            BSShaderManager::BSSM_SHADER_SKY,
            false,
            true);
        // SkyShaderProperty defaults to SO_OTHER (8), which sets g_akSkyColors[0] to black.
        // SO_MOON_SHADOW (7) uses BSSM_SKYBASEPRE only, reads NiTexturingProperty::GetBaseMap(),
        // skips cloud scrolling / horizon fade / stage-1 blend maps, and passes VertexColor through.
        UInt32 uiConfiguredFaces = 0;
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
                ++uiConfiguredFaces;
            }
        }
        fprintf(stderr,
            "[Skybox] PrepareObject(BSSM_SHADER_SKY) returned %d (configured %u/%u SkyShaderProperty faces)\n",
            bPrepared ? 1 : 0,
            static_cast<unsigned int>(uiConfiguredFaces),
            static_cast<unsigned int>(uiChildCount));
        spNode->UpdateProperties();
        spNode->UpdateEffects();
        spNode->Update(0.0f, true);

        s_spSkyboxNode = spNode;
        s_pActiveCell = apInteriorCell;
    }

    void UpdatePosition(const NiPoint3& akCameraPos)
    {
        if (!s_spSkyboxNode)
            return;

        NiPoint3 kLocalPos = akCameraPos;
        NiNode* pParent = s_spSkyboxNode->GetParent();
        float fParentX = 0.0f;
        float fParentY = 0.0f;
        float fParentZ = 0.0f;
        if (pParent)
        {
            const NiPoint3& kParentPos = pParent->GetWorldTranslate();
            fParentX = kParentPos.x;
            fParentY = kParentPos.y;
            fParentZ = kParentPos.z;
            kLocalPos.x -= fParentX;
            kLocalPos.y -= fParentY;
            kLocalPos.z -= fParentZ;
        }

        s_spSkyboxNode->SetTranslate(kLocalPos);
        s_spSkyboxNode->Update(0.0f, true);

        // Log the first two frames per load so frame #1 shows initial parent state
        // and frame #2 shows steady state after Main::DrawWorld has run.
        if (s_iPosLogCount < 2)
        {
            fprintf(stderr,
                "[Skybox] Pos #%d: Cam=(%.1f, %.1f, %.1f) Parent=(%.1f, %.1f, %.1f) Local=(%.1f, %.1f, %.1f)\n",
                s_iPosLogCount + 1,
                static_cast<double>(akCameraPos.x),
                static_cast<double>(akCameraPos.y),
                static_cast<double>(akCameraPos.z),
                static_cast<double>(fParentX),
                static_cast<double>(fParentY),
                static_cast<double>(fParentZ),
                static_cast<double>(kLocalPos.x),
                static_cast<double>(kLocalPos.y),
                static_cast<double>(kLocalPos.z));
            ++s_iPosLogCount;
        }
    }

    bool IsActiveForCell(TESObjectCELL* apCell)
    {
        return apCell && apCell == s_pActiveCell && s_spSkyboxNode != 0;
    }

    void Shutdown()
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
        s_iPosLogCount = 0;
    }
}
