// cgame.c -- starting and running a game, showing the results and returning to the menu

#include "common.h"

void Res_PureUnloadAll(void *pAddr);

static void init_Over(void **adr);
static void exec_Over(void **adr);
static void init_Result(void **adr);
static void exec_Result(void **adr);
static void init_DCResult(void **adr);
static void exec_DCResult(void **adr);
static void init_Select(void **adr);
static void exec_Select(void **adr);
static void init_Ending(void **adr);
static void exec_Ending(void **adr);

static int key_buf;

/*
================
game_init

Selects the default stage and taxi. The game starts with the same random seed each time
================
*/
void game_init(void)
{
    Stage = 1;
    CarType = 0;
    ReverseMode = 0;

    nlRandomSeed(12345);
    EndingFlag = 0;
}

/*
================
Initialize

Waits for the course to load and sets up the taxi, passengers and traffic for a game or demonstration.
The last Crazy Box challenge uses the arcade course
================
*/
void Initialize(void **adr)
{
    Rdr_AANoClearEnable(0);
    nlSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);

    if (Game_No == GAME_CRAZY_BOX) {
        gdc_CourseStartLoadReq();
    }
    gdc_CourseLoadWait();

    if (Game_No != GAME_CRAZY_BOX && CarType < 4) {
        nlsndPackFree(5);
        gdc_FileLoad((char *) 0xC870000, "sndDC3.bin", 0);
        nlsndPackLoad((void *) 0xC870000, 5);
    }
    ResetLight();
    LightEffect(0);

    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);

    if (MainMode == 0) {
        initPlayerADV(0);
    } else {
        initPlayer(0);
    }
    Init_nd_Sprite();
    init_GameSystem(0);
    InitColliObj(CarType);

    switch (CourseMode) {
    case COURSE_ID_COURSE4:
    default:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(70);
        break;
    case COURSE_ID_DC3:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(50);
        break;
    case COURSE_ID_DCM:
        if (MiniGame_No != BOX_ATTACK) {
            InitCollision(MiniGame_No);
            PutCourse_Init(CourseMode);
        } else {
            InitCollision(CourseMode);
            PutCourse_Init(CourseMode);
        }
        SubwayFlag = 0;
        break;
    }

    init_CarMain();
    if (Game_No == GAME_CRAZY_BOX) {
        Init_DCmini();
    }
    initCamera(0);
    if (Game_No != GAME_CRAZY_BOX) {
        SetStartCamera();
    }

    InitKyakuStopArea();
    // the first four games of Crazy Box have no passengers
    if (CourseMode != COURSE_ID_DCM
            || (MiniGame_No != BOX_JUMP && MiniGame_No != BOX_FLAG && MiniGame_No != BOX_BALLOONS && MiniGame_No != BOX_BOWLING)) {
        init_KyakuMain();
    }
    InitSetObject();
    InitLandmark();
    InitHelicopter();
    Act_Init();

    entryCarPut(0);
    trafficControl(0);
    GoiTool(0);
    replayChangeControl(REPLAY_TYPE_INIT_GAME);
    EndingFlag = 0;

    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_FLAG) {
        SetLight(0x2200, 0x6100);
    } else {
        SetLight(0x2200, 0x2900);
    }
    Init_Fog();

    if (Game_No < GAME_CRAZY_BOX) {
        cycleAdvCheck();
    } else {
        cycleAdvFlag = 0;
    }
    SubMode++;
    mode_timer = 0;
}

/*
================
exec_loop

Runs and draws one frame of the game or demonstration. While the pause menu is open, the game stands still
================
*/
void exec_loop(void **adr)
{
    if (PauseDC == 1) {
        gdc_ExecStreamSongDisk();
    }
    if (Pause_ExecRenderTexture1st() == 1) {
        return;
    }

    execCamera(0);
    Exec_Fog();
    switch (CourseMode) {
    case COURSE_ID_COURSE4:
        if (Cam_Pos.y < -1237.0f) {
            LightEffect(1);
            ResetSpark();
            RinAqua_Execute();
        } else {
            LightEffect(0);
        }
        break;
    case COURSE_ID_DC3:
        Exec_SeaFog();
        if (IsSeaFog()) {
            ShallWeHaveSomeRelaxation(-30.0f);
            LightEffect(1);
        } else {
            LightEffect(0);
        }
        break;
    case COURSE_ID_DCM:
        execMiniLight();
        break;
    }

    if (MainMode == 0) {
        execPlayerADV(0);
    } else {
        execPlayer(0);
    }
    exec_GameSystem(0);
    gdc_ExecStreamSongDisk();

    exec_CarMain();
    if (CourseMode != COURSE_ID_DCM
            || (CourseMode == COURSE_ID_DCM && MiniGame_No != BOX_FLAG && MiniGame_No != BOX_BALLOONS
                    && MiniGame_No != BOX_BOWLING && MiniGame_No != BOX_JUMP)) {
        exec_KyakuMain();
    }
    ExecSetObject();
    if (CourseMode != COURSE_ID_DCM || MiniGame_No != BOX_JUMP) {
        ExecKyakuArea();
    }
    if (CourseMode == COURSE_ID_COURSE4) {
        ExecHelicopter();
    }
    Act_Execute();

    entryCarPut(1);
    trafficControl(1);
    if (CourseMode != COURSE_ID_DCM) {
        nd_peopleConstruct();
    }
    if (Game_No == GAME_CRAZY_BOX) {
        Exec_DCmini();
    }

    {
        static int _sprite_disp = 1;

        nlExecuteEvent();
        ExecColliObj();
        PutCourse();
        GoiTool(1);

        if (TaxiSW[1].On & PDD_DGT_TX) {
            _sprite_disp = (_sprite_disp + 1) % 2;
        }
        if (_sprite_disp) {
            execSprite();
        }
    }
    Pause_ExecRenderTexture2nd();
}

/*
================
init_Over

Prepares the GAME OVER sign. Crazy Box goes straight back to its menu and checks for new rewards to save
================
*/
static void init_Over(void **adr)
{
    Rdr_AANoClearEnable(0);
    nlInitEvent();

    Sound_Init();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongDisk();

    if (GetMenuMode(0) == MM_MINI_GAME) {
        MainMode = 3;
        SubMode = 0;
        SetMenuClass(1);
        CheckSecretFlag();
        callSaveData(1);
        return;
    }

    SubMode++;
    mode_timer = 0;
    EndingFlag = 0;
    Init_GameOver();
}

/*
================
exec_Over

Shows GAME OVER for two seconds, then returns to the main menu for record entry
================
*/
static void exec_Over(void **adr)
{
    mode_timer++;
    Put_GameOver2();

    if (mode_timer > 120) {
        MainMode = 3;
        SubMode = 0;
        SetMenuClass(0);
        callRecordEntry();
    }
}

/*
================
init_Result

Prepares the results for the selected driver and resets the file loader before the course loads again
================
*/
static void init_Result(void **adr)
{
    Rdr_AANoClearEnable(0);
    SubMode++;
    mode_timer = 0;

    nlInitEvent();
    Sound_Init();
    gdc_StopStreamSongAll();
    Init_Result(CarType);
    gdc_FileLoadStop();
    gdc_FileLoadInit();
}

/*
================
exec_Result

Shows the driver's earnings, license and rank while the course loads
================
*/
static void exec_Result(void **adr)
{
    mode_timer++;
    Exec_Result();
    nlExecuteEvent();
    gdc_CourseStartLoadReq();
}

/*
================
init_DCResult

guess: Stops the driving music and starts the results screen for Crazy Box
================
*/
static void init_DCResult(void **adr)
{
    SubMode++;
    mode_timer = 0;

    nlInitEvent();
    Sound_Init();
    gdc_StopStreamSongAll();
}

/*
================
exec_DCResult

Runs the last frame of events and goes straight to game over
================
*/
static void exec_DCResult(void **adr)
{
    mode_timer++;
    SubMode = 2;
    nlExecuteEvent();
}

/*
================
init_Select

Prepares the driver selection screen. The driver motions take the place of the menu sprites
================
*/
static void init_Select(void **adr)
{
    if (gSprMenuLoaded) {
        Res_PureUnloadAll(gpMenu);
        Res_PureUnloadAll(gpMLang);
        Ps2_UnloadTitles();
        gSprMenuLoaded = 0;

        Res_PureLoad(gpMotData, "motDC.bin", NULL);
        ps2_MotDC0Construct(gpMotData);
    }
    Rdr_AANoClearEnable(0);
    PatchMotion();

    Init_Adv_Global_Parm();
    nd_CarSelInit();
    gdc_PlayStreamSong(2);

    SubMode++;
    mode_timer = 0;
    nlInitEvent();
    mode_timer = 0;
    CarType = 0;
    ReverseMode = 0;
    key_buf = 0;
}

/*
================
exec_Select

Lets the player choose a driver while the course loads. The game starts when the selection ends
================
*/
static void exec_Select(void **adr)
{
    NLvector v;
    NLvector pos1;
    NLvector pos2;

    mode_timer++;

    v.x = 0.0f;
    v.y = 1.0f;
    v.z = 0.0f;
    pos2 = pos1 = F_ZERO;
    pos2.z = 10.0f;
    nlLookAtUp(&pos1, &pos2, &v);

    nd_CarSelMain(&CarType);
    if (CarSel_Status == 4) {
        SubMode = 0;
        gdc_StopStreamSongAll();
    }

    gdc_FadeManStreamSong();
    gdc_CourseStartLoadReq();
}

/*
================
Initialize_Replay

Sets up the course and player for a replay. Set EndingFlag first for the replay behind the credits
================
*/
void Initialize_Replay(adr)
void **adr;
{
    if (gSprMenuLoaded) {
        Res_PureUnloadAll(gpMenu);
        Res_PureUnloadAll(gpMLang);
        Ps2_UnloadTitles();
        gSprMenuLoaded = 0;

        Res_PureLoad(gpMotData, "motDC.bin", NULL);
        ps2_MotDC0Construct(gpMotData);
    }
    Rdr_AANoClearEnable(0);
    ResetLight();
    LightEffect(0);

    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);

    if (MainMode == 0) {
        initPlayerADV(0);
    } else {
        initPlayer(0);
    }
    Init_Standard();
    init_GameSystem(0);
    InitColliObj(CarType);

    switch (CourseMode) {
    case COURSE_ID_COURSE4:
    default:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(70);
        break;
    case COURSE_ID_DC3:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(50);
        break;
    case COURSE_ID_DCM:
        if (MiniGame_No != BOX_ATTACK) {
            InitCollision(MiniGame_No);
            PutCourse_Init(CourseMode);
        } else {
            InitCollision(CourseMode);
            PutCourse_Init(CourseMode);
        }
        break;
    }

    init_CarMain();
    initCamera(0);
    init_KyakuMain();
    InitSetObject();
    InitHelicopter();
    Act_Init();

    entryCarPut(0);
    trafficControl(0);

    if (EndingFlag == 1) {
        Drv_StartAction(DRV_START, 0, 0);
    }
    if (MainMode == 1 && EndingFlag == 0) {
        Car_Data[0].action = 1;
    }

    if (MainMode == 0 || EndingFlag == 1) {
        GoiTool(0);
    }
    Init_Fog();
    mode_timer = 0;
}

/*
================
Initialize_Replay_Part

Starts another part of the replay with the same player and a fresh demonstration camera
================
*/
void Initialize_Replay_Part(void **adr)
{
    ResetLight();
    LightEffect(0);

    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();
    extRandomSeed(12345);

    Init_Standard();
    init_GameSystem(0);
    InitColliObj(CarType);

    switch (CourseMode) {
    case COURSE_ID_COURSE4:
    default:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(70);
        break;
    case COURSE_ID_DC3:
        InitCollision(CourseMode);
        PutCourse_Init(CourseMode);
        nd_peopleInitialize(50);
        break;
    case COURSE_ID_DCM:
        if (MiniGame_No != BOX_ATTACK) {
            InitCollision(MiniGame_No);
            PutCourse_Init(CourseMode);
        } else {
            InitCollision(CourseMode);
            PutCourse_Init(CourseMode);
        }
        break;
    }

    init_CarMain();
    InitAdvCamera();
    init_KyakuMain();
    InitSetObject();
    InitHelicopter();
    Act_Init();

    entryCarPut(0);
    trafficControl(0);

    Drv_StartAction(DRV_DEFAULT, 0, 0);
    Car_Data[0].action = 1;
    Init_Fog();
}

static int *CarModel[] = {
    ((int *) 2),                                            // CZ_CADI.shp
    ((int *) 24),                                           // CZ_IMPALA.shp
    ((int *) 44),                                           // CZ_MUST.shp
    ((int *) 30)                                            // CZ_MERCURY.shp
};

/*
================
exec_loop_Replay

Runs one frame of the replay. When playback stops, the camera still moves around the stationary taxi
================
*/
void exec_loop_Replay(adr)
void **adr;
{
    ExecAdvCamera();
    execCamera(0);
    Exec_Fog();

    if (MainMode == 0) {
        execPlayerADV(0);
    } else {
        execPlayer(0);
    }

    if (replay(REPLAY_MODE) != REPLAY_PLAY_STOP) {
        exec_CarMain();
        if (!getKyakuOffFlag()) {
            exec_KyakuMain();
        }

        ExecSetObject();
        ExecKyakuArea();
        if (CourseMode == COURSE_ID_COURSE4) {
            ExecHelicopter();
        }
        Act_Execute();
    } else {
        {
            CAR_DATA *cd = &Car_Data[0];

            nlPushUnitMatrix();
            nlTranslateV(&cd->pd.pos);
            nlRotateAY(cd->pd.ang.y);
            nlRotateAX(cd->pd.ang.x);
            nlRotateAZ(cd->pd.ang.z);
            nlPushMatrix(NULL);
            nlRotateAX(cd->body_bias.ang.x);
            nlRotateAZ(cd->body_bias.ang.z);
            nlTranslate(0.0f, -2.5f, 0.0f);
            nlGetMatrix(&cd->body_mat);
            nlObjPutUseViewMatrix(CarModel[CarType]);
            nlPopMatrix(1);
            nlPopMatrix(1);
        }
        {
            KYAKU_TBL *psgr;
            NLpoint3 p;
            int i;

            psgr = kyaku_tbl1;
            for (i = 0; i < 246; i++) {
                p = psgr->posA;
                p.y = GetCollision2D(&p, 0.0f)->t;
                nlPushMatrix(NULL);
                nlTranslateV(&p);
                nlRotateAY(Cam_Angle.y);
                nlObjPutUseViewMatrix((int *) 1454);        // YH_pplMC_p.shp
                nlPopMatrix(1);

                p = kousya_tbl1[psgr->pos_numB[0]].pos;
                p.y = GetCollision2D(&p, 0.0f)->t;
                nlPushMatrix(NULL);
                nlTranslateV(&p);
                nlRotateAY(Cam_Angle.y);
                nlObjPutUseViewMatrix((int *) 1455);        // YH_pplMD_p.shp
                nlPopMatrix(1);
                psgr++;
            }
        }
    }

    entryCarPut(1);
    if (replay(REPLAY_MODE) != REPLAY_PLAY_STOP) {
        trafficControl(1);
    }
    if (replay(REPLAY_MODE) != REPLAY_PLAY_STOP) {
        nd_peopleConstruct();
    }
    if (replay(REPLAY_MODE) != REPLAY_PLAY_STOP) {
        nlExecuteEvent();
        ExecColliObj();
    }
    PutCourse();
    GoiTool(1);
}

/*
================
init_Ending

Starts the credits over a replay of the drive with motion blur
================
*/
static void init_Ending(void **adr)
{
    Rdr_AANoClearEnable(0);
    Sound_Init();
    gdc_StopStreamSongAll();
    nlSetBackColor(0, 0, 0);

    EndingFlag = 1;
    replayChangeControl(REPLAY_TYPE_INIT_ADV);
    Initialize_Replay();                                    // BUG: the argument adr is missing

    setReplayType(REPLAY_TYPE_ENDING);
    SetAdvCamera(&Cam_Pos, 1);
    MotionBlurOn();

    MotionBlurOn();
    SetMotionBlurStrength(0.5f);
    SetMotionBlurColor(0.9f, 0.8f, 0.5f);
    InitEndRoll();

    SubMode++;
    mode_timer = 0;
}

/*
================
exec_Ending

Draws the credits over the replay. The credits keep rolling even when the replay skips a frame
================
*/
static void exec_Ending(void **adr)
{
    mode_timer++;

    if (!replayChangeControl(REPLAY_TYPE_ENDING)) {
        exec_loop_Replay();                                 // BUG: the argument adr is missing
    }

    ExecEndRoll();
}

// Each pair starts a mode and runs it on the following frames
static void *const G_EventTable[] = {
    Initialize,        exec_loop,
    init_Over,         exec_Over,
    init_Select,       exec_Select,
    Initialize_Replay, exec_loop_Replay,
    init_Result,       exec_Result,
    init_DCResult,     exec_DCResult,
    init_Ending,       exec_Ending,
    InitNameEntry,     ExecNameEntry
};

/*
================
Game

Runs one frame while MainMode is 1, from driver selection through name entry
================
*/
void Game(void)
{
    void (*func)();

    func = G_EventTable[SubMode % 16];
    if (!func) {
        SubMode = 0;
    } else {
        (*func)();
    }
}
