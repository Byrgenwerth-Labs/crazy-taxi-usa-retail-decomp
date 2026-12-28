// nlsprite.c -- the arcade board's pictures on the screen, on top of the renderer's sprites

#include "common.h"

void *Res_Load(char *fileName, s32 *pLen, char *typeStr);    // functions.h says why it isn't there

#define MAX_SPRITES 1500                                    // our name

NLthd *gpSpriteList = NULL;
u32 gSpriteIndexTop = 0;
s32 screenOffsetX = 0;

/*
================
nlSprPut

Puts a picture on the screen. arg->sprno is its number in the group of textures that gSpriteIndexTop chooses. A negative one isn't a number: without
its highest bit it is the address of a texture. Nothing happens if the picture isn't loaded.
================
*/
NLint nlSprPut(NLsprarg *arg)
{
    sGfxTexture *pTex;
    u8 r;
    u8 g;
    u8 b;
    u32 sprno;
    u32 attr;
    sRdrSprite spr;
    u32 baseColor;
    u32 offsetColor;
    s32 wd;
    s32 ht;

    sprno = arg->sprno + gSpriteIndexTop;
    attr = arg->attr;
    if (sprno > MAX_SPRITES) {
        if (!(sprno & 0x80000000)) {
            return 0;
        }
    }
    if (!gpSpriteList) {
        return 0;
    }

    if (arg->sprno & 0x80000000) {
        pTex = (sGfxTexture *) (arg->sprno & 0x7FFFFFFF);
        if (!pTex->pBitmap) {
            return 0;
        }
        wd = pTex->wd;
        ht = pTex->ht;
    } else {
        if (gpSpriteList[arg->sprno].address > 0) {
            pTex = (sGfxTexture *) gpSpriteList[sprno].address;
            if (!gpSpriteList[sprno].filename || !pTex->wd || !pTex->ht) {
                return 0;
            }
            wd = gpSpriteList[sprno].width;
            ht = gpSpriteList[sprno].height;
        } else {
            return 0;
        }
    }

    // 0x2000: the colour of the fade instead of the sprite's own. 0x20000 lets the renderer use a colour at all; for it 128 is the full brightness
    if (!(attr & 0x2000)) {
        r = ((arg->base_color >> 16) & 0xFF) >> 1;
        g = ((arg->base_color >> 8) & 0xFF) >> 1;
        b = (arg->base_color & 0xFF) >> 1;
    } else {
        r = gObjFadeColorFinalR * 128.0f;
        g = gObjFadeColorFinalG * 128.0f;
        b = gObjFadeColorFinalB * 128.0f;
        attr |= 0x20000;
        attr &= ~0x2000;
    }
    baseColor = (r << 16) | (g << 8) | b;

    r = (arg->offset_color >> 16) & 0xFF;
    g = (arg->offset_color >> 8) & 0xFF;
    b = arg->offset_color & 0xFF;
    offsetColor = (r << 16) | (g << 8) | b;

    spr.pTexture = pTex;
    spr.screenX = arg->x;
    spr.screenY = arg->y;
    spr.screenZ = arg->z;
    spr.u0 = arg->u0;
    spr.v0 = arg->v0;
    spr.u1 = arg->u1;
    spr.v1 = arg->v1;
    spr.attr = attr;
    spr.angle = arg->ang;
    spr.zoomX = arg->zm_x;
    spr.zoomY = arg->zm_y;
    spr.baseColour = baseColor;
    spr.offsetColour = offsetColor;
    spr.listType = arg->listType;
    spr.trnsl = arg->trnsl;
    spr.width = wd;
    spr.height = ht;
    Rdr_SpritePut(&spr);

    return 0;
}

/*
================
nlInitSprite

Gets the list of the pictures that nbMaxSpr can be in. The other two arguments have no meaning here.
================
*/
NLvoid nlInitSprite(NLsint32 *work, NLsint32 nbLoadSpr, NLsint32 nbMaxSpr)
{
    gpSpriteList = Mem_Malloc(nbMaxSpr * sizeof(NLthd), "NLthd");
    memset(gpSpriteList, 0, nbMaxSpr * sizeof(NLthd));
}

/*
================
nlSpriteLoadTexture

Loads the pictures of the list thdbase, whose end has -1 for the width or the height, into the group that gSpriteIndexTop chooses.
================
*/
NLint nlSpriteLoadTexture(NLthd *thdbase, NLpal *paltb)
{
    NLthd *pSrc;
    NLthd *pDest;
    char filename[100];
    sGfxTexture *pTex;

    pSrc = thdbase;
    pDest = &gpSpriteList[gSpriteIndexTop];

    while (pSrc->width != -1 && pSrc->height != -1) {
        *pDest = *pSrc;
        sprintf(filename, "%s.tex", pDest->filename);
        pTex = Res_Load(filename, NULL, "sGfxTexture");
        if (pTex) {
            Gfx_TexConstruct(pTex);
        }
        pDest->address = (int) pTex;
        pSrc++;
        pDest++;
    }
    return 0;
}

/*
================
nlSpriteFreeTexture

Takes the pictures of the list out of the group. Their memory isn't freed here.
================
*/
NLint nlSpriteFreeTexture(NLthd *thdbase, NLpal *paltb)
{
    NLthd *pSrc;
    NLthd *pDest;

    if (!thdbase) {
        return 0;
    }

    pSrc = thdbase;
    pDest = &gpSpriteList[gSpriteIndexTop];

    while (pSrc->width != -1 && pSrc->height != -1) {
        // BUG: this leaves out the first picture and clears the one behind the last
        pDest++;
        memset(pDest, 0, sizeof(NLthd));
        pSrc++;
    }
    return 0;
}
