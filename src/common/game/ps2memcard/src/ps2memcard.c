// ps2memcard.c -- the memory cards. Sony's functions only start something; Ps2mc_Update asks once a frame how far it is and goes on with the
// next step

#include "common.h"

#define MC_SAVE_SIZE 9745
#define MC_WAIT_FRAMES 3                                    // how long a state is only shown before its work begins
#define MC_CHECK_FRAMES 50                                  // how often the cards are looked at
#define MC_TITLE_LINE_BREAK 22                              // where the title in the browser goes on in the second line

// The steps of Ps2mc_WriteFile and Ps2mc_FileErase, in sCardOps::subState. Our names. The caller sets the first one of each
#define MC_STEP_OPEN 0
#define MC_STEP_OPENING 1
#define MC_STEP_WRITE 2
#define MC_STEP_WRITING 3
#define MC_STEP_CLOSE 4
#define MC_STEP_CLOSING 5
#define MC_STEP_EXISTS 6                                    // nothing asks for this one
#define MC_STEP_ERASE 8
#define MC_STEP_ERASING 9
#define MC_STEP_DONE 14

char gCrazyTaxiProductId[20] = "BASLUS-20202CZYTAXI";
char gCrazyTaxiGameSaveName[22] = "Crazy Taxi Saved Game";
char *gpIconName1[3] = { "slime1.ico", "slime2.ico", "slime3.ico" };
u32 gIconSize1[3] = { 118016, 118016, 118016 };
sceVu0IVECTOR gColor1[4] = {
    { 240, 124, 31 },
    { 241, 205, 31 },
    { 240, 124, 31 },
    { 241, 205, 31 }
};
sceVu0FVECTOR gLightDir1[3] = { { 0.0f } };
sceVu0FVECTOR gLightCol1[3] = { { 0.0f } };
u32 gTrans1 = 96;
sceVu0FVECTOR gAmbient1 = { 0.65f, 0.65f, 0.65f };
sCardClass gCardVar;
sCardOps gCardOps;
void *gpCTGamebackup;
s32 gLoopCount;

/*
================
Ps2mc_Init
================
*/
void Ps2mc_Init(void)
{
    sCardOps *pCardOps = &gCardOps;

    gLoopCount = 0;

    gCardVar.cardSelected = CARD_1;

    sceMcInit();

    pCardOps->cardMode = CARD_MODE_AUTOLOAD_GAME;
    pCardOps->cardSelected = CARD_1;

    pCardOps->card1Status = CARD_NOT_PRESENT;
    pCardOps->cardStatus = CARD_NOT_PRESENT;
    pCardOps->card2Status = CARD_NOT_PRESENT;
    pCardOps->status = STATE_FIRST_TIME;

    pCardOps->checkingCards = 0;
    pCardOps->card1Checked = 0;
    pCardOps->card2Checked = 0;

    gpCTGamebackup = Mem_Malloc(9648, "CT - Save game backup");

    Ps2mc_CardMarkAllRefreshNeeded();
}

/*
================
Ps2mc_Term
================
*/
void Ps2mc_Term(void)
{
    Mem_Free(gpCTGamebackup);
}

/*
================
Ps2mc_Update

Goes one step on with what Ps2mc_CardSetOps has ordered. In STATE_WAITING, when nothing is ordered, it watches which cards are there. Call it once
a frame; it always returns 0
================
*/
s32 Ps2mc_Update(void)
{
    sCardOps *pCardOps = &gCardOps;
    sCardClass *pCardVar = &gCardVar;

    gLoopCount++;

    switch (pCardOps->status) {
    case STATE_FIRST_TIME:
        pCardOps->status = STATE_INITIALISING;
        break;

    case STATE_INITIALISING:
        pCardOps->status = STATE_CHECKING;
        pCardOps->waitCount = MC_WAIT_FRAMES;
        break;

    case STATE_CHECKING:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            Ps2mc_CardWaitASyncFuncTerm();

            pCardOps->card1Status = Ps2mc_CardGetStatus(CARD_1);
            pCardOps->card2Status = Ps2mc_CardGetStatus(CARD_2);

            // stay with the card that was chosen, or take the other one if only that is there
            if (pCardOps->cardSelected != CARD_NONE) {
                if (pCardOps->cardSelected == CARD_1) {
                    if (pCardOps->card1Status == CARD_NOT_PRESENT || pCardOps->card1Status == CARD_LIBRARY_BUG) {
                        if (pCardOps->card2Status != CARD_NOT_PRESENT && pCardOps->card2Status != CARD_LIBRARY_BUG) {
                            pCardOps->cardSelected = CARD_2;
                        }
                    }
                } else if (pCardOps->cardSelected == CARD_2) {
                    if (pCardOps->card2Status == CARD_NOT_PRESENT || pCardOps->card2Status == CARD_LIBRARY_BUG) {
                        if (pCardOps->card1Status != CARD_NOT_PRESENT && pCardOps->card1Status != CARD_LIBRARY_BUG) {
                            pCardOps->cardSelected = CARD_1;
                        }
                    }
                }
            } else {
                if (pCardOps->card1Status != CARD_NOT_PRESENT && pCardOps->card1Status != CARD_LIBRARY_BUG) {
                    pCardOps->cardSelected = CARD_1;
                } else if (pCardOps->card2Status != CARD_NOT_PRESENT && pCardOps->card2Status != CARD_LIBRARY_BUG) {
                    pCardOps->cardSelected = CARD_1;    // BUG: it is card 2 that is there
                }
            }

            pCardOps->status = STATE_WAITING;

            pCardOps->card1PrevStatus = CARD_NOT_PRESENT;
            pCardOps->card2PrevStatus = CARD_NOT_PRESENT;

            pCardOps->checkingCards = 0;
            pCardOps->card1Checked = 0;
            pCardOps->card2Checked = 0;
        }
        break;

    case STATE_PRE_WAITING:
        Ps2mc_CardWaitASyncFuncTerm();

        pCardOps->checkingCards = 0;
        pCardOps->card1Checked = 0;
        pCardOps->card2Checked = 0;

        pCardOps->status = STATE_WAITING;
        break;

    case STATE_WAITING: {
        eCardStatus card1Status;
        eCardStatus card2Status;

        card1Status = pCardOps->card1Status;
        card2Status = pCardOps->card2Status;

        // look at the two cards in turn
        if (!pCardOps->checkingCards) {
            if (gLoopCount >= MC_CHECK_FRAMES) {
                gLoopCount = 0;

                if (!pCardOps->card1Checked) {
                    if (Ps2mc_CardCheckStatusASync(CARD_1)) {
                        pCardOps->checkingCards = 1;
                    }
                } else {
                    if (Ps2mc_CardCheckStatusASync(CARD_2)) {
                        pCardOps->checkingCards = 1;
                    }
                }
            }
        } else {
            if (!pCardOps->card1Checked) {
                if (Ps2mc_CardGetStatusASync(CARD_1, &card1Status)) {
                    pCardOps->checkingCards = 0;
                    pCardOps->card2Checked = 0;
                    pCardOps->card1Checked = 1;
                }
            } else {
                if (Ps2mc_CardGetStatusASync(CARD_2, &card2Status)) {
                    pCardOps->checkingCards = 0;
                    pCardOps->card1Checked = 0;
                    pCardOps->card2Checked = 1;
                }
            }
        }

        if (card1Status == CARD_NEW_CARD || card2Status == CARD_NEW_CARD) {
            pCardOps->status = STATE_INITIALISING;
            break;
        }

        if (pCardOps->cardSelected == CARD_NONE) {
            if (pCardOps->card1Status != card1Status || pCardOps->card2Status != card2Status) {
                pCardOps->status = STATE_INITIALISING;
            }
        } else {
            pCardOps->card1Status = card1Status;
            pCardOps->card2Status = card2Status;

            if (pCardOps->cardSelected == CARD_1) {
                if (pCardOps->card1Status == CARD_NOT_PRESENT || pCardOps->card1Status == CARD_LIBRARY_BUG) {
                    if (pCardOps->card2Status != CARD_NOT_PRESENT && pCardOps->card2Status != CARD_LIBRARY_BUG) {
                        pCardOps->cardSelected = CARD_2;
                    } else {
                        pCardOps->status = STATE_INITIALISING;
                        pCardOps->cardSelected = CARD_NONE;
                    }
                }
            } else {
                if (pCardOps->card2Status == CARD_NOT_PRESENT || pCardOps->card2Status == CARD_LIBRARY_BUG) {
                    if (pCardOps->card1Status != CARD_NOT_PRESENT && pCardOps->card1Status != CARD_LIBRARY_BUG) {
                        pCardOps->cardSelected = CARD_1;
                    } else {
                        pCardOps->status = STATE_INITIALISING;
                        pCardOps->cardSelected = CARD_NONE;
                    }
                }
            }
        }

        pCardOps->card1PrevStatus = pCardOps->card1Status;
        pCardOps->card2PrevStatus = pCardOps->card2Status;
        break;
    }

    case STATE_GET_CARDDIRECTORY:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            Ps2mc_CardWaitASyncFuncTerm();

            Ps2mc_CardChangeDirectory(pCardOps->cardSelected, "/", NULL);

            Ps2mc_CardGetDirectory(pCardOps->cardSelected, gCrazyTaxiProductId, 18, pCardVar->cardDirectory[pCardOps->cardSelected].dirTable);

            pCardOps->cardStatus = Ps2mc_CardGetStatus(pCardOps->cardSelected);

            if (pCardOps->cardStatus != CARD_OKAY && pCardOps->cardStatus != CARD_UNFORMATTED) {
                pCardOps->status = STATE_INITIALISING;
            } else {
                pCardOps->status = STATE_WAITING;
            }

            pCardOps->cardPrevStatus = CARD_OKAY;

            pCardVar->cardDirectory[pCardOps->cardSelected].bRefreshNeeded = 0;
        }
        break;

    case STATE_CONFIRMING_FORMAT:
        if (pCardOps->cardStatus != CARD_OKAY && pCardOps->cardStatus != CARD_UNFORMATTED) {
            pCardOps->status = STATE_INITIALISING;
        } else {
            pCardOps->status = STATE_WAITING;
        }
        break;

    case STATE_FORMATTING:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            pCardOps->status = STATE_DO_FORMATTING;
        }
        break;

    case STATE_DO_FORMATTING:
        Ps2mc_CardWaitASyncFuncTerm();

        if (Ps2mc_CardFormatASync(pCardOps->cardSelected)) {
            pCardOps->status = STATE_AWAIT_FORMATTING_END;
        } else {
            pCardOps->status = STATE_FORMAT_FAILED;
        }
        break;

    case STATE_AWAIT_FORMATTING_END: {
        s32 result;

        if (Ps2mc_CardWaitASyncFuncResult(&result)) {
            if (result == 1) {
                pCardOps->cardStatus = Ps2mc_CardGetStatus(pCardOps->cardSelected);

                if (pCardOps->cardMode == CARD_MODE_GAMESAVE) {
                    pCardOps->gameSaveLoaded = 0;
                    pCardVar->cardDirectory[pCardOps->cardSelected].bRefreshNeeded = 0;

                    pCardOps->status = STATE_WAITING;
                    pCardOps->waitCount = MC_WAIT_FRAMES;
                } else {
                    pCardOps->status = STATE_CONFIRMING_FORMAT;
                }
            } else {
                pCardOps->status = STATE_FORMAT_FAILED;
            }
        }
        break;
    }

    case STATE_GAME_LOADING:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            pCardOps->status = STATE_DO_GAME_LOADING;
        }
        break;

    case STATE_DO_GAME_LOADING: {
        char fileName[256];

        Ps2mc_CardWaitASyncFuncTerm();

        strcpy(fileName, "/");
        strcat(fileName, gCrazyTaxiProductId);
        strcat(fileName, "/");
        strcat(fileName, gCrazyTaxiProductId);

        if (!Ps2mc_CardReadData(pCardOps->cardSelected, fileName, MC_SAVE_SIZE, pCardOps->pSaveBuffer)) {
            pCardOps->status = STATE_LOAD_FAILED;
        } else {
            pCardOps->status = STATE_LOAD_SUCCESSFUL;
        }
        break;
    }

    case STATE_SAVE_SUCCESSFUL:
        pCardOps->status = STATE_PRE_WAITING;
        pCardVar->cardDirectory[CARD_1].bRefreshNeeded = 1;
        pCardVar->cardDirectory[CARD_2].bRefreshNeeded = 1;
        Ps2mc_UnloadIconRes();
        break;

    case STATE_SAVE_FAILED:
        pCardOps->status = STATE_SAVE_FAILED_MSG;
        Ps2mc_UnloadIconRes();
        break;

    case STATE_FORMAT_FAILED:
    case STATE_SAVE_FAILED_MSG:
    case STATE_LOAD_FAILED:
    case STATE_LOAD_SUCCESSFUL:
    case STATE_ERASE_SUCCESSFUL:
    case STATE_ERASE_FAILED:
        pCardOps->status = STATE_PRE_WAITING;
        break;

    case STATE_GAME_ERASE:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            pCardOps->status = STATE_DO_GAME_ERASE;
        }
        break;

    case STATE_DO_GAME_ERASE: {
        s32 result;
        char gameDir[256];

        strcpy(gameDir, "/");
        strcat(gameDir, gCrazyTaxiProductId);
        strcat(gameDir, "/");
        strcat(gameDir, gCrazyTaxiProductId);    // BUG: the name isn't used

        Ps2mc_CardWaitASyncFuncTerm();

        if (Ps2mc_FileErase(pCardOps->cardSelected, gCrazyTaxiProductId, &result)) {
            if (result == 1) {
                pCardOps->status = STATE_ERASE_SUCCESSFUL;
            } else {
                pCardOps->status = STATE_ERASE_FAILED;
            }
        }
        break;
    }

    case STATE_GAME_LOAD_Q:
        if (pCardOps->cardStatus != CARD_OKAY && pCardOps->cardPrevStatus != CARD_OKAY) {
            pCardOps->status = STATE_INITIALISING;
        } else {
            pCardOps->cardPrevStatus = pCardOps->cardStatus;
        }
        break;

    case STATE_GAME_SAVE_Q:
        if (pCardOps->cardStatus != CARD_OKAY && pCardOps->cardPrevStatus != CARD_OKAY) {
            pCardOps->status = STATE_INITIALISING;
        } else {
            pCardOps->cardPrevStatus = pCardOps->cardStatus;
        }
        break;

    case STATE_GAME_SAVING:
        pCardOps->waitCount--;
        if (pCardOps->waitCount == 0) {
            pCardOps->status = STATE_DO_GAME_SAVING;
        }
        break;

    case STATE_DO_GAME_SAVING: {
        char dirFolder[64];

        if (!Ps2mc_LoadIconRes()) {
            pCardOps->status = STATE_SAVE_FAILED;
            break;
        }

        Ps2mc_CardWaitASyncFuncTerm();

        strcpy(dirFolder, "/");
        strcat(dirFolder, gCrazyTaxiProductId);

        Ps2mc_CardChangeDirectoryASync(pCardOps->cardSelected, dirFolder, NULL);

        if (pCardOps->gameSaveLoaded == 1) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH1_A;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH2_A;
        }
        break;
    }

    // Path 1: the saved game is there already, so only its data is written anew
    case STATE_DO_GAME_SAVING_PATH1_A: {
        s32 result;

        if (Ps2mc_CardWaitASyncFuncResult(&result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH1_B;
                pCardOps->subState = MC_STEP_ERASE;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH1_B: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, gCrazyTaxiProductId, &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH1_C;
                pCardOps->subState = MC_STEP_OPEN;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH1_C: {
        s32 result;

        if (Ps2mc_WriteFile(pCardOps->cardSelected, gCrazyTaxiProductId, MC_SAVE_SIZE, pCardOps->pSaveBuffer, &result)) {
            if (result == 1) {
                pCardOps->status = STATE_SAVE_SUCCESSFUL;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    // Path 2: a new saved game: its folder, the description for the browser, three icons, and then the data
    case STATE_DO_GAME_SAVING_PATH2_A: {
        char directoryName[64];
        s32 result;

        if (Ps2mc_CardWaitASyncFuncResult(&result)) {
            if (result == 0) {
                strcpy(directoryName, "/");
                strcat(directoryName, gCrazyTaxiProductId);

                if (Ps2mc_CardCreateDirectoryASync(pCardOps->cardSelected, directoryName)) {
                    pCardOps->status = STATE_DO_GAME_SAVING_PATH2_B;
                } else {
                    pCardOps->status = STATE_SAVE_FAILED;
                }
            } else {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_A;
                pCardOps->subState = MC_STEP_EXISTS;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_B: {
        char directoryName[64];
        s32 result;

        if (Ps2mc_CardWaitASyncFuncResult(&result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                strcpy(directoryName, "/");
                strcat(directoryName, gCrazyTaxiProductId);

                if (Ps2mc_CardChangeDirectoryASync(pCardOps->cardSelected, directoryName, NULL)) {
                    pCardOps->status = STATE_DO_GAME_SAVING_PATH2_C;
                } else {
                    pCardOps->status = STATE_SAVE_FAILED;
                }
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_C: {
        s32 result;

        if (Ps2mc_CardWaitASyncFuncResult(&result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                Ps2mc_CardCreateIconHeader(&pCardVar->icon, gColor1, gLightDir1, gLightCol1, &gAmbient1, gCrazyTaxiGameSaveName, gpIconName1, gTrans1,
                        MC_TITLE_LINE_BREAK);
                pCardOps->status = STATE_DO_GAME_SAVING_PATH2_D;
                pCardOps->subState = MC_STEP_OPEN;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_D: {
        s32 result;

        if (Ps2mc_WriteFile(pCardOps->cardSelected, "icon.sys", sizeof(sceMcIconSys), (u8 *) &pCardVar->icon, &result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH2_E;
                pCardOps->subState = MC_STEP_OPEN;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_E: {
        s32 result;

        if (Ps2mc_WriteFile(pCardOps->cardSelected, gpIconName1[0], gIconSize1[0], pCardOps->loadSaveData.pGameSaveIcon[0], &result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH2_F;
                pCardOps->subState = MC_STEP_OPEN;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_F: {
        s32 result;

        if (Ps2mc_WriteFile(pCardOps->cardSelected, gpIconName1[1], gIconSize1[1], pCardOps->loadSaveData.pGameSaveIcon[1], &result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH2_G;
                pCardOps->subState = MC_STEP_OPEN;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH2_G: {
        s32 result;

        if (Ps2mc_WriteFile(pCardOps->cardSelected, gpIconName1[2], gIconSize1[2], pCardOps->loadSaveData.pGameSaveIcon[2], &result)) {
            if (result == 0) {
                pCardOps->status = STATE_SAVE_FAILED;
            } else {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH1_C;
                pCardOps->subState = MC_STEP_OPEN;
            }
        }
        break;
    }

    // Path 3: the folder is there, but its content isn't known: delete what there is of it and go on with path 2
    case STATE_DO_GAME_SAVING_PATH3_A:
        if (Ps2mc_CardFileExists(pCardOps->cardSelected, "icon.sys")) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_B;
            pCardOps->subState = MC_STEP_ERASE;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_C;
            pCardOps->subState = MC_STEP_EXISTS;
        }
        break;

    case STATE_DO_GAME_SAVING_PATH3_B: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, "icon.sys", &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_C;
                pCardOps->subState = MC_STEP_EXISTS;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH3_C:
        if (Ps2mc_CardFileExists(pCardOps->cardSelected, gpIconName1[0])) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_D;
            pCardOps->subState = MC_STEP_ERASE;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_E;
            pCardOps->subState = MC_STEP_EXISTS;
        }
        break;

    case STATE_DO_GAME_SAVING_PATH3_D: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, gpIconName1[0], &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_E;
                pCardOps->subState = MC_STEP_EXISTS;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH3_E:
        if (Ps2mc_CardFileExists(pCardOps->cardSelected, gpIconName1[1])) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_F;
            pCardOps->subState = MC_STEP_ERASE;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_G;
            pCardOps->subState = MC_STEP_EXISTS;
        }
        break;

    case STATE_DO_GAME_SAVING_PATH3_F: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, gpIconName1[1], &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_G;
                pCardOps->subState = MC_STEP_EXISTS;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH3_G:
        if (Ps2mc_CardFileExists(pCardOps->cardSelected, gpIconName1[2])) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_H;
            pCardOps->subState = MC_STEP_ERASE;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_I;
            pCardOps->subState = MC_STEP_EXISTS;
        }
        break;

    case STATE_DO_GAME_SAVING_PATH3_H: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, gpIconName1[2], &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_I;
                pCardOps->subState = MC_STEP_EXISTS;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH3_I:
        if (Ps2mc_CardFileExists(pCardOps->cardSelected, gCrazyTaxiProductId)) {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_J;
            pCardOps->subState = MC_STEP_ERASE;
        } else {
            pCardOps->status = STATE_DO_GAME_SAVING_PATH3_K;
        }
        break;

    case STATE_DO_GAME_SAVING_PATH3_J: {
        s32 result;

        if (Ps2mc_FileErase(pCardOps->cardSelected, gCrazyTaxiProductId, &result)) {
            if (result == 1) {
                pCardOps->status = STATE_DO_GAME_SAVING_PATH3_K;
            } else {
                pCardOps->status = STATE_SAVE_FAILED;
            }
        }
        break;
    }

    case STATE_DO_GAME_SAVING_PATH3_K:
        Ps2mc_CardCreateIconHeader(&pCardVar->icon, gColor1, gLightDir1, gLightCol1, &gAmbient1, gCrazyTaxiGameSaveName, gpIconName1, gTrans1,
                MC_TITLE_LINE_BREAK);
        pCardOps->status = STATE_DO_GAME_SAVING_PATH2_D;
        pCardOps->subState = MC_STEP_OPEN;
        break;

    case STATE_SHOW_ERROR:
        if (pCardOps->waitCount) {
            pCardOps->waitCount--;
        }
        break;
    }

    return 0;
}

/*
================
Ps2mc_CardSetOps

Orders the next operation. Returns 0 while another one is under way
================
*/
s32 Ps2mc_CardSetOps(eOperationStatus opStatus)
{
    if (gCardOps.status != STATE_WAITING) {
        return 0;
    }

    gCardOps.status = opStatus;
    gCardOps.waitCount = MC_WAIT_FRAMES;

    return 1;
}

/*
================
Ps2mc_CardGetOps
================
*/
eOperationStatus Ps2mc_CardGetOps(void)
{
    return gCardOps.status;
}

/*
================
Ps2mc_CardGetStatus

Looks at a card and waits for the answer. Only a PlayStation 2 card counts as present
================
*/
eCardStatus Ps2mc_CardGetStatus(eCard card)
{
    sCardClass *pCardVar = &gCardVar;
    s32 type;
    s32 free;
    s32 formatted;
    s32 result;

    if (sceMcGetInfo(card, 0, &type, &free, &formatted) != 0) {
        return CARD_LIBRARY_BUG;
    }

    sceMcSync(0, NULL, &result);

    switch (result) {
    case sceMcResSucceed:
        break;

    case sceMcResChangedCard:
        pCardVar->cardDirectory[card].bRefreshNeeded = 1;
        break;

    case sceMcResNoFormat:
        pCardVar->cardDirectory[card].bRefreshNeeded = 1;
        break;

    default:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        return CARD_NOT_PRESENT;
    }

    switch (type) {
    case sceMcTypePS2:
        if (formatted) {
            pCardVar->cardDirectory[card].status = CARD_OKAY;
        } else {
            pCardVar->cardDirectory[card].status = CARD_UNFORMATTED;
        }
        pCardVar->cardDirectory[card].freeClusters = free;
        break;

    case sceMcTypePS1:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;

    case sceMcTypePDA:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;

    default:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;
    }

    return pCardVar->cardDirectory[card].status;
}

/*
================
Ps2mc_CardCheckFreeSpace

Whether a new saved game still fits on the card
================
*/
s32 Ps2mc_CardCheckFreeSpace(eCard card)
{
    s32 sizeNeeded;

    sizeNeeded = 370961;

    return gCardVar.cardDirectory[card].freeClusters * 1024 > sizeNeeded;
}

/*
================
Ps2mc_CardCheckStatusASync

Begins to look at a card. Ps2mc_CardGetStatusASync tells what came out
================
*/
s32 Ps2mc_CardCheckStatusASync(eCard card)
{
    sCardClass *pCardVar = &gCardVar;

    return sceMcGetInfo(card, 0, &pCardVar->type, &pCardVar->free, &pCardVar->formatted) == 0;
}

/*
================
Ps2mc_CardGetStatusASync

Returns 0 while the answer isn't there yet
================
*/
s32 Ps2mc_CardGetStatusASync(eCard card, eCardStatus *pCardStatus)
{
    sCardClass *pCardVar = &gCardVar;
    s32 result;

    if (sceMcSync(1, NULL, &result) == sceMcExecRun) {
        return 0;
    }

    switch (result) {
    case sceMcResSucceed:
        break;

    case sceMcResChangedCard:
        pCardVar->cardDirectory[card].bRefreshNeeded = 1;
        break;

    case sceMcResNoFormat:
        pCardVar->cardDirectory[card].bRefreshNeeded = 1;
        break;

    default:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        *pCardStatus = CARD_NOT_PRESENT;
        return 1;
    }

    switch (pCardVar->type) {
    case sceMcTypePS2:
        if (pCardVar->formatted) {
            pCardVar->cardDirectory[card].status = CARD_OKAY;
        } else {
            pCardVar->cardDirectory[card].status = CARD_UNFORMATTED;
        }
        pCardVar->cardDirectory[card].freeClusters = pCardVar->free;
        break;

    case sceMcTypePS1:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;

    case sceMcTypePDA:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;

    default:
        pCardVar->cardDirectory[card].status = CARD_NOT_PRESENT;
        break;
    }

    *pCardStatus = pCardVar->cardDirectory[card].status;

    return 1;
}

/*
================
Ps2mc_CardWaitASyncFuncTerm

Waits until nothing is under way
================
*/
void Ps2mc_CardWaitASyncFuncTerm(void)
{
    s32 result;

    sceMcSync(0, NULL, &result);
}

/*
================
Ps2mc_CardWaitASyncFuncResult

Returns 0 while the last function is still at work. After that `pResult` tells whether it has succeeded
================
*/
s32 Ps2mc_CardWaitASyncFuncResult(s32 *pResult)
{
    s32 result1;

    if (sceMcSync(1, NULL, &result1) == sceMcExecRun) {
        return 0;
    }

    if (result1 == sceMcResSucceed) {
        *pResult = 1;
    } else {
        *pResult = 0;
    }

    return 1;
}

/*
================
Ps2mc_CardWaitASyncWriteResult

The same behind Ps2mc_CardWriteDataASync. It keeps how many bytes were written
================
*/
s32 Ps2mc_CardWaitASyncWriteResult(s32 *pResult)
{
    sCardClass *pCardVar = &gCardVar;
    s32 bytesWritten;

    if (sceMcSync(1, NULL, &bytesWritten) == sceMcExecRun) {
        return 0;
    }

    if (bytesWritten < 0) {
        *pResult = 0;
    } else {
        pCardVar->bytesWritten = bytesWritten;
        *pResult = 1;
    }

    return 1;
}

/*
================
Ps2mc_CardWaitASyncOpenResult

The same behind Ps2mc_CardOpenFileASync. It keeps the number of the file
================
*/
s32 Ps2mc_CardWaitASyncOpenResult(s32 *pResult)
{
    sCardClass *pCardVar = &gCardVar;
    s32 fileHandle;

    if (sceMcSync(1, NULL, &fileHandle) == sceMcExecRun) {
        return 0;
    }

    if (fileHandle < 0) {
        *pResult = 0;
    } else {
        pCardVar->fileHandle = fileHandle;
        *pResult = 1;
    }

    return 1;
}

/*
================
Ps2mc_CardWaitASyncExistResult

The same behind Ps2mc_CardFileExistsASync. The file is open then
================
*/
s32 Ps2mc_CardWaitASyncExistResult(s32 *pResult)
{
    sCardClass *pCardVar = &gCardVar;
    s32 fileHandle;

    if (sceMcSync(1, NULL, &fileHandle) == sceMcExecRun) {
        return 0;
    }

    if (fileHandle < 0) {
        *pResult = 0;
    } else {
        pCardVar->fileHandle = fileHandle;
        *pResult = 1;
    }

    return 1;
}

/*
================
Ps2mc_CardFileRenameASync

Like all functions that end in ASync it only starts the work, and returns whether that was possible
================
*/
s32 Ps2mc_CardFileRenameASync(eCard card, char *oldName, char *newName)
{
    return sceMcRename(card, 0, oldName, newName) == 0;
}

/*
================
Ps2mc_CardFormatASync
================
*/
s32 Ps2mc_CardFormatASync(eCard card)
{
    return sceMcFormat(card, 0) == 0;
}

/*
================
Ps2mc_CardUnFormat

Makes a card useless again and waits until it is done
================
*/
s32 Ps2mc_CardUnFormat(eCard card)
{
    s32 result;

    if (sceMcUnformat(card, 0) != 0) {
        return 0;
    }

    sceMcSync(0, NULL, &result);

    return result == sceMcResSucceed;
}

/*
================
Ps2mc_CardGetDirectory

Loads the list of files of this name and waits for it. Returns 0 on an error; how many there are is kept with the card
================
*/
s32 Ps2mc_CardGetDirectory(eCard card, char *name, s32 maxEnt, sceMcTblGetDir *pDirTable)
{
    sCardClass *pCardVar = &gCardVar;
    s32 entriesFound;

    if (sceMcGetDir(card, 0, name, 0, maxEnt, pDirTable) == 0) {
        sceMcSync(0, NULL, &entriesFound);

        if (entriesFound >= 0) {
            pCardVar->cardDirectory[card].entriesFound = entriesFound;
            return 1;
        }
    }

    pCardVar->cardDirectory[card].entriesFound = 0;
    return 0;
}

/*
================
Ps2mc_CardCreateIconHeader

Fills in the file icon.sys, from which the memory card's browser knows the title, the icons and their light
================
*/
void Ps2mc_CardCreateIconHeader(sceMcIconSys *pIcon, sceVu0IVECTOR *pBgColor, sceVu0FVECTOR *pLightDir, sceVu0FVECTOR *pLightCol,
        sceVu0FVECTOR *pAmbient, char *title, char **iconName, u32 bgTrans, u16 lineBreakPos)
{
    memset(pIcon, 0, sizeof(sceMcIconSys));

    strcpy((char *) pIcon->Head, "PS2D");
    strncpy((char *) pIcon->TitleName, title, 32);

    Jis_ASCIIStringToJIS(title, (u16 *) pIcon->TitleName, 32);

    pIcon->OffsLF = lineBreakPos;
    pIcon->TransRate = bgTrans;

    memcpy(pIcon->BgColor, pBgColor, sizeof(pIcon->BgColor));
    memcpy(pIcon->LightDir, pLightDir, sizeof(pIcon->LightDir));
    memcpy(pIcon->LightColor, pLightCol, sizeof(pIcon->LightColor));
    memcpy(pIcon->Ambient, pAmbient, sizeof(pIcon->Ambient));

    strcpy((char *) pIcon->FnameView, iconName[0]);
    strcpy((char *) pIcon->FnameCopy, iconName[1]);
    strcpy((char *) pIcon->FnameDel, iconName[2]);
}

/*
================
Ps2mc_CardOpenFileASync
================
*/
s32 Ps2mc_CardOpenFileASync(eCard card, char *fileName, u32 flags)
{
    return sceMcOpen(card, 0, fileName, flags) == 0;
}

/*
================
Ps2mc_CardCloseFileASync

Closes the file of Ps2mc_CardWaitASyncOpenResult
================
*/
s32 Ps2mc_CardCloseFileASync(void)
{
    sCardClass *pCardVar = &gCardVar;

    return sceMcClose(pCardVar->fileHandle) == 0;
}

/*
================
Ps2mc_CardWriteDataASync

Writes to the file of Ps2mc_CardWaitASyncOpenResult: the card and the name are not used
================
*/
s32 Ps2mc_CardWriteDataASync(eCard card, char *fileName, u32 numBytes, u8 *pData)
{
    sCardClass *pCardVar = &gCardVar;

    return sceMcWrite(pCardVar->fileHandle, pData, numBytes) == 0;
}

/*
================
Ps2mc_CardFileExistsASync
================
*/
s32 Ps2mc_CardFileExistsASync(eCard card, char *fileName)
{
    return sceMcOpen(card, 0, fileName, SCE_WRONLY) == 0;
}

/*
================
Ps2mc_CardFileExists

Opens the file, closes it again, and waits for both
================
*/
s32 Ps2mc_CardFileExists(eCard card, char *fileName)
{
    u32 descriptor;
    u32 result;

    if (sceMcOpen(card, 0, fileName, SCE_WRONLY) != 0) {
        return 0;
    }

    sceMcSync(0, NULL, (int *) &descriptor);

    sceMcClose(descriptor);
    sceMcSync(0, NULL, (int *) &result);

    return result == sceMcResSucceed;
}

/*
================
Ps2mc_CardFileEraseASync
================
*/
s32 Ps2mc_CardFileEraseASync(eCard card, char *fileName)
{
    return sceMcDelete(card, 0, fileName) == 0;
}

/*
================
Ps2mc_CardReadData

Loads a whole file and waits for it. Returns 0 if it can't be read or has another length
================
*/
s32 Ps2mc_CardReadData(eCard card, char *fileName, u32 numBytes, u8 *pData)
{
    u32 descriptor;
    u32 len;
    u32 result;

    if (!Ps2mc_CardFileExists(card, fileName)) {
        return 0;
    }

    if (sceMcOpen(card, 0, fileName, SCE_RDONLY) != 0) {
        return 0;
    }
    sceMcSync(0, NULL, (int *) &descriptor);

    if (sceMcRead(descriptor, pData, numBytes) != 0) {
        sceMcClose(descriptor);
        return 0;
    }
    sceMcSync(0, NULL, (int *) &len);
    sceMcClose(descriptor);
    sceMcSync(0, NULL, (int *) &result);

    if (result != sceMcResSucceed || numBytes != len) {
        return 0;
    }

    return 1;
}

/*
================
Ps2mc_CardMarkAllRefreshNeeded
================
*/
void Ps2mc_CardMarkAllRefreshNeeded(void)
{
    sCardClass *pCardVar = &gCardVar;
    u32 i;

    for (i = 0; i < CARD_MAX; i++) {
        pCardVar->cardDirectory[i].bRefreshNeeded = 1;
    }
}

/*
================
Ps2mc_CardCreateDirectoryASync
================
*/
s32 Ps2mc_CardCreateDirectoryASync(eCard card, char *dirName)
{
    return sceMcMkdir(card, 0, dirName) == 0;
}

/*
================
Ps2mc_CardChangeDirectoryASync
================
*/
s32 Ps2mc_CardChangeDirectoryASync(eCard card, char *path, char *pwd)
{
    return sceMcChdir(card, 0, path, pwd) == 0;
}

/*
================
Ps2mc_CardChangeDirectory

The same, and waits until it is done
================
*/
s32 Ps2mc_CardChangeDirectory(eCard card, char *path, char *pwd)
{
    s32 result;

    if (sceMcChdir(card, 0, path, pwd) != 0) {
        return 0;
    }

    sceMcSync(0, NULL, &result);

    return result == sceMcResSucceed;
}

/*
================
Ps2mc_FileErase

Deletes a file in steps, from MC_STEP_ERASE on: call it once a frame until it returns 1. `result` tells then whether it has succeeded
================
*/
s32 Ps2mc_FileErase(eCard card, char *fileName, s32 *result)
{
    sCardOps *pCardOps = &gCardOps;
    s32 retVal;

    retVal = 0;

    switch (pCardOps->subState) {
    case MC_STEP_ERASE:
        if (!Ps2mc_CardFileEraseASync(card, fileName)) {
            *result = 0;
            retVal = 1;
        } else {
            pCardOps->subState = MC_STEP_ERASING;
        }
        break;

    case MC_STEP_ERASING:
        if (Ps2mc_CardWaitASyncFuncResult(result)) {
            pCardOps->subState = MC_STEP_DONE;
            retVal = 1;
        }
        break;

    case MC_STEP_DONE:
        break;
    }

    return retVal;
}

/*
================
Ps2mc_WriteFile

Writes a whole file in steps, from MC_STEP_OPEN on: call it once a frame until it returns 1. `result` tells then whether it has succeeded
================
*/
s32 Ps2mc_WriteFile(eCard card, char *fileName, u32 numBytes, u8 *pData, s32 *result)
{
    sCardOps *pCardOps = &gCardOps;
    sCardClass *pCardVar = &gCardVar;
    s32 retVal = 0;

    switch (pCardOps->subState) {
    case MC_STEP_OPEN:
        if (!Ps2mc_CardOpenFileASync(card, fileName, SCE_CREAT | SCE_RDWR)) {
            *result = 0;
            retVal = 1;
        } else {
            pCardOps->subState = MC_STEP_OPENING;
            retVal = 0;
        }
        break;

    case MC_STEP_OPENING:
        if (!Ps2mc_CardWaitASyncOpenResult(result)) {
            retVal = 0;
        } else {
            if (*result == 1) {
                pCardOps->subState = MC_STEP_WRITE;
                retVal = 0;
            } else {
                retVal = 1;
            }
        }
        break;

    case MC_STEP_WRITE:
        if (!Ps2mc_CardWriteDataASync(card, fileName, numBytes, pData)) {
            *result = 0;
            retVal = 1;
        } else {
            pCardOps->subState = MC_STEP_WRITING;
            retVal = 0;
        }
        break;

    case MC_STEP_WRITING:
        if (!Ps2mc_CardWaitASyncWriteResult(result)) {
            retVal = 0;
        } else {
            if (*result == 1 && pCardVar->bytesWritten == numBytes) {
                pCardOps->subState = MC_STEP_CLOSE;
                retVal = 0;
            } else {
                *result = 0;
                retVal = 1;
            }
        }
        break;

    case MC_STEP_CLOSE:
        if (!Ps2mc_CardCloseFileASync()) {
            *result = 0;
            retVal = 1;
        } else {
            pCardOps->subState = MC_STEP_CLOSING;
            retVal = 0;
        }
        break;

    case MC_STEP_CLOSING:
        if (!Ps2mc_CardWaitASyncFuncResult(result)) {
            retVal = 0;
        } else {
            pCardOps->subState = MC_STEP_DONE;
            retVal = 1;
        }
        break;

    case MC_STEP_DONE:
        break;
    }

    return retVal;
}

/*
================
Ps2mc_CheckCardChange

Whether the first card is missing or has just been put in
================
*/
s32 Ps2mc_CheckCardChange(void)
{
    return gCardOps.card1Status == CARD_NOT_PRESENT || gCardOps.card1Status == CARD_NEW_CARD;
}

/*
================
Ps2mc_LoadIconRes

Loads the three icons of the saved game, one behind the other. Returns 0 if one is missing
================
*/
s32 Ps2mc_LoadIconRes(void)
{
    u32 len;
    p32 pIcon;
    char pIconName[20];

    pIcon = gpIcon;

    strcpy(pIconName, "icons\\");
    strcat(pIconName, gpIconName1[0]);
    Res_PureUnload(pIconName);
    if (!Res_PureLoad(pIcon, pIconName, (s32 *) &len)) {
        return 0;
    }
    gCardOps.loadSaveData.pGameSaveIcon[0] = pIcon;
    pIcon = (u8 *) pIcon + len;

    strcpy(pIconName, "icons\\");
    strcat(pIconName, gpIconName1[1]);
    Res_PureUnload(pIconName);
    if (!Res_PureLoad(pIcon, pIconName, (s32 *) &len)) {
        return 0;
    }
    gCardOps.loadSaveData.pGameSaveIcon[1] = pIcon;
    pIcon = (u8 *) pIcon + len;

    strcpy(pIconName, "icons\\");
    strcat(pIconName, gpIconName1[2]);
    Res_PureUnload(pIconName);
    if (!Res_PureLoad(pIcon, pIconName, (s32 *) &len)) {
        return 0;
    }
    gCardOps.loadSaveData.pGameSaveIcon[2] = pIcon;

    return 1;
}

/*
================
Ps2mc_UnloadIconRes
================
*/
void Ps2mc_UnloadIconRes(void)
{
}
