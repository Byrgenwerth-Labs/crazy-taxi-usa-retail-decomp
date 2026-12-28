// rdr_font.c -- text with proportional letters: puts the letters of a font into textures and draws them as sprites

#include "common.h"

static s32 vcurrPage = 0;
static char vstr[1024];
static sFntTPage *vtpage;
s32 vnumFont;
sFntCtrl *vpFnt[32];

static void Rdr_FntResetPage(sFntTPage *pPage);

/*
================
Rdr_FntInit

Forgets all fonts and begins with an empty texture
================
*/
void Rdr_FntInit(void)
{
    vcurrPage = 0;
    vnumFont = 0;
    Rdr_FntResetPage(vtpage);
}

/*
================
Rdr_FntTerm

Does nothing
================
*/
void Rdr_FntTerm(void)
{
}

/*
================
Rdr_FntResetPage

Empties one of the three textures that the letters go to: 64 by 64 pixels
================
*/
static void Rdr_FntResetPage(sFntTPage *pPage)
{
    pPage->numChar = 0;
    pPage->nextXpos = 0;
    pPage->nextYpos = 0;
    pPage->biggestY = 0;
    memset(pPage->bitmap_ua, 0, sizeof(pPage->bitmap_ua));
    memset(&pPage->tex, 0, sizeof(pPage->tex));
    pPage->tex.wd = 64;
    pPage->tex.ht = 64;
}

/*
================
Rdr_FntConstruct

Prepares a font for use: its pixels follow directly behind pFnt. Text is white and in its own size until colour and scale are changed. Rdr_FntLoad
comes next
================
*/
void Rdr_FntConstruct(sFntCtrl *pCtrl, sFnt *pFnt)
{
    pCtrl->pFnt = pFnt;
    pCtrl->pBit = (s32 *) (pFnt + 1);
    pCtrl->loadedFlag = 0;
    pCtrl->colour = 0xFFFFFF;
    pCtrl->scale = 1.0f;
}

/*
================
Rdr_FntLoad

Copies the 96 letters of a font, from the space on, into the textures, one beside the other, and notes where each is. Returns 0 if a letter is
larger than a texture or if all three are full
================
*/
int Rdr_FntLoad(sFntCtrl *pCtrl)
{
    s32 charlp;
    s32 wd;
    s32 modulo;
    sFntTPage *pTp;
    u32 *pDest;
    u32 *pSrc;
    s32 lpx;
    s32 lpy;
    sFnt *pFnt;
    s32 ht;                                                // our name

    pFnt = pCtrl->pFnt;
    if (!pFnt) {
        return 0;
    }

    if (pFnt->ht > 64) {
        return 0;
    }
    ht = pFnt->ht;

    pTp = &vtpage[vcurrPage];

    for (charlp = 0; charlp < 96; charlp++) {
        wd = pFnt->width[charlp];
        if (wd > 64) {
            return 0;
        }

        if (pTp->nextXpos + wd + 2 > 64) {
            pTp->nextXpos = 0;
            pTp->nextYpos = pTp->biggestY;
        }

        if (pTp->nextYpos + pFnt->ht > 64) {
            if (vcurrPage >= 2) {
                return 0;
            }
            vcurrPage++;
            pTp++;
            Rdr_FntResetPage(pTp);
        }

        modulo = 64 - wd;
        pSrc = (u32 *) ((u8 *) pCtrl->pBit + pFnt->offset[charlp]);
        pDest = pTp->bitmap_ua + pTp->nextXpos + pTp->nextYpos * 64;

        for (lpy = 0; lpy < ht; lpy++) {
            for (lpx = 0; lpx < wd; lpx++) {
                *pDest++ = *pSrc++;
            }
            pDest += modulo;
        }

        pCtrl->uv[charlp].u0 = (f32) pTp->nextXpos / 64.0f;
        pCtrl->uv[charlp].v0 = (f32) pTp->nextYpos / 64.0f;
        pCtrl->uv[charlp].u1 = (f32) (wd + 1) / 64.0f;
        pCtrl->uv[charlp].v1 = (f32) ht / 64.0f;
        pCtrl->uv[charlp].u1 += (f32) pTp->nextXpos / 64.0f;
        pCtrl->uv[charlp].v1 += (f32) pTp->nextYpos / 64.0f;
        pCtrl->uv[charlp].tpidx = vcurrPage;

        pTp->numChar++;
        pTp->nextXpos += wd + 2;
        if (pTp->nextYpos + ht > pTp->biggestY) {
            pTp->biggestY = pTp->nextYpos + ht;
        }
    }

    pCtrl->loadedFlag = 1;

    return 1;
}

/*
================
Rdr_FntUnloadAll

The same as Rdr_FntInit
================
*/
void Rdr_FntUnloadAll(void)
{
    vcurrPage = 0;
    vnumFont = 0;
    Rdr_FntResetPage(vtpage);
}

/*
================
Rdr_FntUnload

Was meant to take one font out of the textures, by loading the others again. Nothing calls it, and nothing ever fills the list of fonts
================
*/
void Rdr_FntUnload(sFntCtrl *pCtrl)
{
    sFntCtrl *pFnt[32];
    s32 lp;
    s32 num;                                                // our name

    memcpy(pFnt, vpFnt, sizeof(pFnt));
    num = vnumFont;

    Rdr_FntInit();

    for (lp = 0; lp < num; lp++) {
        if (pFnt[lp] != pCtrl) {
            // BUG: this loads the font again that was to go, not pFnt[lp]
            Rdr_FntLoad(pCtrl);
        }
    }

    Rdr_FntLoadTPages();

    pCtrl->loadedFlag = 0;
}

/*
================
Rdr_FntLoadTPages

Describes the textures that have letters for the renderer. It has to be called when all fonts are loaded
================
*/
int Rdr_FntLoadTPages(void)
{
    s32 lp;

    for (lp = 0; lp <= vcurrPage; lp++) {
        vtpage[lp].tex.numChan = 4;
        vtpage[lp].tex.ht = 64;
        vtpage[lp].tex.wd = 64;
        vtpage[lp].tex.flags = 1;
        vtpage[lp].tex.pBitmap = (u8 *) vtpage[lp].bitmap_ua;
        vtpage[lp].tex.format = SCE_GS_PSMCT32;
        vtpage[lp].tex.mip_levels = 0;
        vtpage[lp].tex.texNumPages = 1;
        vtpage[lp].tex.chunkWidth = 64;
        vtpage[lp].tex.chunkHeight = 32;
        vtpage[lp].tex.numChunksWide = 1;
        vtpage[lp].tex.numChunksHigh = 2;
    }

    return 1;
}

/*
================
Rdr_FntPrintChar

Draws the letter with the number charidx, counted from the space, with its top left at (x, y)
================
*/
static void Rdr_FntPrintChar(sFntCtrl *pCtrl, s32 x, s32 y, s32 charidx)
{
    u32 colour;
    f32 wd;
    f32 ht;
    sRdrSprite sprite;

    colour = pCtrl->colour | 0x80000000;

    wd = (f32) pCtrl->pFnt->width[charidx];
    ht = (f32) pCtrl->pFnt->ht;

    wd *= pCtrl->scale;
    ht *= pCtrl->scale;

    wd += 1.0f;

    sprite.pTexture = &vtpage[pCtrl->uv[charidx].tpidx].tex;
    sprite.screenX = (f32) x;
    sprite.screenY = (f32) y;
    sprite.screenZ = 0.01f;
    sprite.u0 = pCtrl->uv[charidx].u0;
    sprite.v0 = 1.0f - pCtrl->uv[charidx].v0;
    sprite.u1 = pCtrl->uv[charidx].u1;
    sprite.v1 = 1.0f - pCtrl->uv[charidx].v1;
    sprite.listType = 5;
    sprite.attr = 0x20705;
    sprite.angle = 0;
    sprite.trnsl = 1.0f;
    sprite.baseColour = colour;
    sprite.offsetColour = 0;
    sprite.zoomX = 1.0f;
    sprite.zoomY = 2.0f;
    sprite.width = (s32) wd;
    sprite.height = (s32) ht;

    Rdr_SpritePut(&sprite);
}

/*
================
Rdr_FntPrintf

Once wrote text on the screen for the developers. In the release it does nothing
================
*/
s32 Rdr_FntPrintf(sFntCtrl *pCtrl, s32 x, s32 y, char *fmt, ...)
{
    return 0;
}

/*
================
Rdr_FntStrlen

Returns how many pixels wide the text is that Rdr_FntPrintf would write
================
*/
s32 Rdr_FntStrlen(sFntCtrl *pCtrl, char *fmt, ...)
{
    s32 lp;
    sFnt *pFnt;
    s32 wd;
    s32 len;

    len = 0;
    pFnt = pCtrl->pFnt;

    // BUG: the other arguments don't lie behind fmt on this machine, so the text shows wrong numbers
    vsprintf(vstr, fmt, &fmt + 1);

    for (lp = 0; lp < (s32) strlen(vstr); lp++) {
        s32 charidx = vstr[lp] - ' ';

        wd = pFnt->width[charidx];
        wd *= pCtrl->scale;

        len += wd + pFnt->xspace;
    }

    return len;
}
