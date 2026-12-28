// crunch.c -- packs data and unpacks it again. A piece that has been there before is written as its distance and length.
//
// Unpacking goes from the last byte to the first, so the data can lie at the start of the memory that it is unpacked to. Read in that
// direction, the byte `code` announces something, and every other byte is itself. What follows `code`:
//   0          the byte `code` itself
//   1 to 127   three bytes, from this distance
//   128 and up seven bits of a distance; the next byte has four bits more, and in its upper half the length: less than 8 is the length minus 4,
//              otherwise three bits of a length minus 12, whose other eight bits are in the byte behind it

#include "common.h"

#define CR_BUFFER_SIZE 1024
#define CR_MAX_BACKGROUND 16
#define CR_MIN_SEQ 3                                        // shorter pieces are not worth it
#define CR_MAX_SEQ 2048

sCrunch *gpDeCrunch[CR_MAX_BACKGROUND] = { NULL };
u32 gCrFreqTab[256];
u8 gCrDeBuffer[CR_BUFFER_SIZE];
s32 gCrPosInBuffer;
s32 gCrBufferOffset;
u8 *gpCrBufferStart;

/*
================
Cr_InitBuffer

Copies the last piece of the packed data into the buffer. Returns the address of its last byte
================
*/
static inline u8 *Cr_InitBuffer(sCrunch *pCrunch, u8 *pSrc) // our name
{
    gpCrBufferStart = pSrc;

    gCrBufferOffset = pCrunch->newlen / CR_BUFFER_SIZE;
    gCrBufferOffset *= CR_BUFFER_SIZE;
    gCrPosInBuffer = pCrunch->newlen - gCrBufferOffset - 1;

    memcpy(gCrDeBuffer, &pSrc[gCrBufferOffset], gCrPosInBuffer + 1);
    if (gCrBufferOffset > 0) {
        gCrBufferOffset -= CR_BUFFER_SIZE;
    }

    return &gCrDeBuffer[gCrPosInBuffer];
}

/*
================
Cr_PrevByte

Goes back by one byte in the packed data, and loads the piece before when the buffer is used up. Returns the byte's address, or NULL at the start of
the data
================
*/
static inline u8 *Cr_PrevByte(void) // our name
{
    gCrPosInBuffer--;

    if (gCrPosInBuffer < 0) {
        if (gCrBufferOffset >= 0) {
            memcpy(gCrDeBuffer, &gpCrBufferStart[gCrBufferOffset], CR_BUFFER_SIZE);
            gCrPosInBuffer = CR_BUFFER_SIZE - 1;
            gCrBufferOffset -= CR_BUFFER_SIZE;
        } else {
            return NULL;
        }
    }

    return &gCrDeBuffer[gCrPosInBuffer];
}

/*
================
Cr_Crunch

Packs `oldlen` bytes. `scanWidth` says how far it looks for a piece that is there twice. `newlen` is the length of the result
================
*/
void Cr_Crunch(sCrunch *pCrunch, u8 *pDst, u8 *pSrc, u32 scanWidth)
{
    u8 *pRead;
    u8 *pWrite;
    u8 *pEnd;
    u8 *pScanStart;
    u8 *pScanEnd;
    u8 *pScan;
    u32 seqLen;
    u8 *pSeq;
    u32 count;
    u32 offset;
    u8 code;
    u32 codeCount;
    u32 lp;

    pCrunch->pSrc = NULL;
    pCrunch->pDst = NULL;
    pCrunch->pRead = NULL;
    pCrunch->pWrite = NULL;

    Cr_CalcCheckSum(pCrunch, pSrc);

    // the byte that is used least announces the pieces
    pEnd = &pSrc[pCrunch->oldlen];

    memset(gCrFreqTab, 0, sizeof(gCrFreqTab));

    pRead = pSrc;
    while (pRead < pEnd) {
        gCrFreqTab[*pRead]++;
        pRead++;
    }

    code = 0;
    codeCount = gCrFreqTab[0];
    for (lp = 1; lp < 256; lp++) {
        if (gCrFreqTab[lp] < codeCount) {
            code = lp;
            codeCount = gCrFreqTab[lp];
        }
    }

    pCrunch->code = code;

    pRead = pSrc;
    pWrite = pDst;

    while (pRead < pEnd) {
        // look for the longest piece ahead that begins like the data here
        seqLen = 0;
        pSeq = NULL;

        pScanStart = pRead + 1;
        pScanEnd = pRead + scanWidth + 1;
        if (pScanEnd > pEnd) {
            pScanEnd = pEnd;
        }

        while (pScanStart < pScanEnd) {
            count = 0;

            pScan = pScanStart;
            while (pScan < pEnd && *pScan == pRead[count]) {
                pScan++;
                count++;
            }

            if (count > seqLen) {
                seqLen = count;
                pSeq = pScanStart;
            }

            if (pScan != pScanStart) {
                pScanStart = pScan;
            } else {
                pScanStart++;
            }
        }

        if (seqLen < CR_MIN_SEQ) {
            if (*pRead == code) {
                *pWrite = 0;
                pWrite++;
            }

            *pWrite = *pRead;
            pRead++;
            pWrite++;
        } else {
            offset = pSeq - pRead;

            if (seqLen == CR_MIN_SEQ) {
                if (offset >= 128) {
                    if (*pRead == code) {
                        *pWrite = 0;
                        pWrite++;
                    }

                    *pWrite = *pRead;
                    pRead++;
                    pWrite++;
                } else {
                    pRead += CR_MIN_SEQ;

                    *pWrite = offset;
                    pWrite++;
                    *pWrite = code;
                    pWrite++;
                }
            } else {
                offset--;

                if (seqLen < 12) {
                    pRead += seqLen;

                    seqLen -= 4;
                    seqLen &= 7;

                    *pWrite = (seqLen << 4) | (offset & 0xF);
                    pWrite++;
                    *pWrite = (offset >> 4) | 0x80;
                    pWrite++;
                    *pWrite = code;
                    pWrite++;
                } else {
                    if (seqLen > CR_MAX_SEQ) {
                        seqLen = CR_MAX_SEQ;
                    }
                    pRead += seqLen;

                    seqLen -= 12;

                    *pWrite = seqLen;
                    pWrite++;
                    *pWrite = ((seqLen >> 4) & 0xF0) | 0x80 | (offset & 0xF);
                    pWrite++;
                    *pWrite = (offset >> 4) | 0x80;
                    pWrite++;
                    *pWrite = code;
                    pWrite++;
                }
            }
        }
    }

    pCrunch->newlen = pWrite - pDst;
}

/*
================
Cr_DeCrunch

Unpacks from `pSrc` to `pDst`
================
*/
void Cr_DeCrunch(sCrunch *pCrunch, u8 *pDst, u8 *pSrc)
{
    u8 *pRead;
    u8 *pWrite;
    u8 *pCopy;
    u8 code;
    u32 offset;
    u32 seqLen;

    pRead = pSrc + pCrunch->newlen - 1;
    pWrite = pDst + pCrunch->oldlen - 1;

    code = pCrunch->code;

    while (pRead >= pSrc) {
        if (*pRead != code) {
            *pWrite = *pRead;
            pRead--;
            pWrite--;
            continue;
        }

        pRead--;
        offset = *pRead;

        if (offset == 0) {
            *pWrite = code;
            pRead--;
            pWrite--;
            continue;
        }

        if (!(offset & 0x80)) {
            pRead--;

            pCopy = &pWrite[offset];

            *pWrite = *pCopy;
            pWrite--;
            pCopy--;
            *pWrite = *pCopy;
            pWrite--;
            pCopy--;
            *pWrite = *pCopy;
            pWrite--;
        } else {
            offset &= 0x7F;
            offset <<= 4;

            pRead--;
            offset |= *pRead & 0xF;

            seqLen = *pRead >> 4;

            offset++;

            if (seqLen & 8) {
                pRead--;
                seqLen &= 7;
                seqLen <<= 8;

                seqLen |= *pRead;

                seqLen += 12;
            } else {
                seqLen += 4;
            }

            pRead--;

            pCopy = &pWrite[offset];

            while (seqLen) {
                *pWrite = *pCopy;
                pWrite--;
                pCopy--;

                seqLen--;
            }
        }
    }
}

/*
================
Cr_DeCrunchInPlace

Unpacks data that lies at the start of the memory it is unpacked to. The packed data is read through a buffer, so that the result may overwrite it
================
*/
void Cr_DeCrunchInPlace(sCrunch *pCrunch, u8 *pSrc)
{
    u8 *pRead;
    u8 *pWrite;
    u8 *pCopy;
    u8 code;
    u32 offset;
    u32 seqLen;

    pRead = Cr_InitBuffer(pCrunch, pSrc);
    pWrite = pSrc + pCrunch->oldlen - 1;

    code = pCrunch->code;

    while (pRead) {
        if (*pRead != code) {
            *pWrite = *pRead;
            pWrite--;

            pRead = Cr_PrevByte();
        } else {
            pRead = Cr_PrevByte();
            offset = *pRead;

            if (offset == 0) {
                *pWrite = code;
                pWrite--;

                pRead = Cr_PrevByte();
            } else if (!(offset & 0x80)) {
                pCopy = &pWrite[offset];

                *pWrite = *pCopy;
                pWrite--;
                pCopy--;
                *pWrite = *pCopy;
                pWrite--;
                pCopy--;
                *pWrite = *pCopy;
                pWrite--;

                pRead = Cr_PrevByte();
            } else {
                offset &= 0x7F;
                offset <<= 4;

                pRead = Cr_PrevByte();
                offset |= *pRead & 0xF;

                seqLen = *pRead >> 4;

                offset++;

                if (seqLen & 8) {
                    pRead = Cr_PrevByte();
                    seqLen &= 7;
                    seqLen <<= 8;

                    seqLen |= *pRead;

                    seqLen += 12;
                } else {
                    seqLen += 4;
                }

                pRead = Cr_PrevByte();

                pCopy = &pWrite[offset];

                while (seqLen) {
                    *pWrite = *pCopy;
                    pWrite--;
                    pCopy--;

                    seqLen--;
                }
            }
        }
    }
}

/*
================
Cr_DeCrunchBackgroundInit

Prepares unpacking in small steps
================
*/
void Cr_DeCrunchBackgroundInit(sCrunch *pCrunch, u8 *pDst, u8 *pSrc)
{
    pCrunch->pSrc = pSrc;
    pCrunch->pDst = pDst;
    pCrunch->pRead = pSrc + pCrunch->newlen - 1;
    pCrunch->pWrite = pDst + pCrunch->oldlen - 1;
}

/*
================
Cr_DeCrunchBackground

Unpacks about this many bytes. Returns 1 when all is done, 0 before
================
*/
int Cr_DeCrunchBackground(sCrunch *pCrunch, u32 bytesToWrite)
{
    u8 *pSrc;
    u8 *pRead;
    u8 *pWrite;
    u8 *pCopy;
    u8 *pWriteEnd;
    u8 code;
    u32 offset;
    u32 seqLen;

    pSrc = pCrunch->pSrc;
    pRead = pCrunch->pRead;
    pWrite = pCrunch->pWrite;

    code = pCrunch->code;

    pWriteEnd = pWrite - bytesToWrite;

    while (pRead >= pSrc && pWrite > pWriteEnd) {
        if (*pRead != code) {
            *pWrite = *pRead;
            pRead--;
            pWrite--;
        } else {
            pRead--;
            offset = *pRead;

            if (offset == 0) {
                *pWrite = code;
                pRead--;
                pWrite--;
            } else if (!(offset & 0x80)) {
                pRead--;

                pCopy = &pWrite[offset];

                *pWrite = *pCopy;
                pWrite--;
                pCopy--;
                *pWrite = *pCopy;
                pWrite--;
                pCopy--;
                *pWrite = *pCopy;
                pWrite--;
            } else {
                offset &= 0x7F;
                offset <<= 4;

                pRead--;
                offset |= *pRead & 0xF;

                seqLen = *pRead >> 4;

                offset++;

                if (seqLen & 8) {
                    pRead--;
                    seqLen &= 7;
                    seqLen <<= 8;

                    seqLen |= *pRead;

                    seqLen += 12;
                } else {
                    seqLen += 4;
                }

                pRead--;

                pCopy = &pWrite[offset];

                while (seqLen) {
                    *pWrite = *pCopy;
                    pWrite--;
                    pCopy--;

                    seqLen--;
                }
            }
        }
    }

    pCrunch->pRead = pRead;
    pCrunch->pWrite = pWrite;

    return pRead < pSrc;
}

/*
================
Cr_DeCrunchBackgroundStat

Whether the unpacking in small steps is done
================
*/
int Cr_DeCrunchBackgroundStat(sCrunch *pCrunch)
{
    return pCrunch->pRead < pCrunch->pSrc;
}

/*
================
Cr_DeCrunchBackgroundBegin

Leaves the unpacking to Cr_DeCrunchBackgroundLoop. Returns 0 if that has too much to do already
================
*/
int Cr_DeCrunchBackgroundBegin(sCrunch *pCrunch, u8 *pDst, u8 *pSrc)
{
    s32 lp;

    for (lp = 0; lp < CR_MAX_BACKGROUND; lp++) {
        if (!gpDeCrunch[lp]) {
            gpDeCrunch[lp] = pCrunch;
            Cr_DeCrunchBackgroundInit(pCrunch, pDst, pSrc);

            return 1;
        }
    }

    return 0;
}

/*
================
Cr_DeCrunchBackgroundLoop

Goes on with everything that is being unpacked. Each gets the same share of `bytesToWrite`
================
*/
void Cr_DeCrunchBackgroundLoop(u32 bytesToWrite)
{
    s32 lp;
    u32 toDo;

    for (toDo = lp = 0; lp < CR_MAX_BACKGROUND; lp++) {
        if (gpDeCrunch[lp]) {
            toDo++;
        }
    }

    if (toDo == 0) {
        return;
    }

    bytesToWrite /= toDo;

    for (lp = 0; lp < CR_MAX_BACKGROUND; lp++) {
        if (gpDeCrunch[lp]) {
            if (Cr_DeCrunchBackground(gpDeCrunch[lp], bytesToWrite)) {
                gpDeCrunch[lp] = NULL;
            }
        }
    }
}

/*
================
Cr_CalcCheckSum

Works out the checksum of the data before packing
================
*/
void Cr_CalcCheckSum(sCrunch *pCrunch, u8 *pSrc)
{
    u32 lp;

    pCrunch->checksum = 0;

    for (lp = 0; lp < pCrunch->oldlen; lp++) {
        pCrunch->checksum ^= pSrc[lp] << ((lp & 3) * 8);
    }
}

/*
================
Cr_TestCheckSum

Whether unpacked data is what it was before packing
================
*/
int Cr_TestCheckSum(sCrunch *pCrunch, u8 *pSrc)
{
    u32 checksum;
    int isSame; // our name

    checksum = pCrunch->checksum;

    Cr_CalcCheckSum(pCrunch, pSrc);

    isSame = pCrunch->checksum == checksum;

    pCrunch->checksum = checksum;

    return isSame;
}
