// SplitConstruct (common/game/rdr/src/rdr_shape.c, 652 bytes): 0 of 163 instructions differ, but only with a jump into a loop that never repeats, which nobody would have written
// The original goes from tag to tag and works out fixlistlp * 24 afresh each time: 24 is loaded and multiplied at 18775C to 187764 (line 343), inside the loop. With a plain
// `while (1)`, as in Rdr_StripFixup, or with `for (;;)` or `do`, 61 differ: the compiler loads 24 in front of the loop and counts the product along. It leaves that out only
// where it doesn't see a loop, and the two `goto`s below do that. With one `goto` alone 80 differ, in their registers; with the label in front of the `while` 2, a `nop`.
//
// The records have a block without a variable, 187718 to 18775C, from line 314 on: the body of the `if` around lines 314 to 354 had a local, but it isn't known which.
// The compiler counts the product along because that is worth it by a little. With `s32 last = fixlistlp - 1;` at the head of that block and pFixList[last] it doesn't, and 10
// differ: the subtraction has an instruction of its own, which the original doesn't have, and the constants stand in other registers. With a third `fixlistlp++`, the same
// statement in both arms of `if (tex0 > texPos)`, 13 differ. A copy of fixlistlp, pSplit->fixListPos, or a pointer to the entry as the local change nothing (61).
// Tried: about 60 forms of the loop, 55 of its end (`continue`, `goto`, `return`), 60 of the block.

/*
================
SplitConstruct

Divides a shape in two for SplitRender, because its textures don't all fit into the GS's memory at once. The second part begins at the first tag behind which
at most 56 pages of textures are left, and gets lists of its own. There is room for two such shapes
================
*/
void SplitConstruct(sRdrVUStripShape *pShape, char *resName)
{
    sDmaTag *pDmaTag;
    sVifCode *pVifCode;
    s32 fixlistlp;
    s32 count;
    s32 vifSize;
    u8 *pWithinUpk;
    sGfxTexture *pTex;
    u8 vertCount;
    u32 texPages;
    s32 texPos;
    int buildNewFix;
    sRdrVUStrip *pFirstStrip;
    sRdrSplitShape *pSplit;

    buildNewFix = 0;

    pShape->rdrFlags |= 0x8;
    // COURSE_DC3B_004.shp
    if (pShape == (sRdrVUStripShape *) gPs2_Obj[2164].pShape) {
        pSplit = &gaRdrSplit[0];
    } else {
        pSplit = &gaRdrSplit[1];
    }

    fixlistlp = 0;
    pDmaTag = (sDmaTag *) pShape->data.pStrip;
    texPages = 0;
    texPos = -1;

    while (1) {
nextTag:
        pVifCode = pDmaTag->vif;
        pWithinUpk = (u8 *) pVifCode;

        while (pVifCode < (sVifCode *) (pDmaTag + pDmaTag->qwc + 1)) {
            pWithinUpk += 8;

            if (pVifCode[1].cmd == VIF_UNPACK_V4_32) {
                vifSize = pVifCode[1].num;
                if (vifSize == 0) {
                    vifSize = 256;
                }
                vifSize *= 16;

                pVifCode = (sVifCode *) ((u8 *) pVifCode + (vifSize + 8));

                count = 0;
                while (count - vifSize < 0) {
                    // Two more commands can stand between the strip header and the first vertex
                    if (count + sizeof(sRdrVUStrip) < vifSize) {
                        vertCount = pWithinUpk[28];
                    } else {
                        vertCount = pWithinUpk[36];
                    }

                    if (vertCount == 0) {
                        break;
                    }

                    if (buildNewFix) {
                        if (((sRdrVUStrip *) pWithinUpk)->tex1) {
                            pTex = pShape->data.ppTex[((sRdrVUStrip *) pWithinUpk)->tex0];

                            pSplit->pFixList[pSplit->fixListSize].pFixup = (u64 *) pWithinUpk;
                            pSplit->pFixList[pSplit->fixListSize].pTex = pTex;

                            pSplit->ppTex[pSplit->numTex] = (sGfxTexture **) pTex;
                            pSplit->numTex++;

                            pSplit->fixListSize++;
                            fixlistlp++;
                        }
                    } else {
                        if (((sRdrVUStrip *) pWithinUpk)->tex1) {
                            pTex = pShape->data.ppTex[((sRdrVUStrip *) pWithinUpk)->tex0];

                            if ((s32) ((sRdrVUStrip *) pWithinUpk)->tex0 > texPos) {
                                texPages += pTex->texNumPages;
                                texPos = ((sRdrVUStrip *) pWithinUpk)->tex0;
                            }

                            fixlistlp++;
                        }
                    }

                    count += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                    pWithinUpk += sizeof(sRdrVUStrip) + vertCount * sizeof(sRdrVUStripVert);
                }
            } else {
                break;
            }
        }

        if (pDmaTag->id == DMA_RET) {
            goto done;
        }

        if (pShape->data.texNumPages - texPages <= 56 && !buildNewFix) {
            pDmaTag->id = DMA_RET;
            pDmaTag = pDmaTag + pDmaTag->qwc + 1;
            ((sVifCode *) pDmaTag)[-1].cmd = VIF_FLUSH;        // the last command of the first part waits until all is drawn

            pSplit->pRemainder = (u128 *) pDmaTag;
            pSplit->fixListPos = fixlistlp;
            pSplit->texPages = texPages;
            pSplit->texPos = texPos;

            buildNewFix = 1;

            pSplit->fixListSize = 0;
            pSplit->numTex = 0;
            pSplit->ppTex[0] = NULL;

            // The second part may begin with a strip that still uses the last texture of the first part
            pFirstStrip = (sRdrVUStrip *) (pDmaTag + 1);
            if (pFirstStrip->tex1 == 0) {
                pSplit->pFixList[pSplit->fixListSize].pTex = pShape->data.pFixList[fixlistlp - 1].pTex;
                pSplit->pFixList[pSplit->fixListSize].pFixup = (u64 *) pFirstStrip;

                pSplit->ppTex[pSplit->numTex] = (sGfxTexture **) pSplit->pFixList[pSplit->fixListSize].pTex;
                pSplit->numTex++;
                pSplit->fixListSize++;
            }
        } else {
            pDmaTag = pDmaTag + pDmaTag->qwc + 1;
        }
        break;
    }
    goto nextTag;

done:
    // Only now, so that the loop above doesn't enter this strip a second time
    if (pFirstStrip->tex1 == 0) {
        pFirstStrip->tex1 = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    }
}
