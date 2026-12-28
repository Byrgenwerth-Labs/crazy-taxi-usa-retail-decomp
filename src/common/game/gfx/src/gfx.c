// gfx.c -- textures as they stand in a file

#include "common.h"

/*
================
Gfx_TexConstruct

Finds the parts of a texture that has just been loaded. The picture follows its header, and the colour table, which only pictures with 4 or 8 bits
for a
pixel have, begins at the next 16 bytes behind the picture
================
*/
void Gfx_TexConstruct(sGfxTexture *pGfxTexture)
{
    u32 bpp;

    pGfxTexture->pBitmap = (u8 *) (pGfxTexture + 1);

    switch (pGfxTexture->format) {
    case SCE_GS_PSMCT32: bpp = 32; break;
    case SCE_GS_PSMCT16: bpp = 16; break;
    case SCE_GS_PSMT8:   bpp = 8;  break;
    case SCE_GS_PSMT4:   bpp = 4;  break;
    }

    if (bpp <= 8) {
        pGfxTexture->pClut = (u8 *) (pGfxTexture + 1) + (pGfxTexture->wd * pGfxTexture->ht * bpp / 8 + 15) / 16 * 16;
    }
}
