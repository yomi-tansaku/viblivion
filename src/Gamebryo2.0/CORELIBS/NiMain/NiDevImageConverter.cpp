// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDevImageConverter.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBMPReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDDSReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNIFImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSGIReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTGAReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFilename.h"
#include <string.h>


// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071E430 XB1.2.1 ? PC1.2 0x008E9DB0 PC1.1 0x0073BE20 PC1.0 0x0073BFD0 XB1.0 ?.
template <>
NiTListBase<NiTPointerAllocator<unsigned int >, NiImageReader * >::~NiTListBase()
{
}
// FUNCTION PC1.2.1 0x0071E440 XB1.2.1 ? PC1.2 0x008E9DC0 PC1.1 0x0073BE30 PC1.0 0x0073BFE0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiImageReader * >;

// FUNCTION PC1.2.1 0x0071F6A0 XB1.2.1 ? PC1.2 0x008EB020 PC1.1 0x0073D110 PC1.0 0x0073D2C0 XB1.0 ?.
template <>
NiTPointerListBase<NiTPointerAllocator<UInt32>, NiImageReader * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071F860 XB1.2.1 0x82614B28 PC1.2 0x008EB1E0 PC1.1 0x0073D2B0 PC1.0 0x0073D460 XB1.0 ?.
NiDevImageConverter::NiDevImageConverter()
{
    m_kReaders.AddTail(new NiBMPReader);
    m_kReaders.AddTail(new NiDDSReader);
    m_kReaders.AddTail(new NiSGIReader);
    m_kReaders.AddTail(new NiTGAReader);
    m_kReaders.AddTail(new NiNIFImageReader);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071F730 XB1.2.1 0x82613940 PC1.2 0x008EB0B0 PC1.1 0x0073D180 PC1.0 0x0073D330 XB1.0 ?.
NiDevImageConverter::~NiDevImageConverter()
{
    while (m_kReaders.GetSize())
        delete m_kReaders.RemoveHead();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071B460 XB1.2.1 ? PC1.2 0x00899580 PC1.1 0x006C50E0 PC1.0 0x006C4FC0 XB1.0 ?.
bool NiIsPowerOf2(UInt32 value)
{
    if (value == 0)
        return false;
    return (value & (value - 1)) == 0;
}

#define NI_UNPACK_PIXEL(source, bits, mask, shift, quantization) \
    ((UInt8)((((*(source)) & (bits).mask) >> (bits).shift) << \
    (bits).quantization))
#define NI_PACK_PIXEL(value, bits, mask, shift, quantization) \
    (((((unsigned long)(value)) >> (bits).quantization) << \
    (bits).shift) & (bits).mask)

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0071C0B0 XB1.2.1 0x82611CB0 PC1.2 0x008E7A30 PC1.1 0x00739D80 PC1.0 0x00739F30 XB1.0 ?.
NiPixelData* NiDevImageConverter::GenerateBumpMap(const NiPixelData& kSrc, const NiPixelFormat& kDestFmt)
{
    // This function stores up to 4 values in the bump map.  If the dest
    // ends up as BUMP16, then it stores 8 bits of dU followed by 8 bits
    // of dV.  If the foramt is BUMPLUMA32, then dU, dV, L, and H are stored
    // where L is the luma value and H is the original height map height.
    // On most platforms, these 8 bit values are stored as dU, dV, L, H.  On
    // NGC, they are stored as H, L, dU, dV to work correctly with the TEV.
    NiPixelData* pkDest = NULL;

    unsigned int uiWidth = kSrc.GetWidth();
    unsigned int uiHeight = kSrc.GetHeight();
    unsigned int uiLevels = kSrc.GetNumMipmapLevels();
    unsigned int uiSrcPixelStride;
    unsigned int uiDestPixelStride;

    unsigned int l, i, j;

    if (kSrc.GetPixelFormat() == NiPixelFormat::RGBA32)
    {
        pkDest = new NiPixelData(uiWidth, uiHeight, 
            NiPixelFormat::BUMPLUMA32, uiLevels);

        unsigned int l, i, j;

        // copy luminance to the destination
        for (l = 0; l < uiLevels; l++)
        {
            unsigned char* pucDest = pkDest->GetPixels(l);
    
            uiWidth = kSrc.GetWidth(l);
            uiHeight = kSrc.GetHeight(l);
            
            const unsigned char* pucSrc = kSrc.GetPixels(l);

            for (j = 0; j < uiHeight; j++)
            {
                for (i = 0; i < uiWidth; i++)
                {
                    // Copy the luma from the alpha and the red value to be
                    // the height.  This assumes that the RGB is a true 
                    // greyscale height map and R == G == B.  This is ifdef'd 
                    // for NGC because NGC bump formats need height in R and
                    // 255 in G instead of B and A
                    pucDest[2] = pucSrc[3];
                    pucDest[3] = pucSrc[0];

                    pucSrc += 4;
                    pucDest += 4;
                }
            }
        }

        uiSrcPixelStride = 4;
        uiDestPixelStride = 4;
    }
    else if ((kSrc.GetPixelFormat() == NiPixelFormat::RGB24) &&
        (kDestFmt == NiPixelFormat::BUMPLUMA32))
    {
        ((void)0);

        pkDest = new NiPixelData(uiWidth, uiHeight, 
            NiPixelFormat::BUMPLUMA32, uiLevels);

        unsigned int l, i, j;

        // copy luminance to the destination
        for (l = 0; l < uiLevels; l++)
        {
            unsigned char* pucDest = pkDest->GetPixels(l);
    
            uiWidth = kSrc.GetWidth(l);
            uiHeight = kSrc.GetHeight(l);
            
            const unsigned char* pucSrc = kSrc.GetPixels(l);

            for (j = 0; j < uiHeight; j++)
            {
                for (i = 0; i < uiWidth; i++)
                {
                    // No alpha in src, so we hard code in 0xff
                    pucDest[2] = 0xff;
                    pucDest[3] = pucSrc[0];

                    pucSrc += 3;
                    pucDest += 4;
                }
            }
        }

        uiSrcPixelStride = 3;
        uiDestPixelStride = 4;
    }
    else if (kSrc.GetPixelFormat() == NiPixelFormat::RGB24)
    {
        pkDest = new NiPixelData(uiWidth, uiHeight, NiPixelFormat::BUMP16, 
            uiLevels);

        uiSrcPixelStride = 3;
        uiDestPixelStride = 2;
    }
    else
    {
        return NULL;
    }
    
    for (l = 0; l < uiLevels; l++)
    {
        unsigned char* pucDest = pkDest->GetPixels(l);

        uiWidth = kSrc.GetWidth(l);
        uiHeight = kSrc.GetHeight(l);
        
        const unsigned char* pucSrc = kSrc.GetPixels(l);
        const unsigned char* pucSrcU = pucSrc + uiSrcPixelStride;
        const unsigned char* pucSrcV = pucSrc + (uiWidth * uiSrcPixelStride);

        uiWidth--;
        uiHeight--;

        for (j = 0; j < uiHeight; j++)
        {
            for (i = 0; i < uiWidth; i++)
            {
                // using first-order forward diffs
                short s00 = *pucSrc;
                short s01 = *pucSrcU;
                short s10 = *pucSrcV;

                short sDU = s01 - s00;
                short sDV = s10 - s00;

                // the values above could end up being 9 bits (-255...255)
                // but we DO NOT shift them to the right one bit before
                // assigning them to the 8-bit map.  Rather, we choose to
                // simply drop the high-order bit.  As a result, if a 
                // height-map pixel and its neighbor differ by more than 
                // 127 levels in either direction (+/-), then the 
                // resulting bump pixel will be "noise".  However, a bump
                // height discontinuity of >127 is such a spike that noise
                // is probably a reasonable value.

                pucDest[0] = (unsigned char)sDU;
                pucDest[1] = (unsigned char)sDV;

                pucSrc += uiSrcPixelStride;
                pucSrcU += uiSrcPixelStride;
                pucSrcV += uiSrcPixelStride;
                pucDest += uiDestPixelStride;
            }

            
            if (i)
            {
                // backward first difference
                pucDest[0] = *pucSrc - *(pucSrc - uiSrcPixelStride);
            }
            else
            {
                // single column - just use 0
                pucDest[0] = 0;
            }

            pucDest[1] = *pucSrcV - *pucSrc;

            pucSrc += uiSrcPixelStride;
            pucSrcU += uiSrcPixelStride;
            pucSrcV += uiSrcPixelStride;
            pucDest += uiDestPixelStride;
        }

        pucSrcV = pucSrc - (uiWidth + 1) * uiSrcPixelStride;

        for (i = 0; i < uiWidth; i++)
        {
            // using first-order forward diffs
            short s00 = *pucSrc;
            short s01 = *pucSrcU;
            short s10 = *pucSrcV;

            short sDU = s01 - s00;

            // Must flip, as s10 is a backward diff
            short sDV = s00 - s10;

            // the values above could end up being 9 bits (-255...255)
            // but we DO NOT shift them to the right one bit before
            // assigning them to the 8-bit map.  Rather, we choose to
            // simply drop the high-order bit.  As a result, if a 
            // height-map pixel and its neighbor differ by more than 
            // 127 levels in either direction (+/-), then the 
            // resulting bump pixel will be "noise".  However, a bump
            // height discontinuity of >127 is such a spike that noise
            // is probably a reasonable value.

            pucDest[0] = (unsigned char)sDU;
            pucDest[1] = (unsigned char)sDV;

            pucSrc += uiSrcPixelStride;
            pucSrcU += uiSrcPixelStride;
            pucSrcV += uiSrcPixelStride;
            pucDest += uiDestPixelStride;
        }

        
        if (i)
        {
            // backward first difference
            pucDest[0] = *pucSrc - *(pucSrc - uiSrcPixelStride);

            if (j)
            {
                // backward first difference
                pucDest[1] = *pucSrc - *pucSrcV;

            }
            else
            {
                pucDest[1] = 0;
            }
        }
        else
        {
            // single column - just use 0
            pucDest[0] = 0;

            if (j)
            {
                // backward first difference
                pucDest[1] = *pucSrc - *pucSrcV;

            }
            else
            {
                pucDest[1] = 0;
            }
        }
    }

    return pkDest;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071C490 XB1.2.1 0x8260FB18 PC1.2 0x008E7E10 PC1.1 0x0073A160 PC1.0 0x0073A310 XB1.0 ?.
void NiDevImageConverter::ConvertRGBA16ToBGRA16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* sourcePixels =
        (const unsigned short*)pucSrc;
    unsigned short* pusW = (unsigned short*)pucDest;

    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 red = NI_UNPACK_PIXEL(sourcePixels, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            UInt8 green = NI_UNPACK_PIXEL(sourcePixels, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            UInt8 blue = NI_UNPACK_PIXEL(sourcePixels, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            UInt8 alpha = NI_UNPACK_PIXEL(sourcePixels, kSrcBits,
                m_uiAM, m_ucAS, m_ucAQ);

            *pusW = (unsigned short)(
                NI_PACK_PIXEL(red, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(green, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(blue, kDestBits, m_uiBM,
                    m_ucBS, m_ucBQ) |
                NI_PACK_PIXEL(alpha, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));

            pusW++;
            sourcePixels++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0071C5B0 XB1.2.1 ? PC1.2 0x008E7F30 PC1.1 0x0073A270 PC1.0 0x0073A420 XB1.0 ?.
void NiDevImageConverter::ConvertBGRA16ToRGBA16(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest, const NiPalette* pkSrcPal, const PixelBits& kDestBits, const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    // Function
    ConvertRGBA16ToBGRA16( uiWidth, uiHeight, uiDestSize, pucDest, pkSrcPal,
        kDestBits, pucSrc, kSrcBits );
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071C5C0 XB1.2.1 0x82612298 PC1.2 0x008E8080 PC1.1 0x0073A280 PC1.0 0x0073A430 XB1.0 ?.
void NiDevImageConverter::ConvertPAL4To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();
    UInt8* expanded = new UInt8[uiHeight * uiWidth];
    UInt8* expandedStart = expanded;

    UInt32 i;
    for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
    {
        *expanded++ = pucSrc[i] >> 4;
        *expanded++ = pucSrc[i] & 0x0F;
    }

    expanded = expandedStart;
    unsigned long aulLut[16];
    for (i = 0; i < 16; i++)
    {
        aulLut[i] = (unsigned long)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(255, kDestBits, m_uiAM,
                m_ucAS, m_ucAQ));
    }

    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(destinationWords++) = aulLut[*(expanded++)];
    }

    delete[] expandedStart;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0071C840 XB1.2.1 0x826120F8 PC1.2 0x008E7F40 PC1.1 0x0073A4F0 PC1.0 0x0073A6A0 XB1.0 ?.
void NiDevImageConverter::ConvertPAL4To24(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest, const NiPalette* pkSrcPal, const PixelBits& kDestBits, const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
    
    // Expand out and treat as ConvertPAL8To32
    unsigned char* pucExpanded = NiAlloc(unsigned char, uiHeight * uiWidth);
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    // If width is odd, then assert, since that format is not supported.
    assert(!(uiWidth & 0x1));

    for (i=0; i < uiHeight*(uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;

    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;

                pucExpanded++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;

                pucExpanded++;
            }
        }
    }

    NiFree(pucStart);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071C980 XB1.2.1 0x82612750 PC1.2 0x008E8300 PC1.1 0x0073A600 PC1.0 0x0073A7B0 XB1.0 ?.
void NiDevImageConverter::ConvertPALA4To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();
    UInt8* expanded = new UInt8[uiHeight * uiWidth];
    UInt8* expandedStart = expanded;

    UInt32 i;
    for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
    {
        *expanded++ = pucSrc[i] >> 4;
        *expanded++ = pucSrc[i] & 0x0F;
    }

    expanded = expandedStart;
    unsigned long aulLut[16];
    for (i = 0; i < 16; i++)
    {
        aulLut[i] = (unsigned long)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucAlpha, kDestBits,
                m_uiAM, m_ucAS, m_ucAQ));
    }

    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(destinationWords++) = aulLut[*(expanded++)];
    }

    delete[] expandedStart;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071CC50 XB1.2.1 0x82612AA8 PC1.2 0x008E85D0 PC1.1 0x0073A8B0 PC1.0 0x0073AA60 XB1.0 ?.
void NiDevImageConverter::ConvertPAL8To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // must expand data from palettized to RGB
    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(255, kDestBits, m_uiAM,
                m_ucAS, m_ucAQ));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071CF40 XB1.2.1 0x82612E38 PC1.2 0x008E89A0 PC1.1 0x0073AC00 PC1.0 0x0073ACF0 XB1.0 ?.
void NiDevImageConverter::ConvertPAL8To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(255, kDestBits, m_uiAM,
                m_ucAS, m_ucAQ));
    }

    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(destinationWords++) = aulLut[*(pucSrc++)];
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071D160 XB1.2.1 0x826130E0 PC1.2 0x008E8BC0 PC1.1 0x0073AE20 PC1.0 0x0073AF10 XB1.0 ?.
void NiDevImageConverter::ConvertPALA8To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    // must expand data from palettized to RGB
    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucAlpha, kDestBits,
                m_uiAM, m_ucAS, m_ucAQ));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071D4A0 XB1.2.1 ? PC1.2 0x008E88C0 PC1.1 0x0073AB40 PC1.0 0x0073B1F0 XB1.0 ?.
void NiDevImageConverter::ConvertPALA8To24(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest, const NiPalette* pkSrcPal, const PixelBits& kDestBits, const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;
    
    if (kDestBits.m_uiRM == 0x000000ff)
    {
        // must expand data from palettized to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;

                pucSrc++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from palettized to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;

                pucSrc++;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071D580 XB1.2.1 0x826134B8 PC1.2 0x008E8F00 PC1.1 0x0073B100 PC1.0 0x0073B2B0 XB1.0 ?.
void NiDevImageConverter::ConvertPALA8To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    assert(pkSrcPal);
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            NI_PACK_PIXEL(pkPal[i].m_ucRed, kDestBits, m_uiRM,
                m_ucRS, m_ucRQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucGreen, kDestBits,
                m_uiGM, m_ucGS, m_ucGQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucBlue, kDestBits, m_uiBM,
                m_ucBS, m_ucBQ) |
            NI_PACK_PIXEL(pkPal[i].m_ucAlpha, kDestBits,
                m_uiAM, m_ucAS, m_ucAQ));
    }

    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
            *(destinationWords++) = aulLut[*(pucSrc++)];
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071D7F0 XB1.2.1 0x8260FC98 PC1.2 0x008E9170 PC1.1 0x0073B360 PC1.0 0x0073B510 XB1.0 ?.
void NiDevImageConverter::ConvertRGB24To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    unsigned short* pusW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 red = *(pucSrc++);
            UInt8 green = *(pucSrc++);
            UInt8 blue = *(pucSrc++);
            *pusW = (unsigned short)(
                NI_PACK_PIXEL(red, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(green, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(blue, kDestBits, m_uiBM,
                    m_ucBS, m_ucBQ) |
                NI_PACK_PIXEL(255, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            pusW++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x0071D8D0 XB1.2.1 ? PC1.2 0x008E9250 PC1.1 - PC1.0 - XB1.0 ?.
void NiDevImageConverter::ConvertRGB24To24(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    // direct copy of 24-bit data
    if (kDestBits.m_uiGM != 0x00ff00)
        return;

    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from RGB to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (UInt32 x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;
                pucSrc += 3;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        memcpy(pucDest, pucSrc, 3 * uiWidth * uiHeight);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071D960 XB1.2.1 0x8260FD78 PC1.2 0x008E92E0 PC1.1 0x0073B4B0 PC1.0 0x0073B660 XB1.0 ?.
void NiDevImageConverter::ConvertRGB24To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 red = *(pucSrc++);
            UInt8 green = *(pucSrc++);
            UInt8 blue = *(pucSrc++);
            *destinationWords = (UInt32)(
                NI_PACK_PIXEL(red, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(green, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(blue, kDestBits, m_uiBM,
                    m_ucBS, m_ucBQ) |
                NI_PACK_PIXEL(255, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            destinationWords++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DA20 XB1.2.1 0x8260FE48 PC1.2 0x008E93A0 PC1.1 0x0073B570 PC1.0 0x0073B720 XB1.0 ?.
void NiDevImageConverter::ConvertRGBA32To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    unsigned short* pusW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 red = *(pucSrc++);
            UInt8 green = *(pucSrc++);
            UInt8 blue = *(pucSrc++);
            UInt8 alpha = *(pucSrc++);
            *pusW = (unsigned short)(
                NI_PACK_PIXEL(red, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(green, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(blue, kDestBits, m_uiBM,
                    m_ucBS, m_ucBQ) |
                NI_PACK_PIXEL(alpha, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            pusW++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071DB00 XB1.2.1 ? PC1.2 0x008E9480 PC1.1 0x0073B630 PC1.0 0x0073B7E0 XB1.0 ?.
void NiDevImageConverter::ConvertRGBA32To24(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest, const NiPalette* pkSrcPal, const PixelBits& kDestBits, const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        // convert to BGR
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;
                pucSrc += 4; // skip the alpha component
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        // convert to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                pucSrc++; // skip the alpha component
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DBD0 XB1.2.1 0x82610008 PC1.2 0x008E9550 PC1.1 0x0073B6E0 PC1.0 0x0073B890 XB1.0 ?.
void NiDevImageConverter::ConvertRGBA32To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 red = *(pucSrc++);
            UInt8 green = *(pucSrc++);
            UInt8 blue = *(pucSrc++);
            UInt8 alpha = *(pucSrc++);
            *destinationWords = (UInt32)(
                NI_PACK_PIXEL(red, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(green, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(blue, kDestBits, m_uiBM,
                    m_ucBS, m_ucBQ) |
                NI_PACK_PIXEL(alpha, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            destinationWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DCB0 XB1.2.1 ? PC1.2 0x008E9630 PC1.1 0x0073B7A0 PC1.0 0x0073B950 XB1.0 ?.
void NiDevImageConverter::Convert16ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* sourceWords = (const unsigned short*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            sourceWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DD40 XB1.2.1 ? PC1.2 0x008E96C0 PC1.1 0x0073B820 PC1.0 0x0073B9D0 XB1.0 ?.
void NiDevImageConverter::Convert16AlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* sourceWords = (const unsigned short*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiAM, m_ucAS, m_ucAQ);
            sourceWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DDF0 XB1.2.1 0x82610248 PC1.2 0x008E9770 PC1.1 0x0073B8B0 PC1.0 0x0073BA60 XB1.0 ?.
void NiDevImageConverter::Convert16NoAlphaToRGBA32(UInt32 uiWidth,
    UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* sourceWords = (const unsigned short*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            *(pucDest++) = 255;
            sourceWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (unsigned int -> UInt32).
// FUNCTION PC1.2.1 0x0071DE80 XB1.2.1 ? PC1.2 0x008E9800 PC1.1 - PC1.0 - XB1.0 ?.
void NiDevImageConverter::Convert24ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    if (kSrcBits.m_uiGM != 0x00ff00)
        return;
    
    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from BGR to RGB
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (UInt32 x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;
                pucSrc += 3;
            }
        }
    }
    else if (kSrcBits.m_uiRM == 0x000000ff)
    {
        memcpy(pucDest, pucSrc, 3 * uiWidth * uiHeight);
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071DF10 XB1.2.1 ? PC1.2 0x008E9890 PC1.1 0x0073B9C0 PC1.0 0x0073BB70 XB1.0 ?.
void NiDevImageConverter::Convert24ToRGBA32(UInt32 uiWidth, UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest, const NiPalette* pkSrcPal, const PixelBits& kDestBits, const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    if (kSrcBits.m_uiGM != 0x0000ff00)
        return;
   
    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        // must expand data from BGR to RGBA
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc+2);
                *(pucDest++) = *(pucSrc+1);
                *(pucDest++) = *pucSrc;
                *(pucDest++) = 255;

                pucSrc+=3;
            }
        }
    }
    else
    {
        // must expand data from RGB to RGBA
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = 255;
            }
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071DFE0 XB1.2.1 ? PC1.2 0x008E9960 PC1.1 0x0073BA60 PC1.0 0x0073BC10 XB1.0 ?.
void NiDevImageConverter::Convert32ToRGB24(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const UInt32* sourceWords = (const UInt32*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            sourceWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E060 XB1.2.1 ? PC1.2 0x008E99E0 PC1.1 0x0073BAE0 PC1.0 0x0073BC90 XB1.0 ?.
void NiDevImageConverter::Convert32AlphaToRGBA32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const UInt32* sourceWords = (const UInt32*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiAM, m_ucAS, m_ucAQ);
            sourceWords++;
        }
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E110 XB1.2.1 0x82610560 PC1.2 0x008E9A90 PC1.1 0x0073BB70 PC1.0 0x0073BD20 XB1.0 ?.
void NiDevImageConverter::Convert32NoAlphaToRGBA32(UInt32 uiWidth,
    UInt32 uiHeight, UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    const UInt32* sourceWords = (const UInt32*)pucSrc;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiRM, m_ucRS, m_ucRQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiGM, m_ucGS, m_ucGQ);
            *(pucDest++) = NI_UNPACK_PIXEL(sourceWords, kSrcBits,
                m_uiBM, m_ucBS, m_ucBQ);
            *(pucDest++) = 255;
            sourceWords++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E1A0 XB1.2.1 0x82610618 PC1.2 0x008E9B20 PC1.1 0x0073BBF0 PC1.0 0x0073BDA0 XB1.0 ?.
void NiDevImageConverter::ConvertBUMPLUMA32To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 u = *(pucSrc++);
            UInt8 v = *(pucSrc++);
            UInt8 luma = *(pucSrc++);
            pucSrc++;
            *destinationWords = (UInt32)(
                NI_PACK_PIXEL(u, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(v, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(luma, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            destinationWords++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E240 XB1.2.1 0x826106C8 PC1.2 0x008E9BC0 PC1.1 0x0073BC80 PC1.0 0x0073BE30 XB1.0 ?.
void NiDevImageConverter::ConvertBUMPLUMA32To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 u = *(pucSrc++);
            UInt8 v = *(pucSrc++);
            UInt8 luma = *(pucSrc++);
            pucSrc++;
            *puiW = (unsigned short)(
                NI_PACK_PIXEL(u, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(v, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(luma, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            puiW++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E300 XB1.2.1 0x82610788 PC1.2 0x008E9C80 PC1.1 0x0073BD20 PC1.0 0x0073BED0 XB1.0 ?.
void NiDevImageConverter::ConvertBUMP16To32(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    UInt32* destinationWords = (UInt32*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 u = *(pucSrc++);
            UInt8 v = *(pucSrc++);
            *destinationWords = (UInt32)(
                NI_PACK_PIXEL(u, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(v, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(0xFFFFFFFF, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            destinationWords++;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071E390 XB1.2.1 0x82610838 PC1.2 0x008E9D10 PC1.1 0x0073BDA0 PC1.0 0x0073BF50 XB1.0 ?.
void NiDevImageConverter::ConvertBUMP16To16(UInt32 uiWidth, UInt32 uiHeight,
    UInt32 uiDestSize, UInt8* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const UInt8* pucSrc, const PixelBits& kSrcBits)
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (UInt32 y = 0; y < uiHeight; y++)
    {
        for (UInt32 x = 0; x < uiWidth; x++)
        {
            UInt8 u = *(pucSrc++);
            UInt8 v = *(pucSrc++);
            *puiW = (unsigned short)(
                NI_PACK_PIXEL(u, kDestBits, m_uiRM,
                    m_ucRS, m_ucRQ) |
                NI_PACK_PIXEL(v, kDestBits, m_uiGM,
                    m_ucGS, m_ucGQ) |
                NI_PACK_PIXEL(0xFFFFFFFF, kDestBits, m_uiAM,
                    m_ucAS, m_ucAQ));
            puiW++;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (strcpy -> NiStrcpy; +,NI_MAX_PATH).
// FUNCTION PC1.2.1 0x0071E460 XB1.2.1 0x82610AD8 PC1.2 0x008E9DE0 PC1.1 0x0073BE50 PC1.0 0x0073C000 XB1.0 ?.
bool NiDevImageConverter::CanReadImageFile(const char* pcFilename) const
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[NI_MAX_PATH];
    NiStrcpy(acStandardFilename, NI_MAX_PATH, pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename, 
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            delete pkIstr;
            return true;
        }
    }

    return false;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 1.2.2.6 (NI_MAX_PATH -> 260; strcpy -> NiStrcpy; +,sizeof(acStandardFilename); +,uiNumFaces).
// FUNCTION PC1.2.1 0x0071E550 XB1.2.1 0x82610BD8 PC1.2 0x008E9ED0 PC1.1 0x0073BF40 PC1.0 0x0073C0F0 XB1.0 ?.
bool NiDevImageConverter::ReadImageFileInfo(const char* pcFilename,
    NiPixelFormat& kFmt, bool& bMipmap, UInt32& uiWidth, UInt32& uiHeight,
    UInt32& uiNumFaces)
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[260];
    NiStrcpy(acStandardFilename, sizeof(acStandardFilename), pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename,
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            if (pkReader->ReadHeader(*pkIstr, uiWidth, uiHeight, kFmt, bMipmap,
                uiNumFaces))
            {
                delete pkIstr;
                return true;
            }

            delete pkIstr;
        }
    }

    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NI_MAX_PATH -> 260; strcpy -> NiStrcpy; +,sizeof(acStandardFilename)).
// FUNCTION PC1.2.1 0x0071E690 XB1.2.1 0x82610D38 PC1.2 0x008EA010 PC1.1 0x0073C070 PC1.0 0x0073C220 XB1.0 ?.
NiPixelData* NiDevImageConverter::ReadImageFile(const char* pcFilename, NiPixelData* pkOptDest)
{
    NiTListIterator pkIter = m_kReaders.GetHeadPos();

    char acStandardFilename[260];
    NiStrcpy(acStandardFilename, sizeof(acStandardFilename), pcFilename);
    NiStandardizeFilePath(acStandardFilename);
    NiFilename kFileName(acStandardFilename);
    const char* pcExt = kFileName.GetExt();

    while (pkIter)
    {
        NiImageReader* pkReader = m_kReaders.GetNext(pkIter);

        if (pkReader->CanReadFile(pcExt))
        {
            NiFile* pkIstr = NiFile::GetFile(acStandardFilename,
                NiFile::READ_ONLY);
            if ((!pkIstr) || (!(*pkIstr)))
            {
                delete pkIstr;
                return false;
            }

            NiPixelData* pkDest = pkReader->ReadFile(*pkIstr, pkOptDest);

            if (pkDest)
            {
                delete pkIstr;
                return pkDest;
            }

            delete pkIstr;
        }
    }

    return NULL;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071B600 XB1.2.1 0x82610E78 PC1.2 0x008E6F80 PC1.1 0x007392B0 PC1.0 0x00739460 XB1.0 ?.
bool NiDevImageConverter::CanConvertPixelData(const NiPixelFormat& kSrcFmt,
    const NiPixelFormat& kDestFmt) const
{
    const NiPixelFormat::Format destinationFormat = kDestFmt.GetFormat();
    const UInt32 destinationBits = kDestFmt.GetBitsPerPixel();
    const PixelBits bits(kDestFmt);

    if (kSrcFmt == kDestFmt)
        return true;
    if (!kSrcFmt.GetLittleEndian() || !kDestFmt.GetLittleEndian())
        return false;
    if (kDestFmt.GetCompressed())
        return false;
    if (destinationBits == 24 &&
        (bits.m_uiGM != 0x0000FF00 ||
        (bits.m_uiRM != 0x000000FF &&
        bits.m_uiRM != 0x00FF0000)))
        return false;

    if (kSrcFmt == NiPixelFormat::PAL4 || kSrcFmt == NiPixelFormat::PALA4)
    {
        if (destinationFormat == NiPixelFormat::FORMAT_RGB ||
            destinationFormat == NiPixelFormat::FORMAT_RGBA)
        {
            if (destinationBits != 24 && destinationBits != 32)
                return false;
        }
        else if (kDestFmt != NiPixelFormat::PAL4 &&
            kDestFmt != NiPixelFormat::PALA4)
            return false;
    }
    else if (kSrcFmt == NiPixelFormat::PAL8 || kSrcFmt == NiPixelFormat::PALA8)
    {
        if (destinationFormat == NiPixelFormat::FORMAT_RGB ||
            destinationFormat == NiPixelFormat::FORMAT_RGBA)
        {
            if (destinationBits != 16 && destinationBits != 24 &&
                destinationBits != 32)
                return false;
        }
        else if (kDestFmt != NiPixelFormat::PAL8 &&
            kDestFmt != NiPixelFormat::PALA8)
            return false;
    }
    else if (kSrcFmt == NiPixelFormat::RGB24 ||
        kSrcFmt == NiPixelFormat::RGBA32 || kSrcFmt.GetCompressed())
    {
        if (destinationFormat != NiPixelFormat::FORMAT_RGB &&
            destinationFormat != NiPixelFormat::FORMAT_RGBA &&
            destinationFormat != NiPixelFormat::FORMAT_BUMP &&
            destinationFormat != NiPixelFormat::FORMAT_BUMPLUMA)
            return false;
        if (destinationBits != 16 && destinationBits != 24 &&
            destinationBits != 32)
            return false;
    }
    else if (kSrcFmt == NiPixelFormat::BUMP16 ||
        kSrcFmt == NiPixelFormat::BUMPLUMA32)
    {
        if (destinationFormat != NiPixelFormat::FORMAT_BUMP &&
            destinationFormat != NiPixelFormat::FORMAT_BUMPLUMA)
            return false;
        if (destinationBits != 16 && destinationBits != 24 &&
            destinationBits != 32)
            return false;
    }
    else if (kSrcFmt == NiPixelFormat::RGBA16 ||
        kSrcFmt == NiPixelFormat::BGRA16)
    {
        if (destinationBits != 16 || bits.m_uiAM != 0x00008000 ||
            bits.m_uiGM != 0x000003E0)
            return false;
        if (((bits.m_uiRM != 0x0000001F) ||
            (bits.m_uiBM != 0x00007C00)) &&
            ((bits.m_uiRM != 0x00007C00) ||
            (bits.m_uiBM != 0x0000001F)))
            return false;
    }
    else
        return false;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071E790 XB1.2.1 0x82613A58 PC1.2 0x008EA110 PC1.1 0x0073C180 PC1.0 0x0073C330 XB1.0 ?.
NiPixelData* NiDevImageConverter::ConvertPixelData(const NiPixelData& kSrc, const NiPixelFormat& kDestFmt, NiPixelData* pkOptDest, bool bMipmap)
{
    NiPointer<NiPixelData> spCompressionTmp;
    const NiPixelData* pkSrcTmp = &kSrc;
    const NiPixelFormat& kSrcFmt = kSrc.GetPixelFormat();

    const NiPixelFormat& sourceFormat = kSrc.GetPixelFormat();
    if (!sourceFormat.GetLittleEndian() || !kDestFmt.GetLittleEndian())
        return 0;

    if (sourceFormat.GetCompressed() &&
        kDestFmt.GetFormat() != kSrc.GetPixelFormat().GetFormat())
    {
        spCompressionTmp = m_kCodec.ExpandCompressedData(kSrc);
        pkSrcTmp = spCompressionTmp;
    }

    NiPointer<NiPixelData> spMipmap;
    const NiPixelData* pkPostMipmap = 0;

    if (bMipmap && pkSrcTmp->GetNumMipmapLevels() <= 1 &&
        NiIsPowerOf2(pkSrcTmp->GetWidth()) &&
        NiIsPowerOf2(pkSrcTmp->GetHeight()) &&
        ((kDestFmt.GetFormat() == NiPixelFormat::FORMAT_RGB) ||
        (kDestFmt.GetFormat() == NiPixelFormat::FORMAT_RGBA) ||
        (kDestFmt.GetFormat() == NiPixelFormat::FORMAT_BUMP) ||
        (kDestFmt.GetFormat() == NiPixelFormat::FORMAT_BUMPLUMA)))
    {
        // If the optional destination is flat, then don't pass it to the
        // mipmap operation.
        spMipmap = NiDevImageConverter::GenerateMipmapLevels(pkSrcTmp, 
            pkOptDest);

        if (spMipmap)
            pkPostMipmap = spMipmap;
        else
            pkPostMipmap = pkSrcTmp;
    }
    else
    {
        pkPostMipmap = pkSrcTmp;
    }

    // If there is an optional destination, the use it unless:
    if (pkOptDest && (pkOptDest->GetPixelFormat() == kDestFmt) 
        && (!bMipmap || (pkOptDest->GetNumMipmapLevels() > 1)))
    {
        // Source equals post-mipmap equals optional destination - just
        // return the pointer to the optional dest
        if (pkOptDest == pkPostMipmap)
        {
            return pkOptDest;
        }
        else
        {
            // This will fail if the destination does not match in any way
            if (ConvertPixelDataFormat(*pkOptDest, *pkPostMipmap, -1))
                return pkOptDest;
        }
    }

    NiPointer<NiPixelData> spBumpmap;

    const NiPixelData* pkPostBumpmap = pkPostMipmap;

    // if the source data is RGB24 and the dest is BUMP or BUMP32, then we
    // convert the RGB24 to BUMP16 using forward differencing.  Alternatively,
    // if the source is RGBA32 and the dest is BUMP or BUMP32, then we
    // convert the RGBA32 to BUMPLUMA32 using forward differencing.  
    if ((kDestFmt.GetFormat() == NiPixelFormat::FORMAT_BUMP) || 
        (kDestFmt.GetFormat() == NiPixelFormat::FORMAT_BUMPLUMA))
    {
        spBumpmap = GenerateBumpMap(*pkPostMipmap, kDestFmt);

        if (spBumpmap)
            pkPostBumpmap = spBumpmap;
    }

    // allocate the required destination data
    NiPixelData* pkDest = new NiPixelData(pkPostBumpmap->GetWidth(),
        pkPostBumpmap->GetHeight(), kDestFmt,
        pkPostBumpmap->GetNumMipmapLevels(), 
        pkPostBumpmap->GetNumFaces());

    if (ConvertPixelDataFormat(*pkDest, *pkPostBumpmap, -1))
        return pkDest;
    else
        return NULL;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0071EA60 XB1.2.1 0x82613D48 PC1.2 0x008EA3E0 PC1.1 0x0073C470 PC1.0 0x0073C620 XB1.0 ?.
bool NiDevImageConverter::ConvertPixelDataFormat(NiPixelData& kDest, const NiPixelData& kSrc, int iMipmapLevel)
{

    // For now, we can only convert into RGB formats (not PAL or compressed
    // unless there is no conversion

    const NiPixelFormat& kSrcFmt = kSrc.GetPixelFormat();
    const NiPixelFormat& kDestFmt = kDest.GetPixelFormat();
    if (kSrc.GetWidth() != kDest.GetWidth())
        return false;
    if (kSrc.GetHeight() != kDest.GetHeight())
        return false;

    unsigned int uiMaxFaces = kSrc.GetNumFaces();
    if (kSrc.GetNumFaces() != kDest.GetNumFaces())
        return false;

    // if iMipmapLevel is -1, then all mimpmap levels are copied
    // The source must have at least as many mipmap levels as the dest
    unsigned int uiMinLevel, uiMaxLevel;
    if (iMipmapLevel == -1)
    {
        if (kSrc.GetNumMipmapLevels() < kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = 0;
        uiMaxLevel = kDest.GetNumMipmapLevels() - 1;
    }
    else
    {
        // If a mipmap level is specified, it must exist in the source and
        // dest
        if ((unsigned int)iMipmapLevel >= kSrc.GetNumMipmapLevels())
            return false;

        if ((unsigned int)iMipmapLevel >= kDest.GetNumMipmapLevels())
            return false;

        uiMinLevel = uiMaxLevel = (unsigned int)iMipmapLevel;
    }

    // can copy any format into the same format, even if we can't do
    // conversions involving such formats
    if (kSrcFmt == kDestFmt)
    {
        for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
        {
            for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
            {
                NiMemcpy(kDest.GetPixels(uiMip, uiFace), kSrc.GetPixels(uiMip, uiFace), kSrc.GetSizeInBytes(uiMip, uiFace));
            }
        }

        if (kSrc.GetPalette())
        {
            // Copy the palette
            if (!kDest.GetPalette())
                kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
            else
                *kDest.GetPalette() = *kSrc.GetPalette();
        }

        return true;
    }

    NiPixelFormat::Format eDestFmt = kDestFmt.GetFormat();
    NiPixelFormat::Format eSrcFmt = kSrcFmt.GetFormat();
    unsigned int uiDestBPP = kDestFmt.GetBitsPerPixel();
    unsigned int uiSrcBPP = kSrcFmt.GetBitsPerPixel();
    PixelBits kDestBits(kDestFmt);
    PixelBits kSrcBits(kSrcFmt);

    // cannot convert from any format into compressed format
    if ((eDestFmt == NiPixelFormat::FORMAT_DXT1) ||
        (eDestFmt == NiPixelFormat::FORMAT_DXT3) ||
        (eDestFmt == NiPixelFormat::FORMAT_DXT5))
    {
        return false;
    }

    // When dealing with 24-bit data, only support B8G8R8 and R8G8B8
    if ((uiDestBPP == 24) && ((kDestBits.m_uiGM != 0x00ff00) || 
        ((kDestBits.m_uiRM != 0x0000ff) && (kDestBits.m_uiRM != 0xff0000))))
    {
        return false;
    }

    ConverterFunc pfnConverter = NULL;

    if (kSrcFmt == NiPixelFormat::PAL4)
    {
        if (!kSrc.GetPalette())
            return false;

        // Destination formats are PALA4, 
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPAL4To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPAL4To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PALA4) 
        {
            // Copy the image data and the palette, putting 255's in the
            // alpha components of the palette entries
            for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
            {
                for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel;
                    uiMip++)
                {
                    NiMemcpy(kDest.GetPixels(uiMip, uiFace), kSrc.GetPixels(uiMip, uiFace), kSrc.GetSizeInBytes(uiMip, uiFace));
                }
            }

            if (kSrc.GetPalette())
            {
                if (!kDest.GetPalette())
                    kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *kDest.GetPalette() = *kSrc.GetPalette();

                NiPalette::PaletteEntry* pkEntries 
                    = kDest.GetPalette()->GetEntries();

                unsigned int uiEntries = kDest.GetPalette()->GetNumEntries();

                for (unsigned int i = 0; i < uiEntries; i++)
                {
                    pkEntries->m_ucAlpha = 255;
                }

                return true;
            }
            else 
            {
                return false;
            }
        }
        else
        {
            // The equal formats case above handled PAL4 to PAL4, and the
            // case just above this handled PAL4 to PALA4
            // So, this must be a non-4-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PALA4)
    {
        if (!kSrc.GetPalette())
            return false;

        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPAL4To24; // FOLDED of PALA4To24 (ICF)
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPALA4To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PAL4) 
        {
            // Copy the image data and the palette, creating the palette with
            // no alpha
            for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
            {
                for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel;
                    uiMip++)
                {
                    NiMemcpy(kDest.GetPixels(uiMip, uiFace), kSrc.GetPixels(uiMip, uiFace), kSrc.GetSizeInBytes(uiMip, uiFace));
                }
            }

            if (kSrc.GetPalette())
            {
                kDest.SetPalette(new NiPalette(false, 16,
                    kSrc.GetPalette()->GetEntries()));

                return true;
            }
            else
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PALA4 to PALA4, and the
            // case just above this handled PALA4 to PAL4
            // So, this must be a non-4-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PAL8)
    {
        if (!kSrc.GetPalette())
            return false;

        // Destination formats are PALA8, 16 bit RGB(A), 24 bit RGB
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertPAL8To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To24; // FOLDED of PAL8To24 (ICF)
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPAL8To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PALA8) 
        {
            // Copy the image data and the palette, putting 255's in the
            // alpha components of the palette entries
            for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
            {
                for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel;
                    uiMip++)
                {
                    NiMemcpy(kDest.GetPixels(uiMip, uiFace), kSrc.GetPixels(uiMip, uiFace), kSrc.GetSizeInBytes(uiMip, uiFace));
                }
            }

            if (kSrc.GetPalette())
            {
                if (!kDest.GetPalette())
                    kDest.SetPalette(new NiPalette(*kSrc.GetPalette()));
                else
                    *kDest.GetPalette() = *kSrc.GetPalette();

                NiPalette::PaletteEntry* pkEntries 
                    = kDest.GetPalette()->GetEntries();

                unsigned int uiEntries = kDest.GetPalette()->GetNumEntries();

                for (unsigned int i = 0; i < uiEntries; i++)
                {
                    pkEntries->m_ucAlpha = 255;
                }

                return true;
            }
            else
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PAL8 to PAL8, and the
            // case just above this handled PAL8 to PALA8
            // So, this must be a non-8-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::PALA8)
    {
        if (!kSrc.GetPalette())
            return false;

        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertPALA8To32;
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::PAL8) 
        {
            // Copy the image data and the palette, creating the palette with
            // no alpha
            for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
            {
                for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel;
                    uiMip++)
                {
                    NiMemcpy(kDest.GetPixels(uiMip, uiFace), kSrc.GetPixels(uiMip, uiFace), kSrc.GetSizeInBytes(uiMip, uiFace));
                }
            }

            if (kSrc.GetPalette())
            {
                kDest.SetPalette(new NiPalette(false, 256,
                    kSrc.GetPalette()->GetEntries()));

                return true;
            }
            else 
            {
                return false;
            }

        }
        else
        {
            // The equal formats case above handled PALA8 to PALA8, and the
            // case just above this handled PALA8 to PAL8
            // So, this must be a non-8-bit palette format.  We can't
            // convert that
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGB24)
    {
        // Destination formats are 16 bit RGB(A), 24 bit RGB(A) 
        // and 32 bit RGB(A)    
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To24;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertRGB24To32;
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGBA32)
    {
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To16;
            else if (uiDestBPP == 24)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To24; 
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertRGBA32To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::BUMP16)
    {
        if ((eDestFmt == NiPixelFormat::FORMAT_BUMP) || 
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertBUMP16To16;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertBUMP16To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::BUMPLUMA32)
    {
        if ((eDestFmt == NiPixelFormat::FORMAT_BUMP) || 
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA))
        {
            if (uiDestBPP == 16)
                pfnConverter = &NiDevImageConverter::ConvertBUMPLUMA32To16;
            else if (uiDestBPP == 32)
                pfnConverter = &NiDevImageConverter::ConvertBUMPLUMA32To32; 
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    else if (kSrcFmt == NiPixelFormat::RGBA16 &&
        kDestFmt == NiPixelFormat::BGRA16)
    {
        pfnConverter 
            = &NiDevImageConverter::ConvertRGBA16ToBGRA16;
    }
    else if (kSrcFmt == NiPixelFormat::BGRA16 &&
        kDestFmt == NiPixelFormat::RGBA16)
    {
        pfnConverter 
            = &NiDevImageConverter::ConvertBGRA16ToRGBA16;

    }
    else
    {

        // Was not a conversion from standard format to odd format
        // Perhaps it is a conversion from an odd format to a standard format
        // We only support conversions to RGB24 and RGBA32
        // Also, only 16, 24 and 32-bit sources are supported
        if ((eSrcFmt != NiPixelFormat::FORMAT_RGB) && 
            (eSrcFmt != NiPixelFormat::FORMAT_RGBA))
        {
            return false;
        }

        if (kDestFmt == NiPixelFormat::RGBA32)
        {
            if (uiSrcBPP == 16)
            {
                if (kSrcBits.m_uiAM)
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert16AlphaToRGBA32;
                }
                else
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert16NoAlphaToRGBA32;
                }
            }
            else if (uiSrcBPP == 24)
            {
                pfnConverter = &NiDevImageConverter::Convert24ToRGBA32;
            }
            else if (uiSrcBPP == 32)
            {
                if (kSrcBits.m_uiAM)
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert32AlphaToRGBA32;
                }
                else
                {
                    pfnConverter 
                        = &NiDevImageConverter::Convert32NoAlphaToRGBA32;
                }
            }
            else
                return false;
        }
        else if (kDestFmt == NiPixelFormat::RGB24)
        {
            if (uiSrcBPP == 16)
                pfnConverter = &NiDevImageConverter::Convert16ToRGB24;
            else if (uiSrcBPP == 24)
                pfnConverter = &NiDevImageConverter::Convert24ToRGB24;
            else if (uiSrcBPP == 32)
                pfnConverter = &NiDevImageConverter::Convert32ToRGB24;
            else
                return false;
        }
        else
        {
            return false;
        }
    }
    
    for (unsigned int uiFace = 0; uiFace < uiMaxFaces; uiFace++)
    {
        for (unsigned int uiMip = uiMinLevel; uiMip <= uiMaxLevel; uiMip++)
        {
            (*pfnConverter)(kDest.GetWidth(uiMip, uiFace), 
                kDest.GetHeight(uiMip, uiFace),
                kDest.GetSizeInBytes(uiMip, uiFace),
                kDest.GetPixels(uiMip, uiFace), kSrc.GetPalette(), 
                kDestBits, kSrc.GetPixels(uiMip, uiFace), kSrcBits);
        }
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0071F4A0 XB1.2.1 0x82614918 PC1.2 0x008EAE20 PC1.1 0x0073CEF0 PC1.0 0x0073D0A0 XB1.0 ?.
NiPixelData* NiDevImageConverter::GenerateMipmapPyramidFromFiles(const char* apcFilenames[], UInt32 uiNumLevels, const NiPixelData* pkSrc)
{
    if (!apcFilenames[0])
        return 0;

    NiPixelData* pkDest;
    NiPixelFormat kFmt;
    bool bMipmap;
    unsigned int uiWidth;
    unsigned int uiHeight;
    unsigned int uiNumFaces;

    if (ReadImageFileInfo(apcFilenames[0], kFmt, bMipmap, uiWidth, uiHeight,
        uiNumFaces))
    {
        if(uiNumFaces != 1)
            return 0;

        pkDest = new NiPixelData(uiWidth, uiHeight, kFmt, uiNumLevels);

        if (!pkDest)
            return 0;

        for (unsigned int i = 0; i < uiNumLevels; i++)
        {
            if (!apcFilenames[i])
            {
                delete pkDest;
                return 0;
            }

            NiPointer<NiPixelData> spLevel;

            if (i == 0 && pkSrc)
                spLevel = (NiPixelData*)pkSrc;
            else
                spLevel = ReadImageFile(apcFilenames[i], NULL);

            if (!spLevel)
            {
                delete pkDest;
                return 0;
            }

            unsigned int uiDestSize = pkDest->GetSizeInBytes(i);

            if (uiDestSize != spLevel->GetSizeInBytes())
            {
                delete pkDest;
                return 0;
            }

            NiMemcpy(pkDest->GetPixels(i), spLevel->GetPixels(), uiDestSize);

            if (!i && kFmt.GetPalettized())
            {
                // Use the palette from the base image
                pkDest->SetPalette(spLevel->GetPalette());
            }
        }
    }
    else
    {
        return 0;
    }

    return pkDest;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B820 XB1.2.1 0x8260FA98 PC1.2 0x008E71A0 PC1.1 0x007394D0 PC1.0 0x00739680 XB1.0 ?.
bool NiDevImageConverter::IsASupportedMipmapGenerationFormat(const NiPixelFormat& kSrcFmt) const
{
    if (IsAnAlphaSupportedMipmapGenerationFormat(kSrcFmt) ||
        IsANonAlphaSupportedMipmapGenerationFormat(kSrcFmt))
        return true;
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B850 XB1.2.1 ? PC1.2 0x008E71D0 PC1.1 0x00739500 PC1.0 0x007396B0 XB1.0 ?.
bool NiDevImageConverter::IsAnAlphaSupportedMipmapGenerationFormat(const NiPixelFormat& kSrcFmt) const
{
    if ((kSrcFmt == NiPixelFormat::PALA4) ||
        (kSrcFmt == NiPixelFormat::PALA8) ||
        (kSrcFmt == NiPixelFormat::RGBA32))
        return true;
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071B890 XB1.2.1 ? PC1.2 0x008E7210 PC1.1 0x00739540 PC1.0 0x007396F0 XB1.0 ?.
bool NiDevImageConverter::IsANonAlphaSupportedMipmapGenerationFormat(const NiPixelFormat& kSrcFmt) const
{
    if ((kSrcFmt == NiPixelFormat::PAL4) ||
        (kSrcFmt == NiPixelFormat::PAL8) || 
        (kSrcFmt == NiPixelFormat::RGB24))
        return true;
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0071B8D0 XB1.2.1 0x82611280 PC1.2 0x008E7250 PC1.1 0x00739580 PC1.0 0x00739730 XB1.0 ?.
NiPixelData* NiDevImageConverter::GenerateMipmapLevels(const NiPixelData* pkSrc, NiPixelData* pkOptDest)
{
    const NiPixelFormat& kSrcFmt = pkSrc->GetPixelFormat();
    unsigned int uiFineRowStride;

    NiPixelFormat kDestFmt;

    if (IsANonAlphaSupportedMipmapGenerationFormat(kSrcFmt))
    {
        kDestFmt = NiPixelFormat::RGB24;
        uiFineRowStride = pkSrc->GetWidth()*3;
    }
    else if (IsAnAlphaSupportedMipmapGenerationFormat(kSrcFmt))
    {
        kDestFmt = NiPixelFormat::RGBA32;
        uiFineRowStride = pkSrc->GetWidth()*4;
    }
    else
        return NULL;

    NiPixelData* pkDest = 0;

    if (pkOptDest && (pkOptDest->GetPixelFormat() == kDestFmt) &&
        (pkOptDest->GetNumMipmapLevels() > 1) && 
        pkOptDest->GetNumFaces() == pkSrc->GetNumFaces())
    {
        pkDest = pkOptDest;
    }

    if (!pkDest)
    {
        pkDest = new NiPixelData(pkSrc->GetWidth(), pkSrc->GetHeight(), 
            kDestFmt, 0, pkSrc->GetNumFaces());
    }

    unsigned int uiMipmapLevels = pkDest->GetNumMipmapLevels();

    // if the source and the dest are not the same object, then we need to
    // copy/reformat the base mipmap level to the destination
    if (pkSrc != pkDest)
    {
        if(!ConvertPixelDataFormat(*pkDest, *pkSrc))
            return NULL;
    }

    for (unsigned int uiFace = 0; uiFace < pkSrc->GetNumFaces(); uiFace++)
    {
        if (kDestFmt == NiPixelFormat::RGB24)
        {
            unsigned int i, j, k;
            for (k = 1; k < uiMipmapLevels; k++)
            {
                const unsigned char* pucFine =
                    pkDest->GetPixels(k - 1, uiFace);
                unsigned char* pucCoarse = pkDest->GetPixels(k, uiFace);

                unsigned int uiCoarseWidth = pkDest->GetWidth(k, uiFace);
                unsigned int uiCoarseHeight = pkDest->GetHeight(k, uiFace);
                unsigned int uiFineRowStride =
                    pkDest->GetWidth(k - 1, uiFace) * 3;

                if (pkDest->GetWidth(k - 1, uiFace) == 1)
                {
                    // if the fine level has a width of one, must special-case
                    for (j = 0; uiCoarseHeight > j; j++)
                    {
                        *(pucCoarse++) = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[3]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[4]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[5]) >> 1;

                        // step down two pixels
                        pucFine += 6; 
                    }
                }
                else if (pkDest->GetHeight(k - 1, uiFace) == 1)
                {
                    // if the fine level has a height of one, must special-case
                    for (i = 0; i < uiCoarseWidth; i++)
                    {
                        *(pucCoarse++) = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[3]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[4]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[5]) >> 1;

                        pucFine += 6; // step over two pixels
                    }
                }
                else
                {
                    for (j = 0; j < uiCoarseHeight; j++)
                    {
                        for (i = 0; i < uiCoarseWidth; i++)
                        {
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[0] 
                                + (unsigned int)pucFine[3] +
                                (unsigned int)pucFine[uiFineRowStride] +
                                (unsigned int)pucFine[uiFineRowStride + 3])
                                    >> 2;
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[1] +
                                (unsigned int)pucFine[4] +
                                (unsigned int)pucFine[uiFineRowStride + 1] +
                                (unsigned int)pucFine[uiFineRowStride + 4])
                                    >> 2;
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[2] + 
                                (unsigned int)pucFine[5] +
                                (unsigned int)pucFine[uiFineRowStride + 2] +
                                (unsigned int)pucFine[uiFineRowStride + 5])
                                    >> 2;

                            pucFine += 6; // step over two pixels
                        }
                
                        pucFine += uiFineRowStride;
                    }
                }
            }
        }
        else if (kDestFmt == NiPixelFormat::RGBA32)
        {
            unsigned int i, j, k;
            for (k = 1; k < uiMipmapLevels; k++)
            {
                const unsigned char* pucFine =
                    pkDest->GetPixels(k - 1, uiFace);
                unsigned char* pucCoarse = pkDest->GetPixels(k, uiFace);

                unsigned int uiCoarseWidth = pkDest->GetWidth(k, uiFace);
                unsigned int uiCoarseHeight = pkDest->GetHeight(k, uiFace);
                unsigned int uiFineRowStride =
                    pkDest->GetWidth(k - 1, uiFace) * 4;

                if (pkDest->GetWidth(k - 1, uiFace) == 1)
                {
                    // if the fine level has a width of one, must special-case
                    for (j = 0; j < uiCoarseHeight; j++)
                    {
#ifdef VIBLIVION
                        *(pucCoarse++) = ((unsigned int)pucFine[0]
                            + (unsigned int)pucFine[4] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1]
                            + (unsigned int)pucFine[5] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2]
                            + (unsigned int)pucFine[6] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[3]
                            + (unsigned int)pucFine[7] + 1) >> 1;
#else
                        *(pucCoarse++) = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[4]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[5]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[6]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[3] + 
                            (unsigned int)pucFine[7]) >> 1;
#endif

                        // step down two pixels
                        pucFine += 8; 
                    }
                }
                else if (pkDest->GetHeight(k - 1) == 1)
                {
                    // if the fine level has a height of one, must special-case
                    for (i = 0; i < uiCoarseWidth; i++)
                    {
#ifdef VIBLIVION
                        *(pucCoarse++) = ((unsigned int)pucFine[0]
                            + (unsigned int)pucFine[4] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1]
                            + (unsigned int)pucFine[5] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2]
                            + (unsigned int)pucFine[6] + 1) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[3]
                            + (unsigned int)pucFine[7] + 1) >> 1;
#else
                        *(pucCoarse++) = ((unsigned int)pucFine[0] 
                            + (unsigned int)pucFine[4]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[1] +
                            (unsigned int)pucFine[5]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[2] + 
                            (unsigned int)pucFine[6]) >> 1;
                        *(pucCoarse++) = ((unsigned int)pucFine[3] + 
                            (unsigned int)pucFine[7]) >> 1;
#endif

                        pucFine += 8; // step over two pixels
                    }
                }
                else
                {
                    for (j = 0; j < uiCoarseHeight; j++)
                    {
                        for (i = 0; i < uiCoarseWidth; i++)
                        {
#ifdef VIBLIVION
                            *(pucCoarse++)
                                = ((unsigned int)pucFine[0]
                                + (unsigned int)pucFine[4] +
                                (unsigned int)pucFine[uiFineRowStride] +
                                (unsigned int)pucFine[uiFineRowStride + 4] + 2)
                                    >> 2;
                            *(pucCoarse++)
                                = ((unsigned int)pucFine[1] +
                                (unsigned int)pucFine[5] +
                                (unsigned int)pucFine[uiFineRowStride + 1] +
                                (unsigned int)pucFine[uiFineRowStride + 5] + 2)
                                    >> 2;
                            *(pucCoarse++)
                                = ((unsigned int)pucFine[2] +
                                (unsigned int)pucFine[6] +
                                (unsigned int)pucFine[uiFineRowStride + 2] +
                                (unsigned int)pucFine[uiFineRowStride + 6] + 2)
                                    >> 2;
                            *(pucCoarse++)
                                = ((unsigned int)pucFine[3] +
                                (unsigned int)pucFine[7] +
                                (unsigned int)pucFine[uiFineRowStride + 3] +
                                (unsigned int)pucFine[uiFineRowStride + 7] + 2)
                                    >> 2;
#else
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[0] 
                                + (unsigned int)pucFine[4] +
                                (unsigned int)pucFine[uiFineRowStride] + 
                                (unsigned int)pucFine[uiFineRowStride + 4])
                                    >> 2;
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[1] +
                                (unsigned int)pucFine[5] +
                                (unsigned int)pucFine[uiFineRowStride + 1] + 
                                (unsigned int)pucFine[uiFineRowStride + 5])
                                    >> 2;
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[2] + 
                                (unsigned int)pucFine[6] +
                                (unsigned int)pucFine[uiFineRowStride + 2] + 
                                (unsigned int)pucFine[uiFineRowStride + 6])
                                    >> 2;
                            *(pucCoarse++) 
                                = ((unsigned int)pucFine[3] + 
                                (unsigned int)pucFine[7] +
                                (unsigned int)pucFine[uiFineRowStride + 3] + 
                                (unsigned int)pucFine[uiFineRowStride + 7])
                                    >> 2;
#endif

                            pucFine += 8; // step over two pixels
                        }
                
                        pucFine += uiFineRowStride;
                    }
                }
            }
        }
    }

    return pkDest;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071F800 XB1.2.1 ? PC1.2 0x008EB180 PC1.1 0x0073D250 PC1.0 0x0073D400 XB1.0 ?.
NiImageReaderList& NiDevImageConverter::GetImageReaderList()
{
    return m_kReaders;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071BF20 XB1.2.1 ? PC1.2 0x008E78A0 PC1.1 0x00739BE0 PC1.0 0x00739D90 XB1.0 ?.
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormat(
    Platform ePlatform, const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt,
    const NiPixelFormat& kDesiredFmt) const
{
    const NiPixelFormat* destinationFormat = 0;
    if (ePlatform != ANY)
    {
        if (ePlatform == XENON)
            destinationFormat = FindClosestPixelFormatDX9(kFmtPrefs,
                kSrcFmt, kDesiredFmt);
        return destinationFormat;
    }

    destinationFormat = &kDesiredFmt;
    if ((kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_PAL ||
        kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_PALALPHA ||
        kDesiredFmt.GetBitsPerPixel() == 16) &&
        kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        destinationFormat = &NiPixelFormat::RGBA32;
    }
    return destinationFormat;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiNew -> new).
// FUNCTION PC1.2.1 0x0071BE30 XB1.2.1 0x826118E8 PC1.2 0x008E77B0 PC1.1 0x00739AE0 PC1.0 0x00739C90 XB1.0 ?.
NiPixelData* NiDevImageConverter::ConvertForPlatform(Platform ePlatform, const NiTexture::FormatPrefs& kPrefs, const NiPixelData* pkSrc, const NiPixelFormat& kDesiredFormat)
{
    assert(pkSrc);
    const NiPixelFormat& kSrcFmt = pkSrc->GetPixelFormat();

    const NiPixelFormat* pkDestFmt = FindClosestPixelFormat(ePlatform, 
        kPrefs, kSrcFmt, kDesiredFormat);

    if (pkDestFmt == &kSrcFmt)
    {
        // don't convert, since pkSrc is already in correct format
        return (NiPixelData*)pkSrc;
    }

    if (pkDestFmt == NULL)
    {
        return NULL;
    }

    if (*pkDestFmt == pkSrc->GetPixelFormat())
        return (NiPixelData*)pkSrc;

    if (CanConvertPixelData(pkSrc->GetPixelFormat(),*pkDestFmt) == false)
    {
        return NULL;
    }

    // allocate the required destination data
    NiPixelData* pkDest = new NiPixelData(pkSrc->GetWidth(), 
        pkSrc->GetHeight(), *pkDestFmt, pkSrc->GetNumMipmapLevels(),
        pkSrc->GetNumFaces());

    if (ConvertPixelDataFormat(*pkDest, *pkSrc, -1))
        return pkDest;
    else
        return NULL;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0071BF70 XB1.2.1 ? PC1.2 0x008E78F0 PC1.1 0x00739C40 PC1.0 0x00739DF0 XB1.0 ?.
const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatDX9(
    const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt,
    const NiPixelFormat& kDesiredFmt) const
{
    bool sourceAlpha;
    if (kSrcFmt.GetPalettized())
    {
        sourceAlpha = kSrcFmt.GetFormat() ==
            NiPixelFormat::FORMAT_PALALPHA;
    }
    else
    {
        sourceAlpha = kSrcFmt.GetBits(NiPixelFormat::COMP_ALPHA) > 0;
    }
    if (kSrcFmt.GetCompressed())
        sourceAlpha = true;

    // Oblivion's reduced DX9 preference ABI uses layout 13 for its 128-bit
    // destination and layout 12 for its 64-bit destination.
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_64)
        return &NiPixelFormat::RGBA128;
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_32)
        return &NiPixelFormat::RGBA64;
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
        return &NiPixelFormat::BGRA8888;
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        return sourceAlpha ? &NiPixelFormat::BGRA4444 :
            &NiPixelFormat::BGR565;
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
        kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4)
        return sourceAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
            return &NiPixelFormat::DXT1;
        else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
            return &NiPixelFormat::DXT3;
        else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
            return &NiPixelFormat::DXT5;
        return sourceAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
        return &NiPixelFormat::BUMPLUMA32;

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        if (kDesiredFmt.GetPalettized() || kDesiredFmt.GetCompressed())
        {
            if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
                return &NiPixelFormat::DXT1;
            else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
                return &NiPixelFormat::DXT3;
            else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
                return &NiPixelFormat::DXT5;
            return sourceAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;
        }
        if (kDesiredFmt.GetBitsPerPixel() == 16)
            return sourceAlpha ? &NiPixelFormat::BGRA4444 :
                &NiPixelFormat::BGR565;
        if (kDesiredFmt.GetBitsPerPixel() == 64)
            return &NiPixelFormat::RGBA64;
        if (kDesiredFmt.GetBitsPerPixel() == 128)
            return &NiPixelFormat::RGBA128;
    }

    return &NiPixelFormat::BGRA8888;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071F810 XB1.2.1 0x82613A28 PC1.2 0x008EB190 PC1.1 0x0073D260 PC1.0 0x0073D410 XB1.0 ?.
void NiDevImageConverter::AddReader(NiImageReader* pkReader)
{
    m_kReaders.AddTail(pkReader);
}

// FUNCTION PC1.2.1 0x0071F710 XB1.2.1 ? PC1.2 0x008EB090 PC1.1 0x0073D160 PC1.0 0x0073D310 XB1.0 ?.

// FUNCTION PC1.2.1 0x0071F700 XB1.2.1 ? PC1.2 0x008EB080 PC1.1 F0x0073D110 PC1.0 F0x0073D2C0 XB1.0 ?.

