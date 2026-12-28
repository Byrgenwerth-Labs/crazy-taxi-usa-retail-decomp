// rdr_gifpack.c -- writes the packets that set the registers of the graphics chip (GS). Each begins with a tag that says how many follow

#include "common.h"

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
Rdr_GifDefState

Writes the state that everything is drawn with unless it asks for another: the picture but for 3 points at each edge, blending by the alpha of what
is drawn, smooth textures, and the colour of the fog. Like all functions here it returns the size of the packet in units of 16 bytes
================
*/
u32 Rdr_GifDefState(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = 3 | ((gRdr.drawWd - 3) << 16) | ((u64) 3 << 32) | (((u64) gRdr.drawHt - 3) << 48);
    pDst[cnt++] = SCE_GS_SCISSOR_1;

    pDst[cnt++] = SCE_GS_SET_TEXA(0, 0, 128);
    pDst[cnt++] = SCE_GS_TEXA;

    pDst[cnt++] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 0, 1, 0, 0, 1, 1, 3);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = gRdr.fogR | (gRdr.fogG << 8) | (gRdr.fogB << 16);
    pDst[cnt++] = SCE_GS_FOGCOL;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifShadowState

The state for the volumes of the shadows: only the alpha of the picture changes, not its colours
================
*/
u32 Rdr_GifShadowState(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = 3 | ((gRdr.drawWd - 3) << 16) | ((u64) 3 << 32) | (((u64) gRdr.drawHt - 3) << 48);
    pDst[cnt++] = SCE_GS_SCISSOR_1;

    pDst[cnt++] = SCE_GS_SET_TEXA(0, 0, 128);
    pDst[cnt++] = SCE_GS_TEXA;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 1, 1, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(2, 2, 2, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_PRIM(3, 0, 0, 0, 1, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifDestAlphaFill

Sets the alpha of the whole picture to 128, which means no shadow, and leaves its colours
================
*/
u32 Rdr_GifDestAlphaFill(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEST(0, 1, 0, 0, 0, 0, 1, 1);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(2, 2, 2, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = 128 | (128 << 24);                          // red and alpha
    pDst[cnt++] = SCE_GS_RGBAQ;

    pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3), (2048 << 4) - (gRdr.drawHt << 3), 0);
    pDst[cnt++] = SCE_GS_XYZ2;

    pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) + (gRdr.drawWd << 3), (2048 << 4) + (gRdr.drawHt << 3), 0);
    pDst[cnt++] = SCE_GS_XYZ2;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 64, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifFadeScreen

Makes the whole picture half as bright
================
*/
u32 Rdr_GifFadeScreen(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEST(0, 1, 0, 0, 0, 0, 1, 1);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_RGBAQ(0, 0, 0, 64, 0);
    pDst[cnt++] = SCE_GS_RGBAQ;

    pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3), (2048 << 4) - (gRdr.drawHt << 3), 0);
    pDst[cnt++] = SCE_GS_XYZ2;

    pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) + (gRdr.drawWd << 3), (2048 << 4) + (gRdr.drawHt << 3), 0);
    pDst[cnt++] = SCE_GS_XYZ2;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 64, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifCopyShadow

Takes what is marked as shadow in the shadow buffer over into the alpha of the picture, which gets the value 40 there. In ten strips of 64 points
================
*/
u32 Rdr_GifCopyShadow(u64 *pDst)
{
    u32 lp;
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[cnt++] = SCE_GS_SET_TEXA(40, 0, 128);
    pDst[cnt++] = SCE_GS_TEXA;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEX0(gRdr_FsAA.shadFBP * 32, (gRdr_FsAA.drawWd >> 6) & 0x3F, 10, 10, 10, 1, 1, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX0_1;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 4, 40, 0, 0, 0, 1, 1);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(2, 2, 2, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    for (lp = 0; lp < 10; lp++) {
        pDst[cnt++] = SCE_GS_SET_UV((lp * 64) << 4, 0);
        pDst[cnt++] = SCE_GS_UV;

        pDst[cnt++] = 128 | (128 << 8) | (128 << 16) | (128 << 24);
        pDst[cnt++] = SCE_GS_RGBAQ;

        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64) << 4), (2048 << 4) - (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;

        pDst[cnt++] = SCE_GS_SET_UV((lp * 64 + 64) << 4, gRdr_FsAA.drawHt << 4);
        pDst[cnt++] = SCE_GS_UV;

        pDst[cnt++] = 128 | (128 << 8) | (128 << 16) | (128 << 24);
        pDst[cnt++] = SCE_GS_RGBAQ;

        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64 + 64) << 4), (2048 << 4) + (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;
    }

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 64, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifDestAlphaOverlay

Multiplies the picture by its own alpha: 128 leaves a point as it is, 40 makes it darker. In ten strips of 64 points
================
*/
u32 Rdr_GifDestAlphaOverlay(u64 *pDst)
{
    u32 lp;
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_PRIM(6, 0, 1, 0, 1, 0, 1, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEX0(gRdr_FsAA.drawFBP * 32, (gRdr_FsAA.drawWd >> 6) & 0x3F, gRdr_FsAA.drawPSM, 10, 10, 1, 1, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX0_1;

    pDst[cnt++] = SCE_GS_SET_TEST(0, 1, 0, 0, 0, 0, 1, 1);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(1, 2, 1, 2, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    for (lp = 0; lp < 10; lp++) {
        pDst[cnt++] = SCE_GS_SET_UV((lp * 64) << 4, 0);
        pDst[cnt++] = SCE_GS_UV;

        pDst[cnt++] = 128 | (128 << 8) | (128 << 16) | (128 << 24);
        pDst[cnt++] = SCE_GS_RGBAQ;

        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64) << 4), (2048 << 4) - (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;

        pDst[cnt++] = SCE_GS_SET_UV((lp * 64 + 64) << 4, gRdr_FsAA.drawHt << 4);
        pDst[cnt++] = SCE_GS_UV;

        pDst[cnt++] = 128 | (128 << 8) | (128 << 16) | (128 << 24);
        pDst[cnt++] = SCE_GS_RGBAQ;

        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64 + 64) << 4), (2048 << 4) + (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;
    }

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 64, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifDestAlphaFillRect

Sets the alpha of the whole picture to 40, which means shadow everywhere: for a camera that is inside a shadow. In ten strips of 64 points
================
*/
u32 Rdr_GifDestAlphaFillRect(u64 *pDst)
{
    u32 lp;
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 0, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[cnt++] = SCE_GS_SET_TEST(0, 1, 0, 0, 0, 0, 1, 1);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = 0;
    pDst[cnt++] = SCE_GS_FBA_1;

    pDst[cnt++] = SCE_GS_SET_ALPHA(2, 2, 2, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_PRIM(6, 0, 0, 0, 1, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[cnt++] = 40 << 24;
    pDst[cnt++] = SCE_GS_RGBAQ;

    for (lp = 0; lp < 10; lp++) {
        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64) << 4), (2048 << 4) - (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;

        pDst[cnt++] = SCE_GS_SET_XYZ((2048 << 4) - (gRdr.drawWd << 3) + ((lp * 64 + 64) << 4), (2048 << 4) + (gRdr.drawHt << 3), 0);
        pDst[cnt++] = SCE_GS_XYZ2;
    }

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 64, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = SCE_GS_SET_PRIM(3, 0, 0, 0, 1, 0, 0, 0, 0);
    pDst[cnt++] = SCE_GS_PRIM;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifZWriteOn

What is drawn from now on leaves its depth
================
*/
u32 Rdr_GifZWriteOn(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_ZBUF(gRdr_FsAA.zFBP, 0, 0);
    pDst[cnt++] = SCE_GS_ZBUF_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifFlush

An empty packet
================
*/
u32 Rdr_GifFlush(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 0);
    pDst[cnt++] = 0;

    return cnt / 2;
}

/*
================
Rdr_GifZWriteOff

What is drawn from now on leaves the depths as they are
================
*/
u32 Rdr_GifZWriteOff(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_ZBUF(gRdr_FsAA.zFBP, 0, 1);
    pDst[cnt++] = SCE_GS_ZBUF_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifLineState

The state for the lines of Rdr_PrimLine
================
*/
u32 Rdr_GifLineState(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = 3 | ((gRdr.drawWd - 3) << 16) | ((u64) 3 << 32) | (((u64) gRdr.drawHt - 3) << 48);
    pDst[cnt++] = SCE_GS_SCISSOR_1;

    pDst[cnt++] = SCE_GS_SET_TEXA(0, 0, 128);
    pDst[cnt++] = SCE_GS_TEXA;

    pDst[cnt++] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifLineStateAdd

The same for lines that are added to the picture instead of covering it
================
*/
u32 Rdr_GifLineStateAdd(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(0, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = 3 | ((gRdr.drawWd - 3) << 16) | ((u64) 3 << 32) | (((u64) gRdr.drawHt - 3) << 48);
    pDst[cnt++] = SCE_GS_SCISSOR_1;

    pDst[cnt++] = SCE_GS_SET_TEXA(0, 0, 128);
    pDst[cnt++] = SCE_GS_TEXA;

    pDst[cnt++] = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
    pDst[cnt++] = SCE_GS_ALPHA_1;

    pDst[cnt++] = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    pDst[cnt++] = SCE_GS_TEST_1;

    pDst[cnt++] = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TEX1_1;

    pDst[0] |= cnt / 2 - 1;

    return cnt / 2;
}

/*
================
Rdr_GifTex

Sets a texture that has its place in the GS's memory already
================
*/
u32 Rdr_GifTex(u64 *pDst, sGfxTexture *pTex)
{
    int alpha = pTex->flags & 1;                           // our name
    int fmt = pTex->format;

    if (fmt == 1) {
        fmt = 0;
    }

    pDst[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2);
    pDst[1] = SCE_GS_PRIM | (SCE_GIF_PACKED_AD << 4);
    pDst[2] = SCE_GS_SET_PRIM(3, 1, 1, 0, 1, 0, 0, 0, 0);
    pDst[3] = 0;
    pDst[4] = 0;
    pDst[5] = SCE_GS_PABE_1;

    pDst[6] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 2);
    pDst[7] = SCE_GIF_PACKED_AD | (SCE_GS_TEX0_1 << 4);

    if (alpha) {
        pDst[8] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
        pDst[9] = SCE_GS_ALPHA_1;
    } else {
        pDst[8] = SCE_GS_SET_ALPHA(0, 2, 0, 0, 0);
        pDst[9] = SCE_GS_ALPHA_1;
    }

    // BUG: compares flags for format, so a texture with a table of colours goes without it
    if (pTex->flags == SCE_GS_PSMT8 || pTex->flags == SCE_GS_PSMT4) {
        pDst[10] = SCE_GS_SET_TEX0(pTex->idx, MAX(pTex->wd / 128, 2), fmt, BitCount(pTex->wd), BitCount(pTex->ht), 1, 0, pTex->clutIdx, 0, 0, 0, 1);
    } else {
        pDst[10] = SCE_GS_SET_TEX0(pTex->idx, MAX(pTex->wd / 64, 1), fmt, BitCount(pTex->wd), BitCount(pTex->ht), 1, 0, 0, 0, 0, 0, 0);
    }
    pDst[11] = 0;

    return 6;
}

/*
================
Rdr_GifPrim

Begins a list of points with a texture; type is the GS's number for triangles, lines and the like. The points follow with Rdr_GifTVert
================
*/
u32 Rdr_GifPrim(u64 *pDst, s32 type)
{
    pDst[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pDst[1] = SCE_GS_PRIM;

    pDst[2] = SCE_GS_SET_PRIM(type, 1, 1, 0, 1, 0, 0, 0, 0);
    pDst[3] = 0;

    return 2;
}

/*
================
Rdr_GifPrimNoTex

The same without a texture. The points follow with Rdr_GifVert
================
*/
u32 Rdr_GifPrimNoTex(u64 *pDst, s32 type)
{
    pDst[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pDst[1] = SCE_GS_PRIM;

    pDst[2] = SCE_GS_SET_PRIM(type, 1, 0, 0, 1, 0, 0, 0, 0);
    pDst[3] = 0;

    return 2;
}

/*
================
Rdr_GifPrimNoTexNoAlpha

The same without a texture, and nothing shines through
================
*/
u32 Rdr_GifPrimNoTexNoAlpha(u64 *pDst, s32 type)
{
    pDst[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pDst[1] = SCE_GS_PRIM;

    pDst[2] = SCE_GS_SET_PRIM(type, 1, 0, 0, 0, 0, 0, 0, 0);
    pDst[3] = 0;

    return 2;
}

/*
================
Rdr_GifVert

A point of a list without a texture: its place in the picture, its depth and its colour. eop says that it is the last one
================
*/
u32 Rdr_GifVert(u64 *pDst, int eop, float sx, float sy, float sz, u8 r, u8 g, u8 b, u8 a)
{
    u32 cnt = 0;                                           // our name
    u64 x;                                                 // our name
    u64 y;                                                 // our name
    u64 z;                                                 // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(1, eop, 0, 0, 0, 2);
    pDst[cnt++] = SCE_GS_RGBAQ | (SCE_GS_XYZ2 << 4);

    pDst[cnt++] = r | ((u64) g << 32);
    pDst[cnt++] = b | ((u64) a << 32);

    x = (int) (sx * 16.0f);
    y = (int) (sy * 16.0f);
    z = (int) sz;

    pDst[cnt++] = (x & 0xFFFF) | ((y & 0xFFFF) << 32);
    pDst[cnt++] = z;

    return cnt / 2;
}

/*
================
Rdr_GifTVert

A point of a list with a texture. s and t are the place in the texture, each divided by the depth, and rhw is 1 / depth
================
*/
u32 Rdr_GifTVert(u64 *pDst, int eop, float sx, float sy, float sz, float s, float t, float rhw, u8 r, u8 g, u8 b, u8 a)
{
    u32 cnt = 0;                                           // our name
    u64 x;                                                 // our name
    u64 y;                                                 // our name
    u64 z;                                                 // our name

    u32 ns;
    u32 nt;

    pDst[cnt++] = SCE_GIF_SET_TAG(1, eop, 0, 0, 0, 3);
    pDst[cnt++] = SCE_GS_ST | (SCE_GS_RGBAQ << 4) | (SCE_GS_XYZ2 << 8);

    ns = *(u32 *) &s;
    nt = *(u32 *) &t;
    pDst[cnt++] = ((u64) nt << 32) | ns;
    pDst[cnt++] = *(u32 *) &rhw;

    pDst[cnt++] = r | ((u64) g << 32);
    pDst[cnt++] = b | ((u64) a << 32);

    x = (int) (sx * 16.0f);
    y = (int) (sy * 16.0f);
    z = (int) sz;

    pDst[cnt++] = (x & 0xFFFF) | ((y & 0xFFFF) << 32);
    pDst[cnt++] = z;

    return cnt / 2;
}

/*
================
Rdr_GifCopyVram

Copies 256 lines of the picture at block 0xA00 of the GS's memory, from line 128 on, to block 0x3600
================
*/
u32 Rdr_GifCopyVram(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_BITBLTBUF(0xA00, 10, 0, 0x3600, 10, 0);
    pDst[cnt++] = SCE_GS_BITBLTBUF;

    pDst[cnt++] = SCE_GS_SET_TRXREG(640, 256);
    pDst[cnt++] = SCE_GS_TRXREG;

    pDst[cnt++] = SCE_GS_SET_TRXPOS(0, 128, 0, 0, 0);
    pDst[cnt++] = SCE_GS_TRXPOS;

    pDst[cnt++] = SCE_GS_SET_TRXDIR(2);
    pDst[cnt++] = SCE_GS_TRXDIR;

    return cnt / 2;
}

/*
================
Rdr_GifCopyVramBack

Copies them back
================
*/
u32 Rdr_GifCopyVramBack(u64 *pDst)
{
    u32 cnt = 0;                                           // our name

    pDst[cnt++] = SCE_GIF_SET_TAG(4, 1, 0, 0, 0, 1);
    pDst[cnt++] = SCE_GIF_PACKED_AD;

    pDst[cnt++] = SCE_GS_SET_BITBLTBUF(0x3600, 10, 0, 0xA00, 10, 0);
    pDst[cnt++] = SCE_GS_BITBLTBUF;

    pDst[cnt++] = SCE_GS_SET_TRXREG(640, 256);
    pDst[cnt++] = SCE_GS_TRXREG;

    pDst[cnt++] = SCE_GS_SET_TRXPOS(0, 0, 0, 128, 0);
    pDst[cnt++] = SCE_GS_TRXPOS;

    pDst[cnt++] = SCE_GS_SET_TRXDIR(2);
    pDst[cnt++] = SCE_GS_TRXDIR;

    return cnt / 2;
}

/*
================
Rdr_GifUploadTex

Prepares the GS for qwc * 16 bytes of a picture, which have to follow at once, and says where in its memory they go
================
*/
int Rdr_GifUploadTex(u64 *pDst, u32 format, u32 vramAddr, u32 pixWidth, u32 pixHeight, u32 buffWidth, u32 qwc)
{
    pDst[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1);
    pDst[1] = SCE_GIF_PACKED_AD;

    pDst[2] = SCE_GS_SET_BITBLTBUF(0, 0, 0, vramAddr >> 8, buffWidth, format);
    pDst[3] = SCE_GS_BITBLTBUF;

    pDst[4] = SCE_GS_SET_TRXREG(pixWidth, pixHeight);
    pDst[5] = SCE_GS_TRXREG;

    pDst[6] = SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0);
    pDst[7] = SCE_GS_TRXPOS;

    pDst[8] = SCE_GS_SET_TRXDIR(0);
    pDst[9] = SCE_GS_TRXDIR;

    pDst[10] = SCE_GIF_SET_TAG(qwc, 1, 0, 0, 2, 0);
    pDst[11] = 0;

    return 6;
}

/*
================
Rdr_GifFlushTex

Makes the GS forget what it holds of textures. That is needed when something new lies where a texture was
================
*/
u32 Rdr_GifFlushTex(u64 *pDst)
{
    pDst[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    pDst[1] = SCE_GIF_PACKED_AD;

    pDst[2] = 0;
    pDst[3] = SCE_GS_TEXFLUSH;

    return 2;
}

/*
================
Rdr_GifClearVram

Fills all the memory of the GS with black, and waits until that is done
================
*/
void Rdr_GifClearVram(void)
{
    sceGifPacket gif_pkt;
    sceDmaChan *dmaGIF;

    dmaGIF = sceDmaGetChan(SCE_DMA_GIF);

    sceGifPkInit(&gif_pkt, (u_long128 *) 0x70000000);      // the small fast memory of the processor
    sceGifPkReset(&gif_pkt);

    sceGifPkAddGsData(&gif_pkt, SCE_GIF_SET_TAG(8, 1, 0, 0, 0, 1));
    sceGifPkAddGsData(&gif_pkt, SCE_GIF_PACKED_AD);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_FRAME(0, 16, 0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_FRAME_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_XYOFFSET(0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYOFFSET_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_SCISSOR(0, 1023, 0, 1023));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_SCISSOR_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_TEST_1);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_PRIM(6, 0, 0, 0, 0, 0, 0, 0, 0));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_PRIM);

    sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000));
    sceGifPkAddGsData(&gif_pkt, SCE_GS_RGBAQ);

    sceGifPkAddGsData(&gif_pkt, 0);
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);

    sceGifPkAddGsData(&gif_pkt, 0x3FF03FF0);
    sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);

    sceGifPkTerminate(&gif_pkt);

    sceGsSyncPath(0, 0);

    sceDmaSendN(dmaGIF, (void *) ((u32) gif_pkt.pBase | 0x80000000), sceGifPkSize(&gif_pkt));
    sceGsSyncPath(0, 0);
}
