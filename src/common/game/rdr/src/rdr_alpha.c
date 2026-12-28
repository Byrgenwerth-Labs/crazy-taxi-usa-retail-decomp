// rdr_alpha.c -- the see-through shapes: gathered during the frame, and drawn behind all others

#include "common.h"

u32 gAlphaObjectsMax = 0;
u32 gAlphaObjectSort = 0;

/*
================
Rdr_AlphaInit

Does nothing
================
*/
void Rdr_AlphaInit(void)
{
}

/*
================
Rdr_AlphaStartFrame

Begins a new frame's list
================
*/
void Rdr_AlphaStartFrame(void)
{
    gRdr.numAlphaItems = 0;
}

/*
================
Rdr_AlphaEndFrame

Remembers the greatest number of shapes in a frame, for the debug output
================
*/
void Rdr_AlphaEndFrame(void)
{
    if (gRdr.numAlphaItems > gAlphaObjectsMax) {
        gAlphaObjectsMax = gRdr.numAlphaItems;
    }
}

/*
================
compAlphaItemZ

For qsort: the farthest shape first. In this list callData3 is the shape's distance in front of the camera, not an address
================
*/
int compAlphaItemZ(sRdrItem **p1, sRdrItem **p2)
{
    f32 *pZ1;                                               // our name
    f32 *pZ2;                                               // our name

    pZ1 = (f32 *) &(*p1)->callData3;
    pZ2 = (f32 *) &(*p2)->callData3;

    return (int) (*pZ2 - *pZ1);
}

/*
================
compAlphaItemPtr

For qsort: the taxi that is driven comes last and the light of the trains first, and the others are put together by program and shape
================
*/
int compAlphaItemPtr(sRdrItem **p1, sRdrItem **p2)
{
    int diff;

    switch (CarType) {
    case 0:
        if ((*p1)->shapePtr == gPs2_Obj[2].pShape) {        // CZ_CADI.shp
            return 1;
        }
        if ((*p1)->shapePtr == gPs2_Obj[9].pShape) {        // CZ_CADI_mabi.shp
            return 1;
        }
        break;
    case 1:
        if ((*p1)->shapePtr == gPs2_Obj[24].pShape) {       // CZ_IMPALA.shp
            return 1;
        }
        if ((*p1)->shapePtr == gPs2_Obj[25].pShape) {       // CZ_IMPALA_mabi.shp
            return 1;
        }
        break;
    case 2:
        if ((*p1)->shapePtr == gPs2_Obj[44].pShape) {       // CZ_MUST.shp
            return 1;
        }
        if ((*p1)->shapePtr == gPs2_Obj[51].pShape) {       // CZ_MUST_mabi.shp
            return 1;
        }
        break;
    case 3:
        if ((*p1)->shapePtr == gPs2_Obj[30].pShape) {       // CZ_MERCURY.shp
            return 1;
        }
        if ((*p1)->shapePtr == gPs2_Obj[37].pShape) {       // CZ_MERCURY_mabi.shp
            return 1;
        }
        break;
    }

    if ((*p1)->shapePtr == gPs2_Obj[2156].pShape) {         // CZ_train_light.shp
        return -1;
    }
    if ((*p2)->shapePtr == gPs2_Obj[2156].pShape) {
        return 1;
    }

    diff = (u8 *) (*p1)->callProg - (u8 *) (*p2)->callProg;
    if (diff == 0) {
        return (u8 *) (*p1)->shapePtr - (u8 *) (*p2)->shapePtr;
    }

    return diff;
}

/*
================
Rdr_AlphaAllItems

Draws the shapes of the list whose bit 0x20 in rdrFlags agrees with shadFlag, from far to near if gAlphaObjectSort is set. Then the textures
are loaded anew for each of them
================
*/
void Rdr_AlphaAllItems(u32 shadFlag)
{
    sRdr *pRdr = &gRdr;
    u32 lp;
    sRdrItem *pItem;
    sRdrTexMan *pTexMan = &gRdrTexMan;
    u32 texLp;
    void *lastShape = NULL;

    if (pRdr->numAlphaItems == 0) {
        return;
    }

    if (gAlphaObjectSort) {
        qsort(pRdr->apAlphaItems, pRdr->numAlphaItems, sizeof(sRdrItem *), compAlphaItemZ);
    } else {
        qsort(pRdr->apAlphaItems, pRdr->numAlphaItems, sizeof(sRdrItem *), compAlphaItemPtr);
    }

    for (lp = 0; lp < pRdr->numAlphaItems; lp++) {
        pItem = pRdr->apAlphaItems[lp];

        if ((((sRdrVUStripShape *) pItem->shapePtr)->rdrFlags & 0x20) == shadFlag) {
            if (gAlphaObjectSort) {
                pTexMan->vramBuffPtr = pTexMan->vramBuffStart;
                pTexMan->uploadNum++;
                Rdr_TexUploadPath2(&pRdr->vifStream, Res_Load("whiteTransp10_tr.tex", NULL, "tex"));
            }

            if (gAlphaObjectSort || pItem->shapePtr != lastShape) {
                lastShape = pItem->shapePtr;

                // when the room for textures is used up, it begins anew
                if (pTexMan->vramBuffPtr + pItem->numTexPages * 8192 > pTexMan->vramBuffEnd) {
                    pTexMan->vramBuffPtr = pTexMan->vramBuffStart;
                    pTexMan->uploadNum++;
                }

                for (texLp = 0; texLp < pItem->numTex; texLp++) {
                    Rdr_TexUploadPath2(&pRdr->vifStream, pItem->ppTex[texLp]);
                }

                Rdr_TexFixup(pItem->pFixList, pItem->fixListSize);
            }

            Rdr_AddDmaCallProg(&pRdr->vifStream, pItem->callProg, 256, 384);
            Rdr_AddDmaRefUnpack(&pRdr->vifStream, gRdr_ShapeData, ((u8 *) gRdr_GifTex - (u8 *) gRdr_ShapeData) / 16, 0);
            Rdr_AddDmaRefUnpack(&pRdr->vifStream, pItem->refData1, pItem->refQwc1, pItem->refUnpackAddr1);
            Rdr_AddDmaRef(&pRdr->vifStream, pItem->callData2, ((sRdrVUStripShape *) pItem->shapePtr)->alphaData.stripQwc);
        }
    }
}

/*
================
Rdr_AlphaAddItem

Notes the see-through part of a shape for this frame. There is room for 128, and what comes behind them is left out
================
*/
void Rdr_AlphaAddItem(sRdrItem *pItem)
{
    sRdr *pRdr = &gRdr;

    if (pRdr->numAlphaItems < 128) {
        memcpy(&pRdr->aAlphaItems[pRdr->numAlphaItems], pItem, sizeof(sRdrItem));
        pRdr->apAlphaItems[pRdr->numAlphaItems] = &pRdr->aAlphaItems[pRdr->numAlphaItems];
        pRdr->numAlphaItems++;
    }
}
