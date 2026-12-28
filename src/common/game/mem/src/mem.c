// mem.c -- the memory manager. A heap is one block of memory with two lists: what is in use, and what is free. Blocks have a multiple of 16 bytes

#include "common.h"

static void Mem_LogHeap(sMemHeap *pHeap);
static void Mem_GetFreeHeap(sMemHeap *pHeap, u32 *pFreeBytes, u32 *pLargestBlock);

sMem gMem;
u32 gMemStart;
u32 gMemSize;
u32 gMemEnd;
static u32 logItemCount;
static sMemLogItem aLogItem[1024];

#define MEM_TOP 0x2000000                                   // the end of the console's 32 MB
#define STACK_SIZE 0x8000                                   // left free below it: the main thread's stack is there
#define PROGRAM_GAP 0x10000                                 // left free behind the program: malloc starts there
#define MAX_BLOCKS 5000                                     // in each of a heap's lists

/*
================
Mem_Init
================
*/
void Mem_Init(u32 defHeapSize)
{
    sMem *pMem = &gMem;

    pMem->numHeaps = 0;
    pMem->currHeap = 0;
    Mem_NewHeap(defHeapSize);
}

/*
================
Mem_Term
================
*/
void Mem_Term(void)
{
    sMem *pMem = &gMem;
    u32 lp;
    sMemHeap *pHeap;                                        // our name

    for (lp = 0; lp < pMem->numHeaps; lp++) {
        pHeap = &pMem->aHeap[lp];
        free(pHeap->pFree);
        free(pHeap->pUsed);
        free(pHeap->pMem);
    }
}

/*
================
Mem_NewHeap

Makes a heap of all the memory behind the program, whatever heapSize says, and returns its number, or -1
================
*/
s32 Mem_NewHeap(u32 heapSize)
{
    sMem *pMem = &gMem;
    sMemHeap *pHeap;
    s32 heapIdx;
    u32 maxBlk = MAX_BLOCKS;

    heapIdx = pMem->numHeaps;
    pHeap = &pMem->aHeap[heapIdx];

    gMemStart = (u32) _end;
    gMemStart += PROGRAM_GAP;
    gMemEnd = MEM_TOP;

    gMemSize = (gMemEnd - gMemStart - STACK_SIZE) & ~1023;
    // BUG: the two lists below take 100,000 bytes of this block, but the heap keeps the size of the whole of it
    gMemStart = (u32) malloc(gMemSize);
    if (!gMemStart) {
        printf("ERROR: Not enough memory\n");
    }

    gMemStart = ((gMemStart + 15) >> 4) << 4;
    pHeap->pFree = (sMemFreeBlk *) gMemStart;
    gMemStart += maxBlk * sizeof(sMemFreeBlk);
    pHeap->pUsed = (sMemUsedBlk *) gMemStart;
    gMemStart += maxBlk * sizeof(sMemUsedBlk);
    pHeap->pMem = (void *) gMemStart;

    pHeap->maxBlk = maxBlk;
    pHeap->heapSize = gMemSize;

    if (!pHeap->pFree || !pHeap->pUsed || !pHeap->pMem) {
        free(pHeap->pFree);
        free(pHeap->pUsed);
        free(pHeap->pMem);
        return -1;
    }

    pHeap->numUsedBlk = 0;
    pHeap->numFreeBlk = 1;
    pHeap->pFree[0].blkSize = gMemSize;
    pHeap->pFree[0].pBlk = pHeap->pMem;
    pMem->numHeaps++;

    return heapIdx;
}

/*
================
Mem_UseHeap
================
*/
void Mem_UseHeap(s32 heapIdx)
{
    sMem *pMem = &gMem;

    pMem->currHeap = heapIdx;
}

/*
================
Mem_ResetHeap

Frees everything in the heap in use
================
*/
void Mem_ResetHeap(void)
{
    sMem *pMem = &gMem;
    sMemHeap *pHeap = &pMem->aHeap[pMem->currHeap];

    pHeap->numUsedBlk = 0;
    pHeap->numFreeBlk = 1;
    pHeap->pFree[0].blkSize = pHeap->heapSize;
    pHeap->pFree[0].pBlk = pHeap->pMem;
}

/*
================
DefragCompare

For qsort: the block at the lower address first
================
*/
static int DefragCompare(sMemFreeBlk *p1, sMemFreeBlk *p2)
{
    return (u8 *) p1->pBlk - (u8 *) p2->pBlk;
}

/*
================
Mem_DefragHeap

Joins free blocks that lie side by side
================
*/
void Mem_DefragHeap(void)
{
    sMem *pMem = &gMem;
    sMemHeap *pHeap = &pMem->aHeap[pMem->currHeap];
    u32 lp;
    sMemFreeBlk *pThisBlk;
    sMemFreeBlk *pNextBlk;

    if (pHeap->numFreeBlk < 2) {
        return;
    }

    qsort(pHeap->pFree, pHeap->numFreeBlk, sizeof(sMemFreeBlk), DefragCompare);

    for (lp = 0; lp < pHeap->numFreeBlk - 1; lp++) {
again:
        pThisBlk = &pHeap->pFree[lp];
        pNextBlk = &pHeap->pFree[lp + 1];

        if ((u8 *) pThisBlk->pBlk + pThisBlk->blkSize == pNextBlk->pBlk) {
            pThisBlk->blkSize += pNextBlk->blkSize;
            if (pHeap->numFreeBlk - 1 - lp - 1 > 0) {
                memcpy(pNextBlk, pNextBlk + 1, (pHeap->numFreeBlk - 1 - (lp + 1)) * sizeof(sMemFreeBlk));
            }
            pHeap->numFreeBlk--;

            if (lp < pHeap->numFreeBlk - 1) {
                goto again;    // the one behind it may follow, too
            }
        }
    }
}

/*
================
Mem_Malloc

typeStr says for the log what the memory is for
================
*/
void *Mem_Malloc(u32 byteCount, char *typeStr)
{
    sMem *pMem = &gMem;
    sMemHeap *pHeap;
    u32 freeIdx;
    void *pBlk;
    sMemUsedBlk *pUsed;

    byteCount = ((byteCount + 15) >> 4) << 4;
    pHeap = &pMem->aHeap[pMem->currHeap];

    if (pHeap->numUsedBlk >= pHeap->maxBlk) {
        return NULL;
    }

    // the first free block that is large enough
    for (freeIdx = 0; freeIdx < pHeap->numFreeBlk; freeIdx++) {
        if (pHeap->pFree[freeIdx].blkSize >= byteCount) {
            goto found;
        }
    }
    Err_message("Out of memory\n");
    return NULL;

found:
    pBlk = pHeap->pFree[freeIdx].pBlk;
    pUsed = &pHeap->pUsed[pHeap->numUsedBlk];
    pUsed->blkSize = byteCount;
    pUsed->typeStr = typeStr;
    pUsed->pBlk = pBlk;

    if (pHeap->pFree[freeIdx].blkSize > byteCount) {
        pHeap->pFree[freeIdx].blkSize -= byteCount;
        pHeap->pFree[freeIdx].pBlk = (u8 *) pHeap->pFree[freeIdx].pBlk + byteCount;
    } else {
        pHeap->numFreeBlk--;
        if (freeIdx != pHeap->numFreeBlk) {
            pHeap->pFree[freeIdx] = pHeap->pFree[pHeap->numFreeBlk];
        }
    }
    pHeap->numUsedBlk++;

    return pBlk;
}

/*
================
Mem_Free
================
*/
void Mem_Free(void *pAddr)
{
    sMem *pMem = &gMem;
    sMemHeap *pHeap = &pMem->aHeap[pMem->currHeap];
    u32 lp;

    for (lp = 0; lp < pHeap->numUsedBlk; lp++) {
        if (pHeap->pUsed[lp].pBlk == pAddr) {
            break;
        }
    }
    if (lp == pHeap->numUsedBlk) {
        return;
    }

    pHeap->pFree[pHeap->numFreeBlk].blkSize = pHeap->pUsed[lp].blkSize;
    pHeap->pFree[pHeap->numFreeBlk].pBlk = pAddr;
    pHeap->numFreeBlk++;

    pHeap->numUsedBlk--;
    if (lp != pHeap->numUsedBlk) {
        pHeap->pUsed[lp] = pHeap->pUsed[pHeap->numUsedBlk];
    }
}

/*
================
Mem_GetFree

How much is free in all heaps, and how large the largest free block is. Either pointer may be NULL
================
*/
void Mem_GetFree(u32 *pFreeBytes, u32 *pLargestBlock)
{
    sMem *pMem = &gMem;
    u32 lp;
    u32 free;
    u32 largestBlock = 0;
    u32 overallFree = 0;
    u32 overallLargestBlock = 0;

    for (lp = 0; lp < pMem->numHeaps; lp++) {
        Mem_GetFreeHeap(&pMem->aHeap[lp], &free, &largestBlock);
        overallFree += free;
        if (largestBlock > overallLargestBlock) {
            overallLargestBlock = largestBlock;
        }
    }

    if (pFreeBytes) {
        *pFreeBytes = overallFree;
    }
    if (pLargestBlock) {
        *pLargestBlock = overallLargestBlock;
    }
}

/*
================
Mem_Log
================
*/
void Mem_Log(void)
{
    sMem *pMem = &gMem;
    u32 lp;

    printf("\n/*****************************************************************************\n");
    printf(" * Mem Log\n");
    printf(" * -------\n");
    printf(" * No. of heaps : %d\n", pMem->numHeaps);

    for (lp = 0; lp < pMem->numHeaps; lp++) {
        printf(" * Heap %2d\n", lp);
        printf(" * -------\n");
        Mem_LogHeap(&pMem->aHeap[lp]);
    }

    printf(" *****************************************************************************/\n");
}

/*
================
Mem_NewLogItem

Returns the place of typeStr in the log's table, and enters it if it isn't there
================
*/
static int Mem_NewLogItem(char *typeStr)
{
    u32 lp;

    for (lp = 0; lp < logItemCount; lp++) {
        if (!strcmp(typeStr, aLogItem[lp].typeStr)) {
            break;
        }
    }

    if (lp != logItemCount) {
        return lp;
    }

    aLogItem[lp].typeStr = typeStr;
    aLogItem[lp].numUsed = 0;
    aLogItem[lp].byteCount = 0;
    logItemCount++;

    return lp;
}

/*
================
Mem_LogHeap
================
*/
static void Mem_LogHeap(sMemHeap *pHeap)
{
    u32 freeBytes;
    u32 usedBytes;
    u32 lp;
    int item;                                               // our name

    freeBytes = 0;
    for (lp = 0; lp < pHeap->numFreeBlk; lp++) {
        freeBytes += pHeap->pFree[lp].blkSize;
    }

    usedBytes = 0;
    logItemCount = 0;
    for (lp = 0; lp < pHeap->numUsedBlk; lp++) {
        usedBytes += pHeap->pUsed[lp].blkSize;
        item = Mem_NewLogItem(pHeap->pUsed[lp].typeStr);
        aLogItem[item].byteCount += pHeap->pUsed[lp].blkSize;
        aLogItem[item].numUsed++;
    }

    printf(" * Heapsize   %10d\n", pHeap->heapSize);
    printf(" * Used Bytes %10d\n", usedBytes);
    printf(" * Free Bytes %10d in %d Blocks\n", freeBytes, pHeap->numFreeBlk);
    printf(" *\n");
    printf(" * %-32s %10s %10s\n", "TYPE", "No. Used", "Bytes");
    printf(" * %-32s %10s %10s\n", "----", "--------", "-----");
    for (lp = 0; lp < logItemCount; lp++) {
        printf(" * %-32s %10d %10d\n", aLogItem[lp].typeStr, aLogItem[lp].numUsed, aLogItem[lp].byteCount);
    }
    printf(" *\n");
}

/*
================
Mem_GetFreeHeap
================
*/
static void Mem_GetFreeHeap(sMemHeap *pHeap, u32 *pFreeBytes, u32 *pLargestBlock)
{
    u32 freeBytes = 0;
    u32 largestBlock = 0;
    u32 lp;

    for (lp = 0; lp < pHeap->numFreeBlk; lp++) {
        freeBytes += pHeap->pFree[lp].blkSize;
        if (pHeap->pFree[lp].blkSize > largestBlock) {
            largestBlock = pHeap->pFree[lp].blkSize;
        }
    }

    *pFreeBytes = freeBytes;
    *pLargestBlock = largestBlock;
}
