// rdr_sprite.c -- sprites: pictures that lie flat on the screen, such as text, the map and the menus. They have a list of their own for each frame

#include "common.h"

static sRdrSpriteGlobal gSprite;

/*
================
Rdr_SpriteSetClamp

Says what the following sprites show where they reach beyond their picture: its edge, or with 0 the picture again
================
*/
void Rdr_SpriteSetClamp(u32 clamp)
{
    gSprite.pLastGifTag = gSprite.pCurrPos;
    *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    *gSprite.pCurrPos++ = SCE_GIF_PACKED_AD;

    *gSprite.pCurrPos++ = clamp ? 1 | (1 << 2) : 0;
    *gSprite.pCurrPos++ = SCE_GS_CLAMP_1;

    gSprite.qwc += 2;
}

/*
================
Rdr_SpriteSetAlphaMode

Sets how the following sprites are blended: (A - B) * C + D. For A, B and D, 0 is the sprite, 1 the picture behind it and 2 nothing; for C, 0 is the
alpha of the sprite, 1 that of the picture and 2 fix. Rdr_SpritePut sets another one with each sprite
================
*/
void Rdr_SpriteSetAlphaMode(u8 A, u8 B, u8 C, u8 D, u8 fix)
{
    gSprite.pLastGifTag = gSprite.pCurrPos;
    *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    *gSprite.pCurrPos++ = SCE_GIF_PACKED_AD;

    *gSprite.pCurrPos++ = A | (B << 2) | (C << 4) | (D << 6) | ((u64) fix << 32);
    *gSprite.pCurrPos++ = SCE_GS_ALPHA_1;

    *gSprite.pCurrPos++ = 0;
    *gSprite.pCurrPos++ = SCE_GS_PABE_1;

    gSprite.qwc += 3;
}

/*
================
Rdr_SpriteInit

Gets the memory for the sprites of two frames, and begins the first list. maxSprites isn't used
================
*/
void Rdr_SpriteInit(u32 maxSprites)
{
    gSprite.data[0] = NULL;
    gSprite.data[1] = NULL;
    gSprite.pCurrPos = NULL;
    gSprite.whichStream = 0;
    gSprite.pLastGifTag = NULL;
    gSprite.pLastDmaTag = NULL;
    gSprite.qwc = 0;

    gSprite.data[0] = Mem_Malloc(192 * 1024, "Sprite Data Stream");
    gSprite.data[1] = Mem_Malloc(192 * 1024, "Sprite Data Stream");

    gSprite.pCurrPos = gSprite.data[gSprite.whichStream];

    gSprite.pCurrTex = NULL;
    gSprite.currListType = 0xFFFFFFFF;
    gSprite.depthMode = 0xFFFFFFFF;
    gSprite.bilinear = 0xFFFFFFFF;

    gSprite.qwc = 0;
    gSprite.pLastDmaTag = gSprite.pCurrPos;
    *gSprite.pCurrPos++ = (u64) DMA_CNT << 24;
    *gSprite.pCurrPos++ = 0;

    Rdr_SpriteSetClamp(1);
    Rdr_SpriteSetAlphaMode(0, 1, 0, 1, 0);
}

/*
================
Rdr_SpriteTerm

Gives the memory back
================
*/
void Rdr_SpriteTerm(void)
{
    if (gSprite.data[0]) {
        Mem_Free(gSprite.data[0]);
    }
    if (gSprite.data[1]) {
        Mem_Free(gSprite.data[1]);
    }
}

u32 debug_spriteDmaLen = 0;

/*
================
Rdr_SpriteEndFrame

Ends the list of this frame and returns it for the renderer, which draws it last. The list of the next frame begins in the other buffer
================
*/
u64 *Rdr_SpriteEndFrame(void)
{
    u64 *retVal;
    sDmaTag *pDmaTag;                                      // our name

    Rdr_SpriteSetClamp(0);

    *gSprite.pLastDmaTag |= gSprite.qwc;

    pDmaTag = (sDmaTag *) gSprite.pLastDmaTag;
    pDmaTag->vif[0].cmd = VIF_NOP;
    pDmaTag->vif[1].cmd = VIF_DIRECT;
    pDmaTag->vif[1].immediate = gSprite.qwc;

    *gSprite.pCurrPos++ = (u64) DMA_RET << 24;
    *gSprite.pCurrPos = 0;

    if ((u32) gSprite.pCurrPos - (u32) gSprite.data[gSprite.whichStream] > debug_spriteDmaLen) {
        debug_spriteDmaLen = (u32) gSprite.pCurrPos - (u32) gSprite.data[gSprite.whichStream];
    }

    if (gSprite.pLastGifTag) {
        *gSprite.pLastGifTag |= 1 << 15;                      // the last packet
    }

    retVal = gSprite.data[gSprite.whichStream];

    gSprite.whichStream ^= 1;
    gSprite.pCurrPos = gSprite.data[gSprite.whichStream];
    gSprite.pLastGifTag = NULL;

    gSprite.pCurrTex = NULL;
    gSprite.currListType = 0xFFFFFFFF;
    gSprite.depthMode = 0xFFFFFFFF;
    gSprite.bilinear = 0xFFFFFFFF;

    gSprite.qwc = 0;
    gSprite.pLastDmaTag = gSprite.pCurrPos;
    *gSprite.pCurrPos++ = (u64) DMA_CNT << 24;
    *gSprite.pCurrPos++ = 0;

    Rdr_SpriteSetClamp(1);
    Rdr_SpriteSetAlphaMode(0, 1, 0, 1, 0);

    gSprite.pCurrTex = NULL;

    return retVal;
}

/*
================
Rdr_SpritePut

Adds a sprite to this frame's list: a picture that lies flat on the screen, or a part of one from u0, v0 to u1, v1. pTexture can also be what is on
the screen, TEXTURE_THIS_FRAME or TEXTURE_LAST_FRAME. attr says which edge or whether the middle stands at screenX and screenY, whether it is
mirrored, and how its depth is compared. v0, v1, u0 and u1 are changed on the way
================
*/
void Rdr_SpritePut(sRdrSprite *pRdrSprite)
{
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 y3;
    s32 z;
    s32 xc;
    s32 yc;
    u8 A;                                                  // our name, after those of Rdr_SpriteSetAlphaMode, and so are B and C
    u8 B;                                                  // our name
    u8 C;                                                  // our name
    u8 D;
    s32 wd;
    s32 ht;
    u32 alphaBlend;
    u32 alphaTest = 1;
    u32 depthTest;
    u32 depthMode;
    s32 tmp;                                               // our name
    f32 fTmp;
    f32 sin;
    f32 cos;
    u8 r;
    u8 g;
    u8 b;
    u64 tex0;
    u32 tbp;
    sDmaTag *pDmaTag;                                      // our name

    if (pRdrSprite->pTexture != gSprite.pCurrTex) {
        if (pRdrSprite->pTexture == TEXTURE_THIS_FRAME) {
            tbp = gRdr_FsAA.drawFBP * 32;
            tex0 = SCE_GS_SET_TEX0(tbp, 10, SCE_GS_PSMCT32, 10, 9, 0, 0, 0, 0, 0, 0, 0);

            *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
            *gSprite.pCurrPos++ = SCE_GS_TEX0_1;
            *gSprite.pCurrPos++ = tex0;
            *gSprite.pCurrPos++ = 0;
            gSprite.qwc += 2;
        } else if (pRdrSprite->pTexture == TEXTURE_LAST_FRAME) {
            tbp = 0;
            tex0 = SCE_GS_SET_TEX0(tbp, 10, SCE_GS_PSMCT32, 10, 8, 0, 0, 0, 0, 0, 0, 0);

            *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
            *gSprite.pCurrPos++ = SCE_GS_TEX0_1;
            *gSprite.pCurrPos++ = tex0;
            *gSprite.pCurrPos++ = 0;
            gSprite.qwc += 2;
        } else {
            // the list so far ends here, then the texture comes, and a new part of the list begins
            *gSprite.pLastDmaTag |= gSprite.qwc;
            pDmaTag = (sDmaTag *) gSprite.pLastDmaTag;
            pDmaTag->vif[0].cmd = VIF_NOP;
            pDmaTag->vif[1].cmd = VIF_DIRECT;
            pDmaTag->vif[1].immediate = gSprite.qwc;

            gSprite.pCurrPos = Rdr_TexUploadPath2Sprite(pRdrSprite->pTexture, gSprite.pCurrPos);
            tex0 = pRdrSprite->pTexture->tex0;

            gSprite.pLastDmaTag = gSprite.pCurrPos;
            *gSprite.pCurrPos++ = (u64) DMA_CNT << 24;
            *gSprite.pCurrPos++ = 0;

            *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
            *gSprite.pCurrPos++ = SCE_GS_TEX0_1;
            *gSprite.pCurrPos++ = tex0;
            *gSprite.pCurrPos++ = 0;
            gSprite.qwc = 2;

            gSprite.pCurrTex = pRdrSprite->pTexture;
        }
    }

    if (pRdrSprite->attr & 0x20000) {
        r = pRdrSprite->baseColour >> 16;
        g = pRdrSprite->baseColour >> 8;
        b = pRdrSprite->baseColour;
    } else {
        r = b = g = 128;
    }

    if (pRdrSprite->listType == 0) {
        alphaBlend = 0;
        A = 0;
        B = 1;
        C = 0;
        D = 0;
    } else if (pRdrSprite->listType == 2) {
        alphaBlend = 1;
        A = 0;
        B = 1;
        C = 0;
        D = 1;
    } else if (pRdrSprite->listType == 4) {
        // BUG: A to D aren't set here, so how such a sprite is blended is left to chance
        alphaBlend = 1;
        puts("List Type Punch");
    } else if (pRdrSprite->listType == 5) {
        alphaBlend = 0;
        alphaTest = 0;
    } else {
        alphaBlend = 1;
        A = 0;
        B = 1;
        C = 0;
        D = 1;
    }

    // how depths are compared: here a greater one is nearer, on the machine that attr is from it was a smaller one
    depthMode = pRdrSprite->attr & 0x700;
    if (depthMode == 0x300 || depthMode == 0) {
        depthTest = 2;                                     // draw if nearer or as near
    } else if (depthMode == 0x100) {
        depthTest = 3;                                     // only if nearer
    } else if (depthMode == 0x700) {
        depthTest = 1;                                     // always
    } else {
        depthTest = 2;
    }

    if (gRdr.fsAA) {
        wd = pRdrSprite->width * pRdrSprite->zoomX;
        ht = pRdrSprite->height * pRdrSprite->zoomY;
        x0 = pRdrSprite->screenX + 2048.0f - gRdr.drawWd / 2;
        // the finished picture is shown 16 of the screen's lines higher (Rdr_AASetupSprite), which are 32 here
        y0 = pRdrSprite->screenY + 2048.0f - gRdr.drawHt / 2 + 32.0f;
    } else {
        // the picture has only half the lines
        wd = pRdrSprite->width * pRdrSprite->zoomX;
        ht = pRdrSprite->height / 2 * pRdrSprite->zoomY;
        x0 = pRdrSprite->screenX + 2048.0f - gRdr.drawWd / 2;
        y0 = pRdrSprite->screenY * 0.5f + 2048.0f - gRdr.drawHt / 2;
    }

    z = 1.0f / pRdrSprite->screenZ * 42949672.96f;

    // the GS counts in sixteenths of a point
    if (pRdrSprite->angle == 0) {
        switch (pRdrSprite->attr & 3) {
        case 2:
            x0 -= wd >> 1;
            break;
        case 3:
            x0 -= wd;
            break;
        }

        switch ((pRdrSprite->attr >> 2) & 3) {
        case 2:
            y0 -= ht >> 1;
            break;
        case 3:
            y0 -= ht;
            break;
        }

        x1 = x0 + wd;
        y1 = y0 + ht;

        x0 <<= 4;
        y0 <<= 4;
        x1 <<= 4;
        y1 <<= 4;
    } else {
        // turned: first the corners around the point that it turns about
        xc = x0 << 4;
        yc = y0 << 4;

        switch (pRdrSprite->attr & 3) {
        case 1:
            x0 = 0;
            x1 = wd << 4;
            break;
        case 2:
            x0 = -(wd << 3);
            x1 = wd << 3;
            break;
        case 3:
            x0 = -(wd << 4);
            x1 = 0;
            break;
        }
        x2 = x0;
        x3 = x1;

        switch ((pRdrSprite->attr >> 2) & 3) {
        case 1:
            y0 = 0;
            y2 = ht << 4;
            break;
        case 2:
            y0 = -(ht << 3);
            y2 = ht << 3;
            break;
        case 3:
            y0 = -(ht << 4);
            y2 = 0;
            break;
        }
        y1 = y0;
        y3 = y2;

        nlFastSinCos(pRdrSprite->angle, &sin, &cos);

        tmp = x0 * cos + y0 * -sin;
        y0 = x0 * sin + y0 * cos;
        x0 = tmp;

        tmp = x1 * cos + y1 * -sin;
        y1 = x1 * sin + y1 * cos;
        x1 = tmp;

        tmp = x2 * cos + y2 * -sin;
        y2 = x2 * sin + y2 * cos;
        x2 = tmp;

        tmp = x3 * cos + y3 * -sin;
        y3 = x3 * sin + y3 * cos;
        x3 = tmp;

        x0 += xc;
        y0 += yc;
        x1 += xc;
        y1 += yc;
        x2 += xc;
        y2 += yc;
        x3 += xc;
        y3 += yc;
    }

    // textures stand on their head
    pRdrSprite->v0 = 1.0f - pRdrSprite->v0;
    pRdrSprite->v1 = 1.0f - pRdrSprite->v1;

    if (pRdrSprite->attr & 0x10) {
        fTmp = pRdrSprite->u0;
        pRdrSprite->u0 = pRdrSprite->u1;
        pRdrSprite->u1 = fTmp;
    }
    if (pRdrSprite->attr & 0x20) {
        fTmp = pRdrSprite->v0;
        pRdrSprite->v0 = pRdrSprite->v1;
        pRdrSprite->v1 = fTmp;
    }

    if (pRdrSprite->angle) {
        // four corners, as two triangles
        gSprite.pLastGifTag = gSprite.pCurrPos;
        *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 12);
        *gSprite.pCurrPos++ = SCE_GS_PRIM
                | ((u64) SCE_GIF_PACKED_AD << 4)
                | ((u64) SCE_GIF_PACKED_AD << 8)
                | ((u64) SCE_GS_ST << 12)
                | ((u64) SCE_GS_RGBAQ << 16)
                | ((u64) SCE_GS_XYZ2 << 20)
                | ((u64) SCE_GS_ST << 24)
                | ((u64) SCE_GS_XYZ2 << 28)
                | ((u64) SCE_GS_ST << 32)
                | ((u64) SCE_GS_XYZ2 << 36)
                | ((u64) SCE_GS_ST << 40)
                | ((u64) SCE_GS_XYZ2 << 44);

        *gSprite.pCurrPos = SCE_GS_SET_PRIM(5, 0, 1, 0, alphaBlend, 0, 0, 0, 0);
        gSprite.pCurrPos += 2;

        if (alphaBlend) {
            *gSprite.pCurrPos++ = 1 | ((alphaTest ? 5 : 1) << 1) | (127 << 4) | (1 << 16) | (depthTest << 17);
        } else {
            *gSprite.pCurrPos++ = 1 | ((alphaTest ? 5 : 1) << 1) | (63 << 4) | (1 << 16) | (depthTest << 17);
        }
        *gSprite.pCurrPos++ = SCE_GS_TEST_1;

        *gSprite.pCurrPos++ = A | (B << 2) | (C << 4) | (D << 6);
        *gSprite.pCurrPos++ = SCE_GS_ALPHA_1;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u0;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v0;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = r | ((u64) g << 32);
        *gSprite.pCurrPos++ = b | ((u64) (u32) (pRdrSprite->trnsl * 128.0f) << 32);

        *gSprite.pCurrPos++ = x0 | ((u64) y0 << 32);
        *gSprite.pCurrPos++ = z;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u1;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v0;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = x1 | ((u64) y1 << 32);
        *gSprite.pCurrPos++ = z;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u1;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v1;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = x3 | ((u64) y3 << 32);
        *gSprite.pCurrPos++ = z;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u0;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v1;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = x2 | ((u64) y2 << 32);
        *gSprite.pCurrPos++ = z;

        gSprite.qwc += 13;
    } else {
        // two corners, as a rectangle
        gSprite.pLastGifTag = gSprite.pCurrPos;
        *gSprite.pCurrPos++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 8);
        *gSprite.pCurrPos++ = SCE_GS_PRIM
                | ((u64) SCE_GIF_PACKED_AD << 4)
                | ((u64) SCE_GIF_PACKED_AD << 8)
                | ((u64) SCE_GS_ST << 12)
                | ((u64) SCE_GS_RGBAQ << 16)
                | ((u64) SCE_GS_XYZ2 << 20)
                | ((u64) SCE_GS_ST << 24)
                | ((u64) SCE_GS_XYZ2 << 28);

        *gSprite.pCurrPos = SCE_GS_SET_PRIM(6, 0, 1, 0, alphaBlend, 0, 0, 0, 0);
        gSprite.pCurrPos += 2;

        if (alphaBlend) {
            *gSprite.pCurrPos++ = 1 | ((alphaTest ? 5 : 1) << 1) | (1 << 4) | (1 << 16) | (depthTest << 17);
        } else {
            *gSprite.pCurrPos++ = 1 | ((alphaTest ? 5 : 1) << 1) | (63 << 4) | (1 << 16) | (depthTest << 17);
        }
        *gSprite.pCurrPos++ = SCE_GS_TEST_1;

        *gSprite.pCurrPos++ = A | (B << 2) | (C << 4) | (D << 6);
        *gSprite.pCurrPos++ = SCE_GS_ALPHA_1;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u0;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v0;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = r | ((u64) g << 32);
        *gSprite.pCurrPos++ = b | ((u64) (u32) (pRdrSprite->trnsl * 128.0f) << 32);

        *gSprite.pCurrPos++ = x0 | ((u64) y0 << 32);
        *gSprite.pCurrPos++ = z;

        ((f32 *) gSprite.pCurrPos)[0] = pRdrSprite->u1;
        ((f32 *) gSprite.pCurrPos)[1] = pRdrSprite->v1;
        ((f32 *) gSprite.pCurrPos)[2] = 1.0f;
        gSprite.pCurrPos += 2;

        *gSprite.pCurrPos++ = x1 | ((u64) y1 << 32);
        *gSprite.pCurrPos++ = z;

        gSprite.qwc += 9;
    }
}
