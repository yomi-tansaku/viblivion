// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GlobalFunc.cpp).
// Global helper functions.
#include "TESShared/FileIO/FileFinder.h"
#include <assert.h>
#include "OblivionVersion.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShared/BSXFlags.h"
#include "TESShared/Settings/XINISetting.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDefaultAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkcollide/util/hkAabbUtil.h>
#include <hkdynamics/action/hkUnaryAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/type/hkColor.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/Interface/InterfaceManager.h"
#include "TESShared/GlobalFunc.h"
#include "Oblivion/AI/ProcessLists.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/BSFadeNode.h"
#include "TESShared/Havok/WeaponObject.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESQuestTarget.h"
#include <time.h>
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkTransform.h>
#include <io.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>

// Set when the random seed must be refreshed from the clock.
// GLOBAL PC1.2.1 0x00B069C3 XB1.2.1 ? PC1.2 0x00B069C3 PC1.1 0x00AC8497 PC1.0 0x00AB2E97 XB1.0 ?. Name src: inferred
static bool g_bRandomNeedsSeed = true;

// GLOBAL PC1.2.1 0x00B34190 XB1.2.1 ? PC1.2 0x00B34190 PC1.1 0x00AEEE68 PC1.0 0x00AD8190 XB1.0 ?. Name src: OR PDB
char computerName[0x104];

bool IsNearlyEqual(float afA, float afB, float afEpsilon);
// GLOBAL PC1.2.1 0x00B34390 XB1.2.1 ? PC1.2 0x00B34390 PC1.1 0x00AEF068 PC1.0 0x00AD8390 XB1.0 ?. Name src: OR PDB
bool bCullEditorMarker;

// Declarations of code that stayed in its original file.
void GetCollisionObjectByIndex(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData);

// Whether the copied texture keeps its mipmaps.

#ifdef XENON
// The Xbox 360 RNG: a Mersenne Twister seeded from the tick count, returning a value below the range
// (masked for the 0x7FFF and all-bits ranges).
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A83600 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static UInt32 s_auiRandomState[624];
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A4D934 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static SInt32 s_iRandomIndex = 625;
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A4D938 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
static UInt32 s_auiRandomMag01[2] = { 0, 0x9908B0DF };
// GLOBAL PC1.2.1 ? XB1.2.1 0x82A83FC0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Only the seed writes it. Name src: inferred
UInt32 g_uiRandomSeedCount;

// Seeds the generator.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A42C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SeedRandom(UInt32 auiSeed)
{
    s_auiRandomState[0] = auiSeed;
    g_uiRandomSeedCount = 0;
    s_iRandomIndex = 624;
    for (SInt32 kk = 1; kk < 624; kk++)
        s_auiRandomState[kk] = s_auiRandomState[kk - 1] * 69069;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
int Random(UInt32 auiRange)
{
    if (!auiRange)
        return 0;
    if (s_iRandomIndex >= 624)
    {
        SInt32 kk;
        UInt32 y;
        if (s_iRandomIndex == 625)
        {
            s_auiRandomState[0] = GetTickCount();
            for (kk = 1; kk < 624; kk++)
                s_auiRandomState[kk] = s_auiRandomState[kk - 1] * 69069;
        }
        for (kk = 0; kk < 624 - 397; kk++)
        {
            y = (s_auiRandomState[kk] & 0x80000000) | (s_auiRandomState[kk + 1] & 0x7FFFFFFF);
            s_auiRandomState[kk] = s_auiRandomState[kk + 397] ^ (y >> 1) ^ s_auiRandomMag01[y & 1];
        }
        for (; kk < 624 - 1; kk++)
        {
            y = (s_auiRandomState[kk] & 0x80000000) | (s_auiRandomState[kk + 1] & 0x7FFFFFFF);
            s_auiRandomState[kk] = s_auiRandomState[kk + (397 - 624)] ^ (y >> 1) ^ s_auiRandomMag01[y & 1];
        }
        y = (s_auiRandomState[624 - 1] & 0x80000000) | (s_auiRandomState[0] & 0x7FFFFFFF);
        s_auiRandomState[624 - 1] = s_auiRandomState[397 - 1] ^ (y >> 1) ^ s_auiRandomMag01[y & 1];
        s_iRandomIndex = 0;
    }
    UInt32 y = s_auiRandomState[s_iRandomIndex++];
    if (auiRange == 0xFFFFFFFF || auiRange == 0x7FFF)
        return y & auiRange;
    return y % auiRange;
}
#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047DF80 XB1.2.1 - PC1.2 0x0047DDA0 PC1.1 0x00476720 PC1.0 0x004767F0 XB1.0 -.
int Random(UInt32 seed)
{
    if (seed)
    {
        srand(seed);
        g_bRandomNeedsSeed = false;
        return rand();
    }
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return rand();
}
#endif

// RHI: D3DX's surface conversion is replaced by a CPU decode of 8888/DXT1-5 levels to RGBA and a DXT encoder.
static void Expand565(UInt16 c, UInt8* rgb)
{
    rgb[0] = (UInt8)(((c >> 11) & 31) * 255 / 31);
    rgb[1] = (UInt8)(((c >> 5) & 63) * 255 / 63);
    rgb[2] = (UInt8)((c & 31) * 255 / 31);
}

static void DecodeToRGBA(D3DFORMAT eFormat, const UInt8* pSrc, UInt32 uiPitch, UInt32 w, UInt32 h, UInt8* pOut)
{
    if (eFormat == D3DFMT_A8R8G8B8 || eFormat == D3DFMT_X8R8G8B8 || eFormat == D3DFMT_A8B8G8R8)
    {
        bool bBGRA = eFormat != D3DFMT_A8B8G8R8;
        for (UInt32 y = 0; y < h; y++)
            for (UInt32 x = 0; x < w; x++)
            {
                const UInt8* s = pSrc + y * uiPitch + x * 4;
                UInt8* d = pOut + (y * w + x) * 4;
                d[0] = s[bBGRA ? 2 : 0];
                d[1] = s[1];
                d[2] = s[bBGRA ? 0 : 2];
                d[3] = eFormat == D3DFMT_X8R8G8B8 ? 255 : s[3];
            }
        return;
    }
    if (eFormat != D3DFMT_DXT1 && eFormat != D3DFMT_DXT3 && eFormat != D3DFMT_DXT5)
        return;
    UInt32 uiBlock = eFormat == D3DFMT_DXT1 ? 8 : 16;
    for (UInt32 by = 0; by < (h + 3) / 4; by++)
        for (UInt32 bx = 0; bx < (w + 3) / 4; bx++)
        {
            const UInt8* b = pSrc + by * uiPitch + bx * uiBlock;
            const UInt8* c = uiBlock == 16 ? b + 8 : b;
            UInt8 pal[4][4];
            UInt16 c0 = (UInt16)(c[0] | c[1] << 8), c1 = (UInt16)(c[2] | c[3] << 8);
            Expand565(c0, pal[0]);
            Expand565(c1, pal[1]);
            bool bFour = c0 > c1 || uiBlock == 16;
            for (int k = 0; k < 3; k++)
            {
                pal[2][k] = (UInt8)(bFour ? (2 * pal[0][k] + pal[1][k]) / 3 : (pal[0][k] + pal[1][k]) / 2);
                pal[3][k] = (UInt8)(bFour ? (pal[0][k] + 2 * pal[1][k]) / 3 : 0);
            }
            pal[0][3] = pal[1][3] = pal[2][3] = 255;
            pal[3][3] = bFour ? 255 : 0;
            UInt8 alpha[16];
            if (eFormat == D3DFMT_DXT3)
                for (int i = 0; i < 16; i++)
                    alpha[i] = (UInt8)(((b[i / 2] >> (4 * (i & 1))) & 15) * 17);
            else if (eFormat == D3DFMT_DXT5)
            {
                UInt8 a[8] = {b[0], b[1]};
                for (int i = 2; i < 8; i++)
                    a[i] = (UInt8)(b[0] > b[1] ? ((8 - i) * b[0] + (i - 1) * b[1]) / 7
                                               : i < 6 ? ((6 - i) * b[0] + (i - 1) * b[1]) / 5 : i == 6 ? 0 : 255);
                unsigned __int64 bits = 0;
                for (int i = 0; i < 6; i++)
                    bits |= (unsigned __int64)b[2 + i] << (8 * i);
                for (int i = 0; i < 16; i++)
                    alpha[i] = a[(bits >> (3 * i)) & 7];
            }
            for (int i = 0; i < 16; i++)
            {
                UInt32 x = bx * 4 + (i & 3), y = by * 4 + (i >> 2);
                if (x >= w || y >= h)
                    continue;
                const UInt8* e = pal[(c[4 + (i >> 2)] >> (2 * (i & 3))) & 3];
                UInt8* d = pOut + (y * w + x) * 4;
                d[0] = e[0];
                d[1] = e[1];
                d[2] = e[2];
                d[3] = uiBlock == 16 ? alpha[i] : e[3];
            }
        }
}

static UInt16 Pack565(const int* rgb)
{
    return (UInt16)(((rgb[0] * 31 + 127) / 255) << 11 | ((rgb[1] * 63 + 127) / 255) << 5 | ((rgb[2] * 31 + 127) / 255));
}

// Bounding-box endpoints and the nearest palette entry per texel: a fast compressor's quality.
static void EncodeDXT(D3DFORMAT eFormat, const UInt8* pRGBA, UInt32 w, UInt32 h, UInt8* pDst)
{
    static const int kAlphaIndex[8] = {0, 2, 3, 4, 5, 6, 7, 1};   // hi .. lo in 7 steps -> DXT5 index
    UInt32 uiBlock = eFormat == D3DFMT_DXT1 ? 8 : 16;
    for (UInt32 by = 0; by < (h + 3) / 4; by++)
        for (UInt32 bx = 0; bx < (w + 3) / 4; bx++, pDst += uiBlock)
        {
            UInt8 px[16][4];
            for (int i = 0; i < 16; i++)
            {
                UInt32 x = bx * 4 + (i & 3), y = by * 4 + (i >> 2);
                memcpy(px[i], pRGBA + ((y < h ? y : h - 1) * w + (x < w ? x : w - 1)) * 4, 4);
            }
            UInt8* c = uiBlock == 16 ? pDst + 8 : pDst;
            if (eFormat == D3DFMT_DXT3)
                for (int i = 0; i < 8; i++)
                    pDst[i] = (UInt8)((px[2 * i][3] >> 4) | (px[2 * i + 1][3] >> 4) << 4);
            else if (eFormat == D3DFMT_DXT5)
            {
                int lo = 255, hi = 0;
                for (int i = 0; i < 16; i++)
                {
                    lo = px[i][3] < lo ? px[i][3] : lo;
                    hi = px[i][3] > hi ? px[i][3] : hi;
                }
                pDst[0] = (UInt8)hi;
                pDst[1] = (UInt8)lo;
                unsigned __int64 bits = 0;
                if (hi > lo)
                    for (int i = 0; i < 16; i++)
                        bits |= (unsigned __int64)kAlphaIndex[((hi - px[i][3]) * 7 + (hi - lo) / 2) / (hi - lo)] << (3 * i);
                for (int i = 0; i < 6; i++)
                    pDst[2 + i] = (UInt8)(bits >> (8 * i));
            }
            int lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0};
            for (int i = 0; i < 16; i++)
                for (int k = 0; k < 3; k++)
                {
                    lo[k] = px[i][k] < lo[k] ? px[i][k] : lo[k];
                    hi[k] = px[i][k] > hi[k] ? px[i][k] : hi[k];
                }
            UInt16 c0 = Pack565(hi), c1 = Pack565(lo);
            UInt32 indices = 0;
            if (c0 != c1)
            {
                UInt8 pal[4][4];
                Expand565(c0, pal[0]);
                Expand565(c1, pal[1]);
                for (int k = 0; k < 3; k++)
                {
                    pal[2][k] = (UInt8)((2 * pal[0][k] + pal[1][k]) / 3);
                    pal[3][k] = (UInt8)((pal[0][k] + 2 * pal[1][k]) / 3);
                }
                for (int i = 0; i < 16; i++)
                {
                    int best = 0, bestDist = 0x7FFFFFFF;
                    for (int j = 0; j < 4; j++)
                    {
                        int d = 0;
                        for (int k = 0; k < 3; k++)
                            d += (px[i][k] - pal[j][k]) * (px[i][k] - pal[j][k]);
                        if (d < bestDist)
                        {
                            bestDist = d;
                            best = j;
                        }
                    }
                    indices |= (UInt32)best << (2 * i);
                }
            }
            c[0] = (UInt8)c0;
            c[1] = (UInt8)(c0 >> 8);
            c[2] = (UInt8)c1;
            c[3] = (UInt8)(c1 >> 8);
            memcpy(c + 4, &indices, 4);
        }
}

// Reads a renderer texture back into system memory in a pixel format (8888 or DXT) and wraps the pixels in a new
// source texture.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00480000 XB1.2.1 0x821AA828 PC1.2 0x0047FE20 PC1.1 0x00478B90 PC1.0 0x00478C90 XB1.0 ?.
NiSourceTexture* ConvertTexture(NiRefObject* apTex, const NiPixelFormat& arFormat)
{
    NiRenderer* pRenderer = NiRenderer::GetRenderer();
    NiPixelFormat kFormat(arFormat);
    NiTexture* pTexture = (NiTexture*)apTex;
    if (!pTexture || !pRenderer)
        return 0;
    D3DFORMAT eFormat = (D3DFORMAT)NiDX9PixelFormat::DetermineD3DFormat(kFormat);
    switch (eFormat)
    {
    case D3DFMT_A8B8G8R8:
        eFormat = D3DFMT_A8R8G8B8;
    case D3DFMT_A8R8G8B8:
    case D3DFMT_DXT1:
    case D3DFMT_DXT3:
    case D3DFMT_DXT5:
        break;
    default:
        return 0;
    }
    UInt32 uiWidth = pTexture->GetWidth();
    UInt32 uiHeight = pTexture->GetHeight();
    UInt32 uiLevels = ((NiSourceTexture*)pTexture)->m_spSrcPixelData
        ? ((NiSourceTexture*)pTexture)->m_spSrcPixelData->GetNumMipmapLevels() : 1;
    BS_ASSERT_LINE(uiLevels > 0, "C:\\Projects\\tes4\\TES Shared\\GlobalFunc.cpp", 1175);
    rhi::Texture* pSource =
        (rhi::Texture*)((NiDX9TextureData*)pTexture->GetRendererData())->GetD3DTexture();
    if (!pSource)
        return 0;
    NiPixelData* pData = new NiPixelData(uiWidth, uiHeight, kFormat, uiLevels, 1);
    std::vector<UInt8> kRGBA;
    for (UInt32 i = 0; i < uiLevels; i++)
    {
        rhi::Surface* pFrom = 0;
        D3DSURFACE_DESC kDesc;
        D3DLOCKED_RECT kRect;
        if (pSource->GetSurfaceLevel(i, &pFrom) != D3D_OK || !pFrom)
            break;
        UInt32 w = pData->GetWidth(i), h = pData->GetHeight(i);
        kRGBA.assign(w * h * 4, 0);
        if (pFrom->GetDesc(&kDesc) == D3D_OK && pFrom->LockRect(&kRect, 0, D3DLOCK_READONLY) == D3D_OK)
        {
            DecodeToRGBA(kDesc.Format, (const UInt8*)kRect.pBits, kRect.Pitch, w, h, &kRGBA[0]);
            pFrom->UnlockRect();
        }
        pFrom->Release();
        if (eFormat == D3DFMT_A8R8G8B8)
            memcpy(pData->GetPixels(i), &kRGBA[0], w * h * 4);   // NiPixelData RGBA32 byte order
        else
            EncodeDXT(eFormat, &kRGBA[0], w, h, pData->GetPixels(i));
    }
    NiSourceTexture* pResult = NiSourceTexture::Create(pData, NiSourceTexture::ms_kDefaultPrefs);
    NiSourceTexture::SetUseMipmapping(uiLevels > 1);
    return pResult;
}

// Days per month.

// Cumulative days before each month; follows the days-per-month table.

// Month name settings (defined with the calendar).
extern SettingT<GameSettingCollection>* pGSMonth[12];

// Shared with the copy constructor.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0047D270 XB1.2.1 ? PC1.2 F0x0047D0C0 PC1.1 F0x00475FA0 PC1.0 F0x00476010 XB1.0 ?.
Date& Date::operator=(const Date& aDate)
{
    sDate = aDate.sDate;
    sYear = aDate.sYear;
    return *this;
}

// LineVsRect.

// Where the move from apPos to apNewPos crosses the border of a grid rectangle (x from left to top, y from
// right to bottom); false when the move stays inside or outside.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047E320 XB1.2.1 0x821A9278 PC1.2 0x0047E140 PC1.1 0x00476C70 PC1.0 0x00476D40 XB1.0 ?.
bool LineVsRect(struct tagRECT* aTestRect, float* aStartPt, NiPoint3* aEndPt, NiPoint3* aOutputIntersectPt)
{
    bool bIntersect = false;
    if (aTestRect->left >= aTestRect->right)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\GlobalFunc.cpp", 554);
        return false;
    }
    if (aTestRect->bottom >= aTestRect->top)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\GlobalFunc.cpp", 559);
        return false;
    }
    if (aStartPt[0] < (float)aTestRect->left && aEndPt->x < (float)aTestRect->left)
        return false;
    if (aStartPt[1] < (float)aTestRect->bottom && aEndPt->y < (float)aTestRect->bottom)
        return false;
    if (aStartPt[0] > (float)aTestRect->right && aEndPt->x > (float)aTestRect->right)
        return false;
    if (aStartPt[1] > (float)aTestRect->top && aEndPt->y > (float)aTestRect->top)
        return false;
    if (aStartPt[0] > (float)aTestRect->left && aStartPt[0] < (float)aTestRect->right && aStartPt[1] > (float)aTestRect->bottom
        && aStartPt[1] < (float)aTestRect->top && aEndPt->x > (float)aTestRect->left && aEndPt->x < (float)aTestRect->right
        && aEndPt->y > (float)aTestRect->bottom && aEndPt->y < (float)aTestRect->top)
        return false;
    if (aEndPt->x == aStartPt[0] || aEndPt->y == aStartPt[1])
    {
        if (aEndPt->x == aStartPt[0] && aEndPt->y == aStartPt[1])
        {
            if (aStartPt[0] <= (float)aTestRect->right && aStartPt[0] >= (float)aTestRect->left && aStartPt[1] <= (float)aTestRect->top
                && aStartPt[1] >= (float)aTestRect->bottom)
            {
                bIntersect = true;
                *aOutputIntersectPt = *(NiPoint3*)aStartPt;
            }
        }
        else if (aEndPt->x == aStartPt[0])
        {
            if (aStartPt[0] <= (float)aTestRect->right && aStartPt[0] >= (float)aTestRect->left)
            {
                bIntersect = true;
                if (aStartPt[1] > aEndPt->y)
                    *aOutputIntersectPt = NiPoint3(aStartPt[0], (float)aTestRect->top, 0.0f);
                else
                    *aOutputIntersectPt = NiPoint3(aStartPt[0], (float)aTestRect->bottom, 0.0f);
            }
        }
        else if (aEndPt->y == aStartPt[1])
        {
            if (aStartPt[1] <= (float)aTestRect->top && aStartPt[1] >= (float)aTestRect->bottom)
            {
                bIntersect = true;
                if (aStartPt[0] > aEndPt->x)
                    *aOutputIntersectPt = NiPoint3((float)aTestRect->right, aStartPt[1], 0.0f);
                else
                    *aOutputIntersectPt = NiPoint3((float)aTestRect->left, aStartPt[1], 0.0f);
            }
        }
    }
    else
    {
        SInt32 intersectsFound = 0;
        NiPoint3 intersect1(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 intersect2(FLT_MAX, FLT_MAX, FLT_MAX);
        float slope = (aEndPt->y - aStartPt[1]) / (aEndPt->x - aStartPt[0]);
        float intercept = aEndPt->y - aEndPt->x * slope;
        if (intersectsFound < 2)
        {
            float YatBorder = slope * (float)aTestRect->left + intercept;
            if (YatBorder <= (float)aTestRect->top && YatBorder >= (float)aTestRect->bottom)
            {
                if (!intersectsFound)
                    intersect1 = NiPoint3((float)aTestRect->left, YatBorder, 0.0f);
                else
                    intersect2 = NiPoint3((float)aTestRect->left, YatBorder, 0.0f);
                intersectsFound++;
            }
        }
        if (intersectsFound < 2)
        {
            float XatBorder = ((float)aTestRect->top - intercept) / slope;
            if (XatBorder <= (float)aTestRect->right && XatBorder >= (float)aTestRect->left)
            {
                if (!intersectsFound)
                    intersect1 = NiPoint3(XatBorder, (float)aTestRect->top, 0.0f);
                else
                    intersect2 = NiPoint3(XatBorder, (float)aTestRect->top, 0.0f);
                intersectsFound++;
            }
        }
        if (intersectsFound < 2)
        {
            float YatBorder = slope * (float)aTestRect->right + intercept;
            if (YatBorder <= (float)aTestRect->top && YatBorder >= (float)aTestRect->bottom)
            {
                if (!intersectsFound)
                    intersect1 = NiPoint3((float)aTestRect->right, YatBorder, 0.0f);
                else
                    intersect2 = NiPoint3((float)aTestRect->right, YatBorder, 0.0f);
                intersectsFound++;
            }
        }
        if (intersectsFound < 2)
        {
            float XatBorder = ((float)aTestRect->bottom - intercept) / slope;
            if (XatBorder <= (float)aTestRect->right && XatBorder >= (float)aTestRect->left)
            {
                if (!intersectsFound)
                    intersect1 = NiPoint3(XatBorder, (float)aTestRect->bottom, 0.0f);
                else
                    intersect2 = NiPoint3(XatBorder, (float)aTestRect->bottom, 0.0f);
                intersectsFound++;
            }
        }
        if (intersectsFound)
        {
            bIntersect = true;
            if (intersectsFound == 2)
            {
                if (aStartPt[0] > (float)aTestRect->left && aStartPt[0] < (float)aTestRect->right && aStartPt[1] > (float)aTestRect->bottom
                    && aStartPt[1] < (float)aTestRect->top)
                {
                    NiPoint3 linevect = *aEndPt - *(NiPoint3*)aStartPt;
                    NiPoint3 intersect1vect = intersect1 - *(NiPoint3*)aStartPt;
                    linevect.z = 0.0f;
                    intersect1vect.z = 0.0f;
                    linevect.Unitize();
                    intersect1vect.Unitize();
                    if ((linevect + intersect1vect).Length() > 1.0f)
                        *aOutputIntersectPt = intersect1;
                    else
                        *aOutputIntersectPt = intersect2;
                }
                else if ((intersect1 - *(NiPoint3*)aStartPt).Length() < (intersect2 - *(NiPoint3*)aStartPt).Length())
                    *aOutputIntersectPt = intersect1;
                else
                    *aOutputIntersectPt = intersect2;
            }
            else
                *aOutputIntersectPt = intersect1;
        }
    }
    return bIntersect;
}

// Searches the children of a node for a property.
NiProperty* FindPerPixelLighting_Recurse(NiNode* node);

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 IsPerPixelLightingShaderU(BSShaderProperty* p) { return (SInt32)p->GetShaderPropertyType() >= 5 && (SInt32)p->GetShaderPropertyType() <= 10; }

// Finds the lighting property below a node.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480630 XB1.2.1 0x821AB640 PC1.2 0x00480450 PC1.1 0x00479250 PC1.0 0x00479380 XB1.0 ?.
NiProperty* FindPerPixelLighting(NiNode* apNode)
{
    UInt16 n = apNode->GetArrayCount();
    if (!n)
        return 0;
    for (UInt32 i = n - 1; ; i--)
    {
        NiAVObject* pchild = apNode->GetAt(i);
        if (pchild)
        {
            NiNode* pnode = pchild->IsNode();
            if (pnode)
            {
                NiAVObject* pobj = pnode->GetAt(0);
                if (pobj)
                {
                    BSShaderProperty* property = (BSShaderProperty*)pobj->GetProperty(NiProperty::SHADE);
                    if (property)
                    {
                        NiProperty* result = IsPerPixelLightingShaderU(property) ? property : 0;
                        if (result)
                            return result;
                    }
                }
            }
        }
        if (i == 0)
            break;
    }
    return FindPerPixelLighting_Recurse(apNode);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480BB0 XB1.2.1 0x821ABFC8 PC1.2 0x004809D0 PC1.1 0x004797C0 PC1.0 0x004798E0 XB1.0 ?.
void GetCollisionObjectCount(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    if ((arData.uDataA[3].i & 1) && apCollision)
    {
        for (const NiRTTI* rtti = reinterpret_cast<NiObject*>(apCollision)->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == &WeaponObject::ms_RTTI)
                return;
        }
    }
    if (arData.uDataA[3].i & 2)
    {
        NiObject* pScene = apCollision->GetTargetObject();
        if (pScene)
        {
            for (const NiRTTI* rtti = pScene->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &BSFadeNode::ms_RTTI)
                    return;
            }
        }
    }
    if ((arData.uDataA[3].i & 2) && apCollision->GetTargetObject() && apCollision->GetTargetObject()->GetName()
        && !strcmp(apCollision->GetTargetObject()->GetName(), "Arrow"))
        return;
    arData.uDataA[0].i++;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480C50 XB1.2.1 0x821AC0E8 PC1.2 0x00480A70 PC1.1 0x00479860 PC1.0 0x00479980 XB1.0 ?.
UInt32 GetCollisionObjectCountInSceneGraph(NiNode* apRoot, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows)
{
    bhkWorld::ObjectRecData recData;
    recData.eAction = bhkWorld::OA_TOTAL;
    recData.bRecurse = true;
    recData.uDataA[0].i = 0;
    recData.uDataA[3].i = 0;
    if (abIgnoreWeaponBone)
        recData.uDataA[3].i = 1;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectCount);
    return recData.uDataA[0].i;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480CB0 XB1.2.1 0x821AC158 PC1.2 0x00480AD0 PC1.1 0x004798C0 PC1.0 0x004799E0 XB1.0 ?.
void GetCollisionObjectIndex(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    if ((arData.uDataA[3].i & 1) && apCollision)
    {
        for (const NiRTTI* rtti = reinterpret_cast<NiObject*>(apCollision)->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == &WeaponObject::ms_RTTI)
                return;
        }
    }
    if (arData.uDataA[3].i & 2)
    {
        NiObject* pScene = apCollision->GetTargetObject();
        if (pScene)
        {
            for (const NiRTTI* rtti = pScene->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &BSFadeNode::ms_RTTI)
                    return;
            }
        }
    }
    if ((arData.uDataA[3].i & 2) && apCollision->GetTargetObject() && apCollision->GetTargetObject()->GetName()
        && !strcmp(apCollision->GetTargetObject()->GetName(), "Arrow"))
        return;
    if (apCollision == arData.uDataA[1].p)
        arData.uDataA[2].i = arData.uDataA[0].i;
    arData.uDataA[0].i++;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480D60 XB1.2.1 ? PC1.2 0x00480B80 PC1.1 0x00479970 PC1.0 0x00479A90 XB1.0 ?.
SInt32 GetCollisionObjectIndexInSceneGraph(NiNode* apRoot, NiCollisionObject* apCollision, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows)
{
    bhkWorld::ObjectRecData recData;
    recData.eAction = bhkWorld::OA_TOTAL;
    recData.bRecurse = true;
    recData.uDataA[0].i = 0;
    recData.uDataA[1].p = apCollision;
    recData.uDataA[2].i = 0xFFFFFFFF;
    recData.uDataA[3].i = 0;
    if (abIgnoreWeaponBone)
        recData.uDataA[3].i = 1;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectIndex);
    if ((recData.uDataA[2].i) == -1)
        return -1;
    return (recData.uDataA[2].i);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480DE0 XB1.2.1 0x821AC290 PC1.2 0x00480C00 PC1.1 0x004799F0 PC1.0 0x00479B10 XB1.0 ?.
void GetCollisionObjectByIndex(bhkNiCollisionObject* apCollision, bhkWorld::ObjectRecData& arData)
{
    if ((arData.uDataA[3].i & 1) && apCollision)
    {
        for (const NiRTTI* rtti = reinterpret_cast<NiObject*>(apCollision)->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == &WeaponObject::ms_RTTI)
                return;
        }
    }
    if (arData.uDataA[3].i & 2)
    {
        NiObject* pScene = apCollision->GetTargetObject();
        if (pScene)
        {
            for (const NiRTTI* rtti = pScene->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
            {
                if (rtti == &BSFadeNode::ms_RTTI)
                    return;
            }
        }
    }
    if ((arData.uDataA[3].i & 2) && apCollision->GetTargetObject() && apCollision->GetTargetObject()->GetName()
        && !strcmp(apCollision->GetTargetObject()->GetName(), "Arrow"))
        return;
    UInt32 uiCount = arData.uDataA[0].i;
    if (uiCount == arData.uDataA[2].i)
        arData.uDataA[1].p = apCollision;
    arData.uDataA[0].i = uiCount + 1;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480F00 XB1.2.1 0x821AC3C0 PC1.2 0x00480D20 PC1.1 0x00479B10 PC1.0 0x00479C30 XB1.0 ?.
UInt32 GetGeometryCountInSceneGraph(NiAVObject* apRoot, bool abIgnoreDecals, bool abRestrictToBlocks)
{
    int icount = 0;
    if (apRoot)
    {
        if (apRoot->IsTriBasedGeom())
        {
            bool passes = true;
            if (abIgnoreDecals)
            {
                const char* name = apRoot->GetName();
                if (!name || !strncmp(name, "Decal", 5))
                    passes = false;
            }
            if (passes && abRestrictToBlocks && strncmp(apRoot->GetName(), "Block (", 7))
                passes = false;
            if (passes)
                icount = 1;
        }
        else
        {
            NiNode* pnode = apRoot->IsNode();
            if (pnode)
            {
                for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
                    icount += GetGeometryCountInSceneGraph(pnode->GetAt(i), abIgnoreDecals, abRestrictToBlocks);
            }
        }
    }
    return icount;
}

// Counts the geometries before a geometry of a scene graph.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480FD0 XB1.2.1 0x821AC4E0 PC1.2 0x00480DF0 PC1.1 0x00479BE0 PC1.0 0x00479D00 XB1.0 ?.
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject* apRoot, NiAVObject* apObject, SInt32* ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks)
{
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;
    if (apRoot->IsTriBasedGeom())
    {
        if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5)))
            && (!abRestrictToBlocks || !strncmp(apRoot->GetName(), "Block (", 7)))
            ++*ariIndex;
    }
    NiNode* pnode = apRoot->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            bool bresult = RecurseAndGetGeometryIndexInSceneGraph(pnode->GetAt(i), apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks);
            if (bresult)
                return bresult;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004810A0 XB1.2.1 ? PC1.2 0x00480EC0 PC1.1 0x00479CB0 PC1.0 0x00479DD0 XB1.0 ?.
SInt32 GetGeometryIndexInSceneGraph(NiAVObject* apRoot, NiAVObject* apObject, bool abIgnoreDecals, bool abRestrictToBlocks)
{
    SInt32 iindex = 0;
    if (RecurseAndGetGeometryIndexInSceneGraph(apRoot, apObject, &iindex, abIgnoreDecals, abRestrictToBlocks))
        return iindex;
    return -1;
}

// Finds the geometry at an index of a scene graph, counting down the index.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00481250 XB1.2.1 0x821AC7E0 PC1.2 0x00481070 PC1.1 0x00479E50 PC1.0 0x00479FA0 XB1.0 ?.
NiAVObject* RecurseAndGetGeometryByIndexInSceneGraph(NiAVObject* apRoot, SInt32* ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks)
{
    if (!apRoot)
        return 0;
    if (apRoot->IsTriBasedGeom())
    {
        if ((!abIgnoreDecals || (apRoot->GetName() && strncmp(apRoot->GetName(), "Decal", 5)))
            && (!abRestrictToBlocks || !strncmp(apRoot->GetName(), "Block (", 7)))
        {
            if (!*ariIndex)
                return apRoot;
            --*ariIndex;
        }
    }
    NiNode* pnode = apRoot->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* presult = RecurseAndGetGeometryByIndexInSceneGraph(pnode->GetAt(i), ariIndex, abIgnoreDecals, abRestrictToBlocks);
            if (presult)
                return presult;
        }
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00481320 XB1.2.1 ? PC1.2 0x00481140 PC1.1 0x00479F20 PC1.0 0x0047A070 XB1.0 ?.
NiAVObject* GetGeometryByIndexInSceneGraph(NiAVObject* apRoot, SInt32 aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks)
{
    if (aiIndex == -1)
        return 0;
    SInt32 iindex = aiIndex;
    return RecurseAndGetGeometryByIndexInSceneGraph(apRoot, &iindex, abIgnoreDecals, abRestrictToBlocks);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481350 XB1.2.1 0x821AC918 PC1.2 0x00481170 PC1.1 0x00479F50 PC1.0 0x0047A0A0 XB1.0 ?.
void RecursivelyRemoveAllDecals(NiAVObject* apRoot)
{
    if (!apRoot)
        return;
    if (apRoot->IsTriBasedGeom())
    {
        BSShaderProperty* property = (BSShaderProperty*)apRoot->GetProperty(NiProperty::SHADE);
        if (!property)
            return;
        SInt32 lit = (SInt32)property->GetShaderPropertyType() >= 1 && (SInt32)property->GetShaderPropertyType() <= 10;
        BSShaderLightingProperty* shader = lit ? (BSShaderLightingProperty*)property : 0;
        if (!shader)
            return;
        property->GetShaderPropertyType();
        g_processManager.RemoveTempEffectsForShaderLightingProperty(shader);
        return;
    }
    NiNode* pnode = apRoot->IsNode();
    if (!pnode)
        return;
    for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        RecursivelyRemoveAllDecals(pnode->GetAt(i));
}

// Builds the dirty-flags/property setup of a distant tree node.
typedef UInt32 (*PrepareObjectCallback)(NiAVObject* apObject);

// Preloads the test sphere model and updates its property state.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004814C0 XB1.2.1 0x821ACB38 PC1.2 0x004812E0 PC1.1 0x0047A0C0 PC1.0 0x0047A210 XB1.0 ?.
void LoadBoundingSpehereTestGeometry()
{
    BSShaderAccumulator* pResult = BSShaderManager::GetAccumulator();
    if (!pResult || pResult->spBoundTestGeometry)
        return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the sphere is loaded through the model loader instead of a local model.
    if (!FileFinder::pFinder)
        return;
    if (!FileFinder::pFinder->Exist("Meshes\\TestSphere.NIF", 0, 0))
        return;
    Model kModel("Meshes\\TestSphere.NIF", true);
    NiNode* pRoot = kModel.GetModel();
#else
    if (!pModelLoader || !FileFinder::pFinder)
        return;
    if (!FileFinder::pFinder->Exist("Meshes\\TestSphere.NIF", 0, 0, 0xFFFFFFFF))
        return;
    NiNode* pRoot = pModelLoader->LoadFile("Meshes\\TestSphere.NIF", false, NiBSLODNode::LOD_MULT_NONE, 1);
#endif
    if (pRoot)
    {
        NiAVObject* pChild = pRoot->GetAt(0);
        while (pChild)
        {
            NiNode* pNode = pChild->IsNode();
            NiAVObject* pNext = pNode ? pNode->GetAt(0) : 0;
            pChild = pNext;
        }
        pRoot->UpdateProperties();
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047E190 XB1.2.1 ? PC1.2 0x0047DFB0 PC1.1 0x00476AE0 PC1.0 0x00476BB0 XB1.0 ?.
const char* FormIDToString(UInt8 acFormID)
{
    int oType = FormIDToObjectType(acFormID);
    if (oType >= 0)
        return objectLabel[oType];
    switch (acFormID)
    {
    case 0x09:
        return formString[0];
    case 0x05:
        return formString[1];
    case 0x11:
        return formString[2];
    case 0x0D:
        return formString[3];
    case 0x39:
        return formString[4];
    case 0x30:
        return formString[5];
    case 0x06:
        return formString[6];
    case 0x0A:
        return formString[7];
    case 0x04:
        return formString[8];
    case 0x2F:
        return formString[9];
    case 0x03:
        return formString[10];
    case 0x0C:
        return formString[11];
    case 0x35:
        return formString[12];
    case 0x2E:
        return formString[13];
    case 0x2D:
        return formString[14];
    case 0x0B:
        return formString[15];
    case 0x3B:
        return formString[16];
    case 0x07:
        return formString[17];
    case 0x08:
        return formString[18];
    case 0x31:
        return formString[19];
    case 0x3C:
        return formString[20];
    case 0x3D:
        return formString[21];
    default:
        if (acFormID >= 0x45)
        {
            Warning("Invalid FormID sent to FormIDToString().\r\n", formEnumString[acFormID].pFormString);
            acFormID = 0;
        }
        return formEnumString[acFormID].pFormString;
    }
}

// Length of a named sequence's text key.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480B00 XB1.2.1 0x821ABED0 PC1.2 0x00480920 PC1.1 0x00479710 PC1.0 0x00479840 XB1.0 ?.
float FindTimeForNoteKey(NiNode* pObject, const char* pcSequenceName, const char* pcKeyName)
{
    if (!pObject)
        return 0.0f;
    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(&NiControllerManager::ms_RTTI, pObject->GetControllers());
    if (pmanager)
    {
#if OBLIVION_VERSION < OBLIVION_1_1_425
        NiControllerSequence* value = pmanager->GetSequenceByName(pcSequenceName);
        if (value)
#else
        NiControllerSequence* value;
        if (pmanager->m_kStringMap.GetAt(pcSequenceName, value) && value)
#endif
        {
            NiTextKeyExtraData* ptext = ((NiControllerSequence*)value)->GetTextKeys();
            UInt32 inumKeys;
            NiTextKey* pkeys = ptext->GetKeys(inumKeys);
            size_t isearchKeyLength = strlen(pcKeyName);
            if (isearchKeyLength)
            {
                for (UInt32 i = 0; i < inumKeys; i++)
                {
                    const char* pkeyText = pkeys[i].GetText();
                    if (pkeyText && !_strnicmp(pkeyText, pcKeyName, isearchKeyLength))
                        return pkeys[i].GetTime();
                }
            }
        }
    }
    return 0.0f;
}

// FUNCTION PC1.2.1 0x0047DD90 XB1.2.1 0x821AD470 PC1.2 0x0047DBC0 PC1.1 0x00476450 PC1.0 0x00476530 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D550 XB1.2.1 0x821A90F8 PC1.2 0x0047D380 PC1.1 0x00476630 PC1.0 0x00476700 XB1.0 ?.
int IsAnInteger(const char* str)
{
    SInt32 len = strlen(str);
    if (len != 0)
    {
        char cFirst = str[0];
        if ((cFirst >= '0' && cFirst <= '9') || cFirst == '-')
        {
            if (len != 1 || cFirst != '-')
            {
                SInt32 i = 1;
                for (; i < len; i++)
                {
                    char digit = str[i];
                    if (digit < '0' || digit > '9')
                        return false;
                }
                return true;
            }
        }
    }
    return false;
}

// Whether a string is a decimal number with at most one point.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D5B0 XB1.2.1 0x821A9198 PC1.2 0x0047D3E0 PC1.1 0x00476690 PC1.0 0x00476760 XB1.0 ?.
BOOL IsAFloat(const char* str)
{
    SInt32 len = strlen(str);
    char dot = 0;
    if (!len)
        return FALSE;
    char ch = str[0];
    if ((ch < '0' || ch > '9') && ch != '-' && ch != '.')
        return FALSE;
    if (len == 1)
    {
        if (ch == '-' || ch == '.')
            return FALSE;
    }
    else if (ch == '.')
        dot = 1;
    for (SInt32 i = 1; i < len; i++)
    {
        ch = str[i];
        if ((ch < '0' || ch > '9') && (ch != '.' || dot))
            return FALSE;
        if (ch == '.')
            dot = 1;
    }
    return TRUE;
}

// Whether two points are within a distance on every axis.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D810 XB1.2.1 0x821AB470 PC1.2 0x0047D640 PC1.1 0x00478010 PC1.0 0x00478110 XB1.0 ?.
bool CloseEnough(const NiPoint3* apt1, const NiPoint3* apt2, float afDelta)
{
    if (NiAbs(apt1->x - apt2->x) >= afDelta)
        return false;
    if (NiAbs(apt1->y - apt2->y) >= afDelta)
        return false;
    if (NiAbs(apt1->z - apt2->z) >= afDelta)
        return false;
    return true;
}

#ifndef XENON
// PC only: the Xbox has no user name or network-drive check.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F670 XB1.2.1 - PC1.2 0x0047F490 PC1.1 0x00477F90 PC1.0 0x00478090 XB1.0 -.
void DontRunFromTheNetwork(const char* apAppName)
{
    char message[0x104];
    DWORD size = 0x104;
    if (GetUserNameA(computerName, &size))
    {
        SendInitFlowMessage("%s", apAppName);
        sprintf(message, "Computer Name: %s", computerName);
        SendInitFlowMessage(message);
    }
}
#endif

// Which side of a plane a direction points to.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F6F0 XB1.2.1 ? PC1.2 0x0047F510 PC1.1 0x004780A0 PC1.0 0x004781A0 XB1.0 ?.
SInt32 LengthCheck(const NiPoint3* aVector, float afCompLength)
{
    float fsqrlen = aVector->x * aVector->x + aVector->y * aVector->y + aVector->z * aVector->z;
    float fsqrcomp = afCompLength * afCompLength;
    if (fsqrlen < fsqrcomp)
        return -1;
    return fsqrlen > fsqrcomp;
}

// Random integer from 0 to aiMax.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047E020 XB1.2.1 ? PC1.2 0x0047DE40 PC1.1 0x004767C0 PC1.0 0x00476890 XB1.0 ?.
int RandomInt(int aiMax)
{
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return rand() * aiMax / 32767;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480770 XB1.2.1 0x821AB848 PC1.2 0x00480590 PC1.1 0x00479380 PC1.0 0x004794B0 XB1.0 ?.
bool RemoveScabard(NiNode* apNode)
{
    while (apNode)
    {
        UInt32 n = 0;
        for (;; n++)
        {
            if (n >= apNode->GetArrayCount())
                return false;
            NiAVObject* pobj = apNode->GetAt(n);
            if (!pobj)
                continue;
            const char* pname = pobj->GetName();
            if (!pname)
                continue;
            if (!_stricmp(pname, "Scb"))
            {
                apNode->DetachChildAt(n);
                return true;
            }
            if (!_strnicmp(pname, "FadeNode ", 9))
            {
                apNode = pobj->IsNode();
                break;
            }
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480820 XB1.2.1 0x821AB950 PC1.2 0x00480640 PC1.1 0x00479430 PC1.0 0x00479560 XB1.0 ?.
bool HasMorpherController(NiAVObject* apObj)
{
    if (!apObj)
        return false;
    if (apObj->GetController(&NiGeomMorpherController::ms_RTTI))
        return true;
    NiNode* pnode = apObj->IsNode();
    if (pnode)
    {
        for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
        {
            NiAVObject* pobj = pnode->GetAt(n);
            if (HasMorpherController(pobj))
                return true;
        }
    }
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004808A0 XB1.2.1 0x821ABA08 PC1.2 0x004806C0 PC1.1 0x004794A0 PC1.0 0x004795D0 XB1.0 ?.
bool HasParticleSystem(NiAVObject* apObj)
{
    if (!apObj)
        return false;
    if (apObj->IsKindOf(&NiParticleSystem::ms_RTTI))
        return true;
    NiNode* pnode = apObj->IsNode();
    if (pnode)
    {
        for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
        {
            NiAVObject* pobj = pnode->GetAt(n);
            if (HasParticleSystem(pobj))
                return true;
        }
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481410 XB1.2.1 0x821ACA40 PC1.2 0x00481230 PC1.1 0x0047A010 PC1.0 0x0047A160 XB1.0 ?.
void SetReferenceIDOnScenegraph(NiNode* apObject, UInt32 auiID)
{
    NiAVObject* pObject = (NiAVObject*)apObject;
    if (!pObject)
        return;
    if (pObject->IsGeometry())
    {
        BSShaderProperty* pProperty = (BSShaderProperty*)pObject->GetProperty(NiProperty::SHADE);
        UInt32 n;
        if (pProperty && (SInt32)pProperty->GetShaderPropertyType() >= 1 && (SInt32)pProperty->GetShaderPropertyType() <= 10)
            n = 1;
        else
            n = 0;
        BSShaderLightingProperty* pLit = n ? (BSShaderLightingProperty*)pProperty : 0;
        if (pLit)
            pLit->uiReferenceID = auiID;
    }
    else
    {
        NiNode* pnode = pObject->IsNode();
        if (pnode)
        {
            for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
                SetReferenceIDOnScenegraph((NiNode*)pnode->GetAt(i), auiID);
        }
    }
}

namespace SkillLevel { Value GetSkillLevel(SInt32 value); }

#include "TESShared/BSTimer.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "Oblivion/Interface/Menus/LoadingMenu.h"

// GLOBAL PC1.2.1 0x00B06870 XB1.2.1 ? PC1.2 0x00B06870 PC1.1 0x00AC83A8 PC1.0 0x00AB2DA8 XB1.0 ?. Name src: OR PDB
const char* formString[22] = { "Race", "Class", "Birthsign", "Script", "Dialogue Topic", "Cell", "Faction", "Sound", "Global", "Region", "Game Setting", "Magic Effect", "World Space", "Climate", "Weather", "Skill", "Quest", "Hair", "Eyes", "Reference", "Idle Animation", "AI Package" };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047E060 XB1.2.1 ? PC1.2 0x0047DE80 PC1.1 0x00476800 PC1.0 0x004768D0 XB1.0 ?.
float RandomFloat(float afMin, float afMax)
{
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return afMin + rand() * (afMax - afMin) / 32767.0f;
}

#ifdef XENON  // the Xbox scales the Mersenne Twister draw;
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A4228 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
float RandomFloat0To1()
{
    return (float)(UInt32)Random(0xFFFFFFFF) * 2.3283064e-10f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
float RandomFloat(float afMax)
{
    return RandomFloat0To1() * afMax;
}

#else
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047E0B0 XB1.2.1 - PC1.2 0x0047DED0 PC1.1 0x00476850 PC1.0 0x00476920 XB1.0 -.
float RandomFloat(float afMax)
{
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return rand() * afMax / 32767.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047E0F0 XB1.2.1 - PC1.2 0x0047DF10 PC1.1 0x00476890 PC1.0 0x00476960 XB1.0 -.
float RandomFloat0To1()
{
    float min = 0.0f;
    float max = 1.0f;
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return min + rand() * (max - min) / 32767.0f;
}

#endif

// Random value between -1 and 1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047E140 XB1.2.1 ? PC1.2 0x0047DF60 PC1.1 0x004768D0 PC1.0 0x004769A0 XB1.0 ?.
float RandomFloatNeg1To1()
{
    float min = -1.0f;
    float max = 1.0f;
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return min + rand() * (max - min) / 32767.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F7B0 XB1.2.1 0x821ABD78 PC1.2 0x0047F5D0 PC1.1 0x00478150 PC1.0 0x00478250 XB1.0 ?.
bool NodeInFrustum(NiNode* apNode, NiCamera* apCamera)
{
    if (!apNode || !apCamera)
        return false;
    // GLOBAL PC1.2.1 0x00B069C4 XB1.2.1 ? PC1.2 0x00B069C4 PC1.1 0x00AC8498 PC1.0 0x00AB2E98 XB1.0 ?. Name src: inferred
    static UInt32 g_uiFrustumPlanesTime = 0xFFFFFFFF;
    static NiFrustumPlanes cullPlanes;
    if (g_uiFrustumPlanesTime != appTimer.GetTime())
    {
        cullPlanes.Set(*apCamera);
        g_uiFrustumPlanesTime = appTimer.GetTime();
    }
    NiBound objBounds = apNode->GetWorldBound();
    for (UInt32 uiplane = 0; uiplane < 6; uiplane++)
    {
        NiPlane plane = cullPlanes.GetPlane(uiplane);
        if (objBounds.WhichSide(plane) == 2)
            return false;
    }
    return true;
}

// Declarations of code that stayed in its original file.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);

class NiAVObject;
class TESObjectREFR;

NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Builds a box of the given extents in a colour.

// Creates the debug geometry of a path grid point.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047FD30 XB1.2.1 0x821A99E0 PC1.2 0x0047FB50 PC1.1 0x00478870 PC1.0 0x00478970 XB1.0 ?.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor)
{
    NiPoint3* pverts = (NiPoint3*)FormHeap_Allocate(6 * sizeof(NiPoint3));
    { NiPoint3 point(0.0f, 0.0f, afDrawSize * 1.4142135381698608f); pverts[0] = point; }
    { NiPoint3 point(-afDrawSize, afDrawSize, 0.0f); pverts[1] = point; }
    { NiPoint3 point(afDrawSize, afDrawSize, 0.0f); pverts[2] = point; }
    { NiPoint3 point(afDrawSize, -afDrawSize, 0.0f); pverts[3] = point; }
    { NiPoint3 point(-afDrawSize, -afDrawSize, 0.0f); pverts[4] = point; }
    { NiPoint3 point(0.0f, 0.0f, -afDrawSize * 1.4142135381698608f); pverts[5] = point; }
    NiColorA* pcolors = new NiColorA[6];
    for (int i = 0; i < 6; i++)
        pcolors[i] = aColor;
    UInt16* ptrilist = (UInt16*)FormHeap_Allocate(24 * sizeof(UInt16));
    ptrilist[0] = 0;
    ptrilist[1] = 2;
    ptrilist[2] = 1;
    ptrilist[3] = 0;
    ptrilist[4] = 3;
    ptrilist[5] = 2;
    ptrilist[6] = 0;
    ptrilist[7] = 4;
    ptrilist[8] = 3;
    ptrilist[9] = 0;
    ptrilist[10] = 1;
    ptrilist[11] = 4;
    ptrilist[12] = 1;
    ptrilist[13] = 2;
    ptrilist[14] = 5;
    ptrilist[15] = 2;
    ptrilist[16] = 3;
    ptrilist[17] = 5;
    ptrilist[18] = 3;
    ptrilist[19] = 4;
    ptrilist[20] = 5;
    ptrilist[21] = 4;
    ptrilist[22] = 1;
    ptrilist[23] = 5;
    NiTriShape* ptri = new NiTriShape(6, pverts, 0, pcolors, 0, 0, NiGeometryData::NBT_METHOD_NONE, 8, ptrilist);
    return ptri;
}

// Highest blend priority animating a node under the root.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F750 XB1.2.1 ? PC1.2 0x0047F570 PC1.1 0x00478100 PC1.0 0x00478200 XB1.0 ?.
SInt32 GetHighestPriority(NiObjectNET* apRoot, NiAVObject* apObj)
{
    if (!apRoot || !apObj)
        return 0;
    NiMultiTargetTransformController* pmultiTarget =
        (NiMultiTargetTransformController*)apRoot->GetController(&NiMultiTargetTransformController::ms_RTTI);
    if (!pmultiTarget)
        return 0;
    UInt16 usIndex = pmultiTarget->GetInterpolatorTargetIndex(apObj);
    if (usIndex == NiInterpController::INVALID_INDEX)
        return 0;
    return pmultiTarget->GetBlendInterpolator(usIndex)->GetHighestPriority();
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
extern SettingT<GameSettingCollection> fWeatherTransMax;
extern SettingT<GameSettingCollection> fWeatherTransMin;
extern SettingT<GameSettingCollection> fWeatherTransAccel;


// Declarations of code that stayed in its original file.
bool PickDistanceRecursive(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject);
__declspec(noreturn) void ThrowVectorLengthError();

// Out of line in every version (21 call sites in 1.0 and 1.2).
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047FAC0 XB1.2.1 0x821AD348 PC1.2 0x0047F8E0 PC1.1 0x00478610 PC1.0 0x004786B0 XB1.0 ?.
bhkCollisionObject* bhkCollisionObject::GetbhkCollisionObject(NiAVObject* apObject)
{
    NiCollisionObject* pc = apObject->GetCollisionObject();
    if (!pc)
        return 0;
    return NiIsKindOf(bhkCollisionObject, pc) ? (bhkCollisionObject*)pc : 0;
}

// Picks every leaf under an object whose world bound is within a radius of the pick origin.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047FBD0 XB1.2.1 0x821A9848 PC1.2 0x0047F9F0 PC1.1 0x00478720 PC1.0 0x00478820 XB1.0 ?.
bool PickDistanceRecursive(NiPick* apPick, NiPoint3* aOrigin, NiPoint3* aDir, float afDistance, NiAVObject* apTarget)
{
    bool bResult = false;
    if (apPick && apTarget)
    {
        if (!apPick->GetObserveAppCullFlag() || !apTarget->GetAppCulled())
        {
            NiBound targetbound = apTarget->GetWorldBound();
            NiPoint3 kDelta = targetbound.m_kCenter - *aOrigin;
            float fDistance = NiSqrt(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z);
            if (fDistance < targetbound.m_fRadius + afDistance)
            {
                NiNode* pNode = apTarget->IsNode();
                if (pNode)
                {
                    int iCount = pNode->GetArrayCount();
                    for (int i = 0; i < iCount; i++)
                    {
                        if (PickDistanceRecursive(apPick, aOrigin, aDir, afDistance, pNode->GetAt(i)))
                            bResult = true;
                    }
                }
                else
                {
                    apPick->SetTarget(apTarget);
                    if (apPick->PickObjects(*aOrigin, *aDir, true))
                        bResult = true;
                }
            }
        }
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F1A0 XB1.2.1 0x821AA630 PC1.2 0x0047EFC0 PC1.1 0x00477AB0 PC1.0 0x00477BA0 XB1.0 ?.
NiAVObject* MakeRectangle(float afDrawSize, NiColorA* aColor)
{
    NiPoint3* plineverts = (NiPoint3*)FormHeap_Allocate(sizeof(NiPoint3) * 4);
    NiColorA* plineclrs = new NiColorA[4];
    bool* plineconn = (bool*)FormHeap_Allocate(4);
    float fNeg = -afDrawSize;
    { NiPoint3 point(fNeg, fNeg, 0.0f); plineverts[0] = point; }
    { NiPoint3 point(fNeg, afDrawSize, 0.0f); plineverts[1] = point; }
    { NiPoint3 point(afDrawSize, afDrawSize, 0.0f); plineverts[2] = point; }
    { NiPoint3 point(afDrawSize, fNeg, 0.0f); plineverts[3] = point; }
    for (int i = 0; i < 4; i++)
    {
        plineclrs[i] = *aColor;
        plineconn[i] = true;
    }
    NiLines* plines = new NiLines(4, plineverts, plineclrs, 0, 0, NiGeometryData::NBT_METHOD_NONE, (UInt8*)plineconn);
    return plines;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0047F590 XB1.2.1 0x821AAB38 PC1.2 0x0047F3B0 PC1.1 0x00477EA0 PC1.0 0x00477F90 XB1.0 ?.
void TintUncompressedPixelDataByMipMap(NiPixelData* apData)
{
    if (!apData)
        return;
    UInt32 uiLevels = apData->GetNumMipmapLevels();
    BS_ASSERT_LINE(uiLevels > 0, "C:\\Projects\\tes4\\TES Shared\\GlobalFunc.cpp", 1544);
    for (UInt32 uiLevel = 1; uiLevel < uiLevels; uiLevel++)
    {
        UInt32 uiPixels = apData->m_puiWidth[uiLevel];
        UInt32 uiRows = apData->m_puiHeight[uiLevel];
        UInt8* pBase = apData->m_puiOffsetInBytes[uiLevel] + apData->m_pucPixels;
        UInt32 rowStride = uiPixels * 4;
        for (UInt32 uiRow = 0; uiRow < uiRows; uiRow++)
        {
            UInt32 uiOffset = uiRow * rowStride;
            for (UInt32 uiPixel = 0; uiPixel < uiPixels; uiPixel++)
            {
                switch (uiLevel - 1)
                {
                case 0: pBase[uiOffset] = 0xFF; break;
                case 1: pBase[uiOffset + 1] = 0xFF; break;
                case 2: pBase[uiOffset + 2] = 0xFF; break;
                case 3: pBase[uiOffset + 1] = 0xFF; pBase[uiOffset] = 0xFF; break;
                case 4: pBase[uiOffset + 1] = 0xFF; pBase[uiOffset + 2] = 0xFF; break;
                case 5: pBase[uiOffset + 2] = 0xFF; pBase[uiOffset] = 0xFF; break;
                default: break;
                }
                uiOffset += 4;
            }
        }
    }
    apData->MarkAsChanged();
}

// Copies a rendered texture into a new source texture through a system memory surface (RGBA32, or RGB24 with the
// alpha dropped).
#ifndef XENON
// PC only: the Xbox D3D device has no offscreen plain surfaces or render target readback.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047F340 XB1.2.1 - PC1.2 0x0047F160 PC1.1 0x00477C60 PC1.0 0x00477D50 XB1.0 -.
NiSourceTexture* CopyRenderedTexture(NiTexture* apTexture, NiDX9Renderer* apRenderer, bool abAlpha)
{
    rhi::Surface* pOffscreen = 0;
    rhi::Surface* pSurface = 0;
    NiPixelFormat kFormat(abAlpha ? NiPixelFormat::RGBA32 : NiPixelFormat::RGB24);
    if (!apTexture || !apRenderer)
        return 0;
    NiDX9TextureData* pData = (NiDX9TextureData*)apTexture->GetRendererData();
    rhi::Device* pDevice = apRenderer->GetD3DDevice();
    UInt32 uiWidth = pData->GetWidth();
    UInt32 uiHeight = pData->GetHeight();
    if (!pDevice || !uiWidth || !uiHeight)
        return 0;
    rhi::Texture* pD3DTexture = (rhi::Texture*)((NiDX9TextureData*)pData->GetAsRenderedTexture())->GetD3DTexture();
    pD3DTexture->GetSurfaceLevel(0, &pSurface);
    D3DSURFACE_DESC kDesc;
    pD3DTexture->GetLevelDesc(0, &kDesc);
    pDevice->CreateOffscreenPlainSurface(uiWidth, uiHeight, kDesc.Format, D3DPOOL_SYSTEMMEM, &pOffscreen, 0);
    pDevice->GetRenderTargetData(pSurface, pOffscreen);
    D3DLOCKED_RECT kLocked;
    pOffscreen->LockRect(&kLocked, 0, 0);
    NiPixelData* pPixels = new NiPixelData(uiWidth, uiHeight, kFormat, 1, 1);
    UInt16 usRow = (UInt16)(kLocked.Pitch / 4);
    UInt8* pSrc = (UInt8*)kLocked.pBits;
    UInt8* pDest = pPixels->GetPixels(0, 0);
    if (abAlpha)
        memcpy(pDest, pSrc, usRow * uiHeight * 4);
    else
    {
        for (UInt32 y = 0; y < uiHeight; y++)
        {
            for (int x = 0; x < usRow; x++)
            {
                pDest[x * 3 + 0] = pSrc[x * 4 + 0];
                pDest[x * 3 + 1] = pSrc[x * 4 + 1];
                pDest[x * 3 + 2] = pSrc[x * 4 + 2];
            }
            pDest += usRow * 3;
            pSrc += usRow * 4;
        }
    }
    pOffscreen->UnlockRect();
    pOffscreen->Release();
    pSurface->Release();
    NiSourceTexture* pResult = NiSourceTexture::Create(pPixels, NiSourceTexture::ms_kDefaultPrefs);
    NiSourceTexture::SetUseMipmapping(false);
    return pResult;
}
#endif

// Random roll against a chance.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047FB70 XB1.2.1 ? PC1.2 0x0047F990 PC1.1 0x004786D0 PC1.0 0x004787D0 XB1.0 ?.
bool RandomBool(float afPercentTrue)
{
    float fRoll = RandomFloat0To1();
    return fRoll <= afPercentTrue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047EA60 XB1.2.1 0x821A9D78 PC1.2 0x0047E880 PC1.1 0x00477310 PC1.0 0x00477400 XB1.0 ?.
NiTriShape* MakeTriBox(float afDrawSizeX, float afDrawSizeY, float afDrawSizeZ, const NiColorA& aColor)
{
    afDrawSizeX *= 0.5f;
    afDrawSizeY *= 0.5f;
    afDrawSizeZ *= 0.5f;
    NiPoint3* pverts = (NiPoint3*)FormHeap_Allocate(8 * sizeof(NiPoint3));
    { NiPoint3 point(-afDrawSizeX, afDrawSizeY, afDrawSizeZ); pverts[0] = point; }
    { NiPoint3 point(afDrawSizeX, afDrawSizeY, afDrawSizeZ); pverts[1] = point; }
    { NiPoint3 point(afDrawSizeX, -afDrawSizeY, afDrawSizeZ); pverts[2] = point; }
    { NiPoint3 point(-afDrawSizeX, -afDrawSizeY, afDrawSizeZ); pverts[3] = point; }
    { NiPoint3 point(-afDrawSizeX, afDrawSizeY, -afDrawSizeZ); pverts[4] = point; }
    { NiPoint3 point(afDrawSizeX, afDrawSizeY, -afDrawSizeZ); pverts[5] = point; }
    { NiPoint3 point(afDrawSizeX, -afDrawSizeY, -afDrawSizeZ); pverts[6] = point; }
    { NiPoint3 point(-afDrawSizeX, -afDrawSizeY, -afDrawSizeZ); pverts[7] = point; }
    NiColorA* pcolors = new NiColorA[8];
    for (int i = 0; i < 8; i++)
        pcolors[i] = aColor;
    UInt16* ptrilist = (UInt16*)FormHeap_Allocate(72 * sizeof(UInt16));
    ptrilist[0] = 0;
    ptrilist[1] = 2;
    ptrilist[2] = 1;
    ptrilist[3] = 0;
    ptrilist[4] = 3;
    ptrilist[5] = 2;
    ptrilist[6] = 0;
    ptrilist[7] = 7;
    ptrilist[8] = 3;
    ptrilist[9] = 0;
    ptrilist[10] = 4;
    ptrilist[11] = 7;
    ptrilist[12] = 1;
    ptrilist[13] = 4;
    ptrilist[14] = 0;
    ptrilist[15] = 1;
    ptrilist[16] = 5;
    ptrilist[17] = 4;
    ptrilist[18] = 2;
    ptrilist[19] = 5;
    ptrilist[20] = 1;
    ptrilist[21] = 2;
    ptrilist[22] = 6;
    ptrilist[23] = 5;
    ptrilist[24] = 3;
    ptrilist[25] = 6;
    ptrilist[26] = 2;
    ptrilist[27] = 3;
    ptrilist[28] = 7;
    ptrilist[29] = 6;
    ptrilist[30] = 4;
    ptrilist[31] = 7;
    ptrilist[32] = 6;
    ptrilist[33] = 4;
    ptrilist[34] = 6;
    ptrilist[35] = 5;
    ptrilist[36] = 0;
    ptrilist[37] = 1;
    ptrilist[38] = 2;
    ptrilist[39] = 0;
    ptrilist[40] = 2;
    ptrilist[41] = 3;
    ptrilist[42] = 0;
    ptrilist[43] = 3;
    ptrilist[44] = 7;
    ptrilist[45] = 0;
    ptrilist[46] = 7;
    ptrilist[47] = 4;
    ptrilist[48] = 1;
    ptrilist[49] = 0;
    ptrilist[50] = 4;
    ptrilist[51] = 1;
    ptrilist[52] = 4;
    ptrilist[53] = 5;
    ptrilist[54] = 2;
    ptrilist[55] = 1;
    ptrilist[56] = 5;
    ptrilist[57] = 2;
    ptrilist[58] = 5;
    ptrilist[59] = 6;
    ptrilist[60] = 3;
    ptrilist[61] = 2;
    ptrilist[62] = 6;
    ptrilist[63] = 3;
    ptrilist[64] = 6;
    ptrilist[65] = 7;
    ptrilist[66] = 4;
    ptrilist[67] = 6;
    ptrilist[68] = 7;
    ptrilist[69] = 4;
    ptrilist[70] = 5;
    ptrilist[71] = 6;
    return new NiTriShape(8, pverts, 0, pcolors, 0, 0, NiGeometryData::NBT_METHOD_NONE, 24, ptrilist);
}

// World-space copy of the vertices of a geometry (null when it has none).
// Name src: inferred.
// FUNCTION PC1.2.1 0x004802E0 XB1.2.1 0x821AB168 PC1.2 0x00480100 PC1.1 0x00478EA0 PC1.0 0x00478FD0 XB1.0 ?.
NiPoint3* GetGeometryWorldVertices(NiGeometry* apGeometry)
{
    if (apGeometry)
    {
        if (apGeometry->GetModelData()->GetVertexCount())
        {
            NiPoint3* pWorld = new NiPoint3[apGeometry->GetModelData()->GetVertexCount()];
            NiGeometryData* pData = apGeometry->GetModelData();
            NiProcessorSpecificCode::TransformPoints(pData->GetVertexCount(), (const float*)pData->GetVertices(),
                (float*)pWorld, &apGeometry->GetWorldTransform());
            return pWorld;
        }
    }
    return 0;
}

// Creates a double sided debug triangle with one colour.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047EEF0 XB1.2.1 0x821AA2D8 PC1.2 0x0047ED10 PC1.1 0x00477810 PC1.0 0x00477900 XB1.0 ?.
NiAVObject* MakeTriangle(NiPoint3 aPt1, NiPoint3 aPt2, NiPoint3 aPt3, NiColorA* aColor)
{
    NiPoint3* pverts = (NiPoint3*)FormHeap_Allocate(3 * sizeof(NiPoint3));
    pverts[0] = aPt1;
    pverts[1] = aPt2;
    pverts[2] = aPt3;
    NiColorA* pcolors = new NiColorA[3];
    pcolors[0] = *aColor;
    pcolors[1] = *aColor;
    pcolors[2] = *aColor;
    UInt16* ptrilist = (UInt16*)FormHeap_Allocate(6 * sizeof(UInt16));
    ptrilist[0] = 0;
    ptrilist[1] = 2;
    ptrilist[2] = 1;
    ptrilist[3] = 0;
    ptrilist[4] = 1;
    ptrilist[5] = 2;
    NiTriShape* ptri = new NiTriShape(3, pverts, 0, pcolors, 0, 0, NiGeometryData::NBT_METHOD_NONE, 2, ptrilist);
    return ptri;
}

// Creates a debug line segment between two points with a colour at each end.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F070 XB1.2.1 0x821AA4C0 PC1.2 0x0047EE90 PC1.1 0x00477990 PC1.0 0x00477A80 XB1.0 ?.
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor)
{
    NiPoint3* pverts = (NiPoint3*)FormHeap_Allocate(2 * sizeof(NiPoint3));
    pverts[0] = aStart;
    pverts[1] = aEnd;
    NiColorA* pcolors = new NiColorA[2];
    pcolors[0] = aStartColor;
    pcolors[1] = aEndColor;
    UInt8* pbools = (UInt8*)FormHeap_Allocate(2);
    pbools[0] = 1;
    pbools[1] = 0;
    NiLines* plines = new NiLines(2, pverts, pcolors, 0, 0, NiGeometryData::NBT_METHOD_NONE, pbools);
    return plines;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481920 XB1.2.1 0x821AAC68 PC1.2 0x00481740 PC1.1 0x0047A5B0 PC1.0 0x0047A700 XB1.0 ?.
bool FixNormals(NiGeometry* apSource, NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches)
{
    // GLOBAL PC1.2.1 0x00B34408 XB1.2.1 0x82AF38EC PC1.2 0x00B34408 PC1.1 0x00AEF158 PC1.0 0x00AD8480 XB1.0 ?. Name src: inferred
    static NiGeometry* g_pLastExtrudedGeometry;
    NiTMap<unsigned int, VertexDist> matches;
    bool bResult = false;
    if (!apSource || !apDest || apSource == apDest)
        return false;
    NiPoint3* pvertSource = apSource->GetModelData()->GetVertices();
    NiPoint3* pnormSource = apSource->GetModelData()->GetNormals();
    UInt32 ivertsSource = apSource->GetModelData()->GetVertexCount();
    if (!pvertSource || !pnormSource || !ivertsSource)
        return false;
    NiPoint3* pvertDest = apDest->GetModelData()->GetVertices();
    NiPoint3* pnormDest = apDest->GetModelData()->GetNormals();
    UInt32 ivertsDest = apDest->GetModelData()->GetVertexCount();
    if (!pvertDest || !pnormDest || !ivertsDest)
        return false;
    NiPoint3* pvertSourceTest = GetGeometryWorldVertices(apSource);
    if (!pvertSourceTest)
        return false;
    NiPoint3* pvertDestTest = GetGeometryWorldVertices(apDest);
    if (!pvertDestTest)
    {
#ifdef VIBLIVION
        delete[] pvertSourceTest;
#else
        delete pvertSourceTest;
#endif
        return false;
    }
#ifdef VIBLIVION
    NiMatrix3 matrixNormalModify = apDest->GetWorldTransform().m_Rotate.Inverse() * apSource->GetWorldTransform().m_Rotate;
    const float fTolSqr = afTolerance >= 0.0f ? afTolerance * afTolerance : FLT_MAX;
    const float fCoincSqr = 1e-8f;
    for (UInt32 i = 0; i < ivertsDest; i++)
    {
        UInt32 iminVert = ivertsSource;
        float fBestSqr = fTolSqr;
        for (UInt32 j = 0; j < ivertsSource; j++)
        {
            float fDistSqr = (pvertDestTest[i] - pvertSourceTest[j]).SqrLength();
            if (fDistSqr < fBestSqr)
            {
                fBestSqr = fDistSqr;
                iminVert = j;
            }
        }
        if (iminVert >= ivertsSource)
            continue;
        NiPoint3 kSrcNorm = pnormSource[iminVert];
        for (UInt32 j = 0; j < ivertsSource; j++)
        {
            if (j != iminVert && (pvertSourceTest[j] - pvertSourceTest[iminVert]).SqrLength() <= fCoincSqr)
                kSrcNorm += pnormSource[j];
        }
        if (kSrcNorm.Unitize() == 0.0f)
            continue;
        NiPoint3 kDstNorm = matrixNormalModify * kSrcNorm;
        if (kDstNorm.Unitize() == 0.0f)
            continue;
        pnormDest[i] = kDstNorm;
        bResult = true;
        if (abExtrudeMatches)
        {
            if (g_pLastExtrudedGeometry != apSource)
                pvertSource[iminVert] += (10.0f * pnormSource[iminVert]);
            pvertDest[i] += (10.0f * kDstNorm);
        }
    }
    if (bResult)
    {
        apDest->GetModelData()->AddKeepFlags(NiGeometryData::KEEP_XYZ | NiGeometryData::KEEP_NORM);
        if (abExtrudeMatches)
        {
            apSource->GetModelData()->AddKeepFlags(NiGeometryData::KEEP_XYZ | NiGeometryData::KEEP_NORM);
            apSource->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK);
            apDest->GetModelData()->MarkAsChanged(NiGeometryData::VERTEX_MASK | NiGeometryData::NORMAL_MASK);
        }
        else
            apDest->GetModelData()->MarkAsChanged(NiGeometryData::NORMAL_MASK);
    }
    delete[] pvertSourceTest;
    delete[] pvertDestTest;
    g_pLastExtrudedGeometry = apSource;
    return bResult;
#else
    NiTransform inverseTransDest;
    apDest->GetWorldTransform().Invert(inverseTransDest);
    NiMatrix3 matrixNormalModify;
    matrixNormalModify = apDest->GetWorldTransform().m_Rotate.Inverse() * apSource->GetWorldTransform().m_Rotate;
    float fmindist = FLT_MAX;
    for (UInt32 i = 0; i < ivertsDest; i++)
    {
        UInt32 iminVert = ivertsSource;
        float fBest = afTolerance >= 0.0f ? afTolerance : FLT_MAX;
        for (UInt32 j = 0; j < ivertsSource; j++)
        {
            float fDist = (pvertDestTest[i] - pvertSourceTest[j]).Length();
            if (fDist < fBest)
            {
                fBest = fDist;
                iminVert = j;
            }
            if (fDist < fmindist)
                fmindist = fDist;
        }
        if (iminVert >= ivertsSource)
            continue;
        VertexDist addstruct;
        addstruct.fDistance = fBest;
        VertexDist checkstruct;
        if (matches.GetAt(iminVert, checkstruct))
        {
            if (IsNearlyEqual(fBest, checkstruct.fDistance, 0.001f))
            {
                addstruct.iVertexDest = i;
                addstruct.iVertexDest2 = checkstruct.iVertexDest;
                matches.SetAt(iminVert, addstruct);
                continue;
            }
            if (fBest < checkstruct.fDistance)
            {
                addstruct.iVertexDest = i;
                addstruct.iVertexDest2 = ivertsDest;
                matches.SetAt(iminVert, addstruct);
            }
        }
        else
        {
            addstruct.iVertexDest = i;
            addstruct.iVertexDest2 = ivertsDest;
            matches.SetAt(iminVert, addstruct);
        }
    }
    NiTMapIterator iter = matches.GetFirstPos();
    if (iter)
    {
        do
        {
            bResult = true;
            unsigned int ivertSource;
            VertexDist usestruct;
            matches.GetNext(iter, ivertSource, usestruct);
            pnormDest[usestruct.iVertexDest] = matrixNormalModify * pnormSource[ivertSource];
            NiPoint3* pNormal = &pnormDest[usestruct.iVertexDest];
            pNormal->Unitize();
            if (usestruct.iVertexDest2 < ivertsDest)
                pnormDest[usestruct.iVertexDest2] = *pNormal;
            if (abExtrudeMatches)
            {
                if (g_pLastExtrudedGeometry != apSource)
                    pvertSource[ivertSource] += (10.0f * pnormSource[ivertSource]);
                pvertDest[usestruct.iVertexDest] += (10.0f * *pNormal);
                if (usestruct.iVertexDest2 < ivertsDest)
                    pvertDest[usestruct.iVertexDest2] = pvertDest[usestruct.iVertexDest];
            }
        } while (iter);
        if (abExtrudeMatches)
            apSource->GetModelData()->MarkAsChanged(3);
        apDest->GetModelData()->MarkAsChanged(3);
    }
    delete pvertSourceTest;
    delete pvertDestTest;
    g_pLastExtrudedGeometry = apSource;
    return bResult;
#endif
}

// Index into objectLabel, or -1.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047D640 XB1.2.1 ? PC1.2 0x0047D470 PC1.1 0x00476910 PC1.0 0x004769E0 XB1.0 ?.
int FormIDToObjectType(UInt8 acFormID)
{
    switch (acFormID)
    {
    case 0x12:
        return 0;
    case 0x13:
        return 1;
    case 0x14:
        return 2;
    case 0x15:
        return 3;
    case 0x16:
        return 4;
    case 0x17:
        return 5;
    case 0x18:
        return 6;
    case 0x19:
        return 7;
    case 0x1A:
        return 8;
    case 0x1B:
        return 9;
    case 0x26:
        return 22;
    case 0x27:
        return 21;
    case 0x1C:
        return 10;
    case 0x1D:
        return 11;
    case 0x1E:
        return 12;
    case 0x21:
        return 13;
    case 0x22:
        return 23;
    case 0x23:
        return 14;
    case 0x24:
        return 15;
    case 0x25:
        return 16;
    case 0x10:
        return 17;
    case 0x0F:
        return 18;
    case 0x28:
        return 19;
    case 0x2B:
        return 20;
    case 0x0E:
        return 27;
    case 0x0A:
        return 26;
    case 0x20:
        return 25;
    case 0x1F:
        return 24;
    case 0x3E:
        return 28;
    case 0x3F:
        return 29;
    case 0x40:
        return 30;
    case 0x41:
        return 31;
    case 0x42:
        return 32;
    case 0x29:
        return 33;
    case 0x43:
        return 34;
    case 0x2A:
        return 35;
    }
    return -1;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480340 XB1.2.1 0x821AB210 PC1.2 0x00480160 PC1.1 0x00478F60 PC1.0 0x00479090 XB1.0 ?.
bhkCollisionObject* FindFirstCollisionObject(NiAVObject* ap3D)
{
    bhkCollisionObject* pretcol = 0;
    if (ap3D)
    {
        pretcol = bhkCollisionObject::GetbhkCollisionObject(ap3D);
        if (!pretcol)
        {
            NiNode* pnode = ap3D->IsNode();
            if (pnode)
            {
                UInt32 icount = pnode->GetArrayCount();
                for (UInt32 i = 0; i < icount; i++)
                {
                    pretcol = FindFirstCollisionObject(pnode->GetAt(i));
                    if (pretcol)
                        break;
                }
            }
        }
    }
    return pretcol;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004803C0 XB1.2.1 0x821AB2C0 PC1.2 0x004801E0 PC1.1 0x00478FF0 PC1.0 0x00479120 XB1.0 ?.
bhkWorldObject* FindHeaviestRigidBody(NiAVObject* ap3D)
{
    if (ap3D)
    {
        bhkWorldObject* pBest = 0;
        NiNode* pnode = ap3D->IsNode();
        if (pnode)
        {
            UInt32 icount = pnode->GetArrayCount();
            for (UInt32 i = 0; i < icount; i++)
            {
                bhkWorldObject* pbody = FindHeaviestRigidBody(pnode->GetAt(i));
                if (pbody && (!pBest || ((bhkRigidBody*)pBest)->GetMass() < ((bhkRigidBody*)pbody)->GetMass()))
                    pBest = pbody;
            }
        }
        NiCollisionObject* pObject = ap3D->GetCollisionObject();
        bhkCollisionObject* pcol = 0;
        if (pObject)
            pcol = (bhkCollisionObject*)pObject->DynamicCast(&bhkCollisionObject::ms_RTTI);
        bhkWorldObject* pOwn = pcol ? (bhkWorldObject*)pcol->spWorldObject : 0;
        if (pBest && (!pOwn || ((bhkRigidBody*)pOwn)->GetMass() < ((bhkRigidBody*)pBest)->GetMass()))
            return pBest;
        return pOwn;
    }
    return 0;
}

// Whether two points are within a distance on x and y.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D890 XB1.2.1 ? PC1.2 0x0047D6C0 PC1.1 0x00478060 PC1.0 0x00478160 XB1.0 ?.
bool CloseEnoughXY(const NiPoint3* apt1, const NiPoint3* apt2, float afDelta)
{
    if (NiAbs(apt1->x - apt2->x) >= afDelta)
        return false;
    if (NiAbs(apt1->y - apt2->y) >= afDelta)
        return false;
    return true;
}

// Searches the children of a node for a property.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480560 XB1.2.1 0x821AB528 PC1.2 0x00480380 PC1.1 0x00479190 PC1.0 0x004792C0 XB1.0 ?.
NiProperty* FindPerPixelLighting_Recurse(NiNode* apNode)
{
    NiProperty* result = 0;
    UInt32 iindex = 0;
    UInt16 icount = apNode->GetArrayCount();
    if (!icount)
        return result;
    while (iindex < icount && !result)
    {
        NiAVObject* pobj = apNode->GetAt(iindex);
        if (pobj)
        {
            if (pobj->IsNode())
                result = FindPerPixelLighting_Recurse((NiNode*)pobj);
            else if (pobj->IsGeometry())
            {
                BSShaderProperty* property = (BSShaderProperty*)pobj->GetProperty(NiProperty::SHADE);
                if (property)
                {
                    NiProperty* pretprop = IsPerPixelLightingShaderU(property) ? property : 0;
                    if (pretprop)
                        return pretprop;
                }
            }
        }
        iindex++;
    }
    return result;
}

// Scene graph object of a Havok collidable, through its collision object or the node holder of a phantom.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004806E0 XB1.2.1 0x821AB738 PC1.2 0x00480500 PC1.1 0x004792F0 PC1.0 0x00479420 XB1.0 ?.
NiAVObject* GetAVObjectForCollidable(hkCollidable* aphkCol)
{
    NiAVObject* p3D = 0;
    if (aphkCol)
    {
        hkRigidBody* pbody = hkGetRigidBody(aphkCol);
        hkPhantom* pphantom = pbody ? 0 : hkGetPhantom(aphkCol);
        if (pbody)
        {
            bhkCollisionObject* pcol = bhkCollisionObject::Getbhk(pbody);
            if (pcol)
                p3D = pcol->GetSceneGraphObject();
        }
        else
        {
            NiCollisionObject* pcol = (NiCollisionObject*)bhkPCollisionObject::Getbhk(pphantom);
            if (!pcol || (p3D = pcol->GetSceneGraphObject()) == 0)
            {
                bhkWorldObject* pHolder = pphantom ? (bhkWorldObject*)pphantom->getUserData() : 0;
                if (pHolder)
                    p3D = pHolder->GetAVObject(0);
            }
        }
    }
    return p3D;
}

// Runs OnPreDisplay on every controller of the object and its whole subtree.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480930 XB1.2.1 0x821ABAC0 PC1.2 0x00480750 PC1.1 0x00479520 PC1.0 0x00479650 XB1.0 ?.
void RunOnPreDisplayOnAllControllers(NiAVObject* apObj)
{
    if (!apObj)
        return;
    for (NiTimeController* pcontroller = apObj->GetControllers(); pcontroller; pcontroller = pcontroller->GetNext())
        pcontroller->OnPreDisplay();
    NiNode* pnode = apObj->IsNode();
    if (pnode)
    {
        for (UInt32 n = 0; pnode->GetArrayCount() > n; n++)
        {
            NiAVObject* pobj = pnode->GetArrayCount() <= n ? (NiAVObject*)0 : (NiAVObject*)pnode->m_kChildren.m_pBase[n];
            RunOnPreDisplayOnAllControllers(pobj);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004809A0 XB1.2.1 0x821ABB70 PC1.2 0x004807C0 PC1.1 0x00479590 PC1.0 0x004796C0 XB1.0 ?.
bool RemoveEditorMarkers(NiAVObject* apNode)
{
    // GLOBAL PC1.2.1 0x00B34404 XB1.2.1 ? PC1.2 0x00B34404 PC1.1 0x00AEF154 PC1.0 0x00AD847C XB1.0 ?. Name src: inferred
    static NiAVObject* g_pEditorMarkerRoot;
    // GLOBAL PC1.2.1 0x00B34400 XB1.2.1 ? PC1.2 0x00B34400 PC1.1 0x00AEF150 PC1.0 0x00AD8478 XB1.0 ?. Name src: inferred
    static NiAVObjectPalette* g_pEditorMarkerPalette;
    bool bretVal = false;
    if (!apNode)
        return false;
    if (!g_pEditorMarkerRoot)
    {
        NiExtraData* pextraData = apNode->GetExtraData(BSXFlags::pTag);
        BSXFlags* pBSX = (BSXFlags*)pextraData;
        if (pBSX && pBSX->QEditorMarker())
        {
            g_pEditorMarkerRoot = apNode;
            NiControllerManager* pcontroller = (NiControllerManager*)apNode->GetController(&NiControllerManager::ms_RTTI);
            if (pcontroller)
                g_pEditorMarkerPalette = pcontroller->GetObjectPalette();
        }
        if (!g_pEditorMarkerRoot)
            return false;
    }
    if (apNode->GetName() && !_stricmp(apNode->GetName(), "EditorMarker"))
    {
        if (bCullEditorMarker)
        {
            apNode->SetBit(true, NiAVObject::APP_CULLED_MASK);
            return true;
        }
        if (g_pEditorMarkerPalette)
        {
            g_pEditorMarkerPalette->SetAVObject("EditorMarker", 0);
            g_pEditorMarkerPalette->SetAVObject("EditorMarker:0", 0);
        }
        apNode->GetParent()->DetachChild(apNode);
        if (g_pEditorMarkerRoot == apNode)
        {
            g_pEditorMarkerRoot = 0;
            g_pEditorMarkerPalette = 0;
        }
        return true;
    }
    NiNode* pnode = (NiNode*)apNode;
    for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
    {
        NiAVObject* pobj = pnode->GetAt(n);
        if (pobj)
        {
            NiNode* pChildNode = pobj->IsNode();
            if (pChildNode)
            {
                bretVal = RemoveEditorMarkers(pChildNode);
                if (bretVal)
                {
                    if (g_pEditorMarkerRoot == apNode)
                    {
                        g_pEditorMarkerRoot = 0;
                        g_pEditorMarkerPalette = 0;
                    }
                    return bretVal;
                }
            }
        }
    }
    if (g_pEditorMarkerRoot == apNode)
    {
        g_pEditorMarkerRoot = 0;
        g_pEditorMarkerPalette = 0;
    }
    return bretVal;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480E90 XB1.2.1 ? PC1.2 0x00480CB0 PC1.1 0x00479AA0 PC1.0 0x00479BC0 XB1.0 ?.
bhkNiCollisionObject* GetCollisionObjectByIndexInSceneGraph(NiNode* apRoot, SInt32 aiIndex, bool abIgnoreWeaponBone, bool abIgnoreFadeNodes, bool abIgnoreArrows)
{
    bhkWorld::ObjectRecData recData;
    recData.eAction = bhkWorld::OA_TOTAL;
    recData.bRecurse = true;
    recData.uDataA[0].i = 0;
    recData.uDataA[1].i = 0;
    recData.uDataA[2].i = aiIndex;
    recData.uDataA[3].i = 0;
    if (abIgnoreWeaponBone)
        recData.uDataA[3].i = 1;
    if (abIgnoreFadeNodes)
        recData.uDataA[3].i |= 2;
    if (abIgnoreArrows)
        recData.uDataA[3].i |= 4;
    bhkWorld::DoObjectRec(apRoot, recData, GetCollisionObjectByIndex);
    return (bhkNiCollisionObject*)recData.uDataA[1].p;
}

// Sticks the arrow into the body it hit.
// Gives every geometry of a scene graph without an alpha property a blending one.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00481570 XB1.2.1 0x821ACC50 PC1.2 0x00481390 PC1.1 0x0047A4B0 PC1.0 0x0047A600 XB1.0 ?.
void AddAlphaProperties(NiAVObject* apObject)
{
    if (!apObject)
        return;
    if (apObject->IsGeometry())
    {
        if (apObject->GetProperty(NiProperty::ALPHA))
            return;
        NiAlphaProperty* palphaProp = new NiAlphaProperty;
        palphaProp->SetAlphaBlending(true);
        apObject->AttachProperty(palphaProp);
        return;
    }
    NiNode* pnode = apObject->IsNode();
    if (!pnode)
        return;
    for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
        AddAlphaProperties(pnode->GetAt(n));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480520 XB1.2.1 0x821AB4D0 PC1.2 0x00480340 PC1.1 0x00479150 PC1.0 0x00479280 XB1.0 ?.
SInt32 LengthCheck(const NiPoint3* aPt1, const NiPoint3& aPt2, float afCompLength)
{
    NiPoint3 diff = *aPt1 - aPt2;
    return LengthCheck(&diff, afCompLength);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481660 XB1.2.1 0x821ACD48 PC1.2 0x00481480 PC1.1 0x0047A190 PC1.0 0x0047A2E0 XB1.0 ?.
void ResetAllParticleSystems(NiNode* apObject)
{
    if (!apObject)
        return;
    for (const NiRTTI* rtti = apObject->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
    {
        if (rtti == &NiParticleSystem::ms_RTTI)
        {
            ((NiParticleSystem*)(NiAVObject*)apObject)->m_bResetSystem = true;
            return;
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 n = 0; n < pnode->GetArrayCount(); n++)
            ResetAllParticleSystems((NiNode*)pnode->GetAt(n));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D8F0 XB1.2.1 0x821ACDF8 PC1.2 0x0047D720 PC1.1 0x00478280 PC1.0 0x00478380 XB1.0 ?.
bool StandardizeTexturePath(const char* apInPath, char* apOutPath)
{
    const char* pPath = apInPath;
    apOutPath[0] = 0;

    if (apInPath[1] == ':')
        pPath = apInPath + 3;
    if (pPath[0] == '\\')
        ++pPath;
    if (_strnicmp(pPath, "data\\", 5) == 0)
        pPath += 5;

    strcat(apOutPath, pPath);
    _strlwr(apOutPath);
    return true;
}

// INI settings defined in this file.
// INIT PC1.2.1 0x009DC370 XB1.2.1 ? PC1.2 0x009DC090 PC1.1 0x009A28D0 PC1.0 0x0099C870 XB1.0 ?.
// DEST PC1.2.1 0x00A186E0 XB1.2.1 ? PC1.2 0x00A18400 PC1.1 0x009F01D0 PC1.0 0x009DEB80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B068C8 XB1.2.1 ? PC1.2 0x00B068C8 PC1.1 0x00AEF0B4 PC1.0 0x00AD83DC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> springDamp("fSD:HAVOK", 0.98f);

// INIT PC1.2.1 0x009DC3D0 XB1.2.1 ? PC1.2 0x009DC0F0 PC1.1 0x009A28F0 PC1.0 0x0099C890 XB1.0 ?.
// DEST PC1.2.1 0x00A18710 XB1.2.1 ? PC1.2 0x00A18430 PC1.1 0x009F01E0 PC1.0 0x009DEB90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B068D0 XB1.2.1 ? PC1.2 0x00B068D0 PC1.1 0x00AEF09C PC1.0 0x00AD83C4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> springElast("fSE:HAVOK", 0.3f);

// INIT PC1.2.1 0x009DC430 XB1.2.1 ? PC1.2 0x009DC150 PC1.1 0x009A2910 PC1.0 0x0099C8B0 XB1.0 ?.
// DEST PC1.2.1 0x00A18740 XB1.2.1 ? PC1.2 0x00A18460 PC1.1 0x009F01F0 PC1.0 0x009DEBA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B068D8 XB1.2.1 ? PC1.2 0x00B068D8 PC1.1 0x00AEF094 PC1.0 0x00AD83BC XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> objectDamp("fOD:HAVOK", 0.9f);

// INIT PC1.2.1 0x009DC490 XB1.2.1 ? PC1.2 0x009DC1B0 PC1.1 0x009A2930 PC1.0 0x0099C8D0 XB1.0 ?.
// DEST PC1.2.1 0x00A18770 XB1.2.1 ? PC1.2 0x00A18490 PC1.1 0x009F0200 PC1.0 0x009DEBB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B068E0 XB1.2.1 ? PC1.2 0x00B068E0 PC1.1 0x00AEF0CC PC1.0 0x00AD83F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> relForce("fRF:HAVOK", 1e+03f);

// Counts the geometries before the one using a lighting shader property.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004810E0 XB1.2.1 0x821AC628 PC1.2 0x00480F00 PC1.1 0x00479CF0 PC1.0 0x00479E10 XB1.0 ?.
bool CountGeometryBeforeShader(NiAVObject* apObject, BSShaderProperty* apTarget, SInt32* apiIndex, bool abSkipDecals, bool abBlocksOnly)
{
    if (apObject)
    {
        NiTriBasedGeom* pGeom = apObject->IsTriBasedGeom();
        if (pGeom)
        {
            if (((pGeom->GetProperty(NiProperty::SHADE) && (SInt32)((BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() >= 1
                && (SInt32)((BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE))->GetShaderPropertyType() <= 10) ? (BSShaderProperty*)pGeom->GetProperty(NiProperty::SHADE) : 0) == apTarget)
                return true;
        }
        BS_ASSERT_LINE(NiDynamicCast(BSShaderLightingProperty, apObject->GetProperty(NiProperty::SHADE)) != apTarget,
            "C:\\Projects\\tes4\\TES Shared\\GlobalFunc.cpp", 3087);
        if (pGeom)
        {
            if ((!abSkipDecals || (apObject->GetName() && strncmp(apObject->GetName(), "Decal", 5)))
                && (!abBlocksOnly || !strncmp(apObject->GetName(), "Block (", 7)))
                ++*apiIndex;
        }
        NiNode* pNode = apObject->IsNode();
        if (pNode)
        {
            for (UInt32 i = 0; i < pNode->GetArrayCount(); i++)
            {
                bool bFound = CountGeometryBeforeShader(pNode->GetAt(i), apTarget, apiIndex, abSkipDecals, abBlocksOnly);
                if (bFound)
                    return bFound;
            }
        }
        return false;
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00481210 XB1.2.1 ? PC1.2 0x00481030 PC1.1 0x00479E10 PC1.0 0x00479F60 XB1.0 ?.
SInt32 GetShaderGeometryIndex(NiAVObject* apObject, BSShaderProperty* apTarget, bool abSkipDecals, bool abBlocksOnly)
{
    SInt32 iIndex = 0;
    if (CountGeometryBeforeShader(apObject, apTarget, &iIndex, abSkipDecals, abBlocksOnly))
        return iIndex;
    return -1;
}

// Copies the RGB of a rendered texture into a square D3D texture (alpha cleared) and saves it as a DDS file.
// Returns whether the save succeeded.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004816E0 XB1.2.1 ? PC1.2 0x00481500 PC1.1 0x0047A200 PC1.0 0x0047A350 XB1.0 ?.
bool SaveTextureToDDS(NiTexture* apTexture, SInt32 aiSize, rhi::Texture* apTarget, const char* apPath)
{
    HRESULT hr = -1;
    NiSourceTexture* pSource = CopyRenderedTexture(apTexture, Renderer::GetNIRenderer(), false);
    if (pSource)
    {
        NiPixelData* pPixels = pSource->GetSourcePixelData();
        if (pPixels)
        {
            UInt8* pSrc = pPixels->GetPixels();
            if (pSrc && apTarget)
            {
                D3DLOCKED_RECT kLocked;
                if (SUCCEEDED(apTarget->LockRect(0, &kLocked, 0, 0)))
                {
                    UInt32 uiStride = pPixels->GetPixelStride();
                    UInt8* pBits = (UInt8*)kLocked.pBits;
                    for (SInt32 y = 0; y < aiSize; y++)
                    {
                        UInt8* pRow = pSrc + y * uiStride * aiSize;
                        for (SInt32 x = 0; x < aiSize; x++)
                        {
                            pBits[kLocked.Pitch * y + x * 4] = pRow[x * uiStride];
                            pBits[kLocked.Pitch * y + x * 4 + 1] = pRow[x * uiStride + 1];
                            pBits[kLocked.Pitch * y + x * 4 + 2] = pRow[x * uiStride + 2];
                            pBits[kLocked.Pitch * y + x * 4 + 3] = 0;
                        }
                    }
                    apTarget->UnlockRect(0);
                    hr = E_NOTIMPL;  // RHI: no D3DX texture writer (tools path)
                }
            }
        }
    }
    return SUCCEEDED(hr);
}

// Resets the pick results then picks leaves around the origin.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00481890 XB1.2.1 INLINEE PC1.2 0x004816B0 PC1.1 0x0047A410 PC1.0 0x0047A560 XB1.0 ?.
bool PickDistance(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject, bool abClear)
{
    bool result = false;
    if (apPick && apObject && afRadius != 0.0f)
    {
    if (abClear)
    {
        apPick->m_spRoot = 0;
        apPick->PickObjects(NiPoint3::ZERO, NiPoint3::ZERO, false);
    }
    result = PickDistanceRecursive(apPick, apOrigin, apDirection, afRadius, apObject);
    }
    return result;
}

// Random integer from aiMin to aiMax.
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DFD0 XB1.2.1 ? PC1.2 0x0047DDF0 PC1.1 0x00476770 PC1.0 0x00476840 XB1.0 ?.
int RandomRange(int aiMin, int aiMax)
{
    if (g_bRandomNeedsSeed)
    {
        srand((UInt32)time(0));
        g_bRandomNeedsSeed = false;
    }
    return aiMin + rand() * (aiMax - aiMin) / 32767;
}

