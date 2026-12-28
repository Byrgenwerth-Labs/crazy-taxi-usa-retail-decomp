// FM.c -- files: from the PC through Sony's functions, from the disc by sector, with a list of all its files that is made at the start

#include "common.h"

static void FM_ReadConcurrentCallbackFunc(int reason);
static void FM_ReadDirectConcurrentCallbackFunc(int reason);
static char *FM_Filename(char *pFilename);
static int FM_FileFetchSectors(u32 sectorNum, u8 *pBuffer, u32 count);
static int FM_FileFetchSectorsASync(u32 sectorNum, u8 *pBuffer, u32 count);
static int FM_CheckDiscISO(void);
static int FM_GetRootDirDetails(u32 *secNum, u32 *numSectors);
static int FM_BuildFileCacheList(u32 startSector, u32 numSectors);
static void FM_DeleteCacheList(void);
static int FM_AddFileToCacheList(char *filename, u32 start, u32 length);

#define FM_MAX_FILES 16
#define FM_MAX_DIRS 256

char *gFMFileString = "FM";
sFMClass gFMVar;
static u8 gCallbackStack[8192];
static u8 gFMSpaceForSector[2048];

/*
================
FM_Init

Starts without files. For the disc it reads all directories first. Returns 0 if that fails
================
*/
int FM_Init(eFMFileSystem fileSystem)
{
    sFMClass *pFMVar = &gFMVar;
    s32 i; // our name

    pFMVar->fileSystem = fileSystem;

    pFMVar->pFileCacheList = NULL;

    pFMVar->pFiles = NULL;
    pFMVar->maxOpen = FM_MAX_FILES;
    pFMVar->numOpen = 0;

    pFMVar->pReadBuffer = NULL;

    pFMVar->readBufferSize = 0;

    if (fileSystem == FM_FILE_SYSTEM_CD) {
        u32 startSector;
        u32 numSectors;
        s32 threadId; // our name

        sceCdInitEeCB(0, gCallbackStack, sizeof(gCallbackStack));
        threadId = GetThreadId();
        ChangeThreadPriority(threadId, 1);

        if (!FM_CheckDiscISO()) {
            return 0;
        }

        if (!FM_GetRootDirDetails(&startSector, &numSectors)) {
            return 0;
        }

        if (!FM_BuildFileCacheList(startSector, numSectors)) {
            return 0;
        }
    }

    // all entries are free
    for (i = 0; i < FM_MAX_FILES; i++) {
        if (i == 0) {
            pFMVar->pClosedFiles = &pFMVar->aFiles[i];
        }

        if (i < FM_MAX_FILES - 1) {
            pFMVar->aFiles[i].pNext = &pFMVar->aFiles[i + 1];
        } else {
            pFMVar->aFiles[i].pNext = NULL;
        }
    }

    FM_Prepare(32768);

    return 1;
}

/*
================
FM_Term

Closes the files and forgets the disc's directories
================
*/
void FM_Term(void)
{
    sFMClass *pFMVar = &gFMVar;    // our name

    FMCloseAll();

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_CD) {
        FM_DeleteCacheList();
    }
}

/*
================
FM_Prepare

Gets the buffer that FM_Read and FM_ReadConcurrent need for the disc, of whole sectors
================
*/
int FM_Prepare(u32 size)
{
    sFMClass *pFMVar = &gFMVar;
    u32 bufferSize;

    if (size & 2047) {
        bufferSize = (size - 2047) & ~2047;    // BUG: + was meant, so the buffer is one or two sectors too small
    } else {
        bufferSize = size;
    }

    pFMVar->pReadBuffer = Mem_Malloc(bufferSize, "FM Read Buffer");
    if (!pFMVar->pReadBuffer) {
        return 0;
    }

    pFMVar->readBufferSize = bufferSize;

    return 1;
}

/*
================
FM_UnPrepare

Does nothing: the buffer stays
================
*/
void FM_UnPrepare(void)
{
}

/*
================
FM_Open

Opens a file. On the disc it is looked up in the list of all files, and perms doesn't matter. FM_PERMISSION_WRITE_ONLY empties it
================
*/
int FM_Open(sFMFile **ppFile, char *pFilename, eFMPermissions perms)
{
    sFMClass *pFMVar = &gFMVar;
    sFMFile *pFile; // our name
    s32 handle = 0;
    u32 startSector = 0;
    u32 length = 0;

    pFilename = FM_Filename(pFilename);

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        switch (perms) {
        case FM_PERMISSION_READ_ONLY:
            handle = sceOpen(pFilename, SCE_RDONLY);
            break;
        case FM_PERMISSION_WRITE_ONLY:
            handle = sceOpen(pFilename, SCE_WRONLY | SCE_TRUNC);
            break;
        case FM_PERMISSION_READ_WRITE:
            handle = sceOpen(pFilename, SCE_RDWR);
            break;
        case FM_PERMISSION_CREATE:
            handle = sceOpen(pFilename, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
            break;
        default:
            printf("FM_Open of \"%s\" has failed (Unsupported permissions)\n", pFilename);

            return 0;
        }

        if (handle < 0) {
            printf("FM_Open of \"%s\" has failed (Failed to open the file)\n", pFilename);

            return 0;
        }
    } else {
        sFMFileCache *pCacheFile;
        int bFileInCache = 0;

        for (pCacheFile = pFMVar->pFileCacheList; pCacheFile != NULL; pCacheFile = pCacheFile->pNext) {
            if (strcmp(pCacheFile->filename, pFilename) == 0) {
                startSector = pCacheFile->start;
                length = pCacheFile->length;
                bFileInCache = 1;
                break;
            }
        }

        if (!bFileInCache) {
            printf("FM_Open of \"%s\" has failed (File not in cache)\n", pFilename);

            return 0;
        }
    }

    if (!pFMVar->pClosedFiles) {
        printf("FM_Open of \"%s\" has failed (Max files already open)\n", pFilename);

        return 0;
    }

    pFile = pFMVar->pClosedFiles;
    pFMVar->pClosedFiles = pFile->pNext;

    pFile->pPrev = NULL;
    pFile->pNext = pFMVar->pFiles;
    if (pFMVar->pFiles != NULL) {
        pFMVar->pFiles->pPrev = pFile;
    }
    pFMVar->pFiles = pFile;

    pFile->perms = perms;

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        pFile->handle = handle;
        pFile->start = 0;
        pFile->offset = 0;

        FM_Seek(pFile, 0, FM_SEEK_MODE_FROM_END);
        pFile->length = FM_Offset(pFile);
        FM_Seek(pFile, 0, FM_SEEK_MODE_FROM_START);
    } else {
        pFile->handle = 0;
        pFile->start = startSector;
        pFile->length = length;
        pFile->offset = 0;

        FM_Seek(pFile, 0, FM_SEEK_MODE_FROM_START);
    }

    *ppFile = pFile;
    pFMVar->numOpen++;

    printf("FM_Open of \"%s\" has succeeded\n", pFilename);

    return 1;
}

/*
================
FM_Close

Closes a file and takes it out of the list of open files.
================
*/
void FM_Close(sFMFile **ppFile)
{
    sFMClass *pFMVar = &gFMVar;
    sFMFile *pFile;
    sFMFile *pPrev;
    sFMFile *pNext;

    pFile = *ppFile;

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        sceClose(pFile->handle);
    }

    pPrev = pFile->pPrev;
    pNext = pFile->pNext;
    if (pPrev != NULL) {
        pPrev->pNext = pNext;
    }
    if (pNext != NULL) {
        pNext->pPrev = pPrev;
    }

    pFile->pNext = pFMVar->pClosedFiles;
    pFMVar->pClosedFiles = pFile;

    if (pFMVar->pFiles == pFile) {
        pFMVar->pFiles = pNext;
    }

    pFMVar->numOpen--;
}

/*
================
FMCloseAll
================
*/
void FMCloseAll(void)
{
    sFMClass *pFMVar = &gFMVar;

    while (pFMVar->pFiles != NULL) {
        FM_Close(&pFMVar->pFiles);
    }
}

/*
================
FM_Read

Reads from the file's place onwards, a multiple of 16 bytes. From the disc the sectors go through the buffer that FM_Prepare gets
================
*/
int FM_Read(sFMFile *pFile, void *pBuffer, u32 bytesToRead)
{
    sFMClass *pFMVar = &gFMVar;    // our name

    bytesToRead = (bytesToRead + 15) / 16 * 16;

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        return sceRead(pFile->handle, pBuffer, bytesToRead) == bytesToRead;
    } else {
        u32 bytesLeft;
        u32 bytesToCopy;
        u32 startSector;
        u32 sectorsToRead;
        u32 offset;

        bytesLeft = bytesToRead;
        offset = pFile->offset & 2047;
        startSector = pFile->offset / 2048 + pFile->start;

        while (bytesLeft != 0) {
            sectorsToRead = (bytesLeft + 2047) & ~2047;
            sectorsToRead /= 2048;
            if (sectorsToRead > pFMVar->readBufferSize / 2048) {
                sectorsToRead = pFMVar->readBufferSize / 2048;
            }

            if (!FM_FileFetchSectors(startSector, pFMVar->pReadBuffer, sectorsToRead)) {
                return 0;
            }

            if (sectorsToRead * 2048 < bytesLeft) {
                bytesToCopy = sectorsToRead * 2048 - offset;
            } else {
                bytesToCopy = bytesLeft;    // BUG: without regard to offset, so the end can lie in a sector that wasn't read
            }

            memcpy(pBuffer, &pFMVar->pReadBuffer[offset], bytesToCopy);

            pBuffer = (u8 *) pBuffer + bytesToCopy;
            bytesLeft -= bytesToCopy;
            startSector += sectorsToRead;
            offset = 0;
        }

        pFile->offset += bytesToRead;

        return 1;
    }
}

/*
================
FM_ReadConcurrent

Starts to read through FM_Prepare's buffer and returns at once. The function is called at the end. Only one such read can go on at a time.
Files on the PC are read before it returns
================
*/
int FM_ReadConcurrent(sFMFile *pFile, void *pBuffer, u32 bytesToRead, pFnFMCallback pFnCallback)
{
    sFMClass *pFMVar = &gFMVar;
    sFMConcurReadInfo *pConcurReadInfo = &pFMVar->concurReadInfo;

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        if (sceRead(pFile->handle, pBuffer, bytesToRead) == bytesToRead) {
            pFnCallback();
            return 1;
        }

        return 0;
    } else {
        u32 sectorsToRead;

        if (pConcurReadInfo->pFnCallback != NULL) {
            return 0;
        }

        pConcurReadInfo->bytesLeft = bytesToRead;
        pConcurReadInfo->pBuffer = pBuffer;
        pConcurReadInfo->pFile = pFile;
        pConcurReadInfo->offset = pFile->offset & 2047;
        pConcurReadInfo->startSector = pFile->offset / 2048 + pFile->start;

        sectorsToRead = bytesToRead + 2047;
        sectorsToRead /= 2048;
        if (sectorsToRead > pFMVar->readBufferSize / 2048) {
            sectorsToRead = pFMVar->readBufferSize / 2048;
        }
        pConcurReadInfo->sectorsToRead = sectorsToRead;

        sceCdCallback(FM_ReadConcurrentCallbackFunc);

        if (!FM_FileFetchSectorsASync(pConcurReadInfo->startSector, pFMVar->pReadBuffer, pConcurReadInfo->sectorsToRead)) {
            sceCdCallback(NULL);
            return 0;
        }

        pConcurReadInfo->pFnCallback = pFnCallback;

        return 1;
    }
}

/*
================
FM_ReadConcurrentCallbackFunc

The disc's drive calls this when a part of FM_ReadConcurrent's file is there: takes it out of the buffer and starts the next part. At the end,
or if that fails, it calls the function
================
*/
static void FM_ReadConcurrentCallbackFunc(int reason)
{
    sFMClass *pFMVar = &gFMVar;
    sFMConcurReadInfo *pConcurReadInfo = &pFMVar->concurReadInfo;
    u32 bytesToCopy;
    u32 sectorsToRead;

    if (pConcurReadInfo->sectorsToRead * 2048 < pConcurReadInfo->bytesLeft) {
        bytesToCopy = pConcurReadInfo->sectorsToRead * 2048 - pConcurReadInfo->offset;
    } else {
        bytesToCopy = pConcurReadInfo->bytesLeft;    // BUG: the same as in FM_Read
    }

    memcpy(pConcurReadInfo->pBuffer, &pFMVar->pReadBuffer[pConcurReadInfo->offset], bytesToCopy);

    pConcurReadInfo->pFile->offset += bytesToCopy;
    pConcurReadInfo->bytesLeft -= bytesToCopy;
    pConcurReadInfo->pBuffer = (u8 *) pConcurReadInfo->pBuffer + bytesToCopy;

    if (pConcurReadInfo->bytesLeft != 0) {
        pConcurReadInfo->startSector += pConcurReadInfo->sectorsToRead;
        pConcurReadInfo->offset = 0;

        sectorsToRead = pConcurReadInfo->bytesLeft + 2047;
        sectorsToRead /= 2048;
        if (sectorsToRead > pFMVar->readBufferSize / 2048) {
            sectorsToRead = pFMVar->readBufferSize / 2048;
        }
        pConcurReadInfo->sectorsToRead = sectorsToRead;

        if (FM_FileFetchSectorsASync(pConcurReadInfo->startSector, pFMVar->pReadBuffer, pConcurReadInfo->sectorsToRead)) {
            return;
        }
    }

    sceCdCallback(NULL);
    pConcurReadInfo->pFnCallback();
    pConcurReadInfo->pFnCallback = NULL;
}

/*
================
FM_ReadDirect

Reads whole sectors straight into pBuffer, from the start of the sector that the file's place is in
================
*/
int FM_ReadDirect(sFMFile *pFile, void *pBuffer, u32 bytesToRead)
{
    sFMClass *pFMVar = &gFMVar;    // our name

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        return sceRead(pFile->handle, pBuffer, bytesToRead) == bytesToRead;
    } else {
        u32 startSector;
        u32 sectorsLeft;

        if ((bytesToRead & 2047) == 0) {
            sectorsLeft = bytesToRead / 2048;
        } else {
            sectorsLeft = (bytesToRead + 2047) / 2048;
        }

        startSector = pFile->offset / 2048 + pFile->start;

        while (sectorsLeft != 0) {
            if (!FM_FileFetchSectors(startSector, pBuffer, sectorsLeft)) {
                return 0;
            }
            sectorsLeft = 0;
        }

        pFile->offset += bytesToRead;

        return 1;
    }
}

/*
================
FM_ReadDirectConcurrent

Starts to read whole sectors straight into pBuffer and returns at once. The function is called at the end. Only one such read can go on at a
time. Files on the PC are read before it returns
================
*/
int FM_ReadDirectConcurrent(sFMFile *pFile, void *pBuffer, u32 bytesToRead, pFnFMCallback pFnCallback)
{
    sFMClass *pFMVar = &gFMVar;
    sFMConcurReadInfo *pConcurReadInfo = &pFMVar->concurReadInfo;

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        if (sceRead(pFile->handle, pBuffer, bytesToRead) == bytesToRead) {
            pFnCallback();
            return 1;
        }

        return 0;
    } else {
        u32 sectorsToRead;

        if (pConcurReadInfo->pFnCallback != NULL) {
            return 0;
        }

        if ((bytesToRead & 2047) == 0) {
            sectorsToRead = bytesToRead / 2048;
        } else {
            sectorsToRead = (bytesToRead + 2047) / 2048;
        }

        pConcurReadInfo->sectorsToRead = sectorsToRead;
        pConcurReadInfo->bytesLeft = bytesToRead;
        pConcurReadInfo->pFile = pFile;
        pConcurReadInfo->offset = pFile->offset & 2047;
        pConcurReadInfo->startSector = pFile->offset / 2048 + pFile->start;
        sceCdCallback(FM_ReadDirectConcurrentCallbackFunc);

        pConcurReadInfo->pFnCallback = pFnCallback;

        if (!FM_FileFetchSectorsASync(pConcurReadInfo->startSector, pBuffer, pConcurReadInfo->sectorsToRead)) {
            return 0;    // BUG: pFnCallback stays, so no other read can begin
        }
        return 1;
    }
}

/*
================
FM_ReadDirectConcurrentCallbackFunc

The disc's drive calls this when FM_ReadDirectConcurrent's file is there: calls the function
================
*/
static void FM_ReadDirectConcurrentCallbackFunc(int reason)
{
    sFMConcurReadInfo *pConcurReadInfo = &gFMVar.concurReadInfo;

    pConcurReadInfo->pFile->offset += pConcurReadInfo->sectorsToRead * 2048;

    sceCdCallback(NULL);
    pConcurReadInfo->pFnCallback();
    pConcurReadInfo->pFnCallback = NULL;
}

/*
================
FM_Write

Writes to a file on the PC. The disc can't be written to
================
*/
int FM_Write(sFMFile *pFile, void *pBuffer, u32 bytesToWrite)
{
    sFMClass *pFMVar = &gFMVar; // our name

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        return sceWrite(pFile->handle, pBuffer, bytesToWrite) == bytesToWrite;
    } else {
        return 0;
    }
}

/*
================
FM_Seek

Moves the place where the next read or write begins. On the disc it returns 0, and moves nothing, if that place lies behind the end
================
*/
int FM_Seek(sFMFile *pFile, s32 offset, eFMSeekMode seekMode)
{
    sFMClass *pFMVar = &gFMVar;    // our name

    if (pFMVar->fileSystem == FM_FILE_SYSTEM_HD) {
        switch (seekMode) {
        case FM_SEEK_MODE_FROM_START:
            pFile->offset = sceLseek(pFile->handle, offset, SCE_SEEK_SET);
            break;
        case FM_SEEK_MODE_FROM_CURRENT:
            pFile->offset = sceLseek(pFile->handle, offset, SCE_SEEK_CUR);
            break;
        case FM_SEEK_MODE_FROM_END:
            pFile->offset = sceLseek(pFile->handle, offset, SCE_SEEK_END);
            break;
        default:
            break;
        }

        if (pFile->offset == -1) {
            pFile->offset = sceLseek(pFile->handle, offset, SCE_SEEK_SET);
        }

        return pFile->offset != -1;
    } else {
        switch (seekMode) {
        case FM_SEEK_MODE_FROM_START:
            if (offset > pFile->length) {
                return 0;
            }
            pFile->offset = offset;
            break;
        case FM_SEEK_MODE_FROM_CURRENT:
            if (pFile->offset + offset > pFile->length) {
                return 0;
            }
            pFile->offset += offset;
            break;
        case FM_SEEK_MODE_FROM_END:
            if (offset > 0) {
                return 0;
            }
            pFile->offset = pFile->length + offset;
            break;
        default:
            break;
        }

        return 1;
    }
}

/*
================
FM_Length

The length of a file
================
*/
u32 FM_Length(sFMFile *pFile)
{
    return pFile->length;
}

/*
================
FM_Offset

Where the next read or write begins
================
*/
u32 FM_Offset(sFMFile *pFile)
{
    return pFile->offset;
}

/*
================
FM_Exists

Whether there is a file of this name
================
*/
int FM_Exists(char *pFilename)
{
    sFMFile *pFile = NULL;

    if (FM_Open(&pFile, pFilename, FM_PERMISSION_READ_ONLY)) {
        FM_Close(&pFile);
        return 1;
    }

    return 0;
}

/*
================
FM_GetTime

Does nothing in this version
================
*/
int FM_GetTime(char *pFilename, u32 *pTime)
{
    return 0;
}

/*
================
FM_Delete

Does nothing in this version
================
*/
int FM_Delete(char *pFilename)
{
    return 0;
}

/*
================
FM_Filename

The name as Sony's functions want it, in memory that the next call uses again: with "host:" in front for the PC. For the disc it is in capitals, and
has the version behind it. pFilename itself is changed to capitals, too
================
*/
static char *FM_Filename(char *pFilename)
{
    static char filename[256];
    sFMClass *pFMVar = &gFMVar; // our name

    switch (pFMVar->fileSystem) {
    case FM_FILE_SYSTEM_HD:
        strcpy(filename, "host:");
        strcat(filename, pFilename);
        break;
    case FM_FILE_SYSTEM_CD:
        strupr(pFilename);
        strcpy(filename, pFilename);
        strcat(filename, ";1");
        break;
    default:
        break;
    }

    return filename;
}

/*
================
FM_FileFetchSectors

Reads sectors from the disc and waits until they are there. Returns 0 if the drive doesn't take the command for half a second
================
*/
static int FM_FileFetchSectors(u32 sectorNum, u8 *pBuffer, u32 count)
{
    sceCdRMode mode;
    u32 retries;

    sceCdSync(0);
    sceCdCallback(NULL);

    mode.trycount = 32;
    mode.spindlctrl = SCECdSpinNom;
    mode.datapattern = SCECdSecS2048;

    retries = 0;
    while (retries < 30) {
        if (sceCdRead(sectorNum, count, pBuffer, &mode) == 1) {
            break;
        }

        retries++;
        sceGsSyncV(0);
    }

    if (retries == 30) {
        printf("FM_FileFetchSectors failed to read %d sectors\n", count);

        return 0;
    }

    while (sceCdSync(1)) {
        sceGsSyncV(0);
    }

    return 1;
}

/*
================
FM_FileFetchSectorsASync

Starts to read sectors from the disc. The function that sceCdCallback has set is called at the end
================
*/
static int FM_FileFetchSectorsASync(u32 sectorNum, u8 *pBuffer, u32 count)
{
    sceCdRMode mode;

    mode.trycount = 255;
    mode.spindlctrl = SCECdSpinNom;
    mode.datapattern = SCECdSecS2048;

    return sceCdRead(sectorNum, count, pBuffer, &mode) == 1;
}

/*
================
FM_CheckDiscISO

Whether the disc has a file system after ISO 9660: sector 16 says so
================
*/
static int FM_CheckDiscISO(void)
{
    if (!FM_FileFetchSectors(16, gFMSpaceForSector, 1)) {
        return 0;
    }

    if (strncmp((char *) &gFMSpaceForSector[1], "CD001", 5) == 0) {
        return 1;
    }

    return 0;
}

/*
================
FM_GetRootDirDetails

Where the disc's main directory is, and how many sectors it has. Sector 16 has its entry
================
*/
static int FM_GetRootDirDetails(u32 *secNum, u32 *numSectors)
{
    if (!FM_FileFetchSectors(16, gFMSpaceForSector, 1)) {
        return 0;
    }

    *secNum = gFMSpaceForSector[158] + (gFMSpaceForSector[159] << 8) + (gFMSpaceForSector[160] << 16) + (gFMSpaceForSector[161] << 24);
    *numSectors = gFMSpaceForSector[166] + (gFMSpaceForSector[167] << 8) + (gFMSpaceForSector[168] << 16) + (gFMSpaceForSector[169] << 24);
    *numSectors /= 2048;


    return 1;
}

/*
================
FM_BuildFileCacheList

Puts all files of the disc into the list. It starts with the main directory and goes through the others as it finds them
================
*/
static int FM_BuildFileCacheList(u32 startSector, u32 numSectors)
{
    sFMDirInfo *pDirInfo;
    u32 i;
    u32 j;
    u32 first;
    u32 last;
    u32 startSec;
    u32 numSec;
    u32 pos;
    u32 length;
    u32 toDoNdx;
    u32 doNextNdx;
    char filename[256];

    pDirInfo = Mem_Malloc(FM_MAX_DIRS * sizeof(sFMDirInfo), "FM Directory Info");    // it is never freed
    if (!pDirInfo) {
        return 0;
    }

    doNextNdx = 0;

    strcpy(pDirInfo[0].dirName, "\\");
    pDirInfo[0].startSector = startSector;
    pDirInfo[0].numSectors = numSectors;

    toDoNdx = 1;

    while (doNextNdx != toDoNdx) {
        startSec = pDirInfo[doNextNdx].startSector;
        numSec = pDirInfo[doNextNdx].numSectors;

        for (i = 0; i < numSec; i++) {
            j = 0;

            if (!FM_FileFetchSectors(startSec + i, gFMSpaceForSector, 1)) {
                return 0;
            }

            while (gFMSpaceForSector[j] != 0) {
                pos = gFMSpaceForSector[j + 2] + (gFMSpaceForSector[j + 3] << 8)
                        + (gFMSpaceForSector[j + 4] << 16) + (gFMSpaceForSector[j + 5] << 24);
                length = gFMSpaceForSector[j + 10] + (gFMSpaceForSector[j + 11] << 8)
                        + (gFMSpaceForSector[j + 12] << 16) + (gFMSpaceForSector[j + 13] << 24);

                first = j + 33;
                last = j + 32 + gFMSpaceForSector[j + 32];

                // the first two entries stand for the directory itself and the one above it
                if (gFMSpaceForSector[j + 32] != 1 || gFMSpaceForSector[j + 33] != 0) {
                    if (gFMSpaceForSector[j + 32] != 1 || gFMSpaceForSector[j + 33] != 1) {
                        if (gFMSpaceForSector[j + 25] & 2) {
                            pDirInfo[toDoNdx].startSector = pos;
                            pDirInfo[toDoNdx].numSectors = length / 2048;
                            strcpy(pDirInfo[toDoNdx].dirName, pDirInfo[doNextNdx].dirName);
                            strncat(pDirInfo[toDoNdx].dirName, &gFMSpaceForSector[first], last - first + 1);
                            strcat(pDirInfo[toDoNdx].dirName, "\\");
                            toDoNdx++;
                        } else {
                            strcpy(filename, pDirInfo[doNextNdx].dirName);
                            strncat(filename, &gFMSpaceForSector[first], last - first + 1);
                            FM_AddFileToCacheList(filename, pos, length);
                        }
                    }
                }

                j += gFMSpaceForSector[j];
            }
        }

        doNextNdx++;
    }


    return 1;
}

/*
================
FM_DeleteCacheList

Does nothing: the list stays
================
*/
static void FM_DeleteCacheList(void)
{
}

/*
================
FM_AddFileToCacheList

Puts a file of the disc at the front of the list
================
*/
static int FM_AddFileToCacheList(char *filename, u32 start, u32 length)
{
    sFMClass *pFMVar = &gFMVar;
    sFMFileCache *pCacheFile;

    pCacheFile = Mem_Malloc(sizeof(sFMFileCache), "FM File Cache Entry");
    if (!pCacheFile) {
        return 0;
    }

    pCacheFile->pPrev = NULL;
    pCacheFile->pNext = pFMVar->pFileCacheList;
    if (pFMVar->pFileCacheList != NULL) {
        pFMVar->pFileCacheList->pPrev = pCacheFile;
    }
    pFMVar->pFileCacheList = pCacheFile;

    strncpy(pCacheFile->filename, filename, 256);
    pCacheFile->start = start;
    pCacheFile->length = length;

    return 1;
}
