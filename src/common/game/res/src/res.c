// res.c -- loads the game's files from the disc, and remembers which are in memory, so that each is loaded only once

#include "common.h"

#define RES_MAX_REFS 4096
#define RES_NUM_BUCKETS 67
#define RES_STREAM 5                                        // our name: the stream that all files are loaded through

#define RES_HOST "atfile:"                                  // our names: a developer's machine on the network, and its address
#define RES_HOST_ADDRESS "100.131.0.89"

static void Res_MakeHostName(char *pDest, char *fileName);
static s32 Res_GetBucket(char *fileName);
static void *Res_GetExistingFileData(char *fileName, s32 bucket, s32 *pLen);
static void Res_StoreFileRef(char *fileName, u32 len, void *pData, s32 bucket);
static void Res_AddRefToEmpty(sResFileRef *pRef);
static sResFileRef *Res_FindAndRemoveRef(s32 bucket, char *fileName);
static int Res_IsCrunched(char *hostName);
static void *Res_LoadCrunched(void *pAddr, char *hostName, u32 *pLen, char *typeStr);

sMemHeap *gpMemHeap = NULL;
sResFileRef *gpResEmptyRefs = NULL;
sResFileRef *gpResAllRefs = NULL;
char gaResFileRoot[64] = "\\res\\";
sResFileRef *gpResBuckets[RES_NUM_BUCKETS];
sCrunch gResCrunch;
u8 *gpResCrData;

/*
================
Res_SetRoot

Sets the folder in which all files are
================
*/
void Res_SetRoot(char *root)
{
    strcpy(gaResFileRoot, root);
}

/*
================
Res_GetRoot
================
*/
char *Res_GetRoot(void)
{
    return gaResFileRoot;
}

/*
================
Res_Init

Puts all entries on the list of empty ones. They stand in the buffer, or in memory of their own if it is NULL
================
*/
void Res_Init(void *pBuffer)
{
    s32 i;

    if (pBuffer) {
        gpResAllRefs = pBuffer;
    } else {
        gpResAllRefs = Mem_Malloc(RES_MAX_REFS * sizeof(sResFileRef), "sResFileRef");
    }

    for (i = 0; i < RES_MAX_REFS - 1; i++) {
        gpResAllRefs[i].pNext = &gpResAllRefs[i + 1];
    }
    gpResAllRefs[RES_MAX_REFS - 1].pNext = NULL;

    gpResEmptyRefs = gpResAllRefs;

    for (i = 0; i < RES_NUM_BUCKETS; i++) {
        gpResBuckets[i] = NULL;
    }
}

/*
================
Res_Term
================
*/
void Res_Term(void)
{
}

/*
================
Res_Wait

Waits until the stream has done its work. Between two frames that is all; within one it goes on showing pictures meanwhile
================
*/
int Res_Wait(void)
{
    int modret;

    if (!gRdr.inFrame) {
        modret = Strm_GetState(RES_STREAM, 1, NULL);
    } else {
        while ((modret = Strm_GetState(RES_STREAM, 0, NULL)) > STRM_IDLE) {
            Rdr_EndFrame();
            Rdr_StartFrame();
        }
    }

    return modret;
}

/*
================
Res_Load

Loads a file into memory of its own, or returns the data that is there already. Returns NULL if the file can't be opened
================
*/
void *Res_Load(char *fileName, s32 *pLen, char *typeStr)
{
    char hostName[256];
    s32 len;
    void *pData;
    s32 bucket;

    bucket = Res_GetBucket(fileName);

    pData = Res_GetExistingFileData(fileName, bucket, pLen);
    if (pData) {
        return pData;
    }

    Res_MakeHostName(hostName, fileName);

    if (!Res_IsCrunched(fileName)) {
        Strm_OpenFile(RES_STREAM, hostName);
        if (Strm_GetState(RES_STREAM, 1, NULL) != STRM_IDLE) {
            return NULL;
        }

        len = Strm_GetFileSize(RES_STREAM);
        pData = Mem_Malloc(len, typeStr);
        Strm_ReadFile(RES_STREAM, 0, len, pData);
        Res_Wait();

        Strm_CloseFile(RES_STREAM);
    } else {
        pData = Res_LoadCrunched(NULL, hostName, &len, typeStr);
    }

    if (pLen) {
        *pLen = len;
    }

    Res_StoreFileRef(fileName, len, pData, bucket);

    return pData;
}

/*
================
Res_LoadAtmon

The same, but the file comes over the network from the machine of a developer. Nothing calls it
================
*/
void *Res_LoadAtmon(char *fileName, s32 *pLen, char *typeStr)
{
    char hostName[256];
    s32 len;
    sResFileRef *pData;
    s32 bucket;
    int fd;

    bucket = Res_GetBucket(fileName);

    pData = Res_GetExistingFileData(fileName, bucket, pLen);
    if (pData) {
        return pData;
    }

    strcpy(hostName, RES_HOST);
    strcat(hostName, RES_HOST_ADDRESS);
    strcat(hostName, ",");
    strcat(hostName, gaResFileRoot);
    strcat(hostName, fileName);

    if (!Res_IsCrunched(fileName)) {
        fd = sceOpen(hostName, SCE_RDONLY);
        if (fd < 0) {
            return NULL;
        }

        len = sceLseek(fd, 0, SCE_SEEK_END);
        len = (len + 15) / 16 * 16;
        if (pLen) {
            *pLen = len;
        }
        sceLseek(fd, 0, SCE_SEEK_SET);

        pData = Mem_Malloc(len, typeStr);

        sceRead(fd, pData, len);
        sceClose(fd);
    } else {
        pData = Res_LoadCrunched(NULL, hostName, &len, typeStr);
    }

    if (pLen) {
        *pLen = len;
    }

    Res_StoreFileRef(fileName, len, pData, bucket);

    return pData;
}

/*
================
Res_LoadAllAtmon

Loads several files that were packed into one, over the network, and remembers each of them, so that Res_Load finds it. Nothing calls it
================
*/
void *Res_LoadAllAtmon(char *fName, s32 *pLen)
{
    char hostName[256];
    s32 len;
    sResAll *pAll;
    char *pFileName;
    u32 lp;
    u8 *pData;
    s32 bucket;
    int fd;
    void *pExisting; // our name

    strcpy(hostName, RES_HOST);
    strcat(hostName, RES_HOST_ADDRESS);
    strcat(hostName, ",");
    strcat(hostName, gaResFileRoot);
    strcat(hostName, fName);

    if (!Res_IsCrunched(fName)) {
        fd = sceOpen(hostName, SCE_RDONLY);
        if (fd < 0) {
            return NULL;
        }

        len = sceLseek(fd, 0, SCE_SEEK_END);
        len = (len + 15) / 16 * 16;
        sceLseek(fd, 0, SCE_SEEK_SET);

        pAll = Mem_Malloc(len, fName);

        sceRead(fd, pAll, len);
        sceClose(fd);
    } else {
        pAll = Res_LoadCrunched(NULL, hostName, &len, fName);
    }

    if (pLen) {
        *pLen = len;
    }

    pAll->pFiles = (sResAllFile *) (pAll + 1);

    // the data of the files stands behind the list, each at a multiple of 16 bytes
    pData = (u8 *) (pAll + 1) + (pAll->numFiles * sizeof(sResAllFile) + 15) / 16 * 16;

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);

        pExisting = Res_GetExistingFileData(pFileName, bucket, NULL);

        if (!pExisting) {
            Res_StoreFileRef(pFileName, pAll->pFiles[lp].size, pData, bucket);
        }

        pData += pAll->pFiles[lp].size;
    }

    return pAll;
}

/*
================
Res_PureLoad

Like Res_Load, but a file that isn't loaded yet goes to pAddr
================
*/
void *Res_PureLoad(void *pAddr, char *fileName, s32 *pLen)
{
    char hostName[256];
    s32 len;
    void *pData;
    s32 bucket;

    bucket = Res_GetBucket(fileName);

    pData = Res_GetExistingFileData(fileName, bucket, pLen);
    if (pData) {
        return pData;
    }

    Res_MakeHostName(hostName, fileName);

    if (!Res_IsCrunched(fileName)) {
        Strm_OpenFile(RES_STREAM, hostName);
        if (Strm_GetState(RES_STREAM, 1, NULL) != STRM_IDLE) {
            return NULL;
        }

        len = Strm_GetFileSize(RES_STREAM);
        pData = pAddr;
        Strm_ReadFile(RES_STREAM, 0, len, pData);
        Res_Wait();

        Strm_CloseFile(RES_STREAM);
    } else {
        pData = Res_LoadCrunched(pAddr, hostName, &len, NULL);
    }

    if (pLen) {
        *pLen = len;
    }

    Res_StoreFileRef(fileName, len, pData, bucket);

    return pData;
}

/*
================
Res_Unload

Forgets a file and frees its memory, however many times it was asked for
================
*/
void Res_Unload(char *fileName)
{
    sResFileRef *pRef;
    s32 bucket; // our name

    bucket = Res_GetBucket(fileName);
    pRef = Res_FindAndRemoveRef(bucket, fileName);

    if (pRef) {
        Mem_Free(pRef->pData);
        Res_AddRefToEmpty(pRef);
    }
}

/*
================
Res_PureUnload

Forgets a file, but leaves its memory to the caller: for files that were loaded with Res_PureLoad
================
*/
void Res_PureUnload(char *fileName)
{
    sResFileRef *pRef;
    s32 bucket; // our name

    bucket = Res_GetBucket(fileName);
    pRef = Res_FindAndRemoveRef(bucket, fileName);

    if (pRef) {
        Res_AddRefToEmpty(pRef);
    }
}

/*
================
Res_LoadAll

Loads a collection of files that was packed into one file, and remembers each of them, so that Res_Load finds it
================
*/
void *Res_LoadAll(char *fName, s32 *pLen)
{
    char hostName[256];
    s32 len;
    sResAll *pAll;
    char *pFileName;
    u32 lp;
    u8 *pData;
    s32 bucket;
    void *pExisting; // our name

    Res_MakeHostName(hostName, fName);

    if (!Res_IsCrunched(fName)) {
        Strm_OpenFile(RES_STREAM, hostName);
        if (Strm_GetState(RES_STREAM, 1, NULL) != STRM_IDLE) {
            return NULL;
        }

        len = Strm_GetFileSize(RES_STREAM);
        pAll = Mem_Malloc(len, fName);
        Strm_ReadFile(RES_STREAM, 0, len, pAll);
        Res_Wait();

        Strm_CloseFile(RES_STREAM);
    } else {
        pAll = Res_LoadCrunched(NULL, hostName, &len, fName);
    }

    if (pLen) {
        *pLen = len;
    }

    pAll->pFiles = (sResAllFile *) (pAll + 1);

    // the data of the files stands behind the list, each at a multiple of 16 bytes
    pData = (u8 *) (pAll + 1) + (pAll->numFiles * sizeof(sResAllFile) + 15) / 16 * 16;

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);

        pExisting = Res_GetExistingFileData(pFileName, bucket, NULL);

        if (!pExisting) {
            Res_StoreFileRef(pFileName, pAll->pFiles[lp].size, pData, bucket);
        }

        pData += pAll->pFiles[lp].size;
    }

    return pAll;
}

/*
================
Res_LoadAllNonBlocking

Begins to load a collection that isn't packed, and returns at once. When Res_Wait says that it is there, Res_LoadAllFinish does the rest.
BUG: for a packed one it returns a pointer without a value
================
*/
void *Res_LoadAllNonBlocking(char *fName, s32 *pLen)
{
    char hostName[256];
    s32 len;
    sResAll *pAll;

    Res_MakeHostName(hostName, fName);

    if (!Res_IsCrunched(fName)) {
        Strm_OpenFile(RES_STREAM, hostName);
        if (Strm_GetState(RES_STREAM, 1, NULL) != STRM_IDLE) {
            return NULL;
        }

        len = Strm_GetFileSize(RES_STREAM);
        pAll = Mem_Malloc(len, fName);
        Strm_ReadFile(RES_STREAM, 0, len, pAll);
    }

    if (pLen) {
        *pLen = len;
    }

    return pAll;
}

/*
================
Res_LoadAllFinish

Remembers each file of the collection that Res_LoadAllNonBlocking has loaded
================
*/
void Res_LoadAllFinish(void *pBuffer)
{
    u32 lp;
    u8 *pData;
    s32 bucket;
    sResAll *pAll;
    char *pFileName;
    void *pExisting; // our name

    pAll = pBuffer;

    pAll->pFiles = (sResAllFile *) (pAll + 1);

    // the data of the files stands behind the list, each at a multiple of 16 bytes
    pData = (u8 *) (pAll + 1) + (pAll->numFiles * sizeof(sResAllFile) + 15) / 16 * 16;

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);

        pExisting = Res_GetExistingFileData(pFileName, bucket, NULL);

        if (!pExisting) {
            Res_StoreFileRef(pFileName, pAll->pFiles[lp].size, pData, bucket);
        }

        pData += pAll->pFiles[lp].size;
    }
}

/*
================
Res_PureLoadAll

The same with the collection at `pAddr`
================
*/
void *Res_PureLoadAll(p32 pAddr, char *fName, s32 *pLen)
{
    char hostName[256];
    s32 len;
    sResAll *pAll;
    char *pFileName;
    u32 lp;
    u8 *pData;
    s32 bucket;
    void *pExisting; // our name

    Res_MakeHostName(hostName, fName);

    if (!Res_IsCrunched(fName)) {
        Strm_OpenFile(RES_STREAM, hostName);
        if (Strm_GetState(RES_STREAM, 1, NULL) != STRM_IDLE) {
            return NULL;
        }

        len = Strm_GetFileSize(RES_STREAM);
        pAll = pAddr;
        Strm_ReadFile(RES_STREAM, 0, len, pAll);
        Res_Wait();

        Strm_CloseFile(RES_STREAM);
    } else {
        pAll = Res_LoadCrunched(pAddr, hostName, &len, fName);
    }

    if (pLen) {
        *pLen = len;
    }

    pAll->pFiles = (sResAllFile *) (pAll + 1);

    // the data of the files stands behind the list, each at a multiple of 16 bytes
    pData = (u8 *) (pAll + 1) + (pAll->numFiles * sizeof(sResAllFile) + 15) / 16 * 16;

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);

        pExisting = Res_GetExistingFileData(pFileName, bucket, NULL);

        if (!pExisting) {
            Res_StoreFileRef(pFileName, pAll->pFiles[lp].size, pData, bucket);
        }

        pData += pAll->pFiles[lp].size;
    }

    return pAll;
}

/*
================
Res_UnloadAll

Does Res_Unload for each file of a collection that Res_LoadAll has loaded
================
*/
void Res_UnloadAll(void *pAddr)
{
    u32 lp;
    sResFileRef *pRef;
    sResAll *pAll = pAddr;
    char *pFileName;
    s32 bucket; // our name

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);
        pRef = Res_FindAndRemoveRef(bucket, pFileName);

        if (pRef) {
            Mem_Free(pRef->pData);
            Res_AddRefToEmpty(pRef);
        }
    }
}

/*
================
Res_PureUnloadAll

Forgets each file of a collection, but leaves the memory to the caller
================
*/
void Res_PureUnloadAll(void *pAddr)
{
    u32 lp;
    sResFileRef *pRef;
    sResAll *pAll = pAddr;
    char *pFileName;
    s32 bucket; // our name

    for (lp = 0; lp < pAll->numFiles; lp++) {
        pFileName = pAll->pFiles[lp].fName;

        bucket = Res_GetBucket(pFileName);
        pRef = Res_FindAndRemoveRef(bucket, pFileName);

        if (pRef) {
            Res_AddRefToEmpty(pRef);
        }
    }
}

/*
================
Res_MakeHostName

The whole name of a file. The disc wants it in capitals and with a version behind it
================
*/
static void Res_MakeHostName(char *pDest, char *fileName)
{
    strcpy(pDest, gaResFileRoot);
    strcat(pDest, fileName);

    if (strncmp(gaResFileRoot, "cdrom", 5) == 0) {
        strcat(pDest, ";1");
        strupr(&pDest[5]);
    }
}

/*
================
Res_GetBucket

Which list a file belongs to: a sum over the first 16 letters of its name. Turns the name into small letters
================
*/
static s32 Res_GetBucket(char *fileName)
{
    s32 count;
    char *pc;
    s32 bucket = 0;

    strlwr(fileName);
    count = strlen(fileName);
    count = MIN(count, 16);

    for (pc = fileName; count; count--) {
        bucket += *pc++;
    }

    bucket %= RES_NUM_BUCKETS;

    return bucket;
}

/*
================
Res_GetExistingFileData

Returns the data of a file that is in memory already and counts one more use of it, or returns NULL. `pLen` may be NULL
================
*/
static void *Res_GetExistingFileData(char *fileName, s32 bucket, s32 *pLen)
{
    sResFileRef *pRef;

    pRef = gpResBuckets[bucket];
    while (pRef) {
        if (strcmp(fileName, pRef->filename) == 0) {
            if (pLen) {
                *pLen = pRef->len;
            }
            pRef->refCount++;
            return pRef->pData;
        }
        pRef = pRef->pNext;
    }

    return NULL;
}

/*
================
Res_StoreFileRef

Remembers a file that has just been loaded
================
*/
static void Res_StoreFileRef(char *fileName, u32 len, void *pData, s32 bucket)
{
    sResFileRef *pRef;

    pRef = gpResEmptyRefs;
    if (!pRef) {
        printf("Could not store a reference to the resource just loaded.\n");
        return;
    }

    gpResEmptyRefs = pRef->pNext;

    strcpy(pRef->filename, fileName);
    pRef->len = len;
    pRef->pData = pData;
    pRef->refCount = 1;

    pRef->pNext = gpResBuckets[bucket];
    gpResBuckets[bucket] = pRef;
}

/*
================
Res_AddRefToEmpty

Puts an entry that is free again behind the first empty one. With none left it writes through a NULL pointer
================
*/
static void Res_AddRefToEmpty(sResFileRef *pRef)
{
    pRef->filename[0] = '\0';
    pRef->len = 0;
    pRef->pData = NULL;
    pRef->refCount = 0;

    pRef->pNext = gpResEmptyRefs->pNext;    // BUG: gpResEmptyRefs is NULL when all entries were in use
    gpResEmptyRefs->pNext = pRef;
}

/*
================
Res_FindAndRemoveRef

Takes a file out of its list. Returns its entry, or NULL if it isn't there
================
*/
static sResFileRef *Res_FindAndRemoveRef(s32 bucket, char *fileName)
{
    sResFileRef *pRef;
    sResFileRef *pRefPrev;

    pRef = gpResBuckets[bucket];
    pRefPrev = NULL;

    while (pRef) {
        if (strcmp(fileName, pRef->filename) == 0) {
            if (pRefPrev) {
                pRefPrev->pNext = pRef->pNext;
            } else {
                gpResBuckets[bucket] = pRef->pNext;
            }
            return pRef;
        }
        pRefPrev = pRef;
        pRef = pRef->pNext;
    }

    return NULL;
}

/*
================
Res_IsCrunched

Whether the name says that the file is packed
================
*/
static int Res_IsCrunched(char *hostName)
{
    char *pExtension; // our name
    int isCrunched; // our name

    if (strlen(hostName) < 3) {
        return 0;
    }

    pExtension = &hostName[strlen(hostName) - 3];

    isCrunched = strcasecmp(pExtension, ".cr") == 0;

    return isCrunched;
}

/*
================
Res_LoadCrunched

Loads a packed file and unpacks it where it lies. With NULL for `pAddr` it gets memory of its own. The name asks for "file.ext.cr", but the
file on the disc is called "file.cr"
================
*/
static void *Res_LoadCrunched(void *pAddr, char *hostName, u32 *pLen, char *typeStr)
{
    s32 fileLen;
    void *pData;
    char hostName2[1024];
    s32 error;

    strcpy(hostName2, hostName);
    strcpy(&hostName2[strlen(hostName2) - 6], "cr");

    Strm_OpenFile(RES_STREAM, hostName2);
    error = Strm_GetState(RES_STREAM, 1, NULL);
    if (error != STRM_IDLE) {
        printf("Error = %d\n", error);
        return NULL;
    }

    fileLen = Strm_GetFileSize(RES_STREAM);

    Strm_ReadFile(RES_STREAM, 0, sizeof(sCrunch), &gResCrunch);
    Res_Wait();

    if (pAddr) {
        pData = pAddr;
    } else {
        pData = Mem_Malloc(gResCrunch.oldlen, typeStr);
    }

    Strm_ReadFile(RES_STREAM, sizeof(sCrunch), fileLen - sizeof(sCrunch), pData);
    Res_Wait();

    Strm_CloseFile(RES_STREAM);

    Cr_DeCrunchInPlace(&gResCrunch, pData);

    if (pLen) {
        *pLen = gResCrunch.oldlen;
    }

    return pData;
}
