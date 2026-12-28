// adv.c -- the Sega logo, the demonstrations and the title screen

#include "common.h"

int gdc_CoursePointLoadReq(NLpoint3 pos, float r);          // functions.h says why it isn't there

static void init_Sega(void **adr);
static void exec_Sega(void **adr);
static void init_Adv(void **adr);
static void exec_Adv(void **adr);
static void init_Adv2(void **adr);
static void exec_Adv2(void **adr);
static void init_Title(void **adr);
static void exec_Title(void **adr);

VOICEENTRY DJ_Adv_Voice[] = {
    { 689, 0, 2147483647 },
    { 0, 0, 0 }
};
VOICEENTRY DJ_Hey_Hey_Crazy_Title[] = {
    { 179, 0, 2147483647 },
    { 0, 0, 0 }
};
int NextAdv;
int MotLoadFlag;
int mode;
static int advModeFlag;
static AngleR adv_mdl;

/*
================
adv_select

Alternates the demonstrations between the arcade and original courses
================
*/
static void adv_select(void)
{
    AdvMode = 0;
    switch (NextAdv) {
    case 0:
        CourseMode = COURSE_ID_COURSE4;
        NextAdv = 1;
        break;
    case 1:
        CourseMode = COURSE_ID_DC3;
        NextAdv = 0;
        break;
    }
}

static int gShowSEGALogo = 0;

/*
================
init_Sega

Prepares the Sega logo and chooses the course for the next demonstration
================
*/
static void init_Sega(void **adr)
{
    mode = 0;
    SubMode++;
    mode_timer = 0;

    adv_select();
    Coin_disp_mode = 17;
    Init_Adv_Sprite();
    Init_SEGA_LOGO();
    gdc_SpriteSetAdv();
}

/*
================
exec_Sega

Loads the game while the Sega logo is on screen. From the second time on the films of Sega and Acclaim come first, and Start ends them.
Start also skips the moving part of the logo. The saved game is requested only once
================
*/
static void exec_Sega(void **adr)
{
    if (gShowSEGALogo == 1) {
        IntrCounter = 0;
        GameLoadAll();
        SubMode = 6;
        gShowSEGALogo = 2;
        return;
    }

    mode_timer++;
    switch (mode) {
    case 0:
        if (gShowSEGALogo) {
            Rdr_AANoClearEnable(1);
            Res_PureLoadAll(gpMPEGData, "main\\mpegNTSC.all", NULL);
            gColLoaded = -abs(gColLoaded);
            if (PlaySega(1)) {
                PlayAcclaim(1);
            }
            gShowSEGALogo = 1;
        }

        if (mode_timer < 120) {
            if (TaxiSW[0].On & PDD_DGT_ST) {
                Logo_2D_Wait_Time = 120;
                mode_timer = 120;
            }
        }

        if (mode_timer == 123) {
            IntrCounter = 0;
            Rdr_AANoClearEnable(1);
            GameLoadAll();
            mode_timer += IntrCounter;
        }

        if (AdvMode == 1 && mode_timer == 120) {
            gdc_PlayStreamSong(4);
        }
        if (AdvMode == 0 && mode_timer >= 300) {
            mode = 1;
            mode_timer = 0;
        } else if (AdvMode == 1 && mode_timer >= 410) {
            SubMode = 6;
        }
        break;

    case 1:
        mode = 2;
        // fall through
    case 2:
        if (mode_timer == 1) {
            if (MotLoadFlag == -1) {
                IntrCounter = 0;
                mode_timer += IntrCounter;
                MotLoadFlag = 1;
            }
        }

        if (mode_timer >= 0) {
            static int done = 0;

            if (!done) {
                callLoadData(1);
                done = 1;
            }
            gShowSEGALogo = 1;
        }
        break;
    }
}

/*
================
init_Adv

Starts the replay and music for the chosen course
================
*/
static void init_Adv(void **adr)
{
    replayChangeControl(REPLAY_TYPE_INIT_ADV);
    Initialize_Replay();                                    // BUG: the argument adr is missing
    if (CourseMode == COURSE_ID_COURSE4) {
        setReplayType(REPLAY_TYPE_ADV1);
        gdc_PlayStreamSong(7);
    } else {
        setReplayType(REPLAY_TYPE_ADV2);
        gdc_PlayStreamSong(4);
    }
    VR_mode = 7;
    MotionBlurOn();

    advModeFlag = 0;
    IntrCounter = 0;
    mode_timer = 0;
    SubMode++;
    Coin_disp_mode = 17;
}

/*
================
exec_Adv

Runs one frame of the demonstration. The ranking appears over the replay, then the DJ speaks and the music fades
================
*/
static void exec_Adv(void **adr)
{
    int i;

    mode_timer++;

    if (CourseMode == COURSE_ID_COURSE4) {
        i = REPLAY_TYPE_ADV1;
    } else {
        i = REPLAY_TYPE_ADV2;
    }
    if (replayChangeControl(i) == 0) {
        exec_loop_Replay();                                 // BUG: the argument adr is missing
    }

    if (advModeFlag == 0 && IntrCounter >= 3000) {
        Start_Ranking();
        advModeFlag++;
    } else if (advModeFlag == 1 && IntrCounter >= 4190) {
        Voice_Request(DJ_Adv_Voice, 0, 127, 0);
        if (CourseMode == COURSE_ID_COURSE4) {
            gdc_FadeStopStreamSong(0, 1100);
        } else {
            gdc_FadeStopStreamSong(0, 900);
        }
        advModeFlag++;
    } else if (advModeFlag == 2) {
        gdc_FadeManStreamSong();
    }

    if (IntrCounter >= 4760) {
        SubMode = 8;
        if (cycleAdvFlag > 0) {
            cycleAdvFlag--;
        }
        gdc_StopStreamSongAll();
    } else {
        Chk_DispCredit(0);
    }
}

/*
================
init_Adv2

Starts the shorter demonstration with the second replay and leaves the music alone
================
*/
static void init_Adv2(void **adr)
{
    replayChangeControl(REPLAY_TYPE_INIT_ADV);
    Initialize_Replay();                                    // BUG: the argument adr is missing
    setReplayType(REPLAY_TYPE_ADV2);
    VR_mode = 7;
    MotionBlurOn();

    advModeFlag = 0;
    IntrCounter = 0;
    mode_timer = 0;
    SubMode++;
    Coin_disp_mode = 17;
}

/*
================
exec_Adv2

Runs one frame of the shorter demonstration. The ranking and the DJ come in earlier than in exec_Adv
================
*/
static void exec_Adv2(void **adr)
{
    mode_timer++;

    if (replayChangeControl(REPLAY_TYPE_ADV2) == 0) {
        exec_loop_Replay();                                 // BUG: the argument adr is missing
    }

    if (advModeFlag == 0 && IntrCounter >= 2220) {
        Start_Ranking();
        advModeFlag++;
    } else if (advModeFlag == 1 && IntrCounter >= 3390) {
        Voice_Request(DJ_Adv_Voice, 0, 127, 0);
        gdc_FadeStopStreamSong(0, 1620);
        advModeFlag++;
    } else if (advModeFlag == 2) {
        gdc_FadeManStreamSong();
    }

    if (IntrCounter >= 3960) {
        SubMode = 8;
        if (cycleAdvFlag > 0) {
            cycleAdvFlag--;
        }
        gdc_StopStreamSongAll();
    } else {
        Chk_DispCredit(0);
    }
}

static int waitTimer = 0;

/*
================
TitleWaitSet

Sets the title screen wait to 900 ticks or cancels it if init is zero. Both clear the count of remaining demonstrations
================
*/
void TitleWaitSet(int init)
{
    if (init == 0) {
        waitTimer = 0;
    } else {
        waitTimer = 900;
    }
    cycleAdvFlag = 0;
}

/*
================
init_Title

Starts the title screen and selects the replay for the next demonstration.
The DJ announces the title if TitleWaitSet has extended the wait
================
*/
static void init_Title(void **adr)
{
    Rdr_AANoClearEnable(0);

    mode_timer = 0;
    Coin_disp_mode = 17;
    adv_mdl = I_ZERO;
    SubMode++;

    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();

    Init_Adv_Sprite();
    Start_Adv_Title_LOGO(1, 0);
    if (waitTimer > 0) {
        waitTimer = 900;
        Voice_Request(DJ_Crazy_Taxi, 0, 127, 0);
    }

    gdc_FileLoadStop();
    gdc_FileLoadInit();
    if (CourseMode == COURSE_ID_COURSE4) {
        setReplayType(REPLAY_TYPE_ADV1);
    } else {
        setReplayType(REPLAY_TYPE_ADV2);
    }
}

/*
================
exec_Title

While the title is on screen, requests the scenery around six points of the replay.
For the shorter demonstration it requests only the first point and starts the replay sooner
================
*/
static void exec_Title(void **adr)
{
    int endTime = 0;

    mode_timer++;

    if (waitTimer > 0) {
        waitTimer--;
        if (mode_timer > 5) {
            mode_timer = 5;
        }
    }

    if (AdvMode == 0) {
        if (mode_timer == 40) {
            Voice_Request(DJ_Hey_Hey_Crazy_Title, 0, 127, 0);
        }
        endTime = 309;

        {
            NLpoint3 pos;

            if (CourseMode == COURSE_ID_COURSE4) {
                getReplayChangePos(REPLAY_TYPE_ADV1, 0, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
                getReplayChangePos(REPLAY_TYPE_ADV1, 1, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
                getReplayChangePos(REPLAY_TYPE_ADV1, 2, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
                getReplayChangePos(REPLAY_TYPE_ADV1, 3, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
                getReplayChangePos(REPLAY_TYPE_ADV1, 4, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
                getReplayChangePos(REPLAY_TYPE_ADV1, 5, &pos);
                gdc_CoursePointLoadReq(pos, 1500.0f);
            } else {
                getReplayChangePos(REPLAY_TYPE_ADV2, 0, &pos);
                gdc_CoursePointLoadReq(pos, 1000.0f);
                getReplayChangePos(REPLAY_TYPE_ADV2, 1, &pos);
                gdc_CoursePointLoadReq(pos, 800.0f);
                getReplayChangePos(REPLAY_TYPE_ADV2, 2, &pos);
                gdc_CoursePointLoadReq(pos, 600.0f);
                getReplayChangePos(REPLAY_TYPE_ADV2, 3, &pos);
                gdc_CoursePointLoadReq(pos, 400.0f);
                getReplayChangePos(REPLAY_TYPE_ADV2, 4, &pos);
                gdc_CoursePointLoadReq(pos, 400.0f);
                getReplayChangePos(REPLAY_TYPE_ADV2, 5, &pos);
                gdc_CoursePointLoadReq(pos, 400.0f);
            }
        }
    } else if (AdvMode == 1) {
        if (mode_timer == 30) {
            Voice_Request(DJ_Hey_Hey_Crazy_Title, 0, 127, 0);
        }
        endTime = 279;

        {
            NLpoint3 pos;

            getReplayChangePos(REPLAY_TYPE_ADV2, 0, &pos);
            gdc_CoursePointLoadReq(pos, 800.0f);
        }
    }

    if (mode_timer >= endTime) {
        if (AdvMode == 0) {
            SubMode = 2;
        } else if (AdvMode == 1) {
            SubMode = 4;
        }
        End_Adv_Title_LOGO();

        Rdr_AANoClearEnable(1);
    } else {
        Chk_DispCredit(0);
    }
}

/*
================
init_Title2

Starts the title screen that follows a demonstration. The DJ announces the title as the logo comes in
================
*/
void init_Title2(void **adr)
{
    Rdr_AANoClearEnable(0);

    SubMode++;
    mode_timer = 0;
    Coin_disp_mode = 17;

    nlInitEvent();
    gdc_StopStreamSongAll();
    Voice_Clear();

    Init_Adv_Sprite();
    Start_Adv_Title_LOGO(0, 0);
    if (waitTimer > 0) {
        waitTimer = 900;
        Voice_Request(DJ_Crazy_Taxi, 0, 127, 0);
    }

    gdc_FileLoadStop();
    gdc_FileLoadInit();
}

/*
================
exec_Title2

Keeps the title on screen until it is time to start again with the Sega logo
================
*/
void exec_Title2(void **adr)
{
    mode_timer++;

    if (waitTimer > 0) {
        waitTimer--;
        if (mode_timer > 5) {
            mode_timer = 5;
        }
    }

    if (mode_timer >= 240) {
        Rdr_AANoClearEnable(1);
        SubMode = 0;
        End_Adv_Title_LOGO();
    } else {
        Chk_DispCredit(0);
    }
}

// by SubMode
static void *const EventTable[] = {
    init_Sega, exec_Sega,
    init_Adv, exec_Adv,
    init_Adv2, exec_Adv2,
    init_Title, exec_Title,
    init_Title2, exec_Title2,
    NULL, NULL,
    NULL, NULL,
    NULL, NULL
};

/*
================
Advtise

Runs one frame of the Sega logo, title screen or demonstration, then draws any title or ranking on top
================
*/
void Advtise(void)
{
    void (*func)();

    func = EventTable[SubMode];
    if (!func) {
        SubMode = 0;
    } else {
        (*func)();                                          // BUG: the argument adr is missing, though none of the handlers uses it
    }
    execAdvSprite();
}
