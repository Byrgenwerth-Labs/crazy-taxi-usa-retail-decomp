// start_wait.c -- loading the course before a game or demonstration

#include "common.h"

int cs_mode = 0;
int gGameLoadCount = 0;

/*
================
GameLoadAll

Shows the loading message, but not the second time it is called, and reloads the course only when CourseMode has changed.
For the demonstration, MainMode 0, it loads the replay for that, else the one for the credits
================
*/
void GameLoadAll(void)
{
    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();

    gdc_StopStreamSongAll();
    Voice_Clear();

    if (MainMode == 0) {
        Rdr_AANoClearEnable(0);
        Rdr_EndFrame();
        Rdr_StartFrame();
    }

    if (gGameLoadCount != 1) {
        pfSetFont(0);
        Rdr_SetBkColour(255, 197, 0);
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfSize(1.0f, 1.0f);
        pfLocate(320.0 - pfLength("NOW LOADING") * 0.5, 225.0f);
        pfPuts("NOW LOADING");
        Rdr_EndFrame();
        Rdr_StartFrame();
        Rdr_AANoClearEnable(1);
    }

    // the demonstration has no pictures of the game or of a language: the course gets their room, too
    if (MainMode == 0) {
        gpSprGameRam = NULL;
        gpSprLangRam = NULL;
        gCSBRAM_SIZE = 0x2C0000 + SPRGAME_SIZE + SPRLANG_SIZE;
    } else {
        gCSBRAM_SIZE = 0x2C0000;
        gpSprGameRam = (u8 *) gpBlockData + gCSBRAM_SIZE;
        gpSprLangRam = (u8 *) gpSprGameRam + SPRGAME_SIZE;
    }

    if (MainMode != 0) {
        if (CourseMode == COURSE_ID_DCM) {
            gdc_SpriteSetMBox();
        } else {
            gdc_SpriteSetGame();
        }
    }
    Init_Adv_Sprite();

    if (cs_mode != CourseMode) {
        cs_mode = CourseMode;
        gdc_CourseLoadAll(CourseMode, 0);
        CourseTableSet(CourseMode);
    } else if (cs_mode == COURSE_ID_DCM) {
        gdc_CarSoundLoad();
    }

    if (!recDataAdv_bin) {
        recDataAdv_bin = (u32) Mem_Malloc(0x1C000, "Replay Data");
    }

    // The replays share one buffer. Res_PureUnload forgets the file so the next load reads it again.
    // BUG: Res_PureLoad takes three arguments and ignores the description passed as the fourth
    if (MainMode == 0) {
        if (CourseMode == COURSE_ID_COURSE4) {
            Res_PureLoad((void *) recDataAdv_bin, "recAdvAC.BIN", NULL, "Replay Data AC");
            Res_PureUnload("recAdvAC.BIN");
        } else {
            Res_PureLoad((void *) recDataAdv_bin, "recAdvDC.BIN", NULL, "Replay Data DC");
            Res_PureUnload("recAdvDC.BIN");
        }
    } else {
        if (CourseMode == COURSE_ID_COURSE4) {
            Res_PureLoad((void *) recDataAdv_bin, "recEndAC.BIN", NULL, "Replay Data AC");
            Res_PureUnload("recEndAC.BIN");
        } else {
            Res_PureLoad((void *) recDataAdv_bin, "recEndDC.BIN", NULL, "Replay Data DC");
            Res_PureUnload("recEndDC.BIN");
        }
    }

    gGameLoadCount++;
}
