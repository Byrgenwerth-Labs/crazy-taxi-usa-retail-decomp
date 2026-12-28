// sg_bup.c -- the backup functions of the arcade version's library, which saved to a memory card of the Dreamcast, on top of the PlayStation 2's
// memory cards
//
// There is one saved game on the first card. The functions ignore its name, and most of them come back only when the card has done its work.

#include "common.h"

#define SAVE_SIZE 9745                                      // our name: bytes of a saved game with its header

static Sint32 PS2_CheckStatus_IsExistFile(void);

/*
================
buSetCompleteCallback

Not needed here.
================
*/
void buSetCompleteCallback(BU_COMPLETECALLBACK func)
{
}

/*
================
buSetProgressCallback

Not needed here.
================
*/
void buSetProgressCallback(BU_PROGRESSCALLBACK func)
{
}

/*
================
buInit

Not needed here.
================
*/
Sint32 buInit(Sint32 capacity, Sint32 drives, void *work, BU_INITCALLBACK func)
{
    return 1;
}

/*
================
buExit

Not needed here.
================
*/
Sint32 buExit(void)
{
    return 1;
}

/*
================
buIsReady

TRUE if there is a card in the first slot, formatted or not.
================
*/
Sint32 buIsReady(Sint32 drive)
{
    if (drive == 0) {
        if (gCardOps.card1Status == CARD_OKAY || gCardOps.card1Status == CARD_UNFORMATTED) {
            return 1;
        }
    } else {
        return 0;
    }
    return 0;
}

/*
================
buSaveFile

Saves the game that buf holds. Returns 0, or why it failed.
================
*/
Sint32 buSaveFile(Sint32 drive, char *fname, void *buf, Uint32 nblock, BUS_TIME *time, Uint32 flag)
{
    if (drive == 0) {
        if (gCardOps.card1Status == CARD_UNFORMATTED) {
            return BUD_UNFORMATTED;
        }
    }

    while (!Ps2mc_CardSetOps(STATE_DO_GAME_SAVING)) {
        Ps2mc_Update();
    }

    if (!gCardOps.pSaveBuffer) {
        gCardOps.pSaveBuffer = Mem_Malloc(SAVE_SIZE, "CT - Save game data");
    }
    memcpy(gCardOps.pSaveBuffer, buf, SAVE_SIZE);

    while (gCardOps.status != STATE_WAITING) {
        if (gCardOps.status == STATE_SAVE_FAILED) {
            return BUD_FILE_FAILED;
        }
        Ps2mc_Update();
    }
    return 0;
}

/*
================
buMakeBackupFileImage

Puts the header and the data that it points to into buf, one behind the other. Returns the size of both.
================
*/
Sint32 buMakeBackupFileImage(void *buf, BUS_BACKUPFILEHEADER *hdr)
{
    Sint32 size;                                            // our name

    memcpy(buf, hdr, sizeof(BUS_BACKUPFILEHEADER));
    memcpy((char *) buf + sizeof(BUS_BACKUPFILEHEADER), hdr->save_data, hdr->save_size);

    size = hdr->save_size + sizeof(BUS_BACKUPFILEHEADER);
    return size;
}

/*
================
buCalcBackupFileSize

The size of a saved game in blocks of 512 bytes.
================
*/
Sint32 buCalcBackupFileSize(Uint32 inum, Uint32 vtype, Uint32 size)
{
    return 23;
}

/*
================
buAnalyzeBackupFileImage

The opposite of buMakeBackupFileImage. The data goes to gpCTGamebackup, and the header points there.
================
*/
Sint32 buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *hdr, void *buf)
{
    memcpy(hdr, buf, sizeof(BUS_BACKUPFILEHEADER));
    buf = (char *) buf + sizeof(BUS_BACKUPFILEHEADER);
    hdr->save_data = gpCTGamebackup;
    memcpy(hdr->save_data, buf, hdr->save_size);

    return 0;
}

/*
================
buIsExistFile

Looks at the first card. Returns 0 if a saved game is on it, BUD_NO_FILE if there is only room for one, or what is wrong.
================
*/
Sint32 buIsExistFile(Sint32 drive, char *fname)
{
    eCard currentCard;
    char fileName[64];
    s32 i;
    Sint32 ret;                                             // our name

    currentCard = gCardVar.cardSelected;
    Rdr_AANoClearEnable(1);

    while (!Ps2mc_CardSetOps(STATE_CHECKING)) {
        Ps2mc_Update();
    }
    while (gCardOps.status != STATE_WAITING) {
        Ps2mc_Update();
    }

    if (drive == 0) {
        gCardVar.cardSelected = CARD_1;
        if (gCardOps.card1Status == CARD_OKAY) {
            if (gCardVar.cardDirectory[0].bRefreshNeeded) {
                Ps2mc_CardSetOps(STATE_GET_CARDDIRECTORY);
                while (gCardOps.status != STATE_WAITING) {
                    Ps2mc_Update();
                }
            }
        } else {
            if (gCardOps.card1Status == CARD_UNFORMATTED) {
                Rdr_AANoClearEnable(0);
                return BUD_UNFORMATTED;
            }
            if (gCardOps.card1Status == CARD_NOT_PRESENT) {
                Rdr_AANoClearEnable(0);
                return BUD_NO_CARD;
            }
        }
    } else {
        Rdr_AANoClearEnable(0);
        return BUD_NO_CARD;
    }

    gCardOps.checkingCards = 0;
    gCardOps.card1Checked = 0;
    gCardOps.card2Checked = 0;
    ret = PS2_CheckStatus_IsExistFile();
    if (ret != 0) {
        Rdr_AANoClearEnable(0);
        return ret;
    }

    strcpy(fileName, "/");
    strcat(fileName, gCrazyTaxiProductId);
    strcat(fileName, "/");
    strcat(fileName, gCrazyTaxiProductId);

    for (i = 0; i < gCardVar.cardDirectory[gCardVar.cardSelected].entriesFound; i++) {
        if (strncmp(gCrazyTaxiProductId, gCardVar.cardDirectory[gCardVar.cardSelected].dirTable[i].EntryName, strlen(gCrazyTaxiProductId)) == 0) {
            Ps2mc_CardWaitASyncFuncTerm();
            if (Ps2mc_CardFileExists(gCardVar.cardSelected, fileName)) {
                ret = PS2_CheckStatus_IsExistFile();
                Rdr_AANoClearEnable(0);
                if (ret != 0) {
                    return ret;
                }
                gCardOps.cardSelected = currentCard;
                return 0;
            }
        }
    }

    if (!Ps2mc_CardCheckFreeSpace(gCardVar.cardSelected)) {
        ret = PS2_CheckStatus_IsExistFile();
        Rdr_AANoClearEnable(0);
        if (ret != 0) {
            return ret;
        }
        return BUD_CARD_FULL;
    }

    ret = PS2_CheckStatus_IsExistFile();
    Rdr_AANoClearEnable(0);
    if (ret != 0) {
        return ret;
    }
    gCardOps.cardSelected = currentCard;
    return BUD_NO_FILE;
}

/*
================
PS2_CheckStatus_IsExistFile

Looks at the first memory card once more and waits for the answer: BUD_NO_CARD, BUD_UNFORMATTED, or 0 when it is all right. After an error the
picture is cleared again in each frame, as at the end of buIsExistFile.
================
*/
static Sint32 PS2_CheckStatus_IsExistFile(void)
{
    while (!Ps2mc_CardSetOps(STATE_CHECKING)) {
        Ps2mc_Update();
    }
    while (gCardOps.status != STATE_WAITING) {
        Ps2mc_Update();
    }

    if (gCardOps.card1Status == CARD_NOT_PRESENT) {
        Rdr_AANoClearEnable(0);
        return BUD_NO_CARD;
    }
    if (gCardOps.card1Status == CARD_UNFORMATTED) {
        Rdr_AANoClearEnable(0);
        return BUD_UNFORMATTED;
    }
    return 0;
}

/*
================
buGetDiskInfo

Fills in nothing.
================
*/
Sint32 buGetDiskInfo(Sint32 drive, BUS_DISKINFO *info)
{
    return 0;
}

/*
================
buStat

Waits until the card has done its work.
================
*/
Sint32 buStat(Sint32 drive)
{
    while (gCardOps.status != STATE_WAITING) {
        Ps2mc_Update();
    }
    return 0;
}

/*
================
buGetLastError

Not needed here; always returns 0.
================
*/
Sint32 buGetLastError(Sint32 drive)
{
    return 0;
}

/*
================
buLoadFile

Loads the saved game into buf. Returns 0, or BUD_FILE_FAILED.
================
*/
Sint32 buLoadFile(Sint32 drive, char *fname, void *buf, Uint32 nblock)
{
    while (!Ps2mc_CardSetOps(STATE_DO_GAME_LOADING)) {
        Ps2mc_Update();
    }

    if (!gCardOps.pSaveBuffer) {
        gCardOps.pSaveBuffer = Mem_Malloc(SAVE_SIZE, "CT - Save game data");
    }

    while (gCardOps.status != STATE_WAITING) {
        if (gCardOps.status == STATE_LOAD_FAILED) {
            return BUD_FILE_FAILED;
        }
        Ps2mc_Update();
    }
    memcpy(buf, gCardOps.pSaveBuffer, SAVE_SIZE);
    return 0;
}

/*
================
buDeleteFile

Starts erasing the saved game on the memory card and returns 0.
================
*/
Sint32 buDeleteFile(Sint32 drive, char *fname)
{
    while (!Ps2mc_CardSetOps(STATE_DO_GAME_ERASE)) {
        Ps2mc_Update();
    }
    Ps2mc_Update();
    return 0;
}

/*
================
buGetFileInfo

Everything in the answer is 0.
================
*/
Sint32 buGetFileInfo(Sint32 drive, char *fname, BUS_FILEINFO *finfo)
{
    memset(finfo, 0, sizeof(BUS_FILEINFO));
    return 0;
}

/*
================
buGetFileSize

The size of a saved game in blocks of 512 bytes.
================
*/
Sint32 buGetFileSize(Sint32 drive, char *fname)
{
    return 23;
}

/*
================
buFormatDiskPS2

Formats the first card, a step with each call: it is called again as long as it returns BUD_BUSY. *phase starts at 1. The last two steps look whether
the card is good now.
================
*/
Sint32 buFormatDiskPS2(Sint32 drive, Uint8 *volume, Sint32 icon, BUS_TIME *time, Uint32 flag, int *phase)
{
    if (*phase == 1) {
        if (!Ps2mc_CardSetOps(STATE_DO_FORMATTING)) {
            *phase = 1;
            return BUD_BUSY;
        }
        *phase = 2;
        return BUD_BUSY;
    }
    if (*phase == 2) {
        if (gCardOps.status != STATE_WAITING) {
            if (gCardOps.status == STATE_FORMAT_FAILED) {
                *phase = 1;
                return BUD_FORMAT_FAILED;
            }
            *phase = 2;
            return BUD_BUSY;
        }
        *phase = 3;
        return BUD_BUSY;
    }
    if (*phase == 3) {
        Ps2mc_CardCheckStatusASync(CARD_1);
        gCardOps.checkingCards = 1;
        gCardOps.card1Checked = 0;
        *phase = 4;
        return BUD_BUSY;
    }
    if (*phase == 4) {
        if (gCardOps.card1Status != CARD_OKAY) {
            if (gCardOps.checkingCards == 1) {
                *phase = 4;
                return BUD_BUSY;
            }
        }
    }

    *phase = 0;
    return 0;
}

/*
================
Ps2toBUD_MemoryCardStatus

Not called.
================
*/
static s32 Ps2toBUD_MemoryCardStatus(eCardStatus eCardStatus)
{
    switch (eCardStatus) {
    case CARD_OKAY:
    case CARD_NEW_CARD:
        return 0;
    case CARD_UNFORMATTED:
        return BUD_UNFORMATTED;
    case CARD_NOT_PRESENT:
        return BUD_NO_CARD;
    case CARD_LIBRARY_BUG:
        return 0xFFFF0000;
    case CARD_BAD:
        return BUD_CARD_BAD;
    }
    return -1;
}

/*
================
Ps2toBUD_MemoryFreeSpaceStatus

Not called.
================
*/
static s32 Ps2toBUD_MemoryFreeSpaceStatus(eCardFreeSpace eCardFS)
{
    switch (eCardFS) {
    case CARD_FS_CARDFULL_1:
    case CARD_FS_CARDFULL_2:
    case CARD_FS_CARDFULL_BOTH:
        return BUD_CARD_FULL;
    case CARD_FS_NOCARDS_FOUND:
        return BUD_NO_CARD;
    case CARD_FS_SPACE_OK:
        return 0;
    }
    return -1;
}
