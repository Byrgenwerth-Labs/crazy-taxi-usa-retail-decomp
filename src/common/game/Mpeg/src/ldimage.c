// ldimage.c -- the film player's packets for the graphics interface, which load a decoded picture into the video memory. After an example
// program of Sony's

#include "common.h"

// What follows a tag of a DMA chain, its id. The names are ours
#define DMA_TAG_CNT 1                                       // the data behind the tag, and the next tag behind that
#define DMA_TAG_REF 3                                       // data from another address
#define DMA_TAG_END 7                                       // the last one

static void SetLoadImageTagsGeneral(u32 *tags, void *image, s32 skip, sIdec_Movie *movie);
static void SetDMAscTag(u32 *p, u32 spr, void *addr, u32 irq, u32 id, u32 pce, u32 qwc);
static void SetGIFtag(u32 *p, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop, u32 nloop);
static void SetGIFad(u32 *p, u32 reg, u64 value);
static void SetBITBLTBUF(u32 *p, u32 dbp, u32 dbw, u32 dpsm);
static void SetTRXPOS(u32 *p, u32 dir, u32 dsax, u32 dsay);
static void SetTRXREG(u32 *p, u32 rrw, u32 rrh);
static void SetTRXDIR(u32 *p, u32 xdir);

/*
================
Ldi_SetLoadImageTags

Makes the packet that loads the picture at `image` to the place that the movie says. `tags` takes 96 bytes for each block of 16 by 16 pixels and 80
more
================
*/
void Ldi_SetLoadImageTags(u32 *tags, void *image, sIdec_Movie *movie)
{
    SetLoadImageTagsGeneral(tags, image, 512, movie);
}

/*
================
Ldi_SetLoadImageTagsTile

guess: the same for one block that fills the whole picture. But the length of a step, which the two functions give, is not used
================
*/
void Ldi_SetLoadImageTagsTile(u32 *tags, void *image, sIdec_Movie *movie)
{
    SetLoadImageTagsGeneral(tags, image, 0, movie);
}

/*
================
Ldi_LoadImage

Sends the packet
================
*/
void Ldi_LoadImage(u32 *tags)
{
    *D2_TADR = (u32) tags & 0x0FFFFFFF;
    *D2_QWC = 0;
    *D2_CHCR = 0x105;    // start, from memory, as a chain
}

/*
================
SetLoadImageTagsGeneral

Loads each block of 16 by 16 pixels on its own, row by row
================
*/
static void SetLoadImageTagsGeneral(u32 *tags, void *image, s32 skip, sIdec_Movie *movie)
{
    u32 *p;
    u32 dbp;
    u32 dbw;
    u32 dpsm;
    u32 dsax;
    u32 dsay;
    s32 i;
    s32 j;
    s32 pix;

    dbp = movie->texbp;
    dbw = movie->texbw;

    // bytes for each pixel
    if (movie->format == 0) {
        dpsm = SCE_GS_PSMCT32;
        pix = 4;
    } else {
        pix = 2;
        dpsm = SCE_GS_PSMCT16;
    }

    skip = pix * 16 * 16;

    dsax = movie->origin_x;
    dsay = movie->origin_y;

    p = (u32 *) (((u32) tags & 0x0FFFFFFF) | 0x20000000);    // past the cache
    SetDMAscTag(p, 0, NULL, 0, DMA_TAG_CNT, 0, 3);
    p += 4;
    SetGIFtag(p, SCE_GIF_PACKED_AD, 1, 0, 0, 0, 0, 2);
    p += 4;
    SetBITBLTBUF(p, dbp, dbw, dpsm);
    p += 4;
    SetTRXREG(p, 16, 16);
    p += 4;

    for (j = 0; j < movie->mby; j++) {
        for (i = 0; i < movie->mbx; i++) {
            int eop = j == movie->mby - 1 && i == movie->mbx - 1;

            SetDMAscTag(p, 0, NULL, 0, DMA_TAG_CNT, 0, 4);
            p += 4;
            SetGIFtag(p, SCE_GIF_PACKED_AD, 1, 0, 0, 0, 0, 2);
            p += 4;
            SetTRXPOS(p, 0, dsax + i * 16, dsay + j * 16);
            p += 4;
            SetTRXDIR(p, 0);
            p += 4;
            SetGIFtag(p, 0, 0, 2, 0, 0, eop, pix * 16);
            p += 4;

            SetDMAscTag(p, 0, (void *) ((u32) image & 0x0FFFFFFF), 0, DMA_TAG_REF, 0, pix * 16);
            p += 4;

            image = (u8 *) image + skip;
        }
    }

    SetDMAscTag(p, 0, NULL, 0, DMA_TAG_END, 0, 0);
    p += 4;                                                 // as behind each other tag, though nothing follows
}

/*
================
SetDMAscTag

Writes a tag of a DMA chain
================
*/
static void SetDMAscTag(u32 *p, u32 spr, void *addr, u32 irq, u32 id, u32 pce, u32 qwc)
{
    u_long *val = (u_long *) p; // our name

    *val = ((u_long) spr << 63) | ((u_long) ((u32) addr & ~15) << 32) | ((u_long) irq << 31) | ((u_long) id << 28) | ((u_long) pce << 26) | qwc;
}

/*
================
SetGIFtag

Writes a tag for the graphics interface
================
*/
static void SetGIFtag(u32 *p, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop, u32 nloop)
{
    p[0] = (eop << 15) | nloop;
    p[1] = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    p[2] = regs & 0xFFFFFFFF;
    p[3] = (int) (regs >> 32);
}

/*
================
SetGIFad

Writes a register of the graphics synthesizer with its value
================
*/
static void SetGIFad(u32 *p, u32 reg, u64 value)
{
    p[0] = value & 0xFFFFFFFF;
    p[1] = (int) (value >> 32);
    p[2] = reg;
    p[3] = 0;
}

/*
================
SetBITBLTBUF

Writes the register for the place in the video memory
================
*/
static void SetBITBLTBUF(u32 *p, u32 dbp, u32 dbw, u32 dpsm)
{
    u64 val = ((u64) dpsm << 56) | ((u64) dbw << 48) | ((u64) dbp << 32); // our name: XGRA has it

    SetGIFad(p, SCE_GS_BITBLTBUF, val);
}

/*
================
SetTRXPOS

Writes the register for the position there
================
*/
static void SetTRXPOS(u32 *p, u32 dir, u32 dsax, u32 dsay)
{
    u64 val = ((u64) dir << 59) | ((u64) dsay << 48) | ((u64) dsax << 32); // our name: XGRA has it

    SetGIFad(p, SCE_GS_TRXPOS, val);
}

/*
================
SetTRXREG

Writes the register for the size
================
*/
static void SetTRXREG(u32 *p, u32 rrw, u32 rrh)
{
    u64 val = ((u64) rrh << 32) | rrw; // our name: XGRA has it

    SetGIFad(p, SCE_GS_TRXREG, val);
}

/*
================
SetTRXDIR

Writes the register that starts the transfer
================
*/
static void SetTRXDIR(u32 *p, u32 xdir)
{
    SetGIFad(p, SCE_GS_TRXDIR, xdir);
}
