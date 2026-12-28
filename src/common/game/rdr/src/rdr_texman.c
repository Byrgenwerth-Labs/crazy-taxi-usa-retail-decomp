// rdr_texman.c -- brings textures into the memory of the graphics chip (GS), where only few have room at a time, and exchanges the colours of cars

#include "common.h"

char gClutSwapName[14][32] = {
    "C0Z_box_picup_sideA",
    "C0Z_wagon_sedan_sideA",
    "C0Z_wagon_f_rA",
    "C0Z_topA",
    "C0Z_sedan2_f_rA",
    "C0Z_sedan_f_rA",
    "C0Z_RV_comp_sideA2",
    "C0Z_picup_nidai",
    "C0Z_picup_f_rA",
    "C0Z_jeep_f_rA",
    "C0Z_comp_f_rA2",
    "C0Z_box_f_rA",
    "C0Z_ice_sedan2_sidea",
    "C0Z_pictrunka"
};
sRdrTexMan gRdrTexMan;
char *gClutSwapPtr[14][32];
u32 gClutSwapLoaded[14][32];

static void Rdr_TexUploadWithMips(sRdrDmaStream *pVifStream, sGfxTexture *pTex);

/*
================
BitCount

Returns the power of two that wd is, from 1 to 1024, and 0 for any other number. The GS wants the sizes of textures that way
================
*/
static s32 BitCount(s32 wd)
{
    switch (wd) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    case 64:
        return 6;
    case 128:
        return 7;
    case 256:
        return 8;
    case 512:
        return 9;
    case 1024:
        return 10;
    }

    return 0;
}

/*
================
Rdr_TexInit

Gets the memory for the packets of two frames, and says which part of the GS's memory is for textures
================
*/
void Rdr_TexInit(void)
{
    sRdrTexMan *pTexMan = &gRdrTexMan;

    pTexMan->apGifBuff[0] = (u64 *) Mem_Malloc(192 * 1024, "TexMan GifTag Buffers");
    pTexMan->apGifBuff[1] = (u64 *) Mem_Malloc(192 * 1024, "TexMan GifTag Buffers");

    pTexMan->vramBuffStart = 400 * 8192;                   // behind the pictures and the depths, where the shadow buffer lies, too
    pTexMan->vramBuffEnd = 4096 * 1024;
    pTexMan->vramBuffPtr = pTexMan->vramBuffStart;

    pTexMan->uploadNum = 1;
}

/*
================
Rdr_TexTerm

Does nothing any more. Something stood here that has left no instructions
================
*/
void Rdr_TexTerm(void)
{
}

/*
================
Rdr_TexStartFrame

Begins a new frame: all textures have to be brought into the GS's memory again
================
*/
void Rdr_TexStartFrame(u32 frameNo)
{
    sRdrTexMan *pTexMan = &gRdrTexMan;

    pTexMan->uploadNum++;
    pTexMan->vramBuffPtr = pTexMan->vramBuffStart;
    pTexMan->pGifPtr = pTexMan->apGifBuff[frameNo & 1];
}

/*
================
Rdr_TexFixup

Writes the tex0 of a shape's textures into its packet, at the places in pFixList, because only this frame decides where in the GS's memory they are
================
*/
void Rdr_TexFixup(sRdrTexFix *pFixList, u32 fixListSize)
{
    sGfxTexture *pTex;
    u32 lp;

    for (lp = 0; lp < fixListSize; lp++) {
        pTex = pFixList[lp].pTex;
        pFixList[lp].fixVal = pTex->tex0;
    }
}

/*
================
Rdr_TexUploadPath2

Adds the texture to the list, so that it is in the GS's memory when the shapes behind it are drawn, and sets its tex0. Nothing happens if this frame
has it there already. The picture comes in chunks that each fill pages of the GS: one beside the other, or one below the other
================
*/
void Rdr_TexUploadPath2(sRdrDmaStream *pVifStream, sGfxTexture *pTex)
{
    u32 upChunkSize;
    u8 *pUpData;
    u32 qwc;
    u32 fmt;
    u32 bpp;
    u32 pageWidth;
    u32 pageHeight;
    u32 reqTPages;
    u32 chunkX;
    u32 chunkY;
    u32 offsetBlock;
    u32 offsetPage;
    u32 vramStart;
    u32 vramClut;
    sRdrTexMan *pTexMan;

    if (pTex->mip_levels) {
        Rdr_TexUploadWithMips(pVifStream, pTex);
        return;
    }

    pTexMan = &gRdrTexMan;

    if (pTex->loaded == pTexMan->uploadNum) {
        return;
    }

    pTex->loaded = pTexMan->uploadNum;

    fmt = pTex->format;

    switch (fmt) {
    case SCE_GS_PSMCT32:
        bpp = 32;
        pageWidth = 64;
        pageHeight = 32;
        break;
    case SCE_GS_PSMCT16:
        bpp = 16;
        pageWidth = 64;
        pageHeight = 64;
        break;
    case SCE_GS_PSMT8:
        bpp = 8;
        pageWidth = 128;
        pageHeight = 64;
        break;
    case SCE_GS_PSMT4:
        bpp = 4;
        pageWidth = 128;
        pageHeight = 128;
        break;
    default:
        bpp = 0xFFFFFFFF;
        pageWidth = 0;
        pageHeight = 0;
        break;
    }

    upChunkSize = pTex->chunkWidth * pTex->chunkHeight * bpp / 8;

    reqTPages = pTex->texNumPages;

    // from here on places in the GS's memory count in blocks of 256 bytes; 32 of them are a page
    vramStart = pTexMan->vramBuffPtr / 256;
    pTexMan->vramBuffPtr += reqTPages * 8192;

    if (bpp <= 8) {
        // the table of colours goes to the end of the last page, or, if the picture is smaller than a page, of the first
        if (pTex->wd >= pageWidth && pTex->ht >= pageHeight) {
            vramClut = vramStart + (reqTPages - 1) * 32;
        } else {
            if (bpp == 8) {
                vramClut = vramStart + 28;
            } else {
                vramClut = vramStart + 31;
            }
        }

        pTex->clutIdx = vramClut * 256;

        if (bpp == 8) {
            qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, SCE_GS_PSMCT32, pTex->clutIdx, 16, 16, 1, 64);
            Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
            Rdr_AddDmaRefDirect(pVifStream, pTex->pClut, 64);
            pTexMan->pGifPtr += qwc * 2;
        } else {
            qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, SCE_GS_PSMCT32, pTex->clutIdx, 8, 2, 1, 4);
            Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
            Rdr_AddDmaRefDirect(pVifStream, pTex->pClut, 4);
            pTexMan->pGifPtr += qwc * 2;
        }
    }

    pUpData = pTex->pBitmap;

    pTex->idx = vramStart * 256;

    if (pTex->numChunksHigh == 1) {
        for (chunkX = 0; chunkX < pTex->numChunksWide; chunkX++) {
            if (fmt == SCE_GS_PSMT8 || fmt == SCE_GS_PSMT4) {
                offsetBlock = (chunkX * pTex->chunkWidth / 32) & 3;
                offsetPage = chunkX * pTex->chunkWidth / 128;
            } else {
                offsetBlock = (chunkX * pTex->chunkWidth / 16) & 3;
                offsetPage = chunkX * pTex->chunkWidth / 64;
            }

            switch (offsetBlock) {
            case 0:
                offsetBlock = 0;
                break;
            case 1:
                offsetBlock = 4;
                break;
            case 2:
                offsetBlock = 16;
                break;
            case 3:
                offsetBlock = 20;
                break;
            }

            if (fmt == SCE_GS_PSMCT16 || fmt == SCE_GS_PSMT4) {
                offsetBlock /= 2;
            }

            qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, fmt, (vramStart + offsetBlock + offsetPage * 32) * 256, pTex->chunkWidth, pTex->chunkHeight,
                    MAX(pTex->chunkWidth / 64, 1), upChunkSize / 16);
            Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
            Rdr_AddDmaRefDirect(pVifStream, pUpData, upChunkSize / 16);
            pTexMan->pGifPtr += qwc * 2;
            pUpData += upChunkSize;
        }
    } else {
        for (chunkY = 0; chunkY < pTex->numChunksHigh; chunkY++) {
            if (fmt == SCE_GS_PSMCT32) {
                offsetBlock = (chunkY * pTex->chunkHeight / 8) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 32;
            } else if (fmt == SCE_GS_PSMCT16 || fmt == SCE_GS_PSMT8) {
                offsetBlock = (chunkY * pTex->chunkHeight / 16) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 64;
            } else {
                offsetBlock = (chunkY * pTex->chunkHeight / 32) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 128;
            }

            switch (offsetBlock) {
            case 0:
                offsetBlock = 0;
                break;
            case 1:
                offsetBlock = 4;
                break;
            case 2:
                offsetBlock = 16;
                break;
            case 3:
                offsetBlock = 20;
                break;
            }

            if (fmt == SCE_GS_PSMCT32 || fmt == SCE_GS_PSMT8) {
                offsetBlock /= 2;
            }

            qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, fmt, (vramStart + offsetBlock + offsetPage * 32) * 256, pTex->chunkWidth, pTex->chunkHeight,
                    MAX(pTex->chunkWidth / 64, 1), upChunkSize / 16);
            Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
            Rdr_AddDmaRefDirect(pVifStream, pUpData, upChunkSize / 16);
            pTexMan->pGifPtr += qwc * 2;
            pUpData += upChunkSize;
        }
    }

    pTex->tex0 = SCE_GS_SET_TEX0((s64) pTex->idx >> 8, (u32) MAX((s32) (pageWidth / 64), pTex->wd / 64), pTex->format,
            BitCount(pTex->wd), BitCount(pTex->ht), pTex->flags & 1 ? 1 : 0, pTex->flags & 4 ? 2 : 0, (s64) pTex->clutIdx >> 8, 0, 0, 0, 1);

    qwc = Rdr_GifFlushTex(pTexMan->pGifPtr);
    Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
    pTexMan->pGifPtr += qwc * 2;
}

/*
================
Rdr_TexUploadWithMips

The same for a texture with smaller versions of itself (mip maps) for a greater distance. They lie one behind the other, each half as wide and high as
the one before
================
*/
static void Rdr_TexUploadWithMips(sRdrDmaStream *pVifStream, sGfxTexture *pTex)
{
    u32 qwc;
    u32 fmt;
    u32 vramStart;
    u32 vramPos;
    sRdrTexMan *pTexMan;
    u32 lp;
    u32 mipWdHt;
    u8 *pUpData;

    pTexMan = &gRdrTexMan;

    if (pTex->loaded == pTexMan->uploadNum) {
        return;
    }

    pTex->loaded = pTexMan->uploadNum;

    fmt = pTex->format;

    vramStart = pTexMan->vramBuffPtr / 256;
    pTexMan->vramBuffPtr += pTex->texNumPages * 8192;

    pTex->idx = vramStart * 256;

    pUpData = pTex->pBitmap;

    qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, fmt, vramStart * 256, pTex->wd, pTex->ht, MAX(pTex->wd / 64, 1), pTex->wd * pTex->ht / 8);
    Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
    Rdr_AddDmaRefDirect(pVifStream, pTex->pBitmap, pTex->wd * pTex->ht / 8);
    pTexMan->pGifPtr += qwc * 2;

    pUpData += pTex->wd * pTex->ht * 2;
    vramPos = vramStart * 256 + pTex->wd * pTex->ht * 2;
    mipWdHt = pTex->wd / 2;

    for (lp = 0; lp < pTex->mip_levels; lp++) {
        qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, fmt, vramPos, mipWdHt, mipWdHt, MAX(mipWdHt / 64, 1), mipWdHt * mipWdHt / 8);
        Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
        Rdr_AddDmaRefDirect(pVifStream, pUpData, mipWdHt * mipWdHt / 8);
        pTexMan->pGifPtr += qwc * 2;

        pUpData += mipWdHt * mipWdHt * 2;
        vramPos += mipWdHt * mipWdHt * 2;
        mipWdHt /= 2;
    }

    pTex->tex0 = SCE_GS_SET_TEX0((s64) pTex->idx >> 8, MAX(pTex->wd / 64, 1), pTex->format,
            BitCount(pTex->wd), BitCount(pTex->ht), pTex->flags & 1 ? 1 : 0, 0, (s64) pTex->clutIdx >> 8, 0, 0, 0, 1);

    qwc = Rdr_GifFlushTex(pTexMan->pGifPtr);
    Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
    pTexMan->pGifPtr += qwc * 2;
}

/*
================
Rdr_TexUploadPath2Sprite

The same for the pictures of the sprites, which have a list of their own: pDma is its end, and the new end comes back. Always to the first place that
is free for textures, and always anew
================
*/
u64 *Rdr_TexUploadPath2Sprite(sGfxTexture *pTex, u64 *pDma)
{
    u32 upChunkSize;
    u8 *pUpData;
    u32 qwc;
    u32 fmt;
    u32 bpp;
    u32 pageWidth;
    u32 pageHeight;
    u32 reqTPages;
    u32 chunkX;
    u32 chunkY;
    u32 offsetBlock;
    u32 offsetPage;
    u32 vramStart;
    u32 vramClut;
    sRdrTexMan *pTexMan;

    pTexMan = &gRdrTexMan;

    fmt = pTex->format;

    switch (fmt) {
    case SCE_GS_PSMCT32:
        bpp = 32;
        pageWidth = 64;
        pageHeight = 32;
        break;
    case SCE_GS_PSMCT16:
        bpp = 16;
        pageWidth = 64;
        pageHeight = 64;
        break;
    case SCE_GS_PSMT8:
        bpp = 8;
        pageWidth = 128;
        pageHeight = 64;
        break;
    case SCE_GS_PSMT4:
        bpp = 4;
        pageWidth = 128;
        pageHeight = 128;
        break;
    default:
        bpp = 0xFFFFFFFF;
        pageWidth = 0;
        pageHeight = 0;
        break;
    }

    upChunkSize = pTex->chunkWidth * pTex->chunkHeight * bpp / 8;

    reqTPages = pTex->texNumPages;

    // from here on places in the GS's memory count in blocks of 256 bytes; 32 of them are a page
    vramStart = pTexMan->vramBuffStart / 256;

    if (bpp <= 8) {
        // the table of colours goes to the end of the last page, or, if the picture is smaller than a page, of the first
        if (pTex->wd >= pageWidth && pTex->ht >= pageHeight) {
            vramClut = vramStart + (reqTPages - 1) * 32;
        } else {
            if (bpp == 8) {
                vramClut = vramStart + 28;
            } else {
                vramClut = vramStart + 31;
            }
        }

        pTex->clutIdx = vramClut * 256;

        if (bpp == 8) {
            qwc = Rdr_GifUploadTex(pDma + 2, SCE_GS_PSMCT32, pTex->clutIdx, 16, 16, 1, 64);
            ((sDmaTag *) pDma)->id = DMA_CNT;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = qwc;
            ((sDmaTag *) pDma)->qwc = qwc;
            pDma += 2 + qwc * 2;

            ((sDmaTag *) pDma)->id = DMA_REF;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = 64;
            ((sDmaTag *) pDma)->pNext = pTex->pClut;
            ((sDmaTag *) pDma)->qwc = 64;
            pDma += 2;
        } else {
            qwc = Rdr_GifUploadTex(pDma + 2, SCE_GS_PSMCT32, pTex->clutIdx, 8, 2, 1, 4);
            ((sDmaTag *) pDma)->id = DMA_CNT;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = qwc;
            ((sDmaTag *) pDma)->qwc = qwc;
            pDma += 2 + qwc * 2;

            ((sDmaTag *) pDma)->id = DMA_REF;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = 4;
            ((sDmaTag *) pDma)->pNext = pTex->pClut;
            ((sDmaTag *) pDma)->qwc = 4;
            pDma += 2;
        }
    }

    pUpData = pTex->pBitmap;

    pTex->idx = vramStart * 256;

    if (pTex->numChunksHigh == 1) {
        for (chunkX = 0; chunkX < pTex->numChunksWide; chunkX++) {
            if (fmt == SCE_GS_PSMT8 || fmt == SCE_GS_PSMT4) {
                offsetBlock = (chunkX * pTex->chunkWidth / 32) & 3;
                offsetPage = chunkX * pTex->chunkWidth / 128;
            } else {
                offsetBlock = (chunkX * pTex->chunkWidth / 16) & 3;
                offsetPage = chunkX * pTex->chunkWidth / 64;
            }

            switch (offsetBlock) {
            case 0:
                offsetBlock = 0;
                break;
            case 1:
                offsetBlock = 4;
                break;
            case 2:
                offsetBlock = 16;
                break;
            case 3:
                offsetBlock = 20;
                break;
            }

            if (fmt == SCE_GS_PSMCT16 || fmt == SCE_GS_PSMT4) {
                offsetBlock /= 2;
            }

            qwc = Rdr_GifUploadTex(pDma + 2, fmt, (vramStart + offsetBlock + offsetPage * 32) * 256, pTex->chunkWidth, pTex->chunkHeight,
                    MAX(pTex->chunkWidth / 64, 1), upChunkSize / 16);
            ((sDmaTag *) pDma)->id = DMA_CNT;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = qwc;
            ((sDmaTag *) pDma)->qwc = qwc;
            pDma += 2 + qwc * 2;

            ((sDmaTag *) pDma)->id = DMA_REF;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = upChunkSize / 16;
            ((sDmaTag *) pDma)->pNext = pUpData;
            ((sDmaTag *) pDma)->qwc = upChunkSize / 16;
            pDma += 2;
            pUpData += upChunkSize;
        }
    } else {
        for (chunkY = 0; chunkY < pTex->numChunksHigh; chunkY++) {
            if (fmt == SCE_GS_PSMCT32) {
                offsetBlock = (chunkY * pTex->chunkHeight / 8) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 32;
            } else if (fmt == SCE_GS_PSMCT16 || fmt == SCE_GS_PSMT8) {
                offsetBlock = (chunkY * pTex->chunkHeight / 16) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 64;
            } else {
                offsetBlock = (chunkY * pTex->chunkHeight / 32) & 3;
                offsetPage = chunkY * pTex->chunkHeight / 128;
            }

            switch (offsetBlock) {
            case 0:
                offsetBlock = 0;
                break;
            case 1:
                offsetBlock = 4;
                break;
            case 2:
                offsetBlock = 16;
                break;
            case 3:
                offsetBlock = 20;
                break;
            }

            if (fmt == SCE_GS_PSMCT32 || fmt == SCE_GS_PSMT8) {
                offsetBlock /= 2;
            }

            qwc = Rdr_GifUploadTex(pDma + 2, fmt, (vramStart + offsetBlock + offsetPage * 32) * 256, pTex->chunkWidth, pTex->chunkHeight,
                    MAX(pTex->chunkWidth / 64, 1), upChunkSize / 16);
            ((sDmaTag *) pDma)->id = DMA_CNT;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = qwc;
            ((sDmaTag *) pDma)->qwc = qwc;
            pDma += 2 + qwc * 2;

            ((sDmaTag *) pDma)->id = DMA_REF;
            ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
            ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
            ((sDmaTag *) pDma)->vif[1].immediate = upChunkSize / 16;
            ((sDmaTag *) pDma)->pNext = pUpData;
            ((sDmaTag *) pDma)->qwc = upChunkSize / 16;
            pDma += 2;
            pUpData += upChunkSize;
        }
    }

    pTex->tex0 = SCE_GS_SET_TEX0((s64) pTex->idx >> 8, (u32) MAX((s32) (pageWidth / 64), pTex->wd / 64), pTex->format,
            BitCount(pTex->wd), BitCount(pTex->ht), pTex->flags & 1 ? 1 : 0, 0, (s64) pTex->clutIdx >> 8, 0, 0, 0, 1);

    qwc = Rdr_GifFlushTex(pDma + 2);

    ((sDmaTag *) pDma)->id = DMA_CNT;
    ((sDmaTag *) pDma)->vif[0].cmd = VIF_NOP;
    ((sDmaTag *) pDma)->vif[1].cmd = VIF_DIRECT;
    ((sDmaTag *) pDma)->vif[1].immediate = qwc;
    ((sDmaTag *) pDma)->qwc = qwc;
    pDma += 2 + qwc * 2;

    return pDma;
}

/*
================
Rdr_TexInitClutSwap

Loads the tables of colours for the cars: 32 colours for each of the 14 pictures that can change theirs
================
*/
void Rdr_TexInitClutSwap(void)
{
    u32 i;
    u32 j;
    char clutName[1024];

    for (i = 0; i < 14; i++) {
        for (j = 0; j < 32; j++) {
            sprintf(clutName, "clut\\%s_col%d.clt", gClutSwapName[i], j);
            gClutSwapPtr[i][j] = (char *) Res_Load(clutName, NULL, "Clut");

            gClutSwapLoaded[i][j] = 0;
        }
    }
}

/*
================
Rdr_TexGetClutSwap

Returns the table of colours that the picture has in this colour, or NULL if it can't change its colours or already has them. A name counts when it
begins like one in the list
================
*/
char *Rdr_TexGetClutSwap(char *textureName, u32 colour, u32 uploadNum)
{
    u32 i;

    for (i = 0; i < 14; i++) {
        if (strncasecmp(textureName, gClutSwapName[i], strlen(gClutSwapName[i])) == 0) {
            if (gClutSwapLoaded[i][colour] == uploadNum) {
                return NULL;
            }

            return gClutSwapPtr[i][colour];
        }
    }

    return NULL;
}

/*
================
Rdr_TexReplaceClut

Gives a picture of a car the colours of this very car, in the place where the GS has its table of colours. The next car with another colour does the
same
================
*/
void Rdr_TexReplaceClut(sRdrDmaStream *pVifStream, sRdrItem *pItem, u32 texIdx, u32 uploadNum)
{
    u32 colourIdx = pItem->colourIdx;
    sRdrVUStripShape *pShape = (sRdrVUStripShape *) pItem->shapePtr;
    sRdrTexMan *pTexMan = &gRdrTexMan;
    u32 qwc;
    char *pClut;
    sAffcNameList *pNameList;
    sGfxTexture *pTex = pItem->ppTex[texIdx];

    if (pTex->format != SCE_GS_PSMT8) {
        return;
    }

    // the names of the textures stand at the end of the shape, behind the strips, the textures and the fix list, each filled up to 16 bytes
    pNameList = (sAffcNameList *) ((u8 *) pShape
            + (sizeof(sRdrVUStripShape) + 15) / 16 * 16
            + pShape->data.stripQwc * 16
            + (pShape->data.numTex + 3) / 4 * 16
            + (pShape->data.fixListSize * sizeof(sRdrTexFix) + 15) / 16 * 16);

    pClut = Rdr_TexGetClutSwap(pNameList->aNameStr[texIdx], colourIdx, uploadNum);
    if (!pClut) {
        return;
    }

    qwc = Rdr_GifUploadTex(pTexMan->pGifPtr, SCE_GS_PSMCT32, pTex->clutIdx, 16, 16, 1, 64);
    Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
    Rdr_AddDmaRefDirect(pVifStream, pClut, 64);
    pTexMan->pGifPtr += qwc * 2;

    qwc = Rdr_GifFlushTex(pTexMan->pGifPtr);
    Rdr_AddDmaRefDirect(pVifStream, pTexMan->pGifPtr, qwc);
    pTexMan->pGifPtr += qwc * 2;
}
