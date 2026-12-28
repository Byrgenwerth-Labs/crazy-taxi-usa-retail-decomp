// nd_sprite.c -- what lies on top of the picture during the game: time, money, gear, fare, rank, combos and the messages

#include "common.h"

// Bits of spr_flag: what is shown. Each is named after the functions that switch it on and off; our names
#define SPR_TIME_COUNT 0x1
#define SPR_HERE_WE_GO 0x4
#define SPR_DEFAULT2 0x10
#define SPR_DEFAULT 0x20
#define SPR_PASS_DEFAULT2 0x40
#define SPR_PASS_DEFAULT 0x80
#define SPR_TIME_BONUS 0x100
#define SPR_TIME_PLUS 0x200
#define SPR_PASS_JUDGEMENT 0x400
#define SPR_PASS_JUDGEMENT2 0x800
#define SPR_PASS_RANKING 0x1000
#define SPR_REVERSE_DRIVING 0x1000000
#define SPR_GET_PASSENGER 0x2000000
#define SPR_OVER_AREA 0x4000000
#define SPR_TIME_UP 0x10000000

static void Init_Ranking_Manager(void);
static int Check_Pass_Ranking(void);
static void Set_Rank_Drum_Round(int *t_tbl, int *t_tbl2);
static void Put_Time_Count(int idx);
static void Put_Here(void);
static void Put_We(void);
static void Put_Go(void);
static void Put_Default(void);
static void Put_Default2(void);
static void Put_Remain_Time(void);
static void Put_Remain_Time_Mini(void);
static void Default_Bar_Move(void);
static void Lamp_Animation(void);
static void Put_GameTime_Bar(void);
static void Add_Remain_Time(void);
static void Put_Drum_TotalMeter(void);
static int Set_Drum_Round(int *t_tbl, int *t_tbl2);
static void Put_TotalDrum(void);
static void TotalDrum_Move(void);
static void TotalDrum_Put(void);
static void Total_DMoney_DropDown(int tbl_no);
static void TotalDrum_Put_Etc(void);
static void Put_Drum_Fare(void);
static void Drum_Fare_Bar_Move(void);
static void Set_Fare_Drum_Round(int *t_tbl, int *t_tbl2);
static void Put_Fare_TotalDrum(void);
static void Fare_TotalDrum_Move(void);
static void Fare_TotalDrum_Put(void);
static void Fare_TotalDrum_Put_Etc(void);
static void Put_Pass_Judgement2(void);
static void Put_Pass_Judgement(void);
static void Put_Pass_Judgement_Swing(void);
static void Put_Pass_Ranking(void);
static void Pass_Ranking_Bar_Put(void);
static void Pass_Ranking_Move(void);
static void Pass_Ranking_SideBar_Put(void);
static void Pass_Ranking_Put(void);
static void Pass_Ranking_T_Put(void);
static void Put_Combo_Init(EV_COMBO *p_combo, int message, int combo);
static void Put_Combo_Main(EV_COMBO *p_combo);
static void Put_ShiftLever(void);
static void Put_Pass_Time(void);
static void Pass_Time_Bonus_Count(void);
static void Put_Time_Bonus(void);
static void Put_Time_Plus(int AddTime);
static void Pass_TimeBonus_Coin_Entry(int num_coin);
static void BonusCoin_Init(EV_PCOIN *p_c, int no);
static void BonusCoin_Main(EV_PCOIN *p_c);
static void Pass_TimeBonus_Coin(EV_PCOIN *p_c);
static void Pass_TimeBonus_Coin_Close(EV_PCOIN *p_c);
static void Put_ReverseDriving(void);
static void Put_GetPassenger(void);
static void Put_OverArea(void);
static void Put_TimeUp(void);

static int dummy = 0;
static int TotalEarnd_Bar[] = { txn_ST_TE_01, txn_ST_TE_02, txn_ST_TE_03, txn_ST_TE_01, txn_ST_TE_02, txn_ST_TE_03 };
static int PataPata_Meter_Tbl[] = { txn_ST_TotalEarndNo_1, txn_ST_TotalEarndNo_2, txn_ST_TotalEarndNo_3, txn_ST_TotalEarndNo_4, txn_ST_TotalEarndNo_5, txn_ST_TotalEarndNo_6, txn_ST_TotalEarndNo_7, txn_ST_TotalEarndNo_8, txn_ST_TotalEarndNo_9, txn_ST_TotalEarndNo_0, txn_ST_TotalEarndNo_space, txn_ST_TotalEarndNo_doll };
int Num_PataPata_Meter = 12;
static int PataPata_MeterC_Tbl[] = { txn_ST_TotalEarndNo_s1, txn_ST_TotalEarndNo_s2, txn_ST_TotalEarndNo_s3, txn_ST_TotalEarndNo_s4, txn_ST_TotalEarndNo_s5, txn_ST_TotalEarndNo_s6, txn_ST_TotalEarndNo_s7, txn_ST_TotalEarndNo_s8, txn_ST_TotalEarndNo_s9, txn_ST_TotalEarndNo_s0, txn_ST_TotalEarndNo_space, txn_ST_TotalEarndNo_doll };
static int TotalDrum_Bar[] = { txn_ST_TE_01, txn_ST_TE_02, txn_ST_TE_03 };
static int FDrum_Bar[] = { txn_ST_F_01, txn_ST_F_02, txn_ST_F_03 };
static int Fare_Bar[] = { txn_ST_F_01, txn_ST_F_02, txn_ST_F_03, txn_ST_F_01, txn_ST_F_02, txn_ST_F_03 };
static int Fare_Meter_Tbl[] = { txn_ST_FareNo_1, txn_ST_FareNo_2, txn_ST_FareNo_3, txn_ST_FareNo_4, txn_ST_FareNo_5, txn_ST_FareNo_6, txn_ST_FareNo_7, txn_ST_FareNo_8, txn_ST_FareNo_9, txn_ST_FareNo_0, txn_ST_TotalEarndNo_space, txn_ST_FareNo_doll };
int Num_Fare_Meter = 12;
static int Fare_MeterC_Tbl[] = { txn_ST_FareNo_s1, txn_ST_FareNo_s2, txn_ST_FareNo_s3, txn_ST_FareNo_s4, txn_ST_FareNo_s5, txn_ST_FareNo_s6, txn_ST_FareNo_s7, txn_ST_FareNo_s8, txn_ST_FareNo_s9, txn_ST_FareNo_s0, txn_ST_TotalEarndNo_space, txn_ST_FareNo_doll };
static int fare_bar_wait = 0;
static int Judgement_Table[] = { txn_ST_H_BD, txn_ST_H_SL, txn_ST_H_NO, txn_ST_H_SP };
static const int GameOver_Logo[] = { txn_ST_GO_G, txn_ST_GO_A, txn_ST_GO_M, txn_ST_GO_E, txn_ST_GO_O, txn_ST_GO_V, txn_ST_GO_E, txn_ST_GO_R };
static VOICEENTRY DJ_Here_We_Go[] = {
    { 186, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Time_Bonus[] = {
    { 166, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Reverse_Driving[] = {
    { 187, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Get_Passenger[] = {
    { 188, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Remain_Time[] = {
    { 171, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_TimeUp[] = {
    { 189, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_GameOver[] = {
    { 194, 0, 2147483647 },
    { 0, 0, 0 }
};
int tmp_tbl = 0;
int tmp_tbl2 = 0;
int tmp_time = 0;
int Sub_Sprite_Status;
int rew_mv_x;
int mtr_mv_x;
int tip_mv_x;
int sub_mv_x;
Float Sub_Time;
Uint32 spr_flag;
int TimeUp_Pos_x[2];
AngleR GameOver_Angle;
Uint16 GameOver_SharY;
int GameOver_Angle_Count;
Float GameOver_Time;
int GameOver_pix_x;
int *total_addr;
float pass_time_pos_x;
float pass_time_pos_y;
int Judgement;
int GetCombo;
int Max_Combo;
int ranking_vms_save_ok;
static NLsprarg pat[3][9];
static NLsprarg pat_op;
static NLsprarg spr_Std;
static NLsprarg spr_TC;
static NLsprarg spr_RTime;
static NLsprarg spr_TTake;
static NLsprarg spr_TDrm;
static NLsprarg spr_PTime;
static NLsprarg spr_RDrm;
static NLsprarg spr_Fare[3][8];
static NLsprarg spr_FDrm;
static NLsprarg spr_Combo;
static NLsprarg spr_SLever;
static NLsprarg spr_TimeUp;
static NLsprarg spr_GOVER[8];
static int *tc_addr;
static int *cdstart_addr;
static int *rtime_addr;
static int *add_rtime_addr;
static int *add_total_addr;
static int *shift_addr;
float pass_time_zm_x;
float pass_time_zm_y;
float pass_time_colorR;
float pass_time_colorG;
float pass_time_colorB;
static int *pass_time_addr;
static int *rew_addr;
static int *mtr_addr;
static int *tip_addr;
static int *num_pass_addr;
static float default_bar_mv_y;
static int default_x_inter;
static int HereWeGo_Frame;
static float Here_Pos_x;
static float We_Pos_x;
static float Go_Pos_x;
static int Go_Time;
static int RTime_Plus_Time;
static int G_TimeBK;
static int r_sound_flag;
static int TotalEarnd_Lamp;
static int Total_Lamp_Anime;
static int Default_Disp_Status;
static int PataPata_Anime[9];
static int pa_tbl[9];
static int pmtr_tbl[3][9];
static int totaltake_mv_x;
static int totaltake_mv_y;
static int TDrum_Round[8];
static int TDrum_Number[8];
static int TDrum_Stop[8];
static int TDStop_Count;
static int TDrum_Status;
static int TDrum_MaxNum;
static int Shift_BK;
static float shift_zm;
static Uint16 shift_ag;
static int PTime_X;
static int PTime_Y;
static int PTimeBK;
static int PTime_Status;
static NLpoint3 PTime_p1;
static NLpoint3 PTime_q1;
static NLpoint3 PTime_v1;
static float PTime_k1;
static float PTime_zm;
static int Pass_Time_Count;
static int FDrum_Round[7];
static int FDrum_Number[7];
static int FDrum_Stop[7];
static int FDStop_Count;
static int FDrum_Status;
static int FDrum_MaxNum;
static int subtotal;
int Rideoff_Flag;
static int fare_bar_mv_x;
static float fare_bar_mv_y;
static int fare_x_inter;
static int Fare_Lamp;
static int Fare_Lamp_Anime;
static int Fare_Disp_Status;
static int fare_bar_totaladd_x;
static float fare_bar_totaladd_y;
static int Fare_Anime[8];
static int fa_tbl[8];
static int fmtr_tbl[3][8];
static int Num_Bonus_Coin;
static int Bonus_Coin_Wait;
static int TimeBonus_Flag;
static int Time_Bonus_Time;
static int Fare_Homing_Time;
static int Passenger_Status;
static int RDrum_Round[2];
static int RDrum_Number[2];
static int RDrum_Stop[2];
static int RDStop_Count;
static int RDrum_Status;
static int Judge_Time;
static int judge_mv_x;
static float Judge_Ang_Ctrl;
static Uint16 Judge_Swing_Ang_y;
static int Judge_Swing_Flag;
static float Judge_Swing_Amp;
static float Judge_Swing_Z;
static int RevDrive_Time;
static int GetPass_Disp_Time;
static int OverArea_Time;
static int W_Country;
static int TimeUp_Pos_X;
static int TimeUp_Time;
static int TimeUp_Sound;
static int GOVER_St;
static int GOVER_Time;
static int GOVER_Sound;
static int RealTime_Rank_Money[100];
static int NowRank;
static int RealRank_Time;
static int RealRank_bar_inter;
static float RealRank_bar_mv_y;
static int RealRank_Status;
static int RealRank_Lamp;
static int TDrum_Kara01_Stop;
static int FDrum_Kara01_Stop;
static int RDrum_Kara01_Stop;
static int Sound_Checker[10];
static int Combo_Event_Manager;
static int Combo_Message;
static int pause_check;
static int pause_check_fare;
static int pause_check_rank;
static int pause_DJ;

/*
================
Init_nd_Sprite

Prepares everything that the game shows on top of the picture. The numbers that are shown are read through pointers; until a Start_... function sets
one, it points to a 0.
================
*/
void Init_nd_Sprite(void)
{
    int i;

    tc_addr = &dummy;
    cdstart_addr = &dummy;
    rtime_addr = &dummy;
    total_addr = &dummy;
    add_total_addr = &dummy;
    shift_addr = &dummy;
    pass_time_addr = &dummy;
    rew_addr = &dummy;
    mtr_addr = &dummy;
    tip_addr = &dummy;
    num_pass_addr = &dummy;

    for (i = 0; i < 10; i++) {
        Sound_Checker[i] = 0;
    }
    TDrum_Kara01_Stop = 1;
    FDrum_Kara01_Stop = 1;
    RDrum_Kara01_Stop = 1;

    Init_Global_Parm();
    Init_Standard();
    Init_Time_Count();
    Init_Remain_Time();
    Init_TotalDrum();
    Init_Pass_Fare();
    Init_Drum_Fare();
    Init_RankDrum();
    Init_Shift();
    Init_TimeUp();
    Init_sprCombo();

    GetCombo = 0;
    Max_Combo = 0;
    pause_check = 0;
    pause_check_fare = 0;
    pause_check_rank = 0;
    pause_DJ = 0;
}

/*
================
Init_Global_Parm

Only games by the arcade version's rules count for its ranking.
================
*/
void Init_Global_Parm(void)
{
    if (Game_No == GAME_CRAZY_BOX || !GetMenuMode(1)) {
        ranking_vms_save_ok = 1;
        Init_Ranking_Manager();
    } else {
        ranking_vms_save_ok = 0;
    }

    spr_flag = 0;
    HereWeGo_Frame = 0;
    Here_Pos_x = -320.0f;
    We_Pos_x = -320.0f;
    Go_Pos_x = 320.0f;
    Go_Time = 0;
    RTime_Plus_Time = 0;
    r_sound_flag = 0;
    Combo_Event_Manager = 0;
    Combo_Message = 99;
}

/*
================
Init_Ranking_Manager

Makes the list of the hundred best results that the player climbs during the game: the first twenty, then the eighty without a name but for the oldest
of them, whose place will be needed.
================
*/
static void Init_Ranking_Manager(void)
{
    int delete_rank;
    int i;

    for (i = 0; i < 20; i++) {
        RealTime_Rank_Money[i] = Taxi_BACKUP.acRanking[Game_No].topranking[i].money;
    }

    delete_rank = 0;
    for (i = 1; i < 80; i++) {
        if (Taxi_BACKUP.acRanking[Game_No].ranking[i].day < Taxi_BACKUP.acRanking[Game_No].ranking[delete_rank].day) {
            delete_rank = i;
        }
    }

    for (i = 0; i <= delete_rank - 1; i++) {
        RealTime_Rank_Money[20 + i] = Taxi_BACKUP.acRanking[Game_No].ranking[i].money;
    }
    if (delete_rank != 79) {
        for (i = delete_rank; i < 79; i++) {
            RealTime_Rank_Money[20 + i] = Taxi_BACKUP.acRanking[Game_No].ranking[i + 1].money;
        }
    }
    RealTime_Rank_Money[99] = 0;

    NowRank = 100;
    PlayerRank = 100;
}

/*
================
Init_Standard

The start values for the messages in the middle of the picture, and for all pictures that have no settings of their own.
================
*/
void Init_Standard(void)
{
    spr_Std.x = 320.0f;
    spr_Std.y = 240.0f;
    spr_Std.z = 0.2f;
    spr_Std.zm_x = 1.0f;
    spr_Std.zm_y = 1.0f;
    spr_Std.u1 = 1.0f;
    spr_Std.v1 = 1.0f;
    spr_Std.trnsl = 1.0f;
    spr_Std.u0 = 0.0f;
    spr_Std.v0 = 0.0f;
    spr_Std.ang = 0;
    spr_Std.attr = 0xA;
    spr_Std.listType = 2;
}

/*
================
Init_Time_Count

The start values for the digits of the countdown.
================
*/
void Init_Time_Count(void)
{
    spr_TC.x = 0.0f;
    spr_TC.y = 0.0f;
    spr_TC.z = 0.2f;
    spr_TC.zm_x = 1.0f;
    spr_TC.zm_y = 1.0f;
    spr_TC.u0 = 0.0f;
    spr_TC.v0 = 0.0f;
    spr_TC.u1 = 1.0f;
    spr_TC.v1 = 1.0f;
    spr_TC.ang = 0;
    spr_TC.attr = 0xA;
    spr_TC.trnsl = 1.0f;
    spr_TC.listType = 2;
}

/*
================
Init_sprCombo

The start values for the combo messages.
================
*/
void Init_sprCombo(void)
{
    spr_Combo.x = 320.0f;
    spr_Combo.y = 240.0f;
    spr_Combo.z = 0.2f;
    spr_Combo.zm_x = 1.0f;
    spr_Combo.zm_y = 1.0f;
    spr_Combo.u0 = 0.0f;
    spr_Combo.v0 = 0.0f;
    spr_Combo.u1 = 1.0f;
    spr_Combo.v1 = 1.0f;
    spr_Combo.ang = 0;
    spr_Combo.attr = 0x200A;
    spr_Combo.trnsl = 1.0f;
    spr_Combo.listType = 2;
}

/*
================
Init_Remain_Time

The bar with the time that is left begins above the picture and moves in from there.
================
*/
void Init_Remain_Time(void)
{
    default_bar_mv_y = -2.0f;
    default_x_inter = 0;
    TotalEarnd_Lamp = 0;
    Total_Lamp_Anime = 0;

    spr_RTime.x = 32.0f;
    spr_RTime.y = 84.0f;
    spr_RTime.z = 0.05f;
    spr_RTime.zm_x = 1.0f;
    spr_RTime.zm_y = 1.0f;
    spr_RTime.u0 = 0.0f;
    spr_RTime.v0 = 0.0f;
    spr_RTime.u1 = 1.0f;
    spr_RTime.v1 = 1.0f;
    spr_RTime.ang = 0;
    spr_RTime.attr = 0x200A;
    spr_RTime.trnsl = 1.0f;
    spr_RTime.listType = 2;

    G_TimeBK = 0;
}

/*
================
Init_TotalDrum

The drums of the total money: three zeros, and nothing in front of them.
================
*/
void Init_TotalDrum(void)
{
    int i;                                                  // our name

    spr_TDrm.x = 0.0f;
    spr_TDrm.y = 0.0f;
    spr_TDrm.z = 0.2f;
    spr_TDrm.zm_x = 1.0f;
    spr_TDrm.zm_y = 1.0f;
    spr_TDrm.u0 = 0.0f;
    spr_TDrm.v0 = 0.0f;
    spr_TDrm.u1 = 1.0f;
    spr_TDrm.v1 = 1.0f;
    spr_TDrm.ang = 0;
    spr_TDrm.attr = 0x200A;
    spr_TDrm.trnsl = 1.0f;
    spr_TDrm.listType = 2;

    for (i = 0; i < 8; i++) {
        TDrum_Round[i] = 0;
        if (i > 2) {
            TDrum_Number[i] = 10;
        } else {
            TDrum_Number[i] = 0;
        }
        TDrum_Stop[i] = 1;
    }
    TDrum_MaxNum = 2;
    TDStop_Count = 8;
    TDrum_Status = 3;
    Default_Disp_Status = 0;
    totaltake_mv_x = -6;
    totaltake_mv_y = 9;
}

/*
================
Init_Pass_Time

The start values for the passenger's time. PTime_Pos_Set must have set its place before.
================
*/
void Init_Pass_Time(void)
{
    spr_PTime.x = pass_time_pos_x;
    spr_PTime.y = pass_time_pos_y;
    spr_PTime.z = 0.1f;
    spr_PTime.zm_x = 0.5f;
    spr_PTime.zm_y = 0.5f;
    spr_PTime.u0 = 0.0f;
    spr_PTime.v0 = 0.0f;
    spr_PTime.u1 = 1.0f;
    spr_PTime.v1 = 1.0f;
    spr_PTime.ang = 0;
    spr_PTime.attr = 0x300A;
    spr_PTime.trnsl = 1.0f;
    spr_PTime.listType = 2;

    PTime_X = 0;
    PTime_Y = 0;
    PTimeBK = 0;
    Pass_Time_Count = 0;
}

/*
================
Init_RankDrum

The two drums of the rank. Their digits count down from 9.
================
*/
void Init_RankDrum(void)
{
    spr_RDrm.x = 0.0f;
    spr_RDrm.y = 0.0f;
    spr_RDrm.z = 0.2f;
    spr_RDrm.zm_x = 1.0f;
    spr_RDrm.zm_y = 2.0f;
    spr_RDrm.u0 = 0.0f;
    spr_RDrm.v0 = 0.0f;
    spr_RDrm.u1 = 1.0f;
    spr_RDrm.v1 = 1.0f;
    spr_RDrm.ang = 0;
    spr_RDrm.attr = 0xA;
    spr_RDrm.trnsl = 1.0f;
    spr_RDrm.listType = 2;

    RDrum_Round[0] = 0;
    RDrum_Stop[0] = 1;
    RDrum_Round[1] = 0;
    RDrum_Stop[1] = 1;
    RDStop_Count = 2;
    RDrum_Status = 0;
    RealRank_bar_inter = 0;
    RealRank_bar_mv_y = 0.0f;
    if (NowRank == 100) {
        RDrum_Number[1] = 0;
        RDrum_Number[0] = 0;
    } else {
        RDrum_Number[1] = NowRank / 10;
        RDrum_Number[0] = NowRank % 10;
        RDrum_Number[1] = 9 - RDrum_Number[1];
        RDrum_Number[0] = 9 - RDrum_Number[0];
    }
}

/*
================
Init_Drum_Fare

The drums of the fare, as Init_TotalDrum.
================
*/
void Init_Drum_Fare(void)
{
    int i;                                                  // our name

    fare_x_inter = 0;
    Fare_Lamp = 0;
    Fare_Lamp_Anime = 0;
    fare_bar_totaladd_x = 0;
    fare_bar_totaladd_y = 36.0f;
    Fare_Homing_Time = 0;
    Passenger_Status = 0;
    Fare_Disp_Status = 1;
    Num_Bonus_Coin = 0;
    Bonus_Coin_Wait = 0;
    TimeBonus_Flag = 0;

    pat_op.ang = 0;
    pat_op.u0 = 0.0f;
    pat_op.v0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.trnsl = 0.3f;
    pat_op.v1 = 1.0f;
    pat_op.attr = 0x2006;
    pat_op.x = 0.0f;
    pat_op.y = 0.0f;
    pat_op.z = 0.25f;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = 1.0f;
    pat_op.listType = 2;

    spr_FDrm.x = 0.0f;
    spr_FDrm.y = 0.0f;
    spr_FDrm.z = 0.28f;
    spr_FDrm.zm_x = 1.0f;
    spr_FDrm.zm_y = 1.0f;
    spr_FDrm.u0 = 0.0f;
    spr_FDrm.v0 = 0.0f;
    spr_FDrm.u1 = 1.0f;
    spr_FDrm.v1 = 1.0f;
    spr_FDrm.ang = 0;
    spr_FDrm.attr = 0xA;
    spr_FDrm.trnsl = 1.0f;
    spr_FDrm.listType = 2;

    for (i = 0; i < 7; i++) {
        FDrum_Round[i] = 0;
        if (i > 2) {
            FDrum_Number[i] = 10;
        } else {
            FDrum_Number[i] = 0;
        }
        FDrum_Stop[i] = 1;
    }
    FDrum_MaxNum = 2;
    FDStop_Count = 7;
    FDrum_Status = 3;
}

/*
================
Init_Pass_Fare

The fare as a counter whose digits are flaps in two halves: spr_Fare[0] has the lower halves, the other two the upper ones.
================
*/
void Init_Pass_Fare(void)
{
    int i;
    int j;

    fare_bar_mv_x = 0;
    fare_bar_mv_y = -2.0f;
    fare_x_inter = 0;
    Fare_Lamp = 0;
    Fare_Lamp_Anime = 0;
    fare_bar_totaladd_x = -5;
    fare_bar_totaladd_y = nlPow(fare_bar_totaladd_x, 2.0f);
    Fare_Homing_Time = 0;
    Passenger_Status = 0;

    pat_op.ang = 0;
    pat_op.u0 = 0.0f;
    pat_op.v0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.trnsl = 1.0f;
    pat_op.v1 = 1.0f;
    pat_op.attr = 0x6;
    pat_op.x = 0.0f;
    pat_op.y = 0.0f;
    pat_op.z = 0.25f;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = 1.0f;

    for (i = 0; i < 8; i++) {
        spr_Fare[0][i].u0 = 0.0f;
        spr_Fare[0][i].v0 = 0.0f;
        spr_Fare[0][i].u1 = 1.0f;
        spr_Fare[0][i].v1 = 0.5f;

        spr_Fare[1][i].u0 = -1.0f;
        spr_Fare[1][i].v0 = -0.5f;
        spr_Fare[1][i].u1 = 0.0f;
        spr_Fare[1][i].v1 = 0.0f;

        spr_Fare[2][i].u0 = -1.0f;
        spr_Fare[2][i].v0 = -0.5f;
        spr_Fare[2][i].u1 = 0.0f;
        spr_Fare[2][i].v1 = 0.0f;

        spr_Fare[0][i].attr = 0xE;
        spr_Fare[1][i].attr = 0x6;
        spr_Fare[2][i].attr = 0x6;

        for (j = 0; j < 3; j++) {
            spr_Fare[j][i].ang = 0;
            spr_Fare[j][i].x = 0.0f;
            spr_Fare[j][i].y = 240.0f;
            if (j == 1) {
                spr_Fare[j][i].z = 0.25f;
            } else {
                spr_Fare[j][i].z = 0.28f;
            }
            spr_Fare[j][i].zm_x = 1.0f;
            spr_Fare[j][i].zm_y = 0.5f;
            spr_Fare[j][i].ang = 0;
            spr_Fare[j][i].trnsl = 1.0f;
        }

        fa_tbl[i] = 0;
        if (i > 3 && i < 8) {
            fmtr_tbl[0][i] = 10;
        } else if (i == 3) {
            fmtr_tbl[0][i] = 11;
        } else {
            fmtr_tbl[0][i] = 9;
        }
        if (i > 3 && i < 8) {
            fmtr_tbl[1][i] = 10;
        } else if (i == 3) {
            fmtr_tbl[1][i] = 11;
        } else {
            fmtr_tbl[1][i] = 9;
        }
        fmtr_tbl[2][i] = 8;
        Fare_Anime[i] = 10;
    }

    Fare_Disp_Status = 0;
    Num_Bonus_Coin = 0;
    Bonus_Coin_Wait = 0;
    TimeBonus_Flag = 0;
}

/*
================
Init_Shift

The start values for the picture of the gear.
================
*/
void Init_Shift(void)
{
    spr_SLever.y = 388.0f;
    spr_SLever.x = 582.0f;
    spr_SLever.z = 0.2f;
    spr_SLever.zm_x = 1.0f;
    spr_SLever.zm_y = 1.0f;
    spr_SLever.u0 = 0.0f;
    spr_SLever.v0 = 0.0f;
    spr_SLever.u1 = 1.0f;
    spr_SLever.v1 = 1.0f;
    spr_SLever.ang = 0;
    spr_SLever.attr = 0xA;
    spr_SLever.trnsl = 1.0f;
    spr_SLever.listType = 2;

    Shift_BK = 0;
    shift_zm = 0.0f;
    shift_ag = 0;
}

/*
================
Init_TimeUp

The start values for the TIME UP sign.
================
*/
void Init_TimeUp(void)
{
    spr_TimeUp.x = 320.0f;
    spr_TimeUp.y = 240.0f;
    spr_TimeUp.z = 0.2f;
    spr_TimeUp.zm_x = 1.0f;
    spr_TimeUp.zm_y = 1.0f;
    spr_TimeUp.u0 = 0.0f;
    spr_TimeUp.v0 = 0.0f;
    spr_TimeUp.u1 = 1.0f;
    spr_TimeUp.v1 = 1.0f;
    spr_TimeUp.ang = 0;
    spr_TimeUp.attr = 0x200A;
    spr_TimeUp.listType = 2;

    TimeUp_Pos_X = -480;
    TimeUp_Time = 0;
    spr_TimeUp.trnsl = 1.0f;
    TimeUp_Sound = 0;
}

/*
================
Init_GameOver

The eight letters of GAME OVER, each a picture of its own, still too small to be seen.
================
*/
void Init_GameOver(void)
{
    int i;
    NLsprarg *spr;

    spr = spr_GOVER;
    for (i = 0; i < 8; i++, spr++) {
        spr->sprno = GameOver_Logo[i];
        spr->x = 320.0f;
        spr->y = 240.0f;
        spr->z = 2.0f;
        spr->zm_x = 0.0f;
        spr->zm_y = 0.0f;
        spr->u0 = 0.0f;
        spr->v0 = 0.0f;
        spr->u1 = 1.0f;
        spr->v1 = 1.0f;
        spr->attr = 0x200A;
        spr->trnsl = 0.0f;
        spr->ang = 0;
        spr->listType = 2;
    }

    GOVER_St = 0;
    GOVER_Time = 0;
    GOVER_Sound = 0;
}

static int Rank_Number = 0;
static int R_Gb_Time = 0;

/*
================
execSprite

Draws what is switched on in spr_flag, and the names of the special modes that the game is played in. While the game stands still, the voice is
silent.
================
*/
void execSprite(void)
{
    if (spr_flag & SPR_TIME_COUNT) {
        Put_Time_Count(0);
    }

    if (spr_flag & SPR_PASS_DEFAULT) {
        if (!(spr_flag & SPR_TIME_UP) && CourseMode != 2) {
            Put_Pass_Time();
        }
        Put_Drum_Fare();
    }
    if (spr_flag & SPR_TIME_BONUS) {
        Put_Time_Bonus();
    }

    if (CourseMode != 2) {
        if (spr_flag & SPR_PASS_JUDGEMENT) {
            Put_Pass_Judgement();
        }
        if (spr_flag & SPR_PASS_JUDGEMENT2) {
            Put_Pass_Judgement2();
        }
        if (spr_flag & SPR_PASS_RANKING) {
            Put_Pass_Ranking();
        }
    }

    if (spr_flag & SPR_DEFAULT2) {
        Put_Default();
    }
    if (spr_flag & SPR_DEFAULT) {
        Put_Default2();
    }

    if (spr_flag & SPR_REVERSE_DRIVING) {
        Put_ReverseDriving();
    }
    if (spr_flag & SPR_GET_PASSENGER) {
        Put_GetPassenger();
    }
    if (spr_flag & SPR_OVER_AREA) {
        Put_OverArea();
    }
    if (spr_flag & SPR_TIME_UP) {
        Put_TimeUp();
    }

    if (ReverseMode) {
        pfSetFont(0);
        pfSize(1.0f, 1.0f);
        pfSetZ(0.15f);
        pfColor(0xFF00FF00, 0xFFFFFF00, 0xFF00FF00, 0xFFFFFF00);
        pfTextPut(35, 425, "another day");
    }
    if (NoArrow_Mode || NoEro_Mode) {
        pfSetFont(0);
        pfSize(1.0f, 1.0f);
        pfSetZ(0.15f);
        if (NoArrow_Mode && !NoEro_Mode) {
            pfColor(0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF);
            pfTextPut(35, 407, "no arrows");
        } else if (!NoArrow_Mode && NoEro_Mode) {
            pfColor(0xFFFF0000, 0xFF88FFFF, 0xFFFF0000, 0xFF88FFFF);
            pfTextPut(35, 407, "no destination mark");
        } else if (NoArrow_Mode && NoEro_Mode) {
            pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
            pfTextPut(35, 407, "EXPERT");
        }
    }

    if (!PauseDC) {
        pause_DJ = 0;
    } else if (!pause_DJ) {
        gdc_StopStreamVoice(0);
        pause_DJ = 1;
    }
}

/*
================
Start_Time_Count

Shows *tc, a time in frames, as seconds.
================
*/
void Start_Time_Count(int *tc, int idx)
{
    tc_addr = tc;
    if (idx == 0) {
        spr_flag |= SPR_TIME_COUNT;
    }
}

/*
================
End_Time_Count

Hides what Start_Time_Count shows.
================
*/
void End_Time_Count(int idx)
{
    if (idx == 0) {
        spr_flag &= ~SPR_TIME_COUNT;
    }
}

/*
================
Start_Here_We_Go

Begins the words of the start from the first frame again.
================
*/
void Start_Here_We_Go(void)
{
    HereWeGo_Frame = 0;
    spr_flag |= SPR_HERE_WE_GO;
}

/*
================
End_Here_We_Go

Hides what Start_Here_We_Go shows.
================
*/
void End_Here_We_Go(void)
{
    spr_flag &= ~SPR_HERE_WE_GO;
}

/*
================
Start_Default2_Sprite

As Start_Default_Sprite, but without the drums of the money.
================
*/
void Start_Default2_Sprite(int *rtime, int *add_rtime, int *total, int *add_total, int *shift)
{
    rtime_addr = rtime;
    add_rtime_addr = add_rtime;
    total_addr = total;
    add_total_addr = add_total;
    shift_addr = shift;
    spr_flag |= SPR_DEFAULT2;
    Init_Remain_Time();
    Init_Shift();
}

/*
================
End_Default2_Sprite

Hides what Start_Default2_Sprite shows.
================
*/
void End_Default2_Sprite(void)
{
    spr_flag &= ~SPR_DEFAULT2;
}

/*
================
Start_Default_Sprite

Shows what is on the screen during the whole game: the time that is left, the money and the gear, and what is being added to time and money.
================
*/
void Start_Default_Sprite(int *rtime, int *add_rtime, int *total, int *add_total, int *shift)
{
    rtime_addr = rtime;
    add_rtime_addr = add_rtime;
    total_addr = total;
    add_total_addr = add_total;
    shift_addr = shift;
    spr_flag |= SPR_DEFAULT;
    Init_Remain_Time();
    if (CourseMode != 2) {
        Init_TotalDrum();
    }
    Init_Shift();
}

/*
================
End_Default_Sprite

Hides what Start_Default_Sprite shows.
================
*/
void End_Default_Sprite(void)
{
    spr_flag &= ~SPR_DEFAULT;
}

/*
================
Start_Pass_Default2_Sprite

As Start_Pass_Default_Sprite, with the fare on flaps instead of drums. Nothing draws it any more.
================
*/
void Start_Pass_Default2_Sprite(int *ptime)
{
    pass_time_addr = ptime;
    rew_addr = &GSystem.addTimeMoney;
    mtr_addr = &GSystem.addDistMoney;
    tip_addr = &GSystem.addTipMoney;
    spr_flag |= SPR_PASS_DEFAULT2;
    subtotal = 0;
    Init_Pass_Time();
    Init_Pass_Fare();
    Rideoff_Flag = 0;
}

/*
================
End_Pass_Default2_Sprite

Hides what Start_Pass_Default2_Sprite shows.
================
*/
void End_Pass_Default2_Sprite(void)
{
    spr_flag &= ~SPR_PASS_DEFAULT2;
}

/*
================
Start_Pass_Default_Sprite

Shows the passenger's time and the fare, from when a passenger gets in.
================
*/
void Start_Pass_Default_Sprite(int *ptime)
{
    pass_time_addr = ptime;
    rew_addr = &GSystem.addTimeMoney;
    mtr_addr = &GSystem.addDistMoney;
    tip_addr = &GSystem.addTipMoney;
    spr_flag |= SPR_PASS_DEFAULT;
    subtotal = 0;
    Init_Pass_Time();
    Init_Drum_Fare();
    Rideoff_Flag = 0;
}

/*
================
End_Pass_Default_Sprite

Hides what Start_Pass_Default_Sprite shows.
================
*/
void End_Pass_Default_Sprite(void)
{
    spr_flag &= ~SPR_PASS_DEFAULT;
}

/*
================
PTime_Pos_Set

Where the passenger's time is shown: halfway between the point and a place right of the middle of the picture.
================
*/
void PTime_Pos_Set(float _x, float _y)
{
    pass_time_pos_x = (_x - 420.0f) * 0.5f + 420.0f;
    pass_time_pos_y = (250.0f - _y) * 0.5f + 250.0f;
}

/*
================
PTime_Scale_Set

The size of the passenger's time.
================
*/
void PTime_Scale_Set(float zm_x, float zm_y)
{
    pass_time_zm_x = zm_x;
    pass_time_zm_y = zm_y;
}

/*
================
PTime_Color_Set

The color of the passenger's time, 0 to 1 for each part.
================
*/
void PTime_Color_Set(float colorR, float colorG, float colorB)
{
    pass_time_colorR = colorR;
    pass_time_colorG = colorG;
    pass_time_colorB = colorB;
}

/*
================
Pass_Rideoff

The passenger gets out. The time that was left is rounded up to the last frame of its second.
================
*/
void Pass_Rideoff(void)
{
    Fare_Disp_Status = 3;
    Rideoff_Flag = 1;
    if (*pass_time_addr % 60 != 59) {
        *pass_time_addr = *pass_time_addr + (60 - *pass_time_addr % 60) - 1;
    }
}

/*
================
Pass_Angry

Tells the display that the passenger has lost patience.
================
*/
void Pass_Angry(void)
{
    Passenger_Status = 1;
}

/*
================
Start_Time_Bonus

Shows for three seconds how much time the player has won.
================
*/
void Start_Time_Bonus(void)
{
    spr_flag |= SPR_TIME_BONUS;
    Time_Bonus_Time = 0;
}

/*
================
End_Time_Bonus

Hides what Start_Time_Bonus shows.
================
*/
void End_Time_Bonus(void)
{
    spr_flag &= ~SPR_TIME_BONUS;
}

/*
================
Start_Time_Plus

Nothing here draws what this switches on: Put_Time_Bonus calls Put_Time_Plus by itself.
================
*/
void Start_Time_Plus(void)
{
    spr_flag |= SPR_TIME_PLUS;
}

/*
================
End_Time_Plus

Hides what Start_Time_Plus shows.
================
*/
void End_Time_Plus(void)
{
    spr_flag &= ~SPR_TIME_PLUS;
}

/*
================
Start_Pass_Judgement2

As Start_Pass_Judgement, but at the bottom of the picture, without the bounce and the sound.
================
*/
void Start_Pass_Judgement2(int judge)
{
    spr_flag |= SPR_PASS_JUDGEMENT2;
    Judgement = judge;
    Judge_Time = 0;
}

/*
================
End_Pass_Judgement2

Hides what Start_Pass_Judgement2 shows.
================
*/
void End_Pass_Judgement2(void)
{
    spr_flag &= ~SPR_PASS_JUDGEMENT2;
}

/*
================
Start_Pass_Judgement

Shows how fast the passenger was brought to the destination.
================
*/
void Start_Pass_Judgement(int judge)
{
    if (Game_No == GAME_CRAZY_BOX) {
        return;
    }

    spr_flag |= SPR_PASS_JUDGEMENT;
    Judgement = judge;
    Judge_Time = 0;
    Judge_Swing_Ang_y = 0;
    Judge_Swing_Flag = 1;
    Judge_Swing_Amp = 0.5f;
    Judge_Swing_Z = 0.0f;
    Sound_Request(0x100002C, 0);
}

/*
================
End_Pass_Judgement

Hides what Start_Pass_Judgement shows.
================
*/
void End_Pass_Judgement(void)
{
    spr_flag &= ~SPR_PASS_JUDGEMENT;
}

/*
================
Add_Sec

Changes the judgement that is shown.
================
*/
void Add_Sec(int judge)
{
    Judgement = judge;
}

/*
================
Add_Sec_End

-2 is no judgement: nothing is shown any more.
================
*/
void Add_Sec_End(void)
{
    Judgement = -2;
}

/*
================
Start_Pass_Ranking

Shows the rank if the money is enough for a better one than before.
================
*/
void Start_Pass_Ranking(void)
{
    Init_RankDrum();
    if (Check_Pass_Ranking()) {
        spr_flag |= SPR_PASS_RANKING;
        RealRank_Time = 0;
        RealRank_Status = 0;
        RealRank_Lamp = 0;
    }
}

/*
================
End_Pass_Ranking

Hides what Start_Pass_Ranking shows.
================
*/
void End_Pass_Ranking(void)
{
    spr_flag &= ~SPR_PASS_RANKING;
}

/*
================
Check_Pass_Ranking

Looks up the rank that the money is worth now. If it is better than before, the drums begin to turn to it, and the result is 1.
================
*/
static int Check_Pass_Ranking(void)
{
    int i;
    int OldRank;
    int OldRank_P[2];
    int NowRank_P[2];

    OldRank = NowRank;
    if (NowRank == 100) {
        OldRank = 99;
    }
    for (i = 0; i < NowRank; i++) {
        if (RealTime_Rank_Money[i] < *total_addr) {
            if ((i + 1 == OldRank && NowRank != 100) || i + 1 == 100) {
                return 0;
            }

            NowRank = i + 1;
            OldRank_P[1] = OldRank / 10;
            OldRank_P[0] = OldRank % 10;
            NowRank_P[1] = NowRank / 10;
            NowRank_P[0] = NowRank % 10;
            Set_Rank_Drum_Round(OldRank_P, NowRank_P);
            PlayerRank = NowRank;
            return 1;
        }
    }
    return 0;
}

/*
================
Set_Rank_Drum_Round

How many steps each drum has to turn from the digits of t_tbl down to those of t_tbl2. [0] is the ones, [1] the tens.
================
*/
static void Set_Rank_Drum_Round(int *t_tbl, int *t_tbl2)
{
    RDStop_Count = 0;
    if (t_tbl[1] >= t_tbl2[1]) {
        RDrum_Round[1] = t_tbl[1] - t_tbl2[1];
    } else {
        RDrum_Round[1] = t_tbl[1] + 10 - t_tbl2[1];
    }
    if (RDrum_Round[1] == 0) {
        RDrum_Stop[1] = 1;
    } else {
        RDrum_Stop[1] = 0;
    }

    if (t_tbl[0] >= t_tbl2[0]) {
        RDrum_Round[0] = t_tbl[0] - t_tbl2[0];
    } else {
        RDrum_Round[0] = t_tbl[0] + 10 - t_tbl2[0];
    }
    if (RDrum_Round[0] == 0) {
        RDrum_Stop[0] = 1;
    } else {
        RDrum_Stop[0] = 0;
    }
}

/*
================
Start_ReverseDriving

Tells the player that the car goes the wrong way.
================
*/
void Start_ReverseDriving(void)
{
    if (Game_No != GAME_CRAZY_BOX && !NoArrow_Mode) {
        spr_flag |= SPR_REVERSE_DRIVING;
        Init_Standard();
        Voice_ShutUp(0);
        Voice_Request(DJ_Reverse_Driving, 0, 127, 0);
        RevDrive_Time = 0;
        W_Country = LOCATION;
    }
}

/*
================
End_ReverseDriving

Hides what Start_ReverseDriving shows.
================
*/
void End_ReverseDriving(void)
{
    spr_flag &= ~SPR_REVERSE_DRIVING;
}

/*
================
Start_GetPassenger

Tells the player to look for a passenger.
================
*/
void Start_GetPassenger(void)
{
    if (Game_No != GAME_CRAZY_BOX) {
        spr_flag |= SPR_GET_PASSENGER;
        Init_Standard();
        Voice_ShutUp(0);
        Voice_Request(DJ_Get_Passenger, 0, 127, 0);
        GetPass_Disp_Time = 0;
        W_Country = LOCATION;
    }
}

/*
================
End_GetPassenger

Hides what Start_GetPassenger shows.
================
*/
void End_GetPassenger(void)
{
    spr_flag &= ~SPR_GET_PASSENGER;
}

/*
================
Start_OverArea

Tells the player that the car has gone past the destination.
================
*/
void Start_OverArea(void)
{
    if (Game_No != GAME_CRAZY_BOX && !NoArrow_Mode) {
        spr_flag |= SPR_OVER_AREA;
        Init_Standard();
        Voice_ShutUp(0);
        Voice_Request(DJ_Reverse_Driving, 0, 127, 0);
        OverArea_Time = 0;
        W_Country = LOCATION;
    }
}

/*
================
End_OverArea

Hides what Start_OverArea shows.
================
*/
void End_OverArea(void)
{
    spr_flag &= ~SPR_OVER_AREA;
}

/*
================
Start_TimeUp

Shows TIME UP. The messages that ask the player to do something go.
================
*/
void Start_TimeUp(void)
{
    Init_TimeUp();
    spr_flag &= ~SPR_REVERSE_DRIVING;
    spr_flag &= ~SPR_GET_PASSENGER;
    spr_flag &= ~SPR_OVER_AREA;
    spr_flag |= SPR_TIME_UP;
}

/*
================
End_TimeUp

Hides TIME UP and stops all sounds and voices.
================
*/
void End_TimeUp(void)
{
    Sound_Init();
    Voice_Clear();
    spr_flag &= ~SPR_TIME_UP;
}

/*
================
Put_Time_Count

Draws the countdown in seconds. With idx 0 or less than a second left it uses the font; otherwise it turns the sprite digit over during the first
half of each second.
================
*/
static void Put_Time_Count(int idx)
{
    int cnt[2] = { 0 };
    Float tmp;
    int rem;                                                // our name

    Money_Array(cnt, *tc_addr / 60, 2);
    rem = *tc_addr % 60;

    spr_TC.x = 590.0f;
    spr_TC.y = 398.0f;
    if (*tc_addr < 60 || idx == 0) {
        pfCleanString();
        pfSetFont(1);
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfSize(1.0f, 1.0f);
        pfAddNumber(*tc_addr / 60, 1);
        pfLocate(574.0f, 382.0f);
        pfPuts(PF_STRING);
        return;
    }

    if (rem >= 30) {
        spr_TC.zm_x = 1.0f;
        spr_TC.sprno = Numeric[cnt[0]];
    } else {
        tmp = *tc_addr % 30;
        spr_TC.zm_x = nlAbs((int) tmp - 15) / 15.0f;
        if (tmp < 15.0f) {
            if (cnt[0] > 0) {
                spr_TC.sprno = Numeric[(cnt[0] - 1) % 10];
            } else {
                spr_TC.sprno = Numeric[0];
            }
        } else {
            if (cnt[0] > 0) {
                spr_TC.sprno = Numeric[cnt[0] % 10];
            } else {
                spr_TC.sprno = Numeric[0];
            }
        }
    }

    spr_TC.ang = 0;
    nlSprPut(&spr_TC);
}

/*
================
Put_Here_We_Go

Plays the start voice and steps through "Here", "We" and "Go" at the start of a game while tim is between 1 and 336 frames.
================
*/
void Put_Here_We_Go(int tim)
{
    if (tim > 0 && tim <= 336) {
        HereWeGo_Frame++;
        spr_Std.attr = 0x200A;
        if (HereWeGo_Frame == 1) {
            Voice_ShutUp(0);
            Voice_Request(DJ_Here_We_Go, 0, 127, 0);
        }

        if (HereWeGo_Frame >= 222 && HereWeGo_Frame <= 241) {
            Put_Here();
        } else if (HereWeGo_Frame >= 244 && HereWeGo_Frame <= 263) {
            Put_We();
        } else if (HereWeGo_Frame >= 266 && HereWeGo_Frame <= 326) {
            Put_Go();
        }
    }
}

/*
================
Put_Here

Slides two copies of "Here" from the sides of the screen to the middle.
================
*/
static void Put_Here(void)
{
    nlObjPutSetFadeColor(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
    HomingPosX(0.2f, 0.0f, &Here_Pos_x);
    if (Here_Pos_x >= -6.0f) {
        spr_Std.trnsl = 1.0f;
    } else {
        spr_Std.trnsl = 0.5f;
    }
    spr_Std.ang = 0;
    nd_SprPut(&spr_Std, txn_ST_Start_H, Here_Pos_x + 320.0f, 240.0f);
    nd_SprPut(&spr_Std, txn_ST_Start_H, 320.0f - Here_Pos_x, 240.0f);
    ResetFadeColor();
}

/*
================
Put_We

Slides two copies of "We" from the sides of the screen to the middle.
================
*/
static void Put_We(void)
{
    nlObjPutSetFadeColor(1.0f, 164.0f / 255.0f, 41.0f / 255.0f);
    HomingPosX(0.2f, 0.0f, &We_Pos_x);
    spr_Std.ang = 0;
    if (We_Pos_x >= -6.0f) {
        spr_Std.trnsl = 1.0f;
    } else {
        spr_Std.trnsl = 0.5f;
    }
    nd_SprPut(&spr_Std, txn_ST_Start_W, We_Pos_x + 320.0f, 240.0f);
    nd_SprPut(&spr_Std, txn_ST_Start_W, 320.0f - We_Pos_x, 240.0f);
    ResetFadeColor();
}

/*
================
Put_Go

Zooms "Go" out and fades it away in the middle of the screen.
================
*/
static void Put_Go(void)
{
    Go_Time = (Go_Time + 1) % 30;
    nlObjPutSetFadeColor(254.0 / 255.0, 73.0 / 255.0, 0.0f);
    spr_Std.zm_x += 0.1f;
    spr_Std.zm_y = spr_Std.zm_x;
    spr_Std.ang = 0;
    if (spr_Std.trnsl > 0.0f) {
        spr_Std.trnsl -= 0.02f;
    }
    nd_SprPut(&spr_Std, 99, Go_Pos_x, 240.0f);
    ResetFadeColor();
}

/*
================
Put_Default

Draws the time that is left and the gear, without the drums of the total money.
================
*/
static void Put_Default(void)
{
    if (Game_No == GAME_CRAZY_BOX) {
        Put_Remain_Time_Mini();
    } else if (GetMenuMode(1)) {
        Put_Remain_Time_Mini();
    } else {
        Put_Remain_Time();
    }
    Put_ShiftLever();
}

/*
================
Put_Default2

Draws the time that is left, the gear, and outside Crazy Box the drums of the total money.
================
*/
static void Put_Default2(void)
{
    if (Game_No != GAME_CRAZY_BOX) {
        if (GetMenuMode(1)) {
            Put_Remain_Time_Mini();
        } else {
            Put_Remain_Time();
        }
        Put_Drum_TotalMeter();
    } else {
        Put_Remain_Time_Mini();
    }
    Put_ShiftLever();
}

/*
================
Put_Remain_Time

Draws the remaining game time in seconds, plays the warning voice as ten seconds remain, and blinks red with a beep through the final ten seconds.
================
*/
static void Put_Remain_Time(void)
{
    int G_TimeR;
    int G_TimeR2;
    int G_Time100 = 0;
    int G_Time;                                             // our name
    int G_Time10;                                           // our name
    int G_Time1;                                            // our name

    Add_Remain_Time();

    G_Time = *rtime_addr / 60;
    if (*rtime_addr == 659) {
        Voice_ShutUp(0);
        Voice_Request(DJ_Remain_Time, 0, 127, 0);
    }

    if (G_Time > 999) {
        G_TimeR = 999;
    } else {
        G_TimeR = G_Time;
    }

    G_TimeR2 = G_TimeR;
    if (G_Time >= 100) {
        G_Time100 = G_TimeR / 100;
        G_TimeR2 = G_TimeR - G_Time100 * 100;
    }
    G_Time10 = G_TimeR2 / 10;
    G_Time1 = G_TimeR2 % 10;

    Default_Bar_Move();

    spr_RTime.attr = 0x200E;
    spr_RTime.v1 = 1.0f;
    spr_RTime.zm_y = 1.0f;
    spr_RTime.ang = 0;

    if (Rideoff_Flag == 1 || G_TimeR > 10 || G_TimeR <= 0) {
        if (G_TimeR <= 10) {
            nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
        } else {
            nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
        }
        spr_RTime.x = 32.0f;
        spr_RTime.y = 84.0f;
        if (G_Time100 != 0) {
            spr_RTime.sprno = NumericT[G_Time100];
            nlSprPut(&spr_RTime);
        }
        spr_RTime.sprno = NumericT[G_Time10];
        spr_RTime.x = 74.0f;
        nlSprPut(&spr_RTime);
        spr_RTime.sprno = NumericT[G_Time1];
        spr_RTime.x = 116.0f;
        nlSprPut(&spr_RTime);
    } else {
        if ((G_TimeBK < 10 && G_TimeR <= 10 && G_TimeR >= 7)
                || (G_TimeBK < 7 && G_TimeR <= 6 && G_TimeR >= 4)
                || (G_TimeBK < 5 && G_TimeR <= 3 && G_TimeR >= 1)) {
            nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
            spr_RTime.x = 32.0f;
            spr_RTime.y = 84.0f;
            if (G_Time100 != 0) {
                spr_RTime.sprno = NumericT[G_Time100];
                nlSprPut(&spr_RTime);
            }
            spr_RTime.sprno = NumericT[G_Time10];
            spr_RTime.x = 74.0f;
            nlSprPut(&spr_RTime);
            spr_RTime.sprno = NumericT[G_Time1];
            spr_RTime.x = 116.0f;
            nlSprPut(&spr_RTime);
        }
    }

    if (G_TimeR <= 10) {
        nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    }
    Put_GameTime_Bar();
    ResetFadeColor();

    if ((G_TimeBK > 20 && G_TimeR <= 10 && G_TimeR >= 7)
            || (G_TimeBK > 15 && G_TimeR <= 6 && G_TimeR >= 4)
            || (G_TimeBK > 10 && G_TimeR <= 3 && G_TimeR >= 1)) {
        if (!Rideoff_Flag) {
            if (G_TimeR <= 10 && G_TimeR >= 7) {
                Sound_Request(0x100002D, 0);
            }
            if (G_TimeR <= 6 && G_TimeR >= 4) {
                Sound_Request(0x100002D, 0);
            }
            if (G_TimeR <= 3 && G_TimeR >= 1) {
                Sound_Request(0x100002D, 0);
            }
        }
        G_TimeBK = 0;
    }
    G_TimeBK++;
}

static int RTime_Locate_X_Table[] = { 32, 74, 116, 152, 186, 212 };
static int RTime_Locate_X_sec_Table[] = { 74, 116, 150, 176 };

/*
================
Put_Remain_Time_Mini

Draws the remaining time in minutes, seconds and hundredths for timed modes and Crazy Box, turning red and beeping each second during the last ten.
================
*/
static void Put_Remain_Time_Mini(void)
{
    int G_Time[6];
    int i;
    int rtime;
    int keta = 0;
    int min;                                                // our name
    int sec;                                                // our name
    int msec;                                               // our name

    if (CourseMode == 2 && MiniGame_No == BOX_JUMP) {
        return;
    }

    if (Game_No == GAME_CRAZY_BOX && Timer_Stop_Flag) {
        rtime = *rtime_addr + 1;
    } else {
        rtime = *rtime_addr;
    }

    if (rtime > 359999) {
        rtime = 359999;
    }
    min = rtime / 3600;
    sec = (rtime - min * 3600) / 60;
    msec = ((rtime % 60) * 100) / 60;

    if (rtime == 600) {
        Voice_ShutUp(0);
        Voice_Request(DJ_Remain_Time, 0, 127, 0);
    }

    G_Time[0] = min / 10;
    G_Time[1] = min % 10;
    G_Time[2] = sec / 10;
    G_Time[3] = sec % 10;
    G_Time[4] = msec / 10;
    G_Time[5] = msec % 10;

    if (Game_No != GAME_CRAZY_BOX) {
        Default_Bar_Move();
    }

    spr_RTime.attr = 0x200E;
    spr_RTime.v1 = 1.0f;
    spr_RTime.ang = 0;
    spr_RTime.z = 0.04f;

    if (rtime <= 600) {
        nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    } else {
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    }
    spr_RTime.y = 84.0f;

    if (G_Time[0] != 0 || G_Time[1] != 0) {
        if (G_Time[0] != 0) {
            spr_RTime.x = RTime_Locate_X_Table[0];
            spr_RTime.sprno = NumericT[G_Time[0]];
            spr_RTime.zm_x = 1.0f;
            spr_RTime.zm_y = 1.0f;
            nlSprPut(&spr_RTime);
        } else {
            keta = 36;
        }
        for (i = 1; i < 6; i++) {
            spr_RTime.x = RTime_Locate_X_Table[i] - keta;
            spr_RTime.sprno = NumericT[G_Time[i]];
            if (i >= 4) {
                spr_RTime.zm_x = 0.5f;
                spr_RTime.zm_y = 0.5f;
            } else {
                spr_RTime.zm_x = 1.0f;
                spr_RTime.zm_y = 1.0f;
            }
            nlSprPut(&spr_RTime);
        }

        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        if (rtime <= 600) {
            pfColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        } else {
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        }
        if (G_Time[0] != 0) {
            nd_SprPut(&spr_RTime, 16, 96.0f, 34.0f);
            nd_SprPut(&spr_RTime, 16, 174.0f, 34.0f);
            nd_SprPut(&spr_RTime, 16, 182.0f, 34.0f);
        } else {
            nd_SprPut(&spr_RTime, 16, 64.0f, 34.0f);
            nd_SprPut(&spr_RTime, 16, 142.0f, 34.0f);
            nd_SprPut(&spr_RTime, 16, 150.0f, 34.0f);
        }
    } else {
        for (i = 2; i < 6; i++) {
            spr_RTime.x = RTime_Locate_X_sec_Table[i - 2];
            spr_RTime.sprno = NumericT[G_Time[i]];
            if (i >= 4) {
                spr_RTime.zm_x = 0.5f;
                spr_RTime.zm_y = 0.5f;
            } else {
                spr_RTime.zm_x = 1.0f;
                spr_RTime.zm_y = 1.0f;
            }
            nlSprPut(&spr_RTime);
        }

        pfSetFont(2);
        pfSize(1.0f, 1.0f);
        if (rtime <= 600) {
            pfColor(0xFFFF0000, 0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
        } else {
            pfColor(0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00, 0xFFFFFF00);
        }
        nd_SprPut(&spr_RTime, 16, 142.0f, 34.0f);
        nd_SprPut(&spr_RTime, 16, 150.0f, 34.0f);
    }

    if (rtime <= 600) {
        nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    }
    Put_GameTime_Bar();
    ResetFadeColor();

    if (rtime <= 600 && rtime > 0 && rtime % 60 == 0) {
        if (!Rideoff_Flag && !r_sound_flag) {
            Sound_Request(0x100002D, 0);
            r_sound_flag = 1;
        }
    }
    if (rtime % 60 != 0 && r_sound_flag == 1) {
        r_sound_flag = 0;
    }
}

/*
================
Default_Bar_Move

Slides the top status bar into place at the start of a game and steps the lamp flicker animation.
================
*/
static void Default_Bar_Move(void)
{
    if (Default_Disp_Status == 0) {
        if (default_x_inter < 10) {
            default_x_inter++;
        } else {
            default_x_inter = 10;
            Default_Disp_Status = 1;
        }
    } else if (Default_Disp_Status == 1) {
        if (default_bar_mv_y < 1.0f) {
            default_bar_mv_y += 0.1f;
        } else {
            Sound_Request(0x100002F, 0);
            Default_Disp_Status = 2;
        }
        if (default_bar_mv_y > 1.0f) {
            default_bar_mv_y = 1.0f;
        }
    }
    Lamp_Animation();
}

/*
================
Lamp_Animation

Flickers the lamps of the total-earnings and fare displays on when they appear, then leaves them lit.
================
*/
static void Lamp_Animation(void)
{
    if (Default_Disp_Status == 2 && Total_Lamp_Anime < 48) {
        Total_Lamp_Anime++;
        if (Total_Lamp_Anime >= 1 && Total_Lamp_Anime <= 3) {
            TotalEarnd_Lamp = 1;
        } else if (Total_Lamp_Anime >= 4 && Total_Lamp_Anime <= 5) {
            TotalEarnd_Lamp = 2;
        } else if (Total_Lamp_Anime >= 6 && Total_Lamp_Anime <= 8) {
            TotalEarnd_Lamp = 1;
        } else if (Total_Lamp_Anime >= 13 && Total_Lamp_Anime <= 15) {
            TotalEarnd_Lamp = 1;
        } else if (Total_Lamp_Anime >= 16 && Total_Lamp_Anime <= 17) {
            TotalEarnd_Lamp = 2;
        } else if (Total_Lamp_Anime >= 18 && Total_Lamp_Anime <= 20) {
            TotalEarnd_Lamp = 1;
        } else if (Total_Lamp_Anime >= 48) {
            TotalEarnd_Lamp = 2;
        } else {
            TotalEarnd_Lamp = 0;
        }
    }

    if (Fare_Disp_Status == 2 && Fare_Lamp_Anime < 48) {
        Fare_Lamp_Anime++;
        if (Fare_Lamp_Anime >= 1 && Fare_Lamp_Anime <= 3) {
            Fare_Lamp = 1;
        } else if (Fare_Lamp_Anime >= 4 && Fare_Lamp_Anime <= 5) {
            Fare_Lamp = 2;
        } else if (Fare_Lamp_Anime >= 6 && Fare_Lamp_Anime <= 8) {
            Fare_Lamp = 1;
        } else if (Fare_Lamp_Anime >= 13 && Fare_Lamp_Anime <= 15) {
            Fare_Lamp = 1;
        } else if (Fare_Lamp_Anime >= 16 && Fare_Lamp_Anime <= 17) {
            Fare_Lamp = 2;
        } else if (Fare_Lamp_Anime >= 18 && Fare_Lamp_Anime <= 20) {
            Fare_Lamp = 1;
        } else if (Fare_Lamp_Anime >= 48) {
            Fare_Lamp = 2;
        } else {
            Fare_Lamp = 0;
        }
    }
}

/*
================
Put_GameTime_Bar

Draws the label bar behind the remaining game time.
================
*/
static void Put_GameTime_Bar(void)
{
    spr_RTime.x = 158.0f;
    spr_RTime.y = 96.0f;
    spr_RTime.attr = 0x200B;
    spr_RTime.sprno = 15;
    spr_RTime.u0 = 0.0f;
    spr_RTime.u1 = 1.0f;
    spr_RTime.v0 = 0.0f;
    spr_RTime.v1 = 1.0f;
    spr_RTime.zm_x = 1.0f;
    spr_RTime.zm_y = 1.0f;
    spr_RTime.ang = 0;
    nlSprPut(&spr_RTime);
    spr_RTime.zm_x = 1.0f;
    spr_RTime.zm_y = 1.0f;
}

/*
================
Add_Remain_Time

Transfers bonus time into the remaining game time one second per frame.
================
*/
static void Add_Remain_Time(void)
{
    if (*add_rtime_addr > 0) {
        if (*add_rtime_addr < 60) {
            *rtime_addr += *add_rtime_addr;
            *add_rtime_addr = 0;
        } else {
            *rtime_addr += 60;
            *add_rtime_addr -= 60;
        }
    }
}

/*
================
Put_Drum_TotalMeter

Adds earned fare to the total money, starts the total-earnings drums and rank update, stops the drum sound when all drums settle or the game pauses,
and draws the drums.
================
*/
static void Put_Drum_TotalMeter(void)
{
    int t_tbl[8] = { 0 };
    int t_tbl2[8] = { 0 };

    if (Fare_Disp_Status == 9) {
        if (*add_total_addr != 0) {
            *total_addr += *add_total_addr;
            if (*total_addr > 99999999) {
                *total_addr = 99999999;
            }
            Money_Array(t_tbl2, *total_addr, 8);
            Set_Drum_Round(t_tbl, t_tbl2);
            *add_total_addr = 0;
            Sound_Request(0x1000015, 0);
            TDrum_Kara01_Stop = 0;
            if (ranking_vms_save_ok) {
                Start_Pass_Ranking();
            }
        }
    }

    if (TDrum_Stop[7] == 1 && TDrum_Stop[6] == 1 && TDrum_Stop[5] == 1 && TDrum_Stop[4] == 1
            && TDrum_Stop[3] == 1 && TDrum_Stop[2] == 1 && TDrum_Stop[1] == 1 && TDrum_Stop[0] == 1
            && TDrum_Kara01_Stop == 0) {
        Sound_Request(0x2000015, 0);
        TDrum_Kara01_Stop = 1;
    }

    if (!PauseDC) {
        pause_check = 0;
    } else if (!pause_check) {
        Sound_Request(0x2000015, 0);
        pause_check = 1;
    }

    Put_TotalDrum();
}

/*
================
Set_Drum_Round

Sets how many steps each total-earnings drum turns and its starting digit so it lands on the digits of t_tbl2. It returns no value, and
nobody asks for one.
================
*/
static int Set_Drum_Round(int *t_tbl, int *t_tbl2)
{
    int i;
    int chk = 0;

    TDStop_Count = 0;
    for (i = 7; i >= 0; i--) {
        if (t_tbl2[i] != 0 && t_tbl2[i] != 10 && TDrum_MaxNum < i) {
            TDrum_MaxNum = i;
        }

        TDrum_Round[i] = i + 11;
        if (t_tbl2[i] - i - 1 < 0) {
            if (TDrum_MaxNum < i) {
                t_tbl2[i] += 11;
            } else {
                t_tbl2[i] += 10;
            }
            chk = 1;
        }

        if (TDrum_MaxNum < i) {
            TDrum_Number[i] = (t_tbl2[i] - i - 1) % 11;
        } else {
            TDrum_Number[i] = (t_tbl2[i] - i - 1) % 10;
        }
        if (chk == 1) {
            if (TDrum_MaxNum < i) {
                t_tbl2[i] -= 11;
            } else {
                t_tbl2[i] -= 10;
            }
        }

        TDrum_Stop[i] = 0;
    }
}

/*
================
Put_TotalDrum

Draws the total-money drums and their frame, dimming them while the fare counter's lamp is flashing and the total counter's is dark.
================
*/
static void Put_TotalDrum(void)
{
    if (TotalEarnd_Lamp == 0 && Fare_Lamp_Anime > 0 && Total_Lamp_Anime == 48) {
        nlObjPutSetFadeColor(0.55f, 0.55f, 0.55f);
    } else {
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    }
    TotalDrum_Move();
    TotalDrum_Put();
    TotalDrum_Put_Etc();
}

/*
================
TotalDrum_Move

Steps the rolling animation of the total-money drums while at least one digit is still turning.
================
*/
static void TotalDrum_Move(void)
{
    if (TDrum_Stop[7] == 0 || TDrum_Stop[6] == 0 || TDrum_Stop[5] == 0 || TDrum_Stop[4] == 0 ||
            TDrum_Stop[3] == 0 || TDrum_Stop[2] == 0 || TDrum_Stop[1] == 0 || TDrum_Stop[0] == 0) {
        TDrum_Status = (TDrum_Status + 1) % 4;
    }
}

static int TotalDrum_Meter[] = { txn_ST_TotalEarndNo_0, txn_ST_TotalEarndNo_1, txn_ST_TotalEarndNo_2, txn_ST_TotalEarndNo_3, txn_ST_TotalEarndNo_4, txn_ST_TotalEarndNo_5, txn_ST_TotalEarndNo_6, txn_ST_TotalEarndNo_7, txn_ST_TotalEarndNo_8, txn_ST_TotalEarndNo_9, txn_ST_TotalEarndNo_space };
int Num_TotalDrum_Meter = 11;
static int TotalDrum_CMeter[] = { txn_ST_TotalEarndNo_s0, txn_ST_TotalEarndNo_s1, txn_ST_TotalEarndNo_s2, txn_ST_TotalEarndNo_s3, txn_ST_TotalEarndNo_s4, txn_ST_TotalEarndNo_s5, txn_ST_TotalEarndNo_s6, txn_ST_TotalEarndNo_s7, txn_ST_TotalEarndNo_s8, txn_ST_TotalEarndNo_s9, txn_ST_TotalEarndNo_space };

/*
================
TotalDrum_Put

Advances and draws the eight spinning digit drums of the total money, playing a click as each drum stops.
================
*/
static void TotalDrum_Put(void)
{
    int i;
    int drm_plus;

    for (i = 0; i < 8; i++) {
        if (TDrum_Status == 0) {
            if (TDrum_Round[i] > 0) {
                TDrum_Round[i]--;
                if (i > TDrum_MaxNum) {
                    TDrum_Number[i] = (TDrum_Number[i] + 1) % 11;
                } else {
                    TDrum_Number[i] = (TDrum_Number[i] + 1) % 10;
                }
            } else if (TDrum_Stop[i] == 0) {
                TDrum_Stop[i] = 1;
                Sound_Request(0x100002A, 0);
            }
        }

        if (i == 1 || i == 2) {
            drm_plus = -6;
        } else if (i == 3) {
            drm_plus = 2;
        } else if (i == 4 || i == 5) {
            drm_plus = 10;
        } else if (i == 6) {
            drm_plus = 18;
        } else if (i == 7) {
            drm_plus = 26;
        } else {
            drm_plus = -14;
        }

        if (i < 2) {
            spr_TDrm.sprno = TotalDrum_CMeter[TDrum_Number[i]];
        } else {
            spr_TDrm.sprno = TotalDrum_Meter[TDrum_Number[i]];
        }

        spr_TDrm.attr = 0x200E;
        spr_TDrm.v0 = 0.0f;
        if (TDrum_Stop[i] == 0) {
            spr_TDrm.v1 = 1.0f - TDrum_Status * 0.25f;
            spr_TDrm.zm_y = 1.0f - TDrum_Status * 0.25f;
        } else {
            spr_TDrm.v1 = 1.0f;
            spr_TDrm.zm_y = 1.0f;
        }

        spr_TDrm.x = (8 - i) * 24 + 394 + drm_plus;
        totaltake_mv_y = totaltake_mv_x * totaltake_mv_x;
        spr_TDrm.y = totaltake_mv_y + 27;
        Total_DMoney_DropDown(i);
        spr_TDrm.ang = 0;
        spr_TDrm.listType = 0;
        nlSprPut(&spr_TDrm);

        if (TDrum_Stop[i] == 0 && Default_Disp_Status == 2) {
            spr_TDrm.y -= 16.0f;
            if (i < 2) {
                spr_TDrm.sprno = TotalDrum_CMeter[(TDrum_Number[i] + 1) % 10];
            } else {
                if (i > TDrum_MaxNum) {
                    spr_TDrm.sprno = TotalDrum_Meter[(TDrum_Number[i] + 1) % 11];
                } else {
                    spr_TDrm.sprno = TotalDrum_Meter[(TDrum_Number[i] + 1) % 10];
                }
            }
            spr_TDrm.attr = 0x2006;
            spr_TDrm.zm_y = TDrum_Status * 0.25f;
            spr_TDrm.v0 = 1.0f - TDrum_Status * 0.25f;
            spr_TDrm.v1 = 1.0f;
            spr_TDrm.listType = 0;
            nlSprPut(&spr_TDrm);
        }
    }

    if (TDrum_Stop[TDStop_Count] == 1) {
        TDStop_Count++;
    }
}

/*
================
Total_DMoney_DropDown

Clips and positions a total-money digit drum while the total-money bar is dropping open at the start of a game.
================
*/
static void Total_DMoney_DropDown(int tbl_no)
{
    if (Default_Disp_Status == 0) {
        spr_TDrm.zm_y = 0.0f;
    } else if (Default_Disp_Status == 1) {
        if (default_bar_mv_y >= 0.0f) {
            spr_TDrm.zm_y = default_bar_mv_y;
            spr_TDrm.u1 = 1.0f;
            spr_TDrm.v1 = 0.0f;
            spr_TDrm.u0 = 0.0f;
            spr_TDrm.v0 = -default_bar_mv_y;
            spr_TDrm.attr = 0x2006;
            spr_TDrm.y = totaltake_mv_y + 12;
        } else {
            spr_TDrm.u0 = 0.0f;
            spr_TDrm.v0 = 0.0f;
            spr_TDrm.u1 = 0.0f;
            spr_TDrm.v1 = 0.0f;
            spr_TDrm.zm_y = 0.0f;
        }
    }
}

/*
================
TotalDrum_Put_Etc

Draws the frame, currency symbols, side caps and shadow around the total-money drums.
================
*/
static void TotalDrum_Put_Etc(void)
{
    float ub_loc_y;
    float b_zm;
    float d_mv_y;

    pat_op.ang = 0;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = 1.0f;
    pat_op.trnsl = 1.0f;
    pat_op.y = totaltake_mv_y + 2;
    pat_op.v0 = 0.0f;
    if (default_x_inter != 0) {
        pat_op.x = 500.0f;
        pat_op.attr = 0xB;
        pat_op.sprno = TotalDrum_Bar[TotalEarnd_Lamp];
        pat_op.u0 = 0.0f;
        pat_op.u1 = pat_op.zm_x = default_x_inter * 0.05f;
        pat_op.z = 0.1f;
        pat_op.v1 = 1.0f;
        pat_op.ang = 0;
        nlSprPut(&pat_op);

        if (default_bar_mv_y < 0.0f) {
            ub_loc_y = 0.0f;
        } else {
            ub_loc_y = default_bar_mv_y * 16.0f;
        }
        pat_op.sprno = FDrum_Bar[Fare_Lamp];
        pat_op.y = ub_loc_y + 19.0f + totaltake_mv_y;
        nlSprPut(&pat_op);

        pat_op.sprno = TotalDrum_Bar[TotalEarnd_Lamp];
        pat_op.attr = 0x9;
        pat_op.y = totaltake_mv_y + 2;
        pat_op.u0 = 1.0f - default_x_inter * 0.05f;
        pat_op.x = 500.0f;
        pat_op.u1 = 1.0f;
        nlSprPut(&pat_op);

        pat_op.sprno = FDrum_Bar[Fare_Lamp];
        pat_op.y = ub_loc_y + 19.0f + totaltake_mv_y;
        nlSprPut(&pat_op);
        pat_op.z = 0.2f;
    }

    pat_op.x = 500.0f;
    pat_op.y = totaltake_mv_y + 2;
    pat_op.attr = 0x6;
    pat_op.v0 = 0.0f;
    pat_op.ang = 0;
    if (Default_Disp_Status == 0) {
        pat_op.zm_y = 0.0f;
    } else if (Default_Disp_Status == 1) {
        if (default_bar_mv_y >= 0.0f) {
            pat_op.zm_y = default_bar_mv_y;
            pat_op.v0 = 1.0f - default_bar_mv_y;
            pat_op.v1 = 1.0f;
        } else {
            pat_op.zm_y = 0.0f;
            pat_op.v0 = 0.0f;
            pat_op.v1 = 0.0f;
        }
    } else {
        pat_op.zm_y = 1.0f;
        pat_op.v1 = 1.0f;
    }

    pat_op.attr = 0x2006;
    pat_op.sprno = txn_ST_TotalEarndNo_doll;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 428.0f;
    pat_op.y = totaltake_mv_y + 11;
    pat_op.zm_x = 1.0f;
    pat_op.listType = 0;
    nlSprPut(&pat_op);

    if (*total_addr > 99999) {
        pat_op.sprno = txn_ST_TotalEarndNo_conma;
    } else {
        pat_op.sprno = txn_ST_TotalEarndNo_space2;
    }
    pat_op.zm_x = 1.0f;
    pat_op.x = 488.0f;
    pat_op.y = totaltake_mv_y + 11;
    nlSprPut(&pat_op);

    pat_op.sprno = txn_ST_TotalEarndNo_dot;
    pat_op.zm_x = 1.0f;
    pat_op.x = 544.0f;
    pat_op.y = totaltake_mv_y + 11;
    nlSprPut(&pat_op);

    pat_op.sprno = txn_ST_F_TE_Pipe;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.v1 = 1.0f;
    pat_op.x = 418.0f;
    pat_op.y = totaltake_mv_y + 11;
    pat_op.z = 0.29f;
    pat_op.zm_x = 1.0f;
    if (default_bar_mv_y >= 0.0f) {
        pat_op.zm_y = default_bar_mv_y * 0.5f;
        pat_op.v0 = (1.0f - default_bar_mv_y) * 0.5f;
    }
    pat_op.listType = 2;
    nlSprPut(&pat_op);

    pat_op.attr = 0xE;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 582.0f;
    pat_op.y = totaltake_mv_y + 11;
    pat_op.z = 0.29f;
    pat_op.zm_x = 1.0f;
    pat_op.ang = 0x8000;
    nlSprPut(&pat_op);

    pat_op.ang = 0;
    pat_op.zm_y = 1.0f;
    pat_op.v1 = 1.0f;
    pat_op.attr = 0x6;
    pat_op.sprno = txn_ST_No_kage;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 500.0f;
    if (default_bar_mv_y < 0.2f) {
        d_mv_y = 0.2f;
    } else {
        d_mv_y = default_bar_mv_y;
    }
    pat_op.y = (totaltake_mv_y - 4) + (d_mv_y - 0.2f) * 20.0f;
    pat_op.z = 0.05f;
    pat_op.zm_x = 10.0f;
    if (default_bar_mv_y < 0.0f) {
        b_zm = 0.0f;
    } else {
        b_zm = default_bar_mv_y * 5.0f;
    }
    if (b_zm > 1.0f) {
        b_zm = 1.0f;
    }
    pat_op.zm_y = b_zm * 2.0f;
    pat_op.trnsl = 0.7f;
    pat_op.listType = 2;
    nlSprPut(&pat_op);
}

/*
================
Put_Drum_Fare

The money that the passenger pays, in drums that turn: reward, meter and tip are added to it, whenever there is something
new and the drums stand still. Their sound stops with the last drum, and while the game is paused.
================
*/
static void Put_Drum_Fare(void)
{
    int t_tbl[7] = { 0 };
    int t_tbl2[7] = { 0 };

    if (Fare_Disp_Status == 9) {
        End_Pass_Default2_Sprite();
        Rideoff_Flag = 0;
        return;
    }

    Drum_Fare_Bar_Move();

    if (Fare_Disp_Status >= 2 && (*rew_addr != 0 || *mtr_addr != 0 || *tip_addr != 0)
            && FDrum_Round[6] == 0 && FDrum_Round[5] == 0 && FDrum_Round[4] == 0
            && FDrum_Round[3] == 0 && FDrum_Round[2] == 0 && FDrum_Round[1] == 0
            && FDrum_Round[0] == 0) {
        Money_Array(t_tbl, subtotal, 7);
        subtotal = subtotal + *tip_addr + (*rew_addr + *mtr_addr);
        if (subtotal > 9999999) {
            subtotal = 9999999;
        }
        Money_Array(t_tbl2, subtotal, 7);
        Set_Fare_Drum_Round(t_tbl, t_tbl2);
        *rew_addr = 0;
        *mtr_addr = 0;
        *tip_addr = 0;
        Sound_Request(0x1000015, 0);
        FDrum_Kara01_Stop = 0;
    }

    Put_Fare_TotalDrum();

    if (FDrum_Stop[6] == 1 && FDrum_Stop[5] == 1 && FDrum_Stop[4] == 1 && FDrum_Stop[3] == 1
            && FDrum_Stop[2] == 1 && FDrum_Stop[1] == 1 && FDrum_Stop[0] == 1
            && FDrum_Kara01_Stop == 0) {
        Sound_Request(0x2000015, 0);
        FDrum_Kara01_Stop = 1;
    }

    if (!PauseDC) {
        pause_check_fare = 0;
    } else if (!pause_check_fare) {
        Sound_Request(0x2000015, 0);
        pause_check_fare = 1;
    }
}

/*
================
Drum_Fare_Bar_Move

Moves the bar with the fare in and out. When the passenger has paid, it falls onto the total, which gives way a little.
================
*/
static void Drum_Fare_Bar_Move(void)
{
    switch (Fare_Disp_Status) {
    case 1:
        fare_bar_mv_y = 1.0f;
        fare_bar_totaladd_y -= 4.0f;
        if (fare_bar_totaladd_y <= 0.0f) {
            Sound_Request(0x100002F, 0);
            fare_bar_totaladd_y = 0.0f;
            Fare_Disp_Status = 2;
            Fare_Lamp_Anime = 0;
            TotalEarnd_Lamp = 0;
        }
        break;
    case 4:
        if (fare_bar_totaladd_x == 0) {
            fare_bar_wait++;
            if (fare_bar_wait == 8) {
                fare_bar_totaladd_x = 1;
                fare_bar_wait = 0;
            }
        } else {
            fare_bar_totaladd_x++;
        }
        fare_bar_totaladd_y = nlPow(fare_bar_totaladd_x, 2.0f) * 2.0f;
        if (fare_bar_totaladd_y >= 36.0f) {
            fare_bar_totaladd_x = 0;
            fare_bar_totaladd_y = 36.0f;
            Sound_Request(0x1000031, 0);
            Fare_Lamp = 0;
            Fare_Disp_Status = 8;
            *add_total_addr = subtotal;
        }
        break;
    case 8:
        totaltake_mv_x++;
        if (totaltake_mv_x == 6) {
            totaltake_mv_x = -6;
            Sound_Request(0x1000031, 0);
            Total_Lamp_Anime = 0;
            Fare_Disp_Status = 9;
        }
        break;
    case 6:
        if (Rideoff_Flag == 0) {
            fare_bar_mv_y = 1.0f;
            fare_bar_totaladd_y += 4.0f;
            if (fare_bar_totaladd_y >= 36.0f) {
                fare_bar_totaladd_y = 36.0f;
                Fare_Lamp = 0;
                Total_Lamp_Anime = 0;
                Fare_Disp_Status = 9;
            }
        }
        Lamp_Animation();
        break;
    }
}

/*
================
Set_Fare_Drum_Round

How far each drum of the fare has to turn from the digits of t_tbl to those of t_tbl2. An empty place in front of the number, 10, takes a step more.
================
*/
static void Set_Fare_Drum_Round(int *t_tbl, int *t_tbl2)
{
    int i;

    FDStop_Count = 0;
    for (i = 6; i >= 0; i--) {
        if (t_tbl2[i] != 0 && t_tbl2[i] != 10 && FDrum_MaxNum < i) {
            FDrum_MaxNum = i;
        }

        if (t_tbl2[i] >= t_tbl[i]) {
            if (i < FDrum_MaxNum && FDrum_Number[i] == 10) {
                if (t_tbl2[i] == t_tbl[i] && t_tbl2[i] == 0) {
                    FDrum_Round[i] = 1;
                } else {
                    FDrum_Round[i] = t_tbl2[i] - t_tbl[i] + 1;
                }
            } else {
                FDrum_Round[i] = t_tbl2[i] - t_tbl[i];
            }
        } else if (FDrum_MaxNum < i) {
            FDrum_Round[i] = t_tbl2[i] + 11 - t_tbl[i];
        } else {
            FDrum_Round[i] = t_tbl2[i] + 10 - t_tbl[i];
        }

        if (FDrum_Round[i] == 0) {
            FDrum_Stop[i] = 1;
        } else {
            FDrum_Stop[i] = 0;
        }
    }
}

/*
================
Put_Fare_TotalDrum

Draws the passenger fare drums and their frame until the fare display has finished closing.
================
*/
static void Put_Fare_TotalDrum(void)
{
    if (Fare_Disp_Status < 8) {
        Fare_TotalDrum_Move();
        Fare_TotalDrum_Put();
        Fare_TotalDrum_Put_Etc();
    }
}

/*
================
Fare_TotalDrum_Move

Steps the rolling animation of the passenger fare drums while the fare bar is open and at least one digit is still turning.
================
*/
static void Fare_TotalDrum_Move(void)
{
    if (Fare_Disp_Status >= 2 && Fare_Disp_Status <= 5) {
        if (FDrum_Stop[6] == 0 || FDrum_Stop[5] == 0 || FDrum_Stop[4] == 0 || FDrum_Stop[3] == 0 ||
                FDrum_Stop[2] == 0 || FDrum_Stop[1] == 0 || FDrum_Stop[0] == 0) {
            FDrum_Status = (FDrum_Status + 1) % 4;
        }
    }
}

static int Fare_Drum_Meter[] = { txn_ST_FareNo_0, txn_ST_FareNo_1, txn_ST_FareNo_2, txn_ST_FareNo_3, txn_ST_FareNo_4, txn_ST_FareNo_5, txn_ST_FareNo_6, txn_ST_FareNo_7, txn_ST_FareNo_8, txn_ST_FareNo_9, txn_ST_FR_No_space };
int Num_Fare_TotalDrum_Meter = 11;
static int Fare_Drum_CMeter[] = { txn_ST_FareNo_s0, txn_ST_FareNo_s1, txn_ST_FareNo_s2, txn_ST_FareNo_s3, txn_ST_FareNo_s4, txn_ST_FareNo_s5, txn_ST_FareNo_s6, txn_ST_FareNo_s7, txn_ST_FareNo_s8, txn_ST_FareNo_s9, txn_ST_FR_No_space };

/*
================
Fare_TotalDrum_Put

Advances and draws the seven spinning digit drums of the passenger fare, playing a click as each drum stops.
================
*/
static void Fare_TotalDrum_Put(void)
{
    int i;
    int drm_plus;

    for (i = 0; i < 7; i++) {
        if (FDrum_Status == 0) {
            if (FDrum_Round[i] > 0) {
                FDrum_Round[i]--;
                if (i > FDrum_MaxNum) {
                    FDrum_Number[i] = (FDrum_Number[i] + 1) % 11;
                } else {
                    if (FDrum_Number[i] == 10) {
                        if (i < FDrum_MaxNum) {
                            FDrum_Number[i] = (FDrum_Number[i] + 1) % 11;
                        } else {
                            FDrum_Number[i] = (FDrum_Number[i] + 1) % 10;
                        }
                    } else {
                        FDrum_Number[i] = (FDrum_Number[i] + 1) % 10;
                    }
                }
            } else if (FDrum_Stop[i] == 0) {
                FDrum_Stop[i] = 1;
                Sound_Request(0x100002A, 0);
            }
        }

        if (i == 1 || i == 2) {
            drm_plus = -6;
        } else if (i == 3) {
            drm_plus = 2;
        } else if (i == 4 || i == 5) {
            drm_plus = 10;
        } else if (i == 6) {
            drm_plus = 18;
        } else if (i == 7) {
            drm_plus = 26;
        } else {
            drm_plus = -14;
        }

        if (i < 2) {
            spr_FDrm.sprno = Fare_Drum_CMeter[FDrum_Number[i]];
        } else {
            spr_FDrm.sprno = Fare_Drum_Meter[FDrum_Number[i]];
        }

        if (Fare_Disp_Status == 1 || Fare_Disp_Status == 6) {
            spr_FDrm.attr = 0x6;
            spr_FDrm.v0 = 1.0f - fare_bar_mv_y;
            spr_FDrm.v1 = 1.0f;
            spr_FDrm.zm_y = fare_bar_mv_y;
            spr_FDrm.x = (8 - i) * 24 + 386 + drm_plus;
            spr_FDrm.y = 431.0f - fare_bar_totaladd_y - 32.0f - 320.0f;
        } else {
            spr_FDrm.attr = 0xE;
            spr_FDrm.v0 = 0.0f;
            if (FDrum_Stop[i] == 0) {
                spr_FDrm.v1 = 1.0f - FDrum_Status * 0.25f;
                spr_FDrm.zm_y = 1.0f - FDrum_Status * 0.25f;
            } else {
                spr_FDrm.v1 = 1.0f;
                spr_FDrm.zm_y = 1.0f;
            }
            spr_FDrm.x = (8 - i) * 24 + 386 + drm_plus;
            spr_FDrm.y = 431.0f - fare_bar_totaladd_y - 320.0f;
        }

        spr_FDrm.ang = 0;
        spr_FDrm.listType = 0;
        nlSprPut(&spr_FDrm);

        if (Fare_Disp_Status != 1) {
            if (FDrum_Stop[i] == 0) {
                spr_FDrm.y -= 32.0f;
                if (i < 2) {
                    spr_FDrm.sprno = Fare_Drum_CMeter[(FDrum_Number[i] + 1) % 10];
                } else {
                    if (i > FDrum_MaxNum) {
                        spr_FDrm.sprno = Fare_Drum_Meter[(FDrum_Number[i] + 1) % 11];
                    } else {
                        spr_FDrm.sprno = Fare_Drum_Meter[(FDrum_Number[i] + 1) % 10];
                    }
                }
                spr_FDrm.attr = 0x6;
                spr_FDrm.zm_y = FDrum_Status * 0.25f * fare_bar_mv_y;
                spr_FDrm.v0 = (1.0f - FDrum_Status * 0.25f) * fare_bar_mv_y;
                spr_FDrm.v1 = 1.0f;
                spr_FDrm.ang = 0;
                spr_FDrm.listType = 0;
                nlSprPut(&spr_FDrm);
            }
        }
    }

    if (FDrum_Stop[FDStop_Count] == 1) {
        FDStop_Count++;
    }
}

/*
================
Fare_TotalDrum_Put_Etc

The frame around the drums of the fare, with the dollar sign, the commas and the shadows.
================
*/
static void Fare_TotalDrum_Put_Etc(void)
{
    if (Fare_Disp_Status == 1 || Fare_Disp_Status == 6) {
        pat_op.v0 = 1.0f - fare_bar_mv_y;
        pat_op.v1 = 1.0f;
    } else {
        pat_op.v0 = 0.0f;
        pat_op.v1 = 1.0f;
    }

    pat_op.trnsl = 1.0f;
    pat_op.sprno = txn_ST_F_TE_Pipe;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 426.0f;
    pat_op.y = 431.0f - fare_bar_totaladd_y - 32.0f - 320.0f;
    pat_op.z = 0.29f;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = fare_bar_mv_y;
    pat_op.listType = 2;
    nlSprPut(&pat_op);

    pat_op.z = 0.28f;
    pat_op.sprno = txn_ST_FareNo_doll;
    pat_op.x = 436.0f;
    pat_op.listType = 0;
    nlSprPut(&pat_op);

    if (FDrum_Number[5] != 10) {
        pat_op.sprno = txn_ST_FareNo_conma;
    } else {
        pat_op.sprno = txn_ST_FR_No_space_02;
    }
    pat_op.zm_x = 1.0f;
    pat_op.x = 480.0f;
    nlSprPut(&pat_op);

    pat_op.sprno = txn_ST_FareNo_dot;
    pat_op.zm_x = 1.0f;
    pat_op.x = 536.0f;
    nlSprPut(&pat_op);

    pat_op.sprno = txn_ST_F_TE_Pipe;
    pat_op.attr = 0x200E;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 574.0f;
    pat_op.y = 431.0f - fare_bar_totaladd_y - 32.0f - 320.0f;
    pat_op.z = 0.29f;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = fare_bar_mv_y;
    pat_op.ang = 0x8000;
    pat_op.listType = 2;
    nlSprPut(&pat_op);

    pat_op.attr = 0x2006;
    pat_op.ang = 0;
    pat_op.sprno = txn_ST_TE_FR_UB;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 500.0f;
    pat_op.y = 431.0f - fare_bar_totaladd_y - 320.0f;
    pat_op.z = 0.29f;
    pat_op.zm_x = 1.0f;
    pat_op.zm_y = fare_bar_mv_y;
    nlSprPut(&pat_op);

    pat_op.v1 = 1.0f;
    pat_op.sprno = txn_ST_No_kage;
    pat_op.u0 = 0.0f;
    pat_op.u1 = 1.0f;
    pat_op.x = 500.0f;
    pat_op.y = 96.0f;
    pat_op.z = 0.05f;
    pat_op.zm_x = 9.0f;
    pat_op.zm_y = 2.0f;
    pat_op.trnsl = 0.7f;
    pat_op.ang = 0x8000;
    pat_op.listType = 2;
    nlSprPut(&pat_op);

    pat_op.y = 96.0f - fare_bar_totaladd_y;
    pat_op.ang = 0;
    nlSprPut(&pat_op);
}

/*
================
Put_Pass_Judgement2

Shows for three seconds how well the player has driven, without any movement.
================
*/
static void Put_Pass_Judgement2(void)
{
    if (Judgement < -1 || Judgement > 2) {
        return;
    }

    spr_Std.sprno = Judgement_Table[Judgement + 1];
    spr_Std.x = 320.0f;
    spr_Std.y = 430.0f;
    spr_Std.zm_x = 1.0f;
    spr_Std.zm_y = 1.0f;
    spr_Std.trnsl = 1.0f;
    spr_Std.ang = 0;
    spr_Std.attr = 0xA;
    nlSprPut(&spr_Std);
    Judge_Time++;
    if (Judge_Time > 180) {
        End_Pass_Judgement2();
    }
}

/*
================
Put_Pass_Judgement

Shows for three seconds how well the player has driven: green for the best, then yellow and red, and violet for a passenger who has
lost patience.
================
*/
static void Put_Pass_Judgement(void)
{
    if (Judgement < -1 || Judgement > 2) {
        return;
    }

    Put_Pass_Judgement_Swing();
    spr_Std.sprno = Judgement_Table[Judgement + 1];
    spr_Std.x = 320.0f;
    spr_Std.y = 360.0f;
    spr_Std.z = 0.2f;
    spr_Std.zm_x = spr_Std.zm_y = Judge_Swing_Z + 1.0f;
    spr_Std.trnsl = 1.0f;
    spr_Std.ang = 0;
    spr_Std.attr = 0x200A;
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    nlSprPut(&spr_Std);

    spr_Std.z = 0.1f;
    spr_Std.x = 318.0f;
    spr_Std.y = 358.0f;
    spr_Std.listType = 2;
    spr_Std.sprno = Judgement_Table[Judgement + 1];
    if (Judgement == 2) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
    } else if (Judgement == 1) {
        nlObjPutSetFadeColor(1.0f, 230.0 / 255.0, 0.0f);
    } else if (Judgement == 0) {
        nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
    } else if (Judgement == -1) {
        nlObjPutSetFadeColor(175.0 / 255.0, 25.0 / 255.0, 143.0 / 255.0);
    } else {
        nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
    }
    nlSprPut(&spr_Std);
    ResetFadeColor();

    Judge_Time++;
    if (Judge_Time > 180) {
        End_Pass_Judgement();
    }
}

/*
================
Put_Pass_Judgement_Swing

The judgement swings in size when it appears, less and less.
================
*/
static void Put_Pass_Judgement_Swing(void)
{
    if (Judge_Swing_Flag == 1) {
        Judge_Swing_Ang_y += 0x4000;
        Judge_Swing_Amp *= 0.9f;
        if (Judge_Swing_Amp < 0.1f) {
            Judge_Swing_Z = 0.0f;
        } else {
            Judge_Swing_Z = -Judge_Swing_Amp * nlFastSin(Judge_Swing_Ang_y);
        }
    }
}

static int RealRank_Wait = 0;

/*
================
Put_Pass_Ranking

The display of the place in the ranking: it opens, turns to the new place, stays for two seconds and closes.
================
*/
static void Put_Pass_Ranking(void)
{
    int d1;                                                 // our name, never read
    int d0;                                                 // our name, never read

    // guess: they are of NowRank. Only the two divisions by 10 are sure
    d1 = NowRank / 10;
    d0 = NowRank % 10;

    Pass_Ranking_Bar_Put();
    if (RealRank_Status >= 1 && RealRank_Status <= 5) {
        if (RealRank_Status == 3) {
            Pass_Ranking_Move();
        }
        Pass_Ranking_SideBar_Put();
        Pass_Ranking_Put();
        Pass_Ranking_T_Put();
    }

    if (RealRank_Status == 2 && RealRank_Wait > 60) {
        RealRank_Status = 3;
        RealRank_Wait = 0;
        if (NowRank != 99) {
            Sound_Request(0x1000015, 0);
        }
        RDrum_Kara01_Stop = 0;
    }

    if (RealRank_Status == 4 && RealRank_Wait > 120) {
        RealRank_Status = 5;
        RealRank_Wait = 0;
    }

    if (RealRank_Status == 3 && RDrum_Stop[1] == 1 && RDrum_Stop[0] == 1) {
        RealRank_Status = 4;
    }
    if (RealRank_Status == 2 || RealRank_Status == 4) {
        RealRank_Wait++;
    }
}

/*
================
Pass_Ranking_Bar_Put

The bar above the place in the ranking, which grows and shrinks from the middle and has a light that flashes.
================
*/
static void Pass_Ranking_Bar_Put(void)
{
    if (RealRank_Status == 0) {
        RealRank_bar_inter++;
        if (RealRank_bar_inter > 10) {
            RealRank_Status = 1;
            RealRank_bar_inter = 10;
        }
    } else if (RealRank_Status == 6) {
        RealRank_bar_inter--;
        if (RealRank_bar_inter < 0) {
            RealRank_bar_inter = 0;
            End_Pass_Ranking();
        }
    }

    spr_RDrm.x = 532.0f;
    spr_RDrm.y = 190.0f;
    spr_RDrm.z = 0.1f;
    spr_RDrm.u0 = 0.0f;
    spr_RDrm.u1 = spr_RDrm.zm_x = RealRank_bar_inter * 0.05f;
    spr_RDrm.zm_y = 1.0f;
    spr_RDrm.v0 = 0.0f;
    spr_RDrm.v1 = 1.0f;
    spr_RDrm.attr = 0xB;
    RealRank_Lamp++;
    if (RealRank_Lamp % 61 < 50) {
        spr_RDrm.sprno = txn_ST_Rank_Base_01;
    } else {
        spr_RDrm.sprno = txn_ST_Rank_Base_02;
    }
    spr_RDrm.trnsl = 1.0f;
    spr_RDrm.ang = 0;
    nlSprPut(&spr_RDrm);

    spr_RDrm.attr = 0x9;
    spr_RDrm.u0 = 1.0f - RealRank_bar_inter * 0.05f;
    spr_RDrm.u1 = 1.0f;
    nlSprPut(&spr_RDrm);
}

/*
================
Pass_Ranking_Move

Turns the drums by a quarter of a digit.
================
*/
static void Pass_Ranking_Move(void)
{
    if (RDrum_Stop[1] == 0 || RDrum_Stop[0] == 0) {
        RDrum_Status = (RDrum_Status + 1) % 4;
    }
}

/*
================
Pass_Ranking_SideBar_Put

The frame at both sides of the place and below it, which comes down from the bar and goes back up.
================
*/
static void Pass_Ranking_SideBar_Put(void)
{
    if (RealRank_Status == 1) {
        RealRank_bar_mv_y += 0.2f;
        spr_RDrm.v0 = 1.0f - RealRank_bar_mv_y * 0.5f;
        spr_RDrm.v1 = 1.0f;
        if (RealRank_bar_mv_y > 2.0f) {
            RealRank_Status = 2;
            RealRank_bar_mv_y = 2.0f;
        }
    } else if (RealRank_Status == 5) {
        RealRank_bar_mv_y -= 0.2f;
        spr_RDrm.v0 = 1.0f - RealRank_bar_mv_y * 0.5f;
        spr_RDrm.v1 = 1.0f;
        if (RealRank_bar_mv_y <= 0.0f) {
            RealRank_Status = 6;
            RealRank_bar_mv_y = 0.0f;
        }
    } else if (RealRank_Status == 0 || RealRank_Status == 6) {
        spr_RDrm.v0 = 0.0f;
        spr_RDrm.v1 = 0.0f;
    } else {
        spr_RDrm.v0 = 0.0f;
        spr_RDrm.v1 = 1.0f;
    }

    spr_RDrm.attr = 0x6;
    spr_RDrm.sprno = txn_ST_F_TE_Pipe;
    spr_RDrm.u1 = 1.0f;
    spr_RDrm.u0 = 0.0f;
    spr_RDrm.x = 482.0f;
    spr_RDrm.y = 200.0f;
    spr_RDrm.z = 0.29f;
    spr_RDrm.zm_x = 1.0f;
    spr_RDrm.zm_y = RealRank_bar_mv_y;
    nlSprPut(&spr_RDrm);

    spr_RDrm.sprno = txn_ST_F_TE_Pipe;
    spr_RDrm.attr = 0xE;
    spr_RDrm.x = 582.0f;
    spr_RDrm.ang = 0x8000;
    nlSprPut(&spr_RDrm);

    spr_RDrm.attr = 0x6;
    spr_RDrm.ang = 0;
    spr_RDrm.sprno = txn_ST_TE_FR_UB;
    spr_RDrm.x = 532.0f;
    spr_RDrm.y = RealRank_bar_mv_y * 40.0f + 184.0f;
    spr_RDrm.z = 0.1f;
    spr_RDrm.zm_x = 0.7f;
    spr_RDrm.zm_y = 1.0f;
    nlSprPut(&spr_RDrm);

    spr_RDrm.zm_x = 1.0f;
    spr_RDrm.z = 0.29f;
}

static int Rank_Drum_Meter[] = { txn_ST_R_N_No_9, txn_ST_R_N_No_8, txn_ST_R_N_No_7, txn_ST_R_N_No_6, txn_ST_R_N_No_5, txn_ST_R_N_No_4, txn_ST_R_N_No_3, txn_ST_R_N_No_2, txn_ST_R_N_No_1, txn_ST_R_N_No_0 };
int Num_Pass_RankDrum_Meter = 10;

/*
================
Pass_Ranking_Put

The two drums with the place. Each stops with a sound, and the sound of their turning stops while the game is paused.
================
*/
static void Pass_Ranking_Put(void)
{
    int drm_plus;
    int i;

    if (RealRank_Status != 0 && RealRank_Status != 6) {
        for (i = 0; i < 2; i++) {
            if (RDrum_Status == 0 && RealRank_Status == 3) {
                if (RDrum_Round[i] > 0) {
                    RDrum_Round[i]--;
                    RDrum_Number[i] = (RDrum_Number[i] + 1) % 10;
                    if (RDrum_Round[i] == 0 && RDrum_Stop[i] == 0) {
                        if (RDrum_Kara01_Stop == 0) {
                            Sound_Request(0x2000015, 0);
                            RDrum_Kara01_Stop = 1;
                        }
                        Sound_Request(0x100002A, 0);
                        RDrum_Stop[i] = 1;
                        RDStop_Count++;
                    }
                }
            }

            if (i == 1) {
                drm_plus = -6;
            } else {
                drm_plus = -14;
            }

            if (i == 1 && RDrum_Number[1] == 9) {
                spr_RDrm.sprno = txn_ST_R_N_No_Spase;
            } else {
                spr_RDrm.sprno = Rank_Drum_Meter[RDrum_Number[i]];
            }

            if (RealRank_Status == 1 || RealRank_Status == 5) {
                spr_RDrm.attr = 0x6;
                spr_RDrm.v0 = 1.0f - RealRank_bar_mv_y * 0.5f;
                spr_RDrm.v1 = 1.0f;
                spr_RDrm.zm_y = RealRank_bar_mv_y * 0.5f;
                spr_RDrm.x = (1 - i) * 40 + 506 + drm_plus;
                spr_RDrm.y = 200.0f;
            } else {
                spr_RDrm.attr = 0xE;
                spr_RDrm.v0 = 0.0f;
                if (RDrum_Stop[i] == 0) {
                    spr_RDrm.v1 = 1.0f - RDrum_Status * 0.25f;
                    spr_RDrm.zm_y = 1.0f - RDrum_Status * 0.25f;
                } else {
                    spr_RDrm.v1 = 1.0f;
                    spr_RDrm.zm_y = 1.0f;
                }
                spr_RDrm.x = (1 - i) * 40 + 506 + drm_plus;
                spr_RDrm.y = 264.0f;
            }

            spr_RDrm.ang = 0;
            nlSprPut(&spr_RDrm);

            if (RealRank_Status != 1 && RealRank_Status != 5) {
                if (RDrum_Stop[i] == 0) {
                    spr_RDrm.y -= 64.0f;
                    spr_RDrm.sprno = Rank_Drum_Meter[(RDrum_Number[i] + 1) % 10];
                    spr_RDrm.attr = 0x6;
                    spr_RDrm.zm_y = RDrum_Status * 0.25f;
                    spr_RDrm.v0 = 1.0f - RDrum_Status * 0.25f;
                    spr_RDrm.v1 = 1.0f;
                    spr_RDrm.ang = 0;
                    nlSprPut(&spr_RDrm);
                }
            }
        }
        RealRank_Time++;
    }

    if (!PauseDC) {
        pause_check_rank = 0;
    } else if (!pause_check_rank) {
        Sound_Request(0x2000015, 0);
        pause_check_rank = 1;
    }
}

static int Rankth_Drum_Meter[] = { txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_rd, txn_ST_R_N_No_nd, txn_ST_R_N_No_st, txn_ST_R_N_No_th };
static int Rankte_Drum_Meter[] = { txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th, txn_ST_R_N_No_th };

/*
================
Pass_Ranking_T_Put

The drum with st, nd, rd or th behind the place, and the shadows at the upper and lower edge of all drums.
================
*/
static void Pass_Ranking_T_Put(void)
{
    if (RealRank_Status != 0 && RealRank_Status != 6) {
        if (RDrum_Number[1] == 8) {
            spr_RDrm.sprno = Rankte_Drum_Meter[RDrum_Number[0]];
        } else {
            spr_RDrm.sprno = Rankth_Drum_Meter[RDrum_Number[0]];
        }

        if (RealRank_Status == 1 || RealRank_Status == 5) {
            spr_RDrm.attr = 0x6;
            spr_RDrm.v0 = 1.0f - RealRank_bar_mv_y * 0.5f;
            spr_RDrm.v1 = 1.0f;
            spr_RDrm.zm_y = RealRank_bar_mv_y * 0.5f;
            spr_RDrm.x = 564.0f;
            spr_RDrm.y = 200.0f;
        } else {
            spr_RDrm.attr = 0xE;
            spr_RDrm.v0 = 0.0f;
            if (RDrum_Stop[0] == 0) {
                spr_RDrm.v1 = 1.0f - RDrum_Status * 0.25f;
                spr_RDrm.zm_y = 1.0f - RDrum_Status * 0.25f;
            } else {
                spr_RDrm.v1 = 1.0f;
                spr_RDrm.zm_y = 1.0f;
            }
            spr_RDrm.x = 564.0f;
            spr_RDrm.y = 264.0f;
        }

        spr_RDrm.ang = 0;
        nlSprPut(&spr_RDrm);

        if (RealRank_Status != 1 && RealRank_Status != 5) {
            if (RDrum_Stop[0] == 0) {
                spr_RDrm.y -= 64.0f;
                if (RDrum_Number[1] == 8) {
                    spr_RDrm.sprno = Rankte_Drum_Meter[(RDrum_Number[0] + 1) % 10];
                } else {
                    spr_RDrm.sprno = Rankth_Drum_Meter[(RDrum_Number[0] + 1) % 10];
                }
                spr_RDrm.attr = 0x6;
                spr_RDrm.zm_y = RDrum_Status * 0.25f;
                spr_RDrm.v0 = 1.0f - RDrum_Status * 0.25f;
                spr_RDrm.v1 = 1.0f;
                nlSprPut(&spr_RDrm);
            }
        }
    }

    spr_RDrm.sprno = txn_ST_No_kage;
    spr_RDrm.x = 532.0f;
    spr_RDrm.y = RealRank_bar_mv_y * 26.0f + 212.0f;
    spr_RDrm.z = 0.05f;
    spr_RDrm.zm_x = 6.0f;
    spr_RDrm.zm_y = RealRank_bar_mv_y * 2.0f;
    spr_RDrm.v0 = 1.0f - RealRank_bar_mv_y * 0.5f;
    spr_RDrm.v1 = 1.0f;
    spr_RDrm.trnsl = 0.7f;
    spr_RDrm.attr = 0x200E;
    spr_RDrm.ang = 0;
    if (RealRank_bar_mv_y >= 1.4f) {
        nlSprPut(&spr_RDrm);
    }

    spr_RDrm.y = 200.0f;
    spr_RDrm.zm_y = RealRank_bar_mv_y * 2.0f * 1.5f;
    if (spr_RDrm.zm_y > 4.0f) {
        spr_RDrm.zm_y = 4.0f;
    }
    spr_RDrm.ang = 0x8000;
    nlSprPut(&spr_RDrm);
    spr_RDrm.ang = 0;
}

/*
================
Put_Combo_Entry

Shows a combo message. One that is still there makes room for it.
================
*/
void Put_Combo_Entry(int message, int combo)
{
    static EV_COMBO *p_combo_bk;
    EV_COMBO *p_combo;

    if (Combo_Event_Manager == 1) {
        Combo_Message = p_combo_bk->message;
        nlCloseEvent(p_combo_bk);
        Combo_Event_Manager = 0;
    }

    p_combo = nlSetEvent(sizeof(EV_COMBO), Put_Combo_Main);
    Put_Combo_Init(p_combo, message, combo);
    Combo_Event_Manager = 1;
    p_combo_bk = p_combo;
}

/*
================
Put_Combo_Init

Prepares a new combo message to slide in from the right.
================
*/
static void Put_Combo_Init(EV_COMBO *p_combo, int message, int combo)
{
    p_combo->pos_x = 100.0f;
    p_combo->message = message;
    p_combo->combo = combo;
    p_combo->time = 0;
}

/*
================
Put_Combo_Main

One frame of a combo message, which is there for 80 frames: what the player has done, and how many such things one after the other. It slides in from
the right; the words stay in place when the message before had the same ones.
================
*/
static void Put_Combo_Main(EV_COMBO *p_combo)
{
    int t_tbl[3] = { 0 };
    int i = 0;
    float len;

    if (p_combo->time >= 80) {
        Combo_Message = 99;
        nlCloseEvent(p_combo);
        Combo_Event_Manager = 0;
        return;
    }

    pfSetFont(0);
    pfColor(0xFFFFAA00, 0xFFFFFF00, 0xFFFFAA00, 0xFFFFFF00);
    pfSize(1.0f, 1.0f);
    switch (p_combo->message) {
    case 0:
        len = pfLength("Crazy Through!");
        if (Combo_Message != p_combo->message) {
            pfLocate(530.0f - len * 0.5f + p_combo->pos_x, 136.0f);
        } else {
            pfLocate(530.0f - len * 0.5f, 136.0f);
        }
        pfPuts("Crazy Through!");
        break;
    case 1:
        len = pfLength("Crazy Jump!");
        if (Combo_Message != p_combo->message) {
            pfLocate(530.0f - len * 0.5f + p_combo->pos_x, 136.0f);
        } else {
            pfLocate(530.0f - len * 0.5f, 136.0f);
        }
        pfPuts("Crazy Jump!   ");
        break;
    case 2:
        len = pfLength("Crazy Drift!");
        if (Combo_Message != p_combo->message) {
            pfLocate(530.0f - len * 0.5f + p_combo->pos_x, 136.0f);
        } else {
            pfLocate(530.0f - len * 0.5f, 136.0f);
        }
        pfPuts("Crazy Drift!  ");
        break;
    case 3:
        len = pfLength("Crazy Finish!");
        if (Combo_Message != p_combo->message) {
            pfLocate(530.0f - len * 0.5f + p_combo->pos_x, 136.0f);
        } else {
            pfLocate(530.0f - len * 0.5f, 136.0f);
        }
        pfPuts("Crazy Finish! ");
        break;
    }

    GetCombo = p_combo->combo;
    if (GSystem.GameTime > 0 && Max_Combo < p_combo->combo) {
        Max_Combo = p_combo->combo;
    }

    if (p_combo->combo > 1) {
        if (p_combo->combo > 999) {
            p_combo->combo = 999;
        }
        t_tbl[2] = p_combo->combo / 100;
        t_tbl[1] = p_combo->combo / 10 % 10;
        t_tbl[0] = (p_combo->combo - t_tbl[2] * 100) % 10;
        if (t_tbl[2] == 0) {
            i = 24;
            if (t_tbl[1] == 0) {
                i = 48;
            }
        }

        pfColor(0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF);
        pfSize(1.0f, 1.0f);
        pfLocate(i + 480, 166.0f);
        pfPuts("COMBO");

        spr_Combo.sprno = t_tbl[2] + 80;
        spr_Combo.x = p_combo->pos_x + 564.0f;
        spr_Combo.y = 166.0f;
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
        if (t_tbl[2] != 0) {
            nlSprPut(&spr_Combo);
        }
        if (t_tbl[1] != 0 || t_tbl[2] != 0) {
            spr_Combo.sprno = t_tbl[1] + 80;
            spr_Combo.x = p_combo->pos_x + 586.0f;
            nlSprPut(&spr_Combo);
        }
        spr_Combo.sprno = t_tbl[0] + 80;
        spr_Combo.x = p_combo->pos_x + 610.0f;
        nlSprPut(&spr_Combo);
        ResetFadeColor();
    }

    p_combo->pos_x *= 0.7f;
    p_combo->time++;
}

/*
================
Put_Max_Combo

Shows the longest combo so far. In two of the small games it turns blue when it is long enough.
================
*/
void Put_Max_Combo(void)
{
    int t_tbl[3] = { 0 };
    int i = 0;

    if (Max_Combo > 999) {
        Max_Combo = 999;
    }
    t_tbl[2] = Max_Combo / 100;
    t_tbl[1] = Max_Combo / 10 % 10;
    t_tbl[0] = (Max_Combo - t_tbl[2] * 100) % 10;
    if (t_tbl[2] == 0) {
        i = 24;
        if (t_tbl[1] == 0) {
            i = 48;
        }
    }

    pfSetFont(0);
    if (CourseMode == 2 && ((MiniGame_No == BOX_THROUGH && Max_Combo >= 30) || (MiniGame_No == BOX_DRIFT && Max_Combo >= 15))) {
        pfColor(0xFF0088FF, 0xFF88FFFF, 0xFF0088FF, 0xFF88FFFF);
    } else {
        pfColor(0xFFFFFF00, 0xFFFFFFFF, 0xFFFFFF00, 0xFFFFFFFF);
    }
    pfSize(1.0f, 1.0f);
    pfLocate(i + 436, 98.0f);
    pfPuts("MAX COMBO");

    spr_Combo.sprno = t_tbl[2] + 80;
    spr_Combo.x = 564.0f;
    spr_Combo.y = 98.0f;
    if (CourseMode == 2 && ((MiniGame_No == BOX_THROUGH && Max_Combo >= 30) || (MiniGame_No == BOX_DRIFT && Max_Combo >= 15))) {
        nlObjPutSetFadeColor(0.0f, 1.0f, 1.0f);
    } else {
        nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    }
    if (t_tbl[2] != 0) {
        nlSprPut(&spr_Combo);
    }
    if (t_tbl[1] != 0 || t_tbl[2] != 0) {
        spr_Combo.sprno = t_tbl[1] + 80;
        spr_Combo.x = 586.0f;
        nlSprPut(&spr_Combo);
    }
    spr_Combo.sprno = t_tbl[0] + 80;
    spr_Combo.x = 610.0f;
    nlSprPut(&spr_Combo);
    ResetFadeColor();
}

/*
================
Put_ShiftLever

Shows whether the car drives forwards or backwards, with a click when that changes.
================
*/
static void Put_ShiftLever(void)
{
    int sf;

    sf = (*shift_addr != 0);
    if (Shift_BK != sf) {
        Sound_Request(0x1000025, 0);
        Shift_BK = sf;
    }

    if (sf == 0) {
        spr_SLever.sprno = 18;
    } else {
        spr_SLever.sprno = 17;
    }
    nlSprPut(&spr_SLever);
}

/*
================
Put_Pass_Time

The time that the passenger still gives the player, in the color of the judgement that the ride would get now. After the ride it runs down while the
player gets the bonus; when it has run out, the bar with the fare may go.
================
*/
static void Put_Pass_Time(void)
{
    int G_TimeR;
    int G_Time100 = 0;
    int G_Time10;                                           // our name
    int G_Time1;                                            // our name
    int ptime;
    int cur_judge;
    NLpoint3 a;                                             // unused in the original as well: the debug info lists it

    if (Rideoff_Flag == 0 && Fare_Disp_Status < 4) {
        Pass_Time_Count = *pass_time_addr;
    }

    if (Pass_Time_Count <= 0) {
        if (spr_flag & SPR_PASS_DEFAULT) {
            if (Fare_Disp_Status == 2 && Passenger_Status == 1) {
                Fare_Disp_Status = 6;
            } else if (Fare_Disp_Status == 3 && FDStop_Count == 7) {
                Fare_Disp_Status = 4;
                TimeBonus_Flag = 0;
                Bonus_Coin_Wait = 0;
            }
        } else {
            if (Fare_Disp_Status == 2 && Passenger_Status == 1) {
                Fare_Disp_Status = 6;
            } else if (Fare_Disp_Status == 3 && fa_tbl[0] == 0 && fa_tbl[1] == 0 && fa_tbl[2] == 0 && fa_tbl[3] == 0 && fa_tbl[4] == 0
                    && fa_tbl[5] == 0 && fa_tbl[6] == 0 && fa_tbl[7] == 0) {
                Fare_Disp_Status = 4;
                TimeBonus_Flag = 0;
                Bonus_Coin_Wait = 0;
            }
        }
        return;
    }

    ptime = Pass_Time_Count / 60;
    if (ptime > 999) {
        G_TimeR = 999;
    } else {
        G_TimeR = ptime;
    }
    if (ptime >= 100) {
        G_Time100 = G_TimeR / 100;
        G_TimeR -= G_Time100 * 100;
    }
    ptime = G_TimeR;
    G_Time10 = ptime / 10;
    G_Time1 = ptime % 10;

    if (Rideoff_Flag == 0) {
        cur_judge = GS_GuestResult();
        if (cur_judge == 2) {
            nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        } else if (cur_judge == 1) {
            nlObjPutSetFadeColor(1.0f, 230.0 / 255.0, 0.0f);
        } else if (cur_judge == 0) {
            nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
        } else if (cur_judge == -1) {
            nlObjPutSetFadeColor(175.0 / 255.0, 25.0 / 255.0, 143.0 / 255.0);
        } else {
            nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
        }
        if (GSystem.KyakuIraRemain >= Pass_Time_Count && Pass_Time_Count % 60 == 0) {
            Sound_Request(0x1000010, 0);
        }
    } else {
        if (Judgement == 2) {
            nlObjPutSetFadeColor(0.0f, 1.0f, 0.0f);
        } else if (Judgement == 1) {
            nlObjPutSetFadeColor(1.0f, 230.0 / 255.0, 0.0f);
        } else if (Judgement == 0) {
            nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
        } else if (Judgement == -1) {
            nlObjPutSetFadeColor(175.0 / 255.0, 25.0 / 255.0, 143.0 / 255.0);
        } else {
            nlObjPutSetFadeColor(252.0 / 255.0, 0.0f, 0.0f);
        }
    }

    if (Fare_Disp_Status == 3) {
        spr_PTime.trnsl = 0.0f;
        Pass_Time_Bonus_Count();
    }

    PTime_X = pass_time_pos_x - 32.0f;
    PTime_Y = pass_time_pos_y - 64.0f;
    if (pass_time_zm_x > 0.5f) {
        pass_time_zm_x = 0.45f;
    }
    if (pass_time_zm_y > 0.5f) {
        pass_time_zm_y = 0.45f;
    }

    spr_PTime.zm_x = pass_time_zm_x;
    spr_PTime.zm_y = pass_time_zm_x;
    spr_PTime.trnsl = 1.0f;
    spr_PTime.ang = 0;
    if (G_Time100 != 0) {
        spr_PTime.x = PTime_X;
        spr_PTime.y = PTime_Y;
        spr_PTime.z = 0.15f;
        spr_PTime.sprno = NumericT[G_Time100];
        nlSprPut(&spr_PTime);
    }
    if (G_Time100 != 0 || G_Time10 != 0) {
        if (G_Time100 != 0) {
            spr_PTime.x = PTime_X + pass_time_zm_x * 40.0f;
        } else {
            spr_PTime.x = PTime_X;
        }
        spr_PTime.y = PTime_Y;
        spr_PTime.z = 0.225f;
        spr_PTime.sprno = NumericT[G_Time10];
        nlSprPut(&spr_PTime);
    }
    if (G_Time100 != 0) {
        spr_PTime.x = PTime_X + pass_time_zm_x * 80.0f;
    } else if (G_Time10 != 0) {
        spr_PTime.x = PTime_X + pass_time_zm_x * 40.0f;
    } else {
        spr_PTime.x = PTime_X;
    }
    spr_PTime.y = PTime_Y;
    spr_PTime.sprno = NumericT[G_Time1];
    spr_PTime.z = 0.2f;
    if (Pass_Time_Count > 0) {
        nlSprPut(&spr_PTime);
    }
    spr_PTime.trnsl = 1.0f;
    ResetFadeColor();
}

/*
================
Pass_Time_Bonus_Count

Counts down the time that the passenger had left, half a second in each frame, and lets coins fly off meanwhile.
================
*/
static void Pass_Time_Bonus_Count(void)
{
    if (Pass_Time_Count > 0) {
        if (TimeBonus_Flag == 0) {
            TimeBonus_Flag = 1;
            Start_Time_Bonus();
        }
        if (++Bonus_Coin_Wait == 3) {
            Pass_TimeBonus_Coin_Entry(0);
            Bonus_Coin_Wait = 0;
        }
        if (Pass_Time_Count % 60 == 59) {
            Pass_Time_Count -= 29;
        } else {
            Pass_Time_Count -= 30;
        }
    }
}

/*
================
Put_Time_Bonus

A fast ride earns more time, 5 or 2 seconds: shows it for three seconds, in a game by the arcade version's rules only.
================
*/
static void Put_Time_Bonus(void)
{
    int AddTime;

    if (Judgement == 2) {
        AddTime = 5;
    } else if (Judgement == 1) {
        AddTime = 2;
    } else {
        End_Time_Bonus();
        return;
    }

    spr_Std.ang = 0;
    if (Judgement > 0) {
        if (Game_No != GAME_CRAZY_BOX && !GetMenuMode(1)) {
            if (Time_Bonus_Time == 1) {
                Voice_ShutUp(0);
                Voice_Request(DJ_Time_Bonus, 0, 127, 0);
            }
            if (Time_Bonus_Time % 60 < 30) {
                spr_Std.zm_y = spr_Std.zm_x = 1.0f;
                spr_Std.attr = 0xA;
                Put_Time_Plus(AddTime);
            }
        }
        Time_Bonus_Time++;
        if (Time_Bonus_Time >= 180) {
            End_Time_Bonus();
        }
    }
}

/*
================
Put_Time_Plus

The words of the time bonus with the number of seconds.
================
*/
static void Put_Time_Plus(int AddTime)
{
    nlObjPutSetFadeColor(1.0f, 0.5f, 0.0f);
    spr_Std.zm_x = 1.0f;
    spr_Std.zm_y = 1.0f;
    spr_Std.ang = 0;
    spr_Std.attr = 0x200A;
    nd_SprPut(&spr_Std, txn_ST_TB_plus, 175.0f, 68.0f);
    nd_SprPut(&spr_Std, txn_ST_TB_sec, 242.0f, 74.0f);
    nd_SprPut(&spr_Std, txn_ST_TB, 210.0f, 96.0f);

    spr_Std.zm_x = 0.7f;
    spr_Std.zm_y = 0.7f;
    spr_Std.attr = 0x2005;
    spr_Std.trnsl = 1.0f;
    nd_SprPut(&spr_Std, NumericM[AddTime], 184.0f, 44.0f);
    ResetFadeColor();
}

/*
================
Pass_TimeBonus_Coin_Entry

Lets none to three coins fly, by chance. num_coin isn't used.
================
*/
static void Pass_TimeBonus_Coin_Entry(int num_coin)
{
    EV_PCOIN *pcoin[10];
    int i;
    int tbl_no;

    tbl_no = nlRand() % 4;
    for (i = 0; i < tbl_no; i++) {
        if (i >= 10) {
            return;
        }
        pcoin[i] = nlSetEvent(sizeof(EV_PCOIN), BonusCoin_Main);
        BonusCoin_Init(pcoin[i], i);
    }
}

/*
================
BonusCoin_Init

A coin begins at the passenger's time and flies towards the fare, at the upper right.
================
*/
static void BonusCoin_Init(EV_PCOIN *p_c, int no)
{
    NLpoint3 tgt;

    p_c->no = no;
    p_c->pos.x = PTime_X;
    p_c->pos.y = PTime_Y;
    p_c->pos.z = 0.2f;
    p_c->ang.z = p_c->ang.y = p_c->ang.x = 0;
    p_c->time = 0.0f;
    p_c->dist = (nlRand() % 20) * 0.05f + 1.5f;
    tgt.x = nlRand() % 128 + 450;
    tgt.y = 120.0f;
    tgt.z = 0.2f;
    nlSubVector(&tgt, &p_c->pos);
    nlScaleUnitVector(&p_c->tgt, &tgt, 20.0f);
    p_c->add_ang = (nlRand() % 4) * 0x400;
}

/*
================
BonusCoin_Main

One frame of a coin. It goes with a sound when it has arrived.
================
*/
static void BonusCoin_Main(EV_PCOIN *p_c)
{
    Pass_TimeBonus_Coin(p_c);
    if (p_c->pos.y < 120.0f) {
        Sound_Request(0x1000028, 0);
        Pass_TimeBonus_Coin_Close(p_c);
    }
}

/*
================
Pass_TimeBonus_Coin

Draws a coin and moves it on.
================
*/
static void Pass_TimeBonus_Coin(EV_PCOIN *p_c)
{
    AngleR ag;

    nlObjPutSetFadeColor(1.0f, 1.0f, 0.0f);
    nlPushMatrix(NULL);
    p_c->ang.x = 0x8000;
    Model_Put_Sprite3D(p_c->pos.x, p_c->pos.y, p_c->ang, 1.2f, (int *) 2767);      // SK_ling.shp
    ag = p_c->ang;
    ag.y += 0x8000;
    nlPopMatrix(1);
    nlAddVector(&p_c->pos, &p_c->tgt);
    p_c->ang.y += p_c->add_ang;
    ResetFadeColor();
}

/*
================
Pass_TimeBonus_Coin_Close

Ends the event of a bonus coin so it is no longer drawn.
================
*/
static void Pass_TimeBonus_Coin_Close(EV_PCOIN *p_c)
{
    nlCloseEvent(p_c);
}

/*
================
Put_ReverseDriving

Flashes the wrong-way warning on screen every two seconds, choosing the picture by W_Country.
================
*/
static void Put_ReverseDriving(void)
{
    spr_Std.zm_y = spr_Std.zm_x = 1.0f;
    spr_Std.attr = 0xA;
    spr_Std.ang = 0;

    RevDrive_Time = (RevDrive_Time + 1) % 120;
    if (RevDrive_Time < 60) {
        if (W_Country == 0) {
            nd_SprPut(&spr_Std, txn_ST_W_Ggyaku, 320.0f, 180.0f);
        } else {
            nd_SprPut(&spr_Std, txn_ST_W_E_Wrong, 320.0f, 180.0f);
        }
    }
}

/*
================
Put_GetPassenger

Flashes the prompt to pick up a passenger for three seconds, triggers the driver's line partway through, and turns itself off when finished.
================
*/
static void Put_GetPassenger(void)
{
    GetPass_Disp_Time++;
    spr_Std.zm_y = spr_Std.zm_x = 1.0f;
    spr_Std.attr = 0xA;
    spr_Std.ang = 0;

    if (GetPass_Disp_Time % 61 < 50) {
        if (W_Country == 0) {
            nd_SprPut(&spr_Std, txn_ST_W_tei_01, 280.0f, 240.0f);
            nd_SprPut(&spr_Std, txn_ST_W_tei_02, 440.0f, 240.0f);
            nd_SprPut(&spr_Std, txn_ST_W_tei_03, 480.0f, 240.0f);
        } else {
            nd_SprPut(&spr_Std, txn_ST_W_E_Stop, 320.0f, 240.0f);
        }
    }

    if (GetPass_Disp_Time > 180) {
        GetPass_Disp_Time = 0;
        End_GetPassenger();
    }

    if (GetPass_Disp_Time == 105) {
        Drv_PickSomeoneUp();
    }
}

/*
================
Put_OverArea

Flashes the warning that the car has gone past the destination every two seconds, choosing the picture by W_Country.
================
*/
static void Put_OverArea(void)
{
    spr_Std.zm_y = spr_Std.zm_x = 1.0f;
    spr_Std.attr = 0xA;
    spr_Std.ang = 0;

    OverArea_Time = (OverArea_Time + 1) % 120;
    if (OverArea_Time < 60) {
        if (W_Country == 0) {
            nd_SprPut(&spr_Std, txn_ST_W_iki, 320.0f, 180.0f);
        } else {
            nd_SprPut(&spr_Std, txn_ST_W_E_Wrong, 320.0f, 180.0f);
        }
    }
}

/*
================
Put_Stop_and_Brake

Draws the red stop or brake prompt near the top of the screen, choosing the picture by stop_brake and country.
================
*/
void Put_Stop_and_Brake(int stop_brake, int country)
{
    nlObjPutSetFadeColor(1.0f, 0.0f, 0.0f);
    spr_Std.zm_y = spr_Std.zm_x = 1.0f;
    spr_Std.trnsl = 1.0f;
    spr_Std.attr = 0x200A;
    spr_Std.ang = 0;

    if (stop_brake == 0) {
        if (country == 0) {
            nd_SprPut(&spr_Std, txn_stop_JP, 320.0f, 70.0f);
        } else {
            nd_SprPut(&spr_Std, txn_stop_EN, 320.0f, 70.0f);
        }
    } else {
        if (country == 0) {
            nd_SprPut(&spr_Std, txn_brakes_JP, 320.0f, 70.0f);
        } else {
            nd_SprPut(&spr_Std, txn_brakes_EN, 320.0f, 70.0f);
        }
    }

    ResetFadeColor();
    spr_Std.attr = 0xA;
}

/*
================
Put_TimeUp

Grows the two halves of the TIME UP sign to full size over ten frames and plays the announcer's call once it reaches full size.
================
*/
static void Put_TimeUp(void)
{
    if (TimeUp_Time < 10) {
        TimeUp_Time++;
    } else {
        TimeUp_Time = 10;
    }

    spr_TimeUp.zm_x = TimeUp_Time * 0.1f;
    spr_TimeUp.zm_y = spr_TimeUp.zm_x;
    nlObjPutSetFadeColor(1.0f, 1.0f, 0.7f);

    spr_TimeUp.sprno = txn_ST_TU_01;
    spr_TimeUp.x = 320.0f - spr_TimeUp.zm_x * 32.0f;
    spr_TimeUp.ang = 0;
    nlSprPut(&spr_TimeUp);

    spr_TimeUp.sprno = txn_ST_TU_02;
    spr_TimeUp.x = 320.0f + spr_TimeUp.zm_x * 128.0f;
    nlSprPut(&spr_TimeUp);

    ResetFadeColor();

    if (TimeUp_Time == 10) {
        if (TimeUp_Sound == 0) {
            Voice_ShutUp(0);
            Voice_Request(DJ_TimeUp, 0, 127, 0);
            TimeUp_Sound = 1;
        }
    }
}

/*
================
Put_GameOver2

Clears the background to black, plays the game-over call once, and brings out the eight letters of GAME OVER one after another.
================
*/
void Put_GameOver2(void)
{
    int i;
    Float zm;
    NLsprarg *spr;

    nlSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    if (GOVER_Sound == 0) {
        Voice_ShutUp(0);
        Voice_Request(DJ_GameOver, 0, 127, 0);
        GOVER_Sound = 1;
    }

    spr = spr_GOVER;
    for (i = 0; i < 8; i++) {
        spr->ang = 0;
        nlSprPut(spr);
        spr++;
    }

    if (GOVER_St < 8) {
        zm = 1.0f / 6.0f;
        spr = spr_GOVER;
        for (i = 0; i < 8; i++, spr++) {
            if (GOVER_St == i) {
                spr->x += (i - 3.5) * (64.0 / 6.0);
                spr->zm_x += zm;
                spr->zm_y += zm;
                spr->z -= zm;
                spr->trnsl += zm;
                if (++GOVER_Time == 6) {
                    GOVER_St++;
                    GOVER_Time = 0;
                }
            }
        }
    }
}

static int _X[5] = { 0 };
static int _Y[5] = { 0 };
static int d_sw = 0;

/*
================
Money_Array

Splits money into keta decimal digits in tbl, with the ones place at tbl[0].
================
*/
void Money_Array(int *tbl, int money, int keta)
{
    int i;
    int kurai;
    int MoneyR;

    MoneyR = money;
    for (i = keta - 1; i >= 0; i--) {
        kurai = (int) nlPow(10.0f, (Float) i);
        tbl[i] = MoneyR / kurai;
        MoneyR -= tbl[i] * kurai;
    }
}

/*
================
nd_SprPut

Sets a sprite's picture number and screen position and draws it.
================
*/
void nd_SprPut(NLsprarg *sp, Sint32 sprno, Float _X, Float _Y)
{
    sp->sprno = sprno;
    sp->x = _X;
    sp->y = _Y;
    nlSprPut(sp);
}
