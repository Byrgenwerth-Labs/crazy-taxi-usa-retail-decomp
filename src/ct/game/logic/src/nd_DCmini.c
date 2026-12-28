// nd_DCmini.c -- the Crazy Box challenges, their rules and the results on screen

#include "common.h"
#include "nlvect.h"

static void Init_Mini_Sprite(void);
static void Init_miniMenu(void);
static void MN_Car_Data_Set(void);
static void End_JumpDistance(void);
static void Put_ReadySet(void);
static void Put_RGo(void);
static void Put_JumpDistance(void);
static void Put_Excellent(void);
static void Put_Fault(void);
static void The_Rule_of_SKI(void);
static void The_Rule_of_CRAZY_DRIFT(void);
static void The_Rule_of_BEACHFLAG(void);
static void The_Rule_of_BOWLING(void);
static void Put_Remain_Pins(void);
static void Break_Pin_Check(void);
static void Pass_Pin_Check(void);
static void Break_Check(void);
static void Start_Strike(void);
static void Put_Strike(void);
static void Start_Remain_Pin(void);
static void Put_Remain_Pin(void);
static void The_Rule_of_1PASSENGER(void);
static void The_Rule_of_5CIRCLE(void);
static void The_Rule_of_AnyPASSENGERS(int pass);
static void Put_Pole_Option(void);
static void Put_PoleMarriageKiss(void);
static void The_Rule_of_HARD_CRANK(void);
static void Put_Stop_Area(void);
static void Put_Stop_Area2(void);
static void StopArea_Arrow(void);
static void Put_Remain_Customers(void);
static void Put_Remain_Customers_Icon(void);
static void The_Rule_of_CRAZY_THRU(void);
static void Exec_Special(void);
static void Start_MiniGame_Result(void);
static void End_MiniGame_Result(void);
static void Put_MiniGame_Result(void);
static void Put_MiniGame_Result_Swing(void);

const int MiniGame_TimeTbl[16] = { 100, 20, 45, 30, 30, 35, 40, 25, 70, 45, 70, 40, 90, 25, 100, 240 };
const MINIGAME MiniGame_StartPosTbl[16] = {
    { { 0.0f, 5650.0f, -2900.0f }, 0 },
    { { 0.0f, 0.0f, -1600.0f }, 32768 },
    { { 0.0f, 0.0f, 0.0f }, 0 },
    { { 0.0f, 0.0f, -4501.22f }, 0 },
    { { 0.0f, 0.0f, -1700.0f }, 0 },
    { { 900.0f, 400.0f, -1650.0f }, 49152 },
    { { -4300.0f, 200.0f, -1500.0f }, 16384 },
    { { 0.0f, 50.0f, -2400.0f }, 0 },
    { { 36.1f, 32.0f, 816.2f }, 32768 },
    { { 5000.0f, 0.0f, -2600.0f }, 0 },
    { { 0.0f, 0.0f, 0.0f }, 7168 },
    { { 0.0f, 50.0f, -2400.0f }, 0 },
    { { 20.0f, 0.0f, -5080.0f }, 49152 },
    { { 650.0f, -75.0f, 1000.0f }, 32768 },
    { { 0.0f, 0.0f, 1000.0f }, 0 },
    { { -380.8f, 1500.0f, 1796.6f }, 16207 }
};
static const float Sea_Table[] = { 0.0f };
NLpoint3 YorimichiPos[7] = {
    { 1.0f, 50.0f, -915.5f },
    { -1688.0f, 50.0f, -979.2f },
    { -1579.0f, 50.0f, 488.6f },
    { 523.7f, 50.0f, 577.0f },
    { -571.6f, 50.0f, 1781.1f },
    { 821.1f, 50.0f, 2077.4f },
    { -217.5f, 50.0f, 2003.1f }
};
NLpoint3 PolePos[8] = {
    { 1300.0f, 0.0f, 1300.0f },
    { 0.0f, 0.0f, 2600.0f },
    { 1360.0f, 0.0f, 3983.0f },
    { -400.0f, 0.0f, 4700.0f },
    { -400.0f, 0.0f, 6600.0f },
    { 3200.0f, 0.0f, 6650.0f },
    { 1400.0f, 0.0f, 6800.0f },
    { 1400.0f, 0.0f, 8700.0f }
};
NLpoint3 PartyPos = { -57.4f, 50.0f, 9342.7f };
NLpoint3 ParkPos[3] = {
    { -521.8f, 0.0f, -415.6f },
    { -530.4f, 70.0f, 379.3f },
    { 558.5f, 140.0f, 353.5f }
};
static int BoxRemainCustomers2[] = { 51, 47, 46, 63, 62, 43, 42, 41, 40, 39, 38 };
static NLpoint3 island_circle_pos = { 0.0f, 2.0f, 1620.0f };
static int J_Distance = 0;
NLpoint3 FlagPos = { 0.0f, 0.0f, 900.0f };
static float fdummy = 0.0f;
NLsprarg spr_MNG;
int MiniGame_Score;
int Remain_Customers;
int *MiniGame_Global_Score;
int MiniGameV_Global_Score;
int MiniGameV_Global_Inter;
int StopAreaNum;
int Rideoff_Pass;
int Timer_Stop_Flag;
int RideStuff[5];
int fault_flag;
static int After_Mini_Select;
static int After_Select_Wait;
static int Rideoff_Customer;
static Uint16 minispr_flag;
static int Fault_Pass_Flag;
static int Excel_Pass_Flag;
static int Excell_Time;
static int Fault_Time;
static Uint16 MiniRes_Swing_Ang_y;
static int MiniRes_Swing_Flag;
static float MiniRes_Swing_Amp;
static float MiniRes_Swing_Z;
static int MiniRes_Time;
static int pin_pos;
static int remain_pin;
static int break_attack;
int PutStrikeTimer;
int PutRemainPinTimer;
static int Remain_Customers_Disp_Time;
static float *J_Dist_Addr;
static int car_ski_status;
static int Island_Take_On;
static Uint32 island_circle[42];
static Float minigame_distance;
static int JumpDistanceTimer;
static int Num_Rideon_Passengers;
static int PartyRemainWaitTime;
static int party_icon;
static int Icon_Flash_Time;
static int Arrow_Point;
static int RSGtimer;
static int ReadySetGo_Frame;
static float ReadySet_Pos_x;
static float RGo_Pos_x;
static int RGo_Time;
static float RGo_zm;
static float RGo_trnsl;
static int goal_check;
static int goal_area;
static Uint16 Kiss_Angle_Y;
static int pause_DJm;
NLsprarg spr_Window[3];
static int w_counter[3];
static float w_zmx[3];
static float w_zmy[3];
NLpoint3 cp;
static int Fault_Status;
static int PMotionFrameYF;
static Uint16 YF_Angle_Y;
static int MN_Time_MM;
static int MN_Time_SS;
static int MN_Time_MS;
static int MN_Time;
static int CheckPointResult;
static int Put_Result_Mv_X;
static int minigame_ranking;

/*
================
Init_DCmini

Prepares a fresh attempt at the Crazy Box challenge selected by MiniGame_No.
The challenge determines where the taxi starts and how many passengers it must deliver
================
*/
void Init_DCmini(void)
{
    int i;

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    Init_Mini_Sprite();
    Init_Window_Sprite(4);
    Init_miniMenu();
    fault_flag = 0;
    After_Mini_Select = 0;
    After_Select_Wait = 30;
    MiniGame_Score = 0;
    MiniGameV_Global_Score = 0;
    MiniGameV_Global_Inter = 0;
    MiniGame_Global_Score = &MiniGameV_Global_Score;

    Rideoff_Customer = 999;
    Icon_Flash_Time = 180;

    MiniRes_Swing_Ang_y = 0;
    MiniRes_Swing_Flag = 1;
    MiniRes_Swing_Amp = 0.5f;
    MiniRes_Swing_Z = 0.0f;
    MiniRes_Time = 0;
    Timer_Stop_Flag = 0;

    if (MiniGame_No == BOX_POLE) {
        Rideoff_Pass = 8;
    } else if (MiniGame_No == BOX_RUSH) {
        Rideoff_Pass = 5;
    } else if (MiniGame_No == BOX_JAM) {
        Rideoff_Pass = 3;
    } else if (MiniGame_No == BOX_PARTY || MiniGame_No == BOX_ZIGZAG_2) {
        Rideoff_Pass = 7;
    } else {
        Rideoff_Pass = 1;
    }

    minispr_flag = 0;
    J_Dist_Addr = &fdummy;

    RSGtimer = 290;
    ReadySetGo_Frame = 0;
    ReadySet_Pos_x = -320.0f;
    RGo_Pos_x = 320.0f;
    RGo_Time = 0;
    RGo_zm = 1.0f;
    RGo_trnsl = 1.0f;

    if (MiniGame_No == BOX_BOWLING) {
        PutRemainPinTimer = 120;
        PutStrikeTimer = 120;
        ResetPinFlag();
        pin_pos = -1;
        remain_pin = 70;
        break_attack = 0;
    }
    StopAreaNum = 0;

    switch (MiniGame_No) {
    case BOX_POLE:
        Remain_Customers = 8;
        InitArrow(&PolePos[0]);
        Remain_Customers_Disp_Time = 120;
        Kiss_Angle_Y = 0xC000;
        break;
    case BOX_ZIGZAG_2:
    case BOX_PARTY:
        Remain_Customers = 7;
        if (MiniGame_No == BOX_ZIGZAG_2) {
            InitArrow(&YorimichiPos[0]);
        } else {
            InitArrow(&PartyPos);
        }
        ResetPinFlag();
        Remain_Customers_Disp_Time = 120;
        party_icon = 0;
        break;
    case BOX_RUSH:
        Remain_Customers = 5;
        Remain_Customers_Disp_Time = 120;
        for (i = 0; i < 5; i++) {
            RideStuff[i] = 0;
        }
        Proposal_Initialize();
        break;
    case BOX_JAM:
        Remain_Customers = 3;
        Remain_Customers_Disp_Time = 120;
        break;
    case BOX_FLAG:
        InitArrow(&FlagPos);
        ResetBreakBeachFlag();
        break;
    case BOX_PARKING:
        Arrow_Point = 0;
        break;
    }

    if (MiniGame_No == BOX_JUMP || MiniGame_No == 20) {
        End_JumpDistance();
        minigame_distance = 0.0f;
        Start_JumpDistance(&minigame_distance);
        car_ski_status = 0;
        if (MiniGame_No == 20) {
            MakeKyakuTakeArea(island_circle, &island_circle_pos, 250.0f, 0);
            Island_Take_On = 0;
        }
    }
    if (MiniGame_No == BOX_BALLOONS) {
        Init_Balloon();
    }
    if (MiniGame_No == BOX_PARTY) {
        Num_Rideon_Passengers = 0;
        PartyRemainWaitTime = -1;
    }

    Fault_Pass_Flag = 0;
    Excel_Pass_Flag = 0;
    Excell_Time = 0;
    Fault_Time = 0;
    Max_Combo = 0;

    if (MiniGame_No == BOX_ATTACK) {
        goal_check = 0;
        goal_area = 0;
    }

    ReverseMode = 0;
    NoEro_Mode = 0;
    NoArrow_Mode = 0;
    pause_DJm = 0;
}

/*
================
Init_Mini_Sprite

Centers the sprite used for Crazy Box messages and restores its full size
================
*/
static void Init_Mini_Sprite(void)
{
    spr_MNG.x = 320.0f;
    spr_MNG.y = 240.0f;
    spr_MNG.z = 0.2f;
    spr_MNG.zm_x = 1.0f;
    spr_MNG.zm_y = 1.0f;
    spr_MNG.u0 = 0.0f;
    spr_MNG.v0 = 0.0f;
    spr_MNG.u1 = 1.0f;
    spr_MNG.v1 = 1.0f;
    spr_MNG.ang = 0;
    spr_MNG.attr = 0x200A;
    spr_MNG.trnsl = 1.0f;
    spr_MNG.listType = 2;
}

/*
================
Init_Window_Sprite

Resets a window before it opens. Windows are numbered 1 to 3 and 4 resets all three
================
*/
void Init_Window_Sprite(int no)
{
    int i;
    int m;
    int n;

    if (no == 4) {
        m = 0;
        n = 3;
    } else {
        m = no - 1;
        n = no;
    }

    for (i = m; i < n; i++) {
        spr_Window[i].x = 320.0f;
        spr_Window[i].y = 240.0f;
        spr_Window[i].z = 0.2f;
        spr_Window[i].zm_x = 1.0f;
        spr_Window[i].zm_y = 1.0f;
        spr_Window[i].u0 = 0.0f;
        spr_Window[i].v0 = 0.0f;
        spr_Window[i].u1 = 1.0f;
        spr_Window[i].v1 = 1.0f;
        spr_Window[i].ang = 0;
        spr_Window[i].attr = 0xA;
        spr_Window[i].trnsl = 1.0f;
        spr_Window[i].listType = 2;
        w_counter[i] = 0;
        w_zmx[i] = 0.0f;
        w_zmy[i] = 0.0f;
    }
}

/*
================
Init_miniMenu

Places the taxi at the start of the selected challenge
================
*/
static void Init_miniMenu(void)
{
    MN_Car_Data_Set();
}

/*
================
MN_Car_Data_Set

Sets the taxi's starting position and heading. Its previous position is the same
so the move to the start adds no distance
================
*/
static void MN_Car_Data_Set(void)
{
    CAR_DATA *cd;

    cd = &Car_Data[0];
    cd->pd.pos = MiniGame_StartPosTbl[MiniGame_No].pos;
    cd->pd.ang.y = MiniGame_StartPosTbl[MiniGame_No].ang_y;
    cd->old_pd.pos = cd->pd.pos;
    cp = MiniGame_StartPosTbl[MiniGame_No].pos;
}

int Sound_Selector = 0;

/*
================
Exec_DCmini

Runs one frame of the selected challenge and shows its messages and results.
The record time stops changing once the player succeeds or fails
================
*/
void Exec_DCmini(void)
{
    switch (MiniGame_No) {
    case BOX_JUMP:
        The_Rule_of_SKI();
        break;
    case BOX_DRIFT:
        The_Rule_of_CRAZY_DRIFT();
        break;
    case BOX_RUSH:
        The_Rule_of_5CIRCLE();
        break;
    case BOX_THROUGH:
        The_Rule_of_CRAZY_THRU();
        break;
    case BOX_FLAG:
        The_Rule_of_BEACHFLAG();
        break;
    case BOX_ZIGZAG:
    case BOX_ZIGZAG_2:
    case 17:
        The_Rule_of_HARD_CRANK();
        break;
    case BOX_BALLOONS:
        Const_Balloon();
        break;
    case BOX_JAM:
    case BOX_POLE:
    case BOX_PARTY:
    case 18:
        The_Rule_of_AnyPASSENGERS(Rideoff_Pass);
        break;
    case BOX_BOWLING:
        The_Rule_of_BOWLING();
        break;
    case BOX_ATTACK:
        Exec_Special();
        // fall through
    case BOX_TURN:
    case BOX_BOUND:
    case BOX_PARKING:
        The_Rule_of_1PASSENGER();
        break;
    default:
        The_Rule_of_1PASSENGER();
        break;
    }

    if (minispr_flag & 0x4) {
        Put_JumpDistance();
    }
    if (minispr_flag & 0x10) {
        Put_Excellent();
    }
    if (minispr_flag & 0x20) {
        Put_Fault();
    }
    if (minispr_flag & 0x40) {
        Put_MiniGame_Result();
    }
    if (minispr_flag & 0x100) {
        Put_PoleMarriageKiss();
    }

    if (GSystem.flag == 1) {
        if (MiniGameV_Global_Inter < MiniGame_TimeTbl[MiniGame_No] * 60) {
            if (Timer_Stop_Flag == 0) {
                MiniGameV_Global_Inter = MiniGame_TimeTbl[MiniGame_No] * 60 - GSystem.GameTime;
            }
        }
    }

    if (Excel_Pass_Flag == 0 && Fault_Pass_Flag == 0) {
        if (MiniGame_No != BOX_JUMP && MiniGame_No != 20) {
            Set_Record_Time();
        }
    }
    if (!PauseDC) {
        pause_DJm = 0;
    } else if (!pause_DJm) {
        gdc_StopStreamVoice(0);
        pause_DJm = 1;
    }
}

/*
================
Start_JumpDistance

Starts showing the jump distance. The caller keeps *jump up to date while it is on screen
================
*/
void Start_JumpDistance(float *jump)
{
    JumpDistanceTimer = 0;
    J_Dist_Addr = jump;
    J_Distance = (int) *jump;
    minispr_flag |= 0x4;
}

/*
================
End_JumpDistance

Hides the jump distance and clears the displayed value
================
*/
static void End_JumpDistance(void)
{
    J_Distance = 0;
    minispr_flag &= ~0x4;
}

/*
================
Start_Excellent

Shows "Excellent" and stops the clock if the challenge has no result yet
================
*/
void Start_Excellent(void)
{
    if (Excel_Pass_Flag == 0 && Fault_Pass_Flag == 0) {
        minispr_flag |= 0x10;
        Excel_Pass_Flag = 1;
        Judgement = 2;
        Excell_Time = 0;
        if (GSystem.GameTime > 0) {
            Timer_Stop_Flag = 1;
        }
        gdc_StopStreamVoice(0);
    }
}

/*
================
End_Excellent

Hides "Excellent" and ends the attempt
================
*/
static void End_Excellent(void)
{
    minispr_flag &= ~0x10;
    SubMode = 2;
}

/*
================
Start_Fault

Shows the failure message and stops the clock if the challenge has no result yet.
Later calls update the reason for failure without restarting the message
================
*/
void Start_Fault(int status)
{
    if (Fault_Pass_Flag == 0 && Excel_Pass_Flag == 0) {
        minispr_flag |= 0x20;
        Fault_Pass_Flag = 1;
        Fault_Time = 0;
        if (GSystem.GameTime > 0) {
            Timer_Stop_Flag = 1;
        }
        gdc_StopStreamVoice(0);
    }
    Fault_Status = status;
}

/*
================
End_Fault

guess: Asks the player whether to try the challenge again
================
*/
static void End_Fault(void)
{
    callTryAgain();
}

static VOICEENTRY DJ_Readygo1[] = {
    { 610, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Readygo2[] = {
    { 600, 0, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Put_ReadySetGo

Advances the start sequence once per call while tim is between 1 and 260.
The announcer calls "Ready, Set" on the first frame and "Go" on frame 141
================
*/
void Put_ReadySetGo(int tim)
{
    if (tim > 0 && tim <= 260) {
        ReadySetGo_Frame++;
        spr_MNG.attr = 0x200A;

        if (ReadySetGo_Frame == 1) {
            Voice_ShutUp(0);
            Voice_Request(DJ_Readygo1, 0, 127, 0);
        }
        if (ReadySetGo_Frame <= 140) {
            Put_ReadySet();
        } else if (ReadySetGo_Frame > 140 && ReadySetGo_Frame <= 180) {
            if (ReadySetGo_Frame == 141) {
                RGo_trnsl = 1.0f;
                Voice_ShutUp(0);
                Voice_Request(DJ_Readygo2, 0, 127, 0);
            }
            Put_RGo();
        }
    }
}

/*
================
Put_ReadySet

Slides two copies of "Ready, Set" in from opposite sides. They become opaque
as they meet in the middle of the screen
================
*/
static void Put_ReadySet(void)
{
    float trnsl_bk;

    trnsl_bk = spr_MNG.trnsl;
    spr_MNG.trnsl = RGo_trnsl;
    nlObjPutSetFadeColor(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);

    HomingPosX(0.1f, 0.0f, &ReadySet_Pos_x);
    ReadySet_Pos_x = (int) ReadySet_Pos_x;
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    if (ReadySet_Pos_x >= -6.0f) {
        spr_MNG.trnsl = 1.0f;
    } else {
        spr_MNG.trnsl = 0.5f;
    }
    spr_MNG.ang = 0;
    nd_SprPut(&spr_MNG, txn_ST_boxstart_ready, ReadySet_Pos_x + 320.0f, 240.0f);
    nd_SprPut(&spr_MNG, txn_ST_boxstart_ready, 320.0f - ReadySet_Pos_x, 240.0f);

    ResetFadeColor();
    RGo_trnsl = spr_MNG.trnsl;
    spr_MNG.trnsl = trnsl_bk;
}

/*
================
Put_RGo

Enlarges "Go" as it fades away. Other messages keep their size and opacity
================
*/
static void Put_RGo(void)
{
    float trnsl_bk;
    float zm_bk_x;
    float zm_bk_y;

    trnsl_bk = spr_MNG.trnsl;
    zm_bk_x = spr_MNG.zm_x;
    zm_bk_y = spr_MNG.zm_y;
    spr_MNG.zm_x = RGo_zm;
    spr_MNG.zm_x += 0.1;
    spr_MNG.trnsl = RGo_trnsl;
    spr_MNG.zm_y = spr_MNG.zm_x;
    RGo_Time = (RGo_Time + 1) % 30;
    nlObjPutSetFadeColor(254.0 / 255.0, 73.0 / 255.0, 0.0f);

    spr_MNG.ang = 0;
    if (spr_MNG.trnsl > 0.0f) {
        spr_MNG.trnsl -= 0.02;
    }
    nd_SprPut(&spr_MNG, txn_ST_Start_G, RGo_Pos_x, 240.0f);

    ResetFadeColor();
    RGo_zm = spr_MNG.zm_x;
    RGo_trnsl = spr_MNG.trnsl;
    spr_MNG.trnsl = trnsl_bk;
    spr_MNG.zm_x = zm_bk_x;
    spr_MNG.zm_y = zm_bk_y;
}

/*
================
Put_JumpDistance

Shows the distance to two decimal places when the taxi is in the jump area. It is called yards in English and meters in the other languages, and
the number is the same. In Crazy Jump all of it turns cyan at 150
================
*/
static void Put_JumpDistance(void)
{
    int t_tbl[5] = { 0 };
    int dist = 0;
    CAR_DATA *cd;

    cd = &Car_Data[0];
    pfSetFont(0);
    pfColor(0xFFFFAA00, 0xFFFFFFFF, 0xFFFFAA00, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    if (MiniGame_No == BOX_JUMP) {
        nlObjPutSetFadeColor(0.0f, 0.8f, 0.4f);
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
        nd_SprPut(&spr_MNG, txn_ST_box_your, 523.0f, 80.0f);
        ResetFadeColor();
    } else {
        nlObjPutSetFadeColor(1.0f, 0.5f, 0.9f);
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
        nd_SprPut(&spr_MNG, txn_ST_box_topin, 555.0f, 83.0f);
        ResetFadeColor();
    }

    J_Distance = (int) (*J_Dist_Addr * 100.0f);
    dist = J_Distance;

    // Only the display is limited to 999.99
    if (dist < 0) {
        dist = 0;
    }
    if (dist > 99999) {
        dist = 99999;
    }
    t_tbl[4] = dist / 10000;
    t_tbl[3] = dist / 1000 % 10;
    t_tbl[2] = dist / 100 % 10;
    t_tbl[1] = dist / 10 % 10;
    t_tbl[0] = (dist - t_tbl[4] * 10000) % 10;

    if (MiniGame_No == BOX_JUMP && *J_Dist_Addr >= 150.0) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    } else {
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    }
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    if (NowLanguage == _LANG_ENGLISH) {
        pfSetFont(0);
        pfLocate(590.0f, 100.0f);
        if (MiniGame_No == BOX_JUMP && *J_Dist_Addr >= 150.0) {
            pfColor(0xFF00FFFF, 0xFF00FFFF, 0xFF00FFFF, 0xFF00FFFF);
        } else {
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        }
        pfSize(1.0f, 1.0f);
        pfPuts("yd");
    } else {
        nd_SprPut(&spr_MNG, txn_ST_box_m, 601.0f, 108.0f);
    }

    spr_MNG.y = 102.0f;
    spr_MNG.trnsl = 1.0f;
    spr_MNG.ang = 0;
    spr_MNG.attr = 0x200A;

    // Outside the jump area only Crazy Jump shows a placeholder in the hundreds place
    spr_MNG.x = 464.0f;
    if ((MiniGame_No == BOX_JUMP && cd->pd.pos.y > -5100.0)
            || (MiniGame_No == 20 && cd->pd.pos.z >= 1350.0 && cd->pd.pos.z <= 1950.0)) {
        spr_MNG.sprno = txn_ST_R_TE_0 + t_tbl[4];
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
        if (t_tbl[4] != 0) {
            nlSprPut(&spr_MNG);
        }
    } else {
        if (MiniGame_No == BOX_JUMP) {
            spr_MNG.sprno = txn_ST_R_TE_minus;
            nlSprPut(&spr_MNG);
        }
    }

    spr_MNG.x = 488.0f;
    if ((MiniGame_No == BOX_JUMP && cd->pd.pos.y > -5100.0)
            || (MiniGame_No == 20 && cd->pd.pos.z >= 1350.0 && cd->pd.pos.z <= 1950.0)) {
        spr_MNG.sprno = txn_ST_R_TE_0 + t_tbl[3];
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
        if (t_tbl[3] != 0 || t_tbl[4] != 0) {
            nlSprPut(&spr_MNG);
        }
    } else {
        spr_MNG.sprno = txn_ST_R_TE_minus;
        nlSprPut(&spr_MNG);
    }

    if ((MiniGame_No == BOX_JUMP && cd->pd.pos.y > -5100.0)
            || (MiniGame_No == 20 && cd->pd.pos.z >= 1350.0 && cd->pd.pos.z <= 1950.0)) {
        spr_MNG.sprno = txn_ST_R_TE_0 + t_tbl[2];
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    } else {
        spr_MNG.sprno = txn_ST_R_TE_minus;
    }
    spr_MNG.x = 512.0f;
    nlSprPut(&spr_MNG);

    spr_MNG.sprno = txn_ST_R_TE_dot;
    spr_MNG.x = 532.0f;
    spr_MNG.y += 16.0f;
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nlSprPut(&spr_MNG);
    spr_MNG.y -= 16.0f;

    if ((MiniGame_No == BOX_JUMP && cd->pd.pos.y > -5100.0)
            || (MiniGame_No == 20 && cd->pd.pos.z >= 1350.0 && cd->pd.pos.z <= 1950.0)) {
        spr_MNG.sprno = txn_ST_R_TE_0 + t_tbl[1];
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    } else {
        spr_MNG.sprno = txn_ST_R_TE_minus;
    }
    spr_MNG.x = 548.0f;
    nlSprPut(&spr_MNG);

    if ((MiniGame_No == BOX_JUMP && cd->pd.pos.y > -5100.0)
            || (MiniGame_No == 20 && cd->pd.pos.z >= 1350.0 && cd->pd.pos.z <= 1950.0)) {
        spr_MNG.sprno = txn_ST_R_TE_0 + t_tbl[0];
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    } else {
        spr_MNG.sprno = txn_ST_R_TE_minus;
    }
    spr_MNG.x = 572.0f;
    nlSprPut(&spr_MNG);
    ResetFadeColor();
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
}

/*
================
Put_Excellent

Starts the results on the first frame of "Excellent" and ends the attempt on frame 210
================
*/
static void Put_Excellent(void)
{
    if (Excell_Time == 0) {
        Start_MiniGame_Result();
    }
    if (++Excell_Time >= 210) {
        End_MiniGame_Result();
        End_Excellent();
    }
}

/*
================
Put_Fault

Shows the failure message and lets the announcer say what went wrong.
After three seconds the player can try again
================
*/
static void Put_Fault(void)
{
    if (++Fault_Time >= 180) {
        End_Fault();
    }

    Put_MiniGame_Result_Swing();

    spr_MNG.sprno = txn_ST_box_result_fa;
    spr_MNG.attr = 0xA;
    spr_MNG.x = 320.0f;
    spr_MNG.y = 88.0f;
    spr_MNG.zm_y = spr_MNG.zm_x = MiniRes_Swing_Z + 1.0;
    nlSprPut(&spr_MNG);
    spr_MNG.attr = 0x200A;

    if (Fault_Time == 20) {
        switch (Fault_Status) {
        case 0:
            Start_CrazyBox_Voice(9);
            break;
        case 1:                                             // Time runs out
            Start_CrazyBox_Voice(10);
            break;
        case 2:                                             // Into the sea
            Start_CrazyBox_Voice(11);
            break;
        case 3:                                             // Into the valley
            Start_CrazyBox_Voice(12);
            break;
        }
    }

    if ((MiniGame_No == BOX_ZIGZAG || MiniGame_No == BOX_ZIGZAG_2 || MiniGame_No == BOX_TURN
            || MiniGame_No == BOX_BOUND || MiniGame_No == BOX_PARTY) && Fault_Time == 30) {
        VR_mode = 8;
    }
}

/*
================
Set_Record_Time

Converts elapsed frames to a Crazy Box score. The last four digits give
seconds and hundredths, and the digits before them give minutes
================
*/
void Set_Record_Time(void)
{
    int _MM;                                                // our name
    int _SS;

    // nlRoundUp adds a hundredth even when the frame falls on a whole second
    _SS = nlRoundUp((float) MiniGameV_Global_Inter * (100.0 / 60.0));
    _MM = _SS / 6000;
    _SS -= _MM * 6000;
    MiniGameV_Global_Score = _MM * 10000 + _SS;
}

/*
================
The_Rule_of_SKI

Measures the jump from the end of the ramp until the taxi lands on the road.
Crazy Jump is cleared from 150 on, which are called yards in English and meters in the other languages
================
*/
static void The_Rule_of_SKI(void)
{
    CAR_TIRE *ct;
    CAR_DATA *cd;

    cd = &Car_Data[0];
    ct = cd->ct;

    nlObjPutSetFadeColor(1.0f, 0.7f, 0.0f);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nd_SprPut(&spr_MNG, txn_ST_box_kpoint1, 523.0f, 57.0f);
    if (NowLanguage == _LANG_ENGLISH) {
        // without the "m" at the end of the picture
        spr_MNG.u1 = spr_MNG.zm_x = 0.6f;
        nd_SprPut(&spr_MNG, txn_ST_box_150m, 570.0f, 50.0f);
        pfSetFont(0);
        pfLocate(590.0f, 42.0f);
        pfColor(0xFFFFAA00, 0xFFFFAA00, 0xFFFFAA00, 0xFFFFAA00);
        pfSize(1.0f, 1.0f);
        pfPuts("yd");
    } else {
        nd_SprPut(&spr_MNG, txn_ST_box_150m, 580.0f, 50.0f);
    }
    spr_MNG.u1 = spr_MNG.zm_x = 1.0f;
    ResetFadeColor();

    // Only a landing beyond the lip of the ramp counts
    if (cd->pd.pos.z >= 0.0f && car_ski_status == 0) {
        car_ski_status = 1;
    }
    if (car_ski_status < 2) {
        minigame_distance = cd->pd.pos.z * 0.1;
    }
    if (ct->flag == COL_SFC_ROAD && car_ski_status == 1) {
        car_ski_status = 2;
    }

    if (cd->pd.pos.y <= 0.0f && car_ski_status < 2) {
        if (!fault_flag) {
            Start_Fault(0);
            fault_flag = 1;
        }
    }

    if (car_ski_status == 2) {
        MiniGameV_Global_Score = (int) (minigame_distance * 100.0f);
        car_ski_status = 3;
    }
    if (GSystem.GameTime == 0 && !fault_flag) {
        Start_Fault(1);
        fault_flag = 1;
        Car_Data[0].action = 0;
        return;
    }

    if (car_ski_status == 3 && !fault_flag) {
        if (minigame_distance >= 150.0) {
            Start_Excellent();
        } else {
            Start_Fault(0);
        }
        fault_flag = 1;
    }
}

/*
================
The_Rule_of_CRAZY_DRIFT

Shows the longest drift combo so far. When time runs out, a combo of 15 or
more wins and counts as the score
================
*/
static void The_Rule_of_CRAZY_DRIFT(void)
{
    nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nd_SprPut(&spr_MNG, txn_ST_R_TE_1, 483.0f, 55.0f);
    nd_SprPut(&spr_MNG, txn_ST_R_TE_5, 509.0f, 55.0f);
    nlObjPutSetFadeColor(0.0f, 0.3f, 1.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_get, 458.0f, 67.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_combo1, 559.0f, 60.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_combo2, 595.0f, 60.0f);
    ResetFadeColor();

    Put_Max_Combo();

    if (GSystem.GameTime == 0) {
        if (!fault_flag) {
            if (Max_Combo >= 15) {
                MiniGameV_Global_Score = Max_Combo;
                Start_Excellent();
            } else {
                Start_Fault(0);
            }
            fault_flag = 1;
            Car_Data[0].action = 0;
        }
    }
}

/*
================
The_Rule_of_BEACHFLAG

Points out the flag as the taxi approaches it. The player must knock it
down before the clock reaches zero
================
*/
static void The_Rule_of_BEACHFLAG(void)
{
    CAR_DATA *cd;                                           // our name, never read
    Float distance;                                         // our name

    cd = &Car_Data[0];

    if (GSystem.GameTime == 0 && !fault_flag) {
        Start_Fault(1);
        fault_flag = 1;
        Car_Data[0].action = 0;
    }

    if (ReturnBreakBeachFlag() && !fault_flag) {
        Start_Excellent();
        fault_flag = 1;
    }

    distance = nlLength(&Car_Data[0].pd.pos, &FlagPos);
    if (distance < 2000.0f) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        ExecArrow(distance, 1);
        ResetFadeColor();
    }
}

static const NLpoint3 test_pos[] = {
    { 0.0f, 5.0f, -4500.0f },
    { 300.0f, 5.0f, -3000.0f },
    { -400.0f, 5.0f, -1700.0f },
    { -110.7f, 5.0f, -252.14f },
    { -1293.28f, 5.0f, 536.23f },
    { -1015.05f, 5.0f, 1929.99f },
    { -2408.74f, 5.0f, 2208.22f },
    { -55.51f, 5.0f, 5658.15f }
};
static const NLpoint3 test_pos2[] = {
    { -192.202f, 0.0f, 5838.86f },
    { 164.461f, 0.0f, 5581.95f }
};

/*
================
The_Rule_of_BOWLING

Checks the pins the taxi hits or passes. Knocking down the last pin wins
even on the frame the clock reaches zero
================
*/
static void The_Rule_of_BOWLING(void)
{
    Break_Pin_Check();
    Pass_Pin_Check();
    Put_Remain_Pins();

    if (!fault_flag) {
        if (ReturnBreakPinNum() < 1) {
            Start_Excellent();
        } else if (GSystem.GameTime == 0) {
            Start_Fault(1);
            fault_flag = 1;
            Car_Data[0].action = 0;
        }
    }
}

/*
================
Put_Remain_Pins

Shows how many of the 70 pins are still standing, without a leading zero
================
*/
static void Put_Remain_Pins(void)
{
    int t_tbl[2];

    nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nd_SprPut(&spr_MNG, txn_ST_box_pin1, 493.0f, 66.0f);
    ResetFadeColor();

    t_tbl[0] = ReturnBreakPinNum();
    t_tbl[1] = t_tbl[0] / 10;
    t_tbl[0] %= 10;

    if (t_tbl[1] != 0) {
        nd_SprPut(&spr_MNG, txn_ST_R_TE_0 + t_tbl[1], 474.0f, 90.0f);
    }
    nd_SprPut(&spr_MNG, txn_ST_R_TE_0 + t_tbl[0], 498.0f, 90.0f);

    nd_SprPut(&spr_MNG, txn_ST_R_TE_slash, 523.0f, 90.0f);
    nd_SprPut(&spr_MNG, txn_ST_R_TE_7, 550.0f, 90.0f);
    nd_SprPut(&spr_MNG, txn_ST_R_TE_0, 574.0f, 90.0f);
}

/*
================
Break_Pin_Check

Scores the furthest rack the taxi has passed and shows the result.
Driving past the same rack again does not score it twice
================
*/
static void Break_Pin_Check(void)
{
    if (Car_Data[0].pd.pos.z > PinPos[6].z + 50.0f) {
        if (break_attack < 7) {
            break_attack = 7;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.x < PinPos[4].x + 450.0f
            && Car_Data[0].pd.pos.z > PinPos[5].z + 100.0f) {
        if (break_attack < 6) {
            break_attack = 6;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.x < PinPos[4].x - 300.0f
            && Car_Data[0].pd.pos.z > PinPos[4].z - 300.0f) {
        if (break_attack < 5) {
            break_attack = 5;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[3].z + 150.0f) {
        if (break_attack < 4) {
            break_attack = 4;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[2].z + 150.0f) {
        if (break_attack < 3) {
            break_attack = 3;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[1].z + 150.0f) {
        if (break_attack < 2) {
            break_attack = 2;
            Break_Check();
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[0].z + 150.0f) {
        if (break_attack < 1) {
            break_attack = 1;
            Break_Check();
        }
    }

    Put_Strike();
    Put_Remain_Pin();
}

/*
================
Pass_Pin_Check

Points the green arrow at the next rack. The arrow keeps its target
when the taxi backs up
================
*/
static void Pass_Pin_Check(void)
{
    if (Car_Data[0].pd.pos.z > PinPos[5].z) {
        if (pin_pos < 6) {
            pin_pos = 6;
            InitArrow(&PinPos[pin_pos]);
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[4].z) {
        if (pin_pos < 5) {
            pin_pos = 5;
            InitArrow(&PinPos[pin_pos]);
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[3].z) {
        if (pin_pos < 4) {
            pin_pos = 4;
            InitArrow(&PinPos[pin_pos]);
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[2].z) {
        if (pin_pos < 3) {
            pin_pos = 3;
            InitArrow(&PinPos[pin_pos]);
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[1].z) {
        if (pin_pos < 2) {
            pin_pos = 2;
            InitArrow(&PinPos[pin_pos]);
        }
    } else if (Car_Data[0].pd.pos.z > PinPos[0].z) {
        if (pin_pos < 1) {
            pin_pos = 1;
            InitArrow(&PinPos[pin_pos]);
        }
    } else {
        if (pin_pos < 0) {
            pin_pos = 0;
            InitArrow(&PinPos[pin_pos]);
        }
    }

    {
        Float distance = nlLength(&Car_Data[0].pd.pos, &PinPos[pin_pos]);    // our name

        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        ExecArrow(distance, 1);
        ResetFadeColor();
    }
}

/*
================
Pass_Pin_Count

Returns the arrow's target rack number, from 0 to 6, or -1 before the
first arrow appears
================
*/
int Pass_Pin_Count(void)
{
    return pin_pos;
}

static int StrikeRand = 0;
static int GutterRand = 0;
static int RemainRand = 0;

/*
================
Break_Check

Judges the rack just passed as a strike, a miss or a partial hit.
The announcer calls a strike here only if other pins are still standing
================
*/
static void Break_Check(void)
{
    if (ReturnBreakPin((break_attack - 1) * 10 + 1)
            && ReturnBreakPin((break_attack - 1) * 10 + 2)
            && ReturnBreakPin((break_attack - 1) * 10 + 3)
            && ReturnBreakPin((break_attack - 1) * 10 + 4)
            && ReturnBreakPin((break_attack - 1) * 10 + 5)
            && ReturnBreakPin((break_attack - 1) * 10 + 6)
            && ReturnBreakPin((break_attack - 1) * 10 + 7)
            && ReturnBreakPin((break_attack - 1) * 10 + 8)
            && ReturnBreakPin((break_attack - 1) * 10 + 9)
            && ReturnBreakPin((break_attack - 1) * 10 + 10)) {
        Start_Strike();

        if (ReturnBreakPinNum() > 0) {
            Start_CrazyBox_Voice(23 + StrikeRand);
            StrikeRand = (StrikeRand + 1) % 3;
        }
    } else {
        if (!ReturnBreakPin((break_attack - 1) * 10 + 1)
                && !ReturnBreakPin((break_attack - 1) * 10 + 2)
                && !ReturnBreakPin((break_attack - 1) * 10 + 3)
                && !ReturnBreakPin((break_attack - 1) * 10 + 4)
                && !ReturnBreakPin((break_attack - 1) * 10 + 5)
                && !ReturnBreakPin((break_attack - 1) * 10 + 6)
                && !ReturnBreakPin((break_attack - 1) * 10 + 7)
                && !ReturnBreakPin((break_attack - 1) * 10 + 8)
                && !ReturnBreakPin((break_attack - 1) * 10 + 9)
                && !ReturnBreakPin((break_attack - 1) * 10 + 10)) {
            Start_CrazyBox_Voice(29 + GutterRand);
            GutterRand = (GutterRand + 1) % 2;
        } else {
            if (ReturnBreakPinNum() > 0) {
                Start_CrazyBox_Voice(26 + RemainRand);
                RemainRand = (RemainRand + 1) % 3;
            }
        }
        Start_Remain_Pin();
    }

    remain_pin = ReturnBreakPinNum();
}

/*
================
Start_Strike

Restarts the strike message for the next call to Put_Strike
================
*/
static void Start_Strike(void)
{
    PutStrikeTimer = 0;
}

/*
================
Put_Strike

Shows the strike message for 119 frames
================
*/
static void Put_Strike(void)
{
    if (++PutStrikeTimer < 120) {
        spr_MNG.zm_y = spr_MNG.zm_x = 1.4f;
        nd_SprPut(&spr_MNG, txn_ST_box_strike1, 525.0f, 154.0f);
        nd_SprPut(&spr_MNG, txn_ST_box_strike2, 525.0f, 221.0f);
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    }
}

// The diagram follows the same pin order as Break_Check
static int Pin_Manager[7][10] = {
    { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 },
    { 11, 12, 13, 14, 15, 16, 17, 18, 19, 20 },
    { 21, 22, 23, 24, 25, 26, 27, 28, 29, 30 },
    { 31, 32, 33, 34, 35, 36, 37, 38, 39, 40 },
    { 41, 42, 43, 44, 45, 46, 47, 48, 49, 50 },
    { 51, 52, 53, 54, 55, 56, 57, 58, 59, 60 },
    { 61, 62, 63, 64, 65, 66, 67, 68, 69, 70 }
};

// The head pin is at the bottom of the diagram
static int Pin_Disp_Pos[10][2] = {
    { 526, 200 },
    { 516, 180 }, { 536, 180 },
    { 506, 160 }, { 526, 160 }, { 546, 160 },
    { 496, 140 }, { 516, 140 }, { 536, 140 }, { 556, 140 }
};

/*
================
Start_Remain_Pin

Starts the rack diagram and gives the remaining pins time to fall
================
*/
static void Start_Remain_Pin(void)
{
    PutRemainPinTimer = 0;
}

/*
================
Put_Remain_Pin

Shows standing pins in yellow and fallen pins in gray. If the last pin
in the rack falls while the diagram is up, the player still gets a strike
================
*/
static void Put_Remain_Pin(void)
{
    int i;

    if (++PutRemainPinTimer < 120) {
        if (ReturnBreakPin((break_attack - 1) * 10 + 1)
                && ReturnBreakPin((break_attack - 1) * 10 + 2)
                && ReturnBreakPin((break_attack - 1) * 10 + 3)
                && ReturnBreakPin((break_attack - 1) * 10 + 4)
                && ReturnBreakPin((break_attack - 1) * 10 + 5)
                && ReturnBreakPin((break_attack - 1) * 10 + 6)
                && ReturnBreakPin((break_attack - 1) * 10 + 7)
                && ReturnBreakPin((break_attack - 1) * 10 + 8)
                && ReturnBreakPin((break_attack - 1) * 10 + 9)
                && ReturnBreakPin((break_attack - 1) * 10 + 10)) {
            PutRemainPinTimer = 120;
            Start_Strike();
            Start_CrazyBox_Voice(23 + StrikeRand);
            StrikeRand = (StrikeRand + 1) % 3;
            return;
        }

        for (i = 0; i < 10; i++) {
            spr_MNG.zm_y = spr_MNG.zm_x = 2.0f;
            if (ReturnBreakPin(Pin_Manager[break_attack - 1][i])) {
                nlObjPutSetFadeColor(0.75f, 0.75f, 0.75f);
            } else {
                nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
            }
            nd_SprPut(&spr_MNG, txn_TT_test_fire, Pin_Disp_Pos[i][0], Pin_Disp_Pos[i][1]);
        }

        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    }
    ResetFadeColor();
}

NLpoint3 PinPos[7] = {
    { 300.0f, 5.0f, -3000.0f },
    { -400.0f, 5.0f, -1700.0f },
    { -110.7f, 5.0f, -252.14f },
    { -1293.28f, 5.0f, 536.23f },
    { -1015.05f, 5.0f, 1929.99f },
    { -2408.74f, 5.0f, 2208.22f },
    { -55.51f, 5.0f, 5658.15f }
};

/*
================
The_Rule_of_1PASSENGER

One drop-off clears the challenge. In Crazy Bound and Crazy Turn the
player fails if the taxi falls into the sea
================
*/
static void The_Rule_of_1PASSENGER(void)
{
    if (!fault_flag) {
        if (Num_Rideoff_Passenger > 0) {
            Start_Excellent();
            Car_Data[0].action = 0;
        }
        if (GSystem.GameTime == 0) {
            Start_Fault(1);
            fault_flag = 1;
            Car_Data[0].action = 0;
        } else if ((MiniGame_No == BOX_BOUND && Car_Data[0].pd.pos.y <= 20.0)
                || (MiniGame_No == BOX_TURN && Car_Data[0].pd.pos.y <= 0.0f)) {
            Start_Fault(2);
            fault_flag = 1;
            Sound_Request(0x100003A, 0);
        }
    }
}

/*
================
The_Rule_of_5CIRCLE

Shows how many passengers are left in Crazy Rush. Delivering the fifth
passenger counts even on the frame the clock reaches zero
================
*/
static void The_Rule_of_5CIRCLE(void)
{
    if (!fault_flag) {
        if (Num_Rideoff_Passenger >= 5) {
            Start_Excellent();
            fault_flag = 1;
            Car_Data[0].action = 0;
        }
        if (GSystem.GameTime == 0) {
            Start_Fault(1);
            fault_flag = 1;
            Car_Data[0].action = 0;
        }
    }

    Put_Stop_Area();
    Put_Remain_Customers();
    Const_Proposal();
}

/*
================
Start_JumpCalc

Starts the distance display once per jump
================
*/
void Start_JumpCalc(void)
{
    if (car_ski_status == 0) {
        Start_JumpDistance(&minigame_distance);
        car_ski_status++;
    }
}

/*
================
The_Rule_of_AnyPASSENGERS

Checks for the required number of drop-offs and shows how many are left.
In Crazy Party a fall into the valley past the last pickup ends the attempt
================
*/
static void The_Rule_of_AnyPASSENGERS(int pass)
{
    if (MiniGame_No == BOX_PARTY && Num_Rideon_Passengers < 7 && GSystem.GameTime != 0
            && !(Car_Data[0].pd.pos.y < -10.0 && Car_Data[0].pd.pos.z >= 4000.0)) {
        fault_flag = 0;
    }

    if (!fault_flag) {
        if (Num_Rideoff_Passenger >= pass) {
            Start_Excellent();
            fault_flag = 1;
            Car_Data[0].action = 0;
        } else if (GSystem.GameTime == 0) {
            Start_Fault(0);
            fault_flag = 1;
            Car_Data[0].action = 0;
        } else if (MiniGame_No == BOX_PARTY && Car_Data[0].pd.pos.y < -10.0 && Car_Data[0].pd.pos.z >= 4000.0) {
            Start_Fault(3);
            fault_flag = 1;
        }
    }

    if (MiniGame_No == BOX_PARTY && GSystem.GameTime <= 0) {
        Car_Data[0].action = 0;
    }

    if (MiniGame_No != BOX_JAM) {
        Put_Stop_Area2();
    } else {
        Put_Stop_Area();
    }
    Put_Remain_Customers();
    if (MiniGame_No == BOX_POLE) {
        Put_Pole_Option();
    }
}

static const Uint32 PoleMotion_Table[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
    30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57,
    58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85,
    86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110,
    111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132,
    133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154,
    155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176,
    177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198,
    199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220,
    221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242,
    243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264,
    265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277
};
static const Uint32 PoleMotionV_Table[] = {
    278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289, 290, 291, 292, 293, 294, 295, 296, 297, 298, 299,
    300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321,
    322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 333
};
int NUM_POLEMOTION = 278;
int NUM_POLEMOTIONV = 56;
static NLpoint3 Pole_Wedding_Pos = { 1323.8f, 0.0f, 8716.2f };
static NLpoint3 Pole_FlowerMan_Pos = { 1338.1f, 0.0f, 8700.4f };
static NLpoint3 Pole_Prayer_Pos = { 1304.6f, 0.0f, 8708.7f };

/*
================
Put_Pole_Option

Draws the wedding scene at the last stop in Crazy Pole.
The bride faces the taxi until the kiss begins
================
*/
static void Put_Pole_Option(void)
{
    YF_Angle_Y = Current_to_Target_angleY(Car_Data[0].pd.pos, Pole_Wedding_Pos) - 0x8000;

    nlPushMatrix(NULL);
    nlTranslateV(&Pole_Wedding_Pos);
    nlTranslate(0.0f, 0.0f, -10.0f);
    if (minispr_flag & 0x100) {
        nlRotateAY(Kiss_Angle_Y);
    } else {
        nlRotateAY(YF_Angle_Y);
    }
    if (minispr_flag & 0x100) {
        FcvPlay(gAnimList[248].pHead, 22, PMotionFrameYF);
    } else {
        VSklPlay(gAnimList[306].pHead, 22, 0, 0);
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslateV(&Pole_Prayer_Pos);
    nlRotateAY(YF_Angle_Y);
    FcvPlay(gAnimList[272].pHead, 36, 0.0f);
    nlPopMatrix(1);
}

/*
================
Start_PoleMarriageKiss

Starts the kiss when the last passenger reaches the bride
================
*/
void Start_PoleMarriageKiss(void)
{
    minispr_flag |= 0x100;
    PMotionFrameYF = 0;
}

/*
================
Put_PoleMarriageKiss

Draws the groom opposite the bride. Call after Put_Pole_Option so both
use the same frame and hold their pose at frame 64
================
*/
static void Put_PoleMarriageKiss(void)
{
    nlPushMatrix(NULL);
    nlTranslateV(&Pole_FlowerMan_Pos);
    nlTranslate(-3.0f, 0.0f, 26.0f);
    nlRotateAY(Kiss_Angle_Y + 0x8000);
    FcvPlay(gAnimList[248].pHead, 33, PMotionFrameYF);
    nlPopMatrix(1);

    if (PMotionFrameYF < 64) {
        PMotionFrameYF++;
    }
}

/*
================
The_Rule_of_HARD_CRANK

Checks that the taxi stays above water and delivers the passengers in time.
In Crazy Zigzag 2 it must come to a stop at the seventh drop-off
================
*/
static void The_Rule_of_HARD_CRANK(void)
{
    if (!fault_flag) {
        if (GSystem.GameTime == 0) {
            Start_Fault(1);
            fault_flag = 1;
            Car_Data[0].action = 0;
        } else if (Car_Data[0].pd.pos.y > 0.0f) {
            if ((MiniGame_No == BOX_ZIGZAG_2 && Num_Rideoff_Passenger >= 7)
                    || (MiniGame_No != BOX_ZIGZAG_2 && Num_Rideoff_Passenger > 0)) {
                if ((MiniGame_No == BOX_ZIGZAG_2 && nlAbs(Car_Data[0].speed) < 0.15
                        && nlAbs(Car_Data[0].yo_a) < 16.0f && StopAreaNum == 6)
                        || MiniGame_No != BOX_ZIGZAG_2) {
                    Start_Excellent();
                    fault_flag = 1;
                    Car_Data[0].action = 0;
                }
            }
        } else {
            Start_Fault(2);
            fault_flag = 1;
            Sound_Request(0x100003A, 0);
        }
    }

    if (MiniGame_No == BOX_ZIGZAG_2) {
        Put_Remain_Customers();
        Put_Stop_Area2();
    }
}

/*
================
Put_Stop_Area

Counts one drop-off at a time in Crazy Rush and Crazy Jam.
The announcer skips the last drop-off
================
*/
static void Put_Stop_Area(void)
{
    if (Num_Rideoff_Passenger != StopAreaNum) {
        if (Remain_Customers == 0) {
            return;
        }
        Remain_Customers--;
        Remain_Customers_Disp_Time = 0;
        StopAreaNum++;

        if (Remain_Customers != 0) {
            Start_CrazyBox_Voice(BoxRemainCustomers2[Remain_Customers]);
        }
    }
}

/*
================
Start_Party_Remain_Voice

Announces how many passengers are left to pick up once a rider sits down.
Crazy Party has a call for the last pickup too
================
*/
void Start_Party_Remain_Voice(void)
{
    if (Remain_Customers != 0 || MiniGame_No == BOX_PARTY) {
        Start_CrazyBox_Voice(BoxRemainCustomers2[Remain_Customers]);
    }
}

/*
================
Put_Stop_Area2

Points out the next stop after each drop-off in Crazy Pole and Crazy Zigzag 2.
Crazy Party counts pickups and shows the way to the party once all seven
passengers are aboard and the taxi is close enough
================
*/
static void Put_Stop_Area2(void)
{
    float dist;

    if ((Num_Rideoff_Passenger != StopAreaNum && MiniGame_No != BOX_PARTY)
            || (Num_Rideon_Passengers != 7 - Remain_Customers && MiniGame_No == BOX_PARTY)) {
        if (Remain_Customers == 0) {
            return;
        }
        Remain_Customers--;
        Remain_Customers_Disp_Time = 0;
        if (MiniGame_No != BOX_PARTY) {
            StopAreaNum++;
            StopArea_Arrow();
        } else {
            party_icon = 1;
            Icon_Flash_Time = 0;
        }

        if (MiniGame_No != BOX_PARTY && Remain_Customers != 0) {
            Start_CrazyBox_Voice(BoxRemainCustomers2[Remain_Customers]);
        }
    }

    if (MiniGame_No == BOX_POLE) {
        dist = nlLength(&Car_Data[0].pd.pos, &PolePos[StopAreaNum]);
    } else if (MiniGame_No == BOX_PARTY) {
        dist = nlLength(&Car_Data[0].pd.pos, &PartyPos);
    } else {
        dist = nlLength(&Car_Data[0].pd.pos, &YorimichiPos[StopAreaNum]);
    }
    if (MiniGame_No != BOX_PARTY || (dist < 5000.0f && Num_Rideon_Passengers >= 7)) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        ExecArrow(dist, 1);
        ResetFadeColor();
    }
}

/*
================
StopArea_Arrow

Aims the arrow at the stop selected by StopAreaNum on the current route
================
*/
static void StopArea_Arrow(void)
{
    if (MiniGame_No == BOX_POLE) {
        InitArrow(&PolePos[StopAreaNum]);
    } else {
        InitArrow(&YorimichiPos[StopAreaNum]);
    }
}

/*
================
Start_Remain_Icon_Flash

Starts flashing the icon of the passenger getting out.
Call before the remaining count goes down
================
*/
void Start_Remain_Icon_Flash(void)
{
    Rideoff_Customer = Remain_Customers;
    Icon_Flash_Time = 0;
}

/*
================
Put_Remain_Customers

Updates the passenger display once per frame, even between stops
================
*/
static void Put_Remain_Customers(void)
{
    Remain_Customers_Disp_Time++;
    Put_Remain_Customers_Icon();
}

/*
================
Put_Remain_Customers_Icon

Draws one icon per passenger, four across. The icons turn gray from
right to left as passengers get out, or as they board in Crazy Party
================
*/
static void Put_Remain_Customers_Icon(void)
{
    int i;
    int j;

    // Crazy Party keeps the newest rider out of the gray group for three flashes
    for (i = 1; i <= Rideoff_Pass; i++) {
        if ((MiniGame_No != BOX_PARTY && ((Icon_Flash_Time % 60 < 30 && Rideoff_Customer == i) || Remain_Customers < i))
                || (MiniGame_No == BOX_PARTY && ((Icon_Flash_Time % 60 < 30 && Num_Rideon_Passengers > 0
                        && 8 - Num_Rideon_Passengers == i && party_icon == 1)
                        || ((8 - Num_Rideon_Passengers < i && party_icon == 1)
                                || (7 - Num_Rideon_Passengers < i && party_icon == 0))))) {
            nlObjPutSetFadeColor(0.3f, 0.3f, 0.3f);
        } else {
            nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
        }

        // The second row starts four places back and one place down
        j = i > 4 ? 36 : 0;
        spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
        nd_SprPut(&spr_MNG, txn_ST_box_customericon, 466 + (i - 1) * 36 - j * 4, 78 + j);
    }
    ResetFadeColor();

    if (Icon_Flash_Time == 179) {
        party_icon = 0;
    }
    if (Icon_Flash_Time < 180) {
        Icon_Flash_Time++;
    }

    nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nd_SprPut(&spr_MNG, txn_ST_box_remaincus1, 525.0f, 45.0f);
    ResetFadeColor();
}

/*
================
Pass_StopArea_Count

Returns the number of drop-offs counted so far, starting at zero
================
*/
int Pass_StopArea_Count(void)
{
    return StopAreaNum;
}

/*
================
The_Rule_of_CRAZY_THRU

Shows the best combo in Crazy Through. When time runs out, a combo of
30 or more clears the challenge and counts as the score
================
*/
static void The_Rule_of_CRAZY_THRU(void)
{
    nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;
    nd_SprPut(&spr_MNG, txn_ST_R_TE_3, 483.0f, 55.0f);
    nd_SprPut(&spr_MNG, txn_ST_R_TE_0, 509.0f, 55.0f);
    nlObjPutSetFadeColor(0.0f, 0.3f, 1.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_get, 458.0f, 67.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_combo1, 559.0f, 60.0f);
    nd_SprPut(&spr_MNG, txn_ST_box_combo2, 595.0f, 60.0f);
    ResetFadeColor();

    Put_Max_Combo();

    if (GSystem.GameTime == 0) {
        if (!fault_flag) {
            if (Max_Combo >= 30) {
                MiniGameV_Global_Score = Max_Combo;
                Start_Excellent();
            } else {
                Start_Fault(0);
            }
            fault_flag = 1;
            Car_Data[0].action = 0;
        }
    }
}

/*
================
GetNumRideon

Counts a passenger as soon as they start to board in Crazy Party.
Returns the new count, starting at one
================
*/
int GetNumRideon(void)
{
    Remain_Customers_Disp_Time = -120;
    return ++Num_Rideon_Passengers;
}

/*
================
CheckNumRideon

Returns the number of Crazy Party pickups so far without counting another one
================
*/
int CheckNumRideon(void)
{
    return Num_Rideon_Passengers;
}

// in frames: from the start to each of the areas
static int SpecialQualifyFastTime[] = { 0, 1920, 3180, 5040, 6960, 8700, 10800, 12600 };
static int check_point_time = 180;
static int CheckPointVoiceCount = 60;

/*
================
Exec_Special

Shows the time at each checkpoint in Crazy Attack and lets the announcer
comment on the player's pace. The taxi must stop in the last area to finish
================
*/
static void Exec_Special(void)
{
    static int FastVoiceRand = 0;
    static int SlowVoiceRand = 0;
    static int NormalVoiceRand = 0;

    if (GSystem.GameTime == 0 && !fault_flag) {
        Start_Fault(0);
        fault_flag = 1;
        Car_Data[0].action = 0;
    } else {
        if (CheckKyakuArea(&Car_Data[0].pd.pos, StopAreaNum)) {
            if (StopAreaNum == 7) {
                goal_area = 1;
            } else {
                goal_area = 0;
            }

            if (StopAreaNum < 7 || (StopAreaNum == 7 && nlAbs(Car_Data[0].speed) < 0.15
                    && nlAbs(Car_Data[0].yo_a) < 16.0f && !goal_check)) {
                MN_Time = MiniGameV_Global_Inter;
                MN_Time_MM = MN_Time / 3600;
                MN_Time_SS = MN_Time % 3600 / 60;
                MN_Time_MS = MN_Time % 60;

                if (StopAreaNum == 7) {
                    Start_Excellent();
                    goal_check = 1;
                    Start_CrazyBox_Voice(61);
                } else {
                    CheckPointVoiceCount = 0;
                    Start_CrazyBox_Voice(53);
                }
            }
            if (StopAreaNum < 7) {
                StopAreaNum++;
            }
            check_point_time = 0;
        }
    }

    if (CheckPointVoiceCount < 60) {
        CheckPointVoiceCount++;
    }
    if (CheckPointVoiceCount == 59) {
        if (CheckPointResult == 0) {
            Start_CrazyBox_Voice(54 + FastVoiceRand);
            FastVoiceRand = (FastVoiceRand + 1) % 2;
        } else if (CheckPointResult == 1) {
            Start_CrazyBox_Voice(58 + SlowVoiceRand);
            SlowVoiceRand = (SlowVoiceRand + 1) % 2;
        } else {
            Start_CrazyBox_Voice(56 + NormalVoiceRand);
            NormalVoiceRand = (NormalVoiceRand + 1) % 2;
        }
    }

    // StopAreaNum has already advanced, so the first checkpoint uses time 1
    if (check_point_time < 240) {
        if (check_point_time == 0) {
            if (MiniGameV_Global_Inter < SpecialQualifyFastTime[StopAreaNum]) {
                CheckPointResult = 0;
            } else if (MiniGameV_Global_Inter > SpecialQualifyFastTime[StopAreaNum] + 300) {
                CheckPointResult = 1;
            } else {
                CheckPointResult = 2;
            }
        }
        check_point_time++;

        if (StopAreaNum > 0 && StopAreaNum <= 7 && !goal_area) {
            if (check_point_time % 60 < 50) {
                pfSetFont(2);
                pfSize(1.0f, 1.0f);

                if (CheckPointResult == 0) {
                    pfColor(0xFF00FF00, 0xFFCCFFCC, 0xFF00FF00, 0xFFCCFFCC);
                } else if (CheckPointResult == 1) {
                    pfColor(0xFFFF0000, 0xFFFFCCCC, 0xFFFF0000, 0xFFFFCCCC);
                } else {
                    pfColor(0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF);
                }
                pfTextCenterPut(320, 350, "Check Point!");
                pfCrazyBoxRecordTimePut(320, 400, MN_Time);
            }
        }
    }
}

/*
================
execMiniLight

Tints the view blue and hides sparks while the camera is under water
================
*/
void execMiniLight(void)
{
    int flag;

    flag = 0;
    switch (MiniGame_No) {
    case BOX_FLAG:
        if (Cam_Pos.y < -9.8) {
            flag = 1;
        }
        break;
    case BOX_TURN:
    case BOX_BOUND:
    case BOX_ZIGZAG:
    case BOX_ZIGZAG_2:
    case 17:
        if (Cam_Pos.y < 0.0f) {
            flag = 1;
        } else {
            flag = 0;
        }
        break;
    }

    LightEffect(flag);
    if (flag) {
        ResetSpark();
    }
}

/*
================
Start_MiniGame_Result

Starts the results with the record and ranking off screen.
Init_DCmini resets the results timer for each attempt
================
*/
static void Start_MiniGame_Result(void)
{
    minispr_flag |= 0x40;
    Put_Result_Mv_X = 640;
    minigame_ranking = 100;
}

/*
================
End_MiniGame_Result

Hides the results when the success message ends
================
*/
static void End_MiniGame_Result(void)
{
    minispr_flag &= ~0x40;
}

/*
================
Put_MiniGame_Result

Enters the score on the first frame and shows whether it sets a new record.
The player's score flashes if it makes the top three
================
*/
static void Put_MiniGame_Result(void)
{
    static int nowRank;
    int i;

    if (MiniRes_Time == 0) {
        nowRank = CheckRanking(MiniGame_Global_Score);
        SetTotalRecords();
        minigame_ranking = SeachRankTotal(NowEntryNameNo, Game_No + MiniGame_No, nowRank);

        if (MiniGame_No != BOX_ATTACK) {
            if (minigame_ranking == 0) {
                Start_CrazyBox_Voice(5);
            } else {
                Start_CrazyBox_Voice(3);
            }
        }
    }

    if (MiniRes_Time == 105 && MiniGame_No != BOX_ATTACK) {
        if (minigame_ranking == 0) {
            Start_CrazyBox_Voice(7);
        } else {
            Start_CrazyBox_Voice(8);
        }
    }

    if (minigame_ranking == 0) {
        spr_MNG.sprno = txn_ST_box_result_ne;
    } else {
        spr_MNG.sprno = txn_ST_box_result_cl;
    }
    Put_MiniGame_Result_Swing();
    spr_MNG.x = 320.0f;
    spr_MNG.y = 88.0f;
    spr_MNG.zm_y = spr_MNG.zm_x = MiniRes_Swing_Z + 1.0;
    nlSprPut(&spr_MNG);
    spr_MNG.zm_y = spr_MNG.zm_x = 1.0f;

    if (MiniRes_Time >= 87) {
        Put_Window_SpriteXtoY(320, 371, 0.5f, 20.0f, 6.0f, 0.4f, 10, 5, 1);
        if (Put_Result_Mv_X > 0) {
            Put_Result_Mv_X -= 32;
        }
        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);

        if (MiniGame_No == BOX_THROUGH || MiniGame_No == BOX_DRIFT) {
            pfCrazyBoxRecordComboPut(320 + Put_Result_Mv_X, 232, Max_Combo, 1);
        } else if (MiniGame_No == BOX_JUMP) {
            pfCrazyBoxRecordDistPut(320 + Put_Result_Mv_X, 240, minigame_distance, 1);
        } else {
            pfCrazyBoxRecordTimePut(320 + Put_Result_Mv_X, 232, MiniGameV_Global_Inter);
        }

        pfSetFont(0);
        pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        pfTextCenterPut(320 - Put_Result_Mv_X, 144, "your name");
        pfColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        pfTextCenterPut(320 - Put_Result_Mv_X, 214, "your record");
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfTextPut(172 - Put_Result_Mv_X, 324, "ranking");
        pfTextCenterPut(320 - Put_Result_Mv_X, 324, "record");
        pfTextPut(420 - Put_Result_Mv_X, 324, "name");

        PutStringFixPfont(0x20026, 320.0f, 164.0f, Taxi_BACKUP.personal[NowEntryNameNo].name, 38.0f, 1.2f);

        for (i = 0; i < 3; i++) {
            int mv;

            if (i == 1) {
                mv = Put_Result_Mv_X;
            } else {
                mv = -Put_Result_Mv_X;
            }

            if (i == SeachRankTotal(NowEntryNameNo, Game_No + MiniGame_No, nowRank)) {
                if (GlbCntr & 8) {
                    PutRecords(0x47, 190 + mv, 350 + i * 24, -1, Game_No * 4 + MiniGame_No, i, i, 1);
                } else {
                    PutRecords(0x27, 190 + mv, 350 + i * 24, -1, Game_No * 4 + MiniGame_No, i, i, 1);
                }
            } else {
                PutRecords(0x27, 190 + mv, 350 + i * 24, -1, Game_No * 4 + MiniGame_No, i, i, 1);
            }
        }
    }
    MiniRes_Time++;
}

/*
================
Put_MiniGame_Result_Swing

Makes the result or failure message shrink and grow as it appears.
Each swing is smaller until the message settles at its normal size
================
*/
static void Put_MiniGame_Result_Swing(void)
{
    if (MiniRes_Swing_Flag == 1) {
        MiniRes_Swing_Ang_y += 0x4000;
        MiniRes_Swing_Amp *= 0.9;
        if (MiniRes_Swing_Amp < 0.1) {
            MiniRes_Swing_Z = 0.0f;
        } else {
            MiniRes_Swing_Z = -MiniRes_Swing_Amp * nlFastSin(MiniRes_Swing_Ang_y);
        }
    }
}

/*
================
Put_Window_SpriteXandY

Opens the window from its center, increasing width and height together.
Returns 0 while opening, 1 at full size and -1 for a window number outside 1 to 3
================
*/
int Put_Window_SpriteXandY(int _center_x, int _center_y, float _z, float _zm_x, float _zm_y, float _trnsl, int _inter, int _no)
{
    int corner_size = 8;                                    // our name
    float zmx;
    float zmy;

    if (_no < 1 || _no > 3) {
        return -1;
    }

    if (w_counter[_no - 1] < _inter) {
        w_counter[_no - 1]++;
        zmx = _zm_x / _inter * w_counter[_no - 1];
        zmy = _zm_y / _inter * w_counter[_no - 1];
    } else {
        zmx = _zm_x;
        zmy = _zm_y;
    }

    spr_Window[_no - 1].z = _z;
    spr_Window[_no - 1].trnsl = _trnsl;

    spr_Window[_no - 1].zm_x = 1.0f;
    spr_Window[_no - 1].zm_y = 1.0f;
    if (zmx > 0.0f || zmy > 0.0f) {
        // Stretch one point of the corner picture over the inside of the window
        spr_Window[_no - 1].zm_x = zmx * 2.0f;
        spr_Window[_no - 1].zm_y = zmy * 2.0f;
        spr_Window[_no - 1].u0 = 0.9f;
        spr_Window[_no - 1].u1 = 0.9f;
        spr_Window[_no - 1].v0 = 0.9f;
        spr_Window[_no - 1].v1 = 0.9f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y);

        // The centers of the corners lie half a tile beyond the inside edges
        zmx += 0.5;
        zmy += 0.5;

        spr_Window[_no - 1].zm_x = zmx * 2.0f - 1.0f;
        spr_Window[_no - 1].zm_y = 1.0f;
        spr_Window[_no - 1].u0 = 1.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 0.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y - corner_size * zmy);

        spr_Window[_no - 1].v0 = 1.0f;
        spr_Window[_no - 1].v1 = 0.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y + corner_size * zmy);

        spr_Window[_no - 1].zm_x = 1.0f;
        spr_Window[_no - 1].zm_y = zmy * 2.0f - 1.0f;
        spr_Window[_no - 1].u0 = 0.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 1.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y);

        spr_Window[_no - 1].u0 = 1.0f;
        spr_Window[_no - 1].u1 = 0.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y);

        spr_Window[_no - 1].u0 = 0.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 0.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        spr_Window[_no - 1].zm_x = 1.0f;
        spr_Window[_no - 1].zm_y = 1.0f;
    } else {
        zmx += 0.5;
        zmy += 0.5;
    }

    // Turn the upper left corner to fit each of the other three
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y - corner_size * zmy);

    spr_Window[_no - 1].ang = 0xC000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y - corner_size * zmy);

    spr_Window[_no - 1].ang = 0x4000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y + corner_size * zmy);

    spr_Window[_no - 1].ang = 0x8000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y + corner_size * zmy);
    spr_Window[_no - 1].ang = 0;

    // Draw the three matching corner pictures over the rotated ones
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ur, _center_x + corner_size * zmx, _center_y - corner_size * zmy);
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_dl, _center_x - corner_size * zmx, _center_y + corner_size * zmy);
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_dr, _center_x + corner_size * zmx, _center_y + corner_size * zmy);

    if (w_counter[_no - 1] >= _inter) {
        return 1;
    }
    return 0;
}

/*
================
Put_Window_SpriteXtoY

Opens the window to full width before increasing its height.
If _interY is zero, the window starts at full height.
Returns 0 while opening, 1 at full size and -1 for a window number outside 1 to 3
================
*/
int Put_Window_SpriteXtoY(int _center_x, int _center_y, float _z, float _zm_x, float _zm_y, float _trnsl, int _interX, int _interY, int _no)
{
    int corner_size = 8;                                    // our name
    float zmx;
    float zmy;

    if (_no < 1 || _no > 3) {
        return -1;
    }

    if (_interY == 0) {
        if (w_counter[_no - 1] < _interX) {
            w_counter[_no - 1]++;
            zmx = _zm_x / _interX * w_counter[_no - 1];
            zmy = _zm_y;
        } else {
            zmx = _zm_x;
            zmy = _zm_y;
        }
    } else {
        if (w_counter[_no - 1] >= _interX && w_counter[_no - 1] < _interX + _interY) {
            w_counter[_no - 1]++;
            zmx = _zm_x;
            zmy = _zm_y / _interY * (w_counter[_no - 1] - _interX);
        } else if (w_counter[_no - 1] < _interX) {
            w_counter[_no - 1]++;
            zmx = _zm_x / _interX * w_counter[_no - 1];
            zmy = 0.0f;
        } else {
            zmx = _zm_x;
            zmy = _zm_y;
        }
    }

    spr_Window[_no - 1].z = _z;
    spr_Window[_no - 1].trnsl = _trnsl;

    spr_Window[_no - 1].zm_x = 1.0f;
    spr_Window[_no - 1].zm_y = 1.0f;
    if (zmx > 0.0f || zmy > 0.0f) {
        // Stretch one point of the corner picture over the inside of the window
        spr_Window[_no - 1].zm_x = zmx * 2.0f;
        spr_Window[_no - 1].zm_y = zmy * 2.0f;
        spr_Window[_no - 1].u0 = 0.9f;
        spr_Window[_no - 1].u1 = 0.9f;
        spr_Window[_no - 1].v0 = 0.9f;
        spr_Window[_no - 1].v1 = 0.9f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y);

        // The centers of the corners lie half a tile beyond the inside edges
        zmx += 0.5;
        zmy += 0.5;

        spr_Window[_no - 1].zm_x = zmx * 2.0f - 1.0f;
        spr_Window[_no - 1].zm_y = 1.0f;
        spr_Window[_no - 1].u0 = 1.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 0.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y - corner_size * zmy);

        spr_Window[_no - 1].v0 = 1.0f;
        spr_Window[_no - 1].v1 = 0.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x, _center_y + corner_size * zmy);

        spr_Window[_no - 1].zm_x = 1.0f;
        spr_Window[_no - 1].zm_y = zmy * 2.0f - 1.0f;
        spr_Window[_no - 1].u0 = 0.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 1.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y);

        spr_Window[_no - 1].u0 = 1.0f;
        spr_Window[_no - 1].u1 = 0.0f;
        nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y);

        spr_Window[_no - 1].u0 = 0.0f;
        spr_Window[_no - 1].u1 = 1.0f;
        spr_Window[_no - 1].v0 = 0.0f;
        spr_Window[_no - 1].v1 = 1.0f;
        spr_Window[_no - 1].zm_x = 1.0f;
        spr_Window[_no - 1].zm_y = 1.0f;
    } else {
        zmx += 0.5;
        zmy += 0.5;
    }

    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y - corner_size * zmy);

    spr_Window[_no - 1].ang = 0xC000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y - corner_size * zmy);

    spr_Window[_no - 1].ang = 0x4000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x - corner_size * zmx, _center_y + corner_size * zmy);

    spr_Window[_no - 1].ang = 0x8000;
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ul, _center_x + corner_size * zmx, _center_y + corner_size * zmy);
    spr_Window[_no - 1].ang = 0;

    // Draw the three matching corner pictures over the rotated ones
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_ur, _center_x + corner_size * zmx, _center_y - corner_size * zmy);
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_dl, _center_x - corner_size * zmx, _center_y + corner_size * zmy);
    nd_SprPut(&spr_Window[_no - 1], txn_ST_window_corner_dr, _center_x + corner_size * zmx, _center_y + corner_size * zmy);

    if (w_counter[_no - 1] >= _interX + _interY) {
        return 1;
    }
    return 0;
}
