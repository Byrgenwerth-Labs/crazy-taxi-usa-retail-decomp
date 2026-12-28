// nd_result.c -- the results after a game: money, passengers, the class of the license, the rank

#include "common.h"

static void Old_Ranking_Delete(void);
static void Init_Result_Value(void);
static void Set_DramRoll(void);
static void Result_Skip_Check(void);
static void Result_End_Check(void);
static void Result_DJVoice_Manager(void);
static void Result_Put(void);
static void Result_Title_Put(void);
static void Result_Passenger_Put(void);
static void Result_Score_Text_Put(void);
static void Result_Score_Put(void);
static void Sprite_DramRoll(void);
static int Score_Disp_Check(int num);
static void Result_Class_Text_Put(void);
static void Result_Class_Line_Put(void);
static void Result_Class_Put(void);
static void Result_Class_Frame_Put(void);
static void Result_Class_Crazy_Put(void);
static void Result_Class_Awesome_Put(void);
static void Result_Ranking_Put(void);
static void Result_Sprite_Swing(void);
static void Result_SetLight(void);
static void Save_Result_Backup(void);

static int Sound_Check[7] = { 0 };
Uint16 c_ag = 32768;
Uint16 car_ag = 32768;
static Uint16 rs_fgu = 32768;
static Uint16 rs_fgd = 127;
static Float rs_fg_tbl_parm = 0.0f;
static int Result_Number[] = { txn_ST_Ascii_No_0, txn_ST_Ascii_No_1, txn_ST_Ascii_No_2, txn_ST_Ascii_No_3, txn_ST_Ascii_No_4, txn_ST_Ascii_No_5, txn_ST_Ascii_No_6, txn_ST_Ascii_No_7, txn_ST_Ascii_No_8, txn_ST_Ascii_No_9 };
static int Result_Total[] = { 43, 37, 43, 20, 33, 25, 20, 40, 36, 25, 24 };
static int Result_Class[] = { 23, 33, 20, 41, 41 };
static int Result_Level[] = { txn_ST_R_C_S, txn_ST_R_C_A, txn_ST_R_C_B, txn_ST_R_C_C, txn_ST_R_C_D, txn_ST_R_C_E, txn_ST_Result_NL };
static int Result_Ranking[] = { 40, 20, 36, 32, 30, 36, 28 };
static RSLightAng Result_Light_Ang[] = {
    { 62720, 12032 },
    { 57856, 40960 },
    { 38656, 8704 },
    { 55808, 36608 }
};
static VOICEENTRY DJ_All_Right[] = {
    { 172, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_Crazy_License[] = {
    { 688, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_Awesome_License[] = {
    { 601, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_S_License[] = {
    { 167, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_A_License[] = {
    { 190, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_B_License[] = {
    { 173, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_C_License[] = {
    { 191, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_D_License[] = {
    { 174, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_E_License[] = {
    { 604, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Class_No_License[] = {
    { 192, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY *Driver_License[] = {
    Class_S_License, Class_A_License, Class_B_License, Class_C_License, Class_D_License, Class_E_License,
    Class_No_License
};
int Plyr_Car;
int Result_Global_Time;
NLsprarg spr_ResStd;
int Result_Swing_Y;
float Result_Swing_Amp;
Uint16 Result_Swing_Ang_y;
int Result_Swing_Flag;
float Result_Swing_Z;
NLpoint3 res_cam_pos;
static RSLight RSlight;
static int res_amb;
static int Result_Status;
static int Slot_Status;
static int Result_Title_Slot[6];
static int RESULT_DJ_VOICE1;
static int result[8];
static int jun_i[3];
static int Player_Level;
static int Player_Rank;
static int Result_Skip;
static int Skip_to_End_Time;
static int Voice2_Wait;
static int Dram_Round[8];
static int Dram_Number[8];
static int Dram_Stop[8];
static int DStop_Count;
static int Passenger_Count;
static int Passenger_Count_Wait;
static int Sound_Stop_Flag;
static int Awe_Disp_Wait;
static int Awe_Disp_Count;
static int Crz_Disp_Wait;
static int Crz_Disp_Count;
static int ResSound_Check[10];

/*
================
Init_Result

Prepares the results of a game with this car and works out what they will show. A place among the first hundred is entered into the ranking at once,
but only for a game by the arcade version's rules and not in the mode "another day".
================
*/
void Init_Result(int CarNo)
{
    int i;

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    if (Game_No == GAME_CRAZY_BOX || GetMenuMode(1) == 0) {
        ranking_vms_save_ok = 1;
    } else {
        ranking_vms_save_ok = 0;
    }

    for (i = 0; i < 10; i++) {
        ResSound_Check[i] = 0;
    }

    Plyr_Car = CarNo % 4;
    Init_Result_Standard_Sprite();
    Init_Result_Value();

    Player_Rank = PlayerRank;
    Money_Array(jun_i, Player_Rank, 3);
    if (Player_Rank < 100 && ReverseMode == 0 && ranking_vms_save_ok) {
        Old_Ranking_Delete();
        Save_Result_Backup();
    }

    Sound_Stop_Flag = 0;
    Awe_Disp_Wait = 0;
    Awe_Disp_Count = 0;
    Crz_Disp_Wait = 0;
    Crz_Disp_Count = 0;
}

/*
================
Old_Ranking_Delete

Takes the oldest of the eighty places without a name out of the ranking to make room for a new one.
================
*/
static void Old_Ranking_Delete(void)
{
    int delete_rank;
    int i;

    delete_rank = 0;
    for (i = 1; i < 80; i++) {
        if (Taxi_BACKUP.acRanking[Game_No].ranking[i].day < Taxi_BACKUP.acRanking[Game_No].ranking[delete_rank].day) {
            delete_rank = i;
        }
    }

    if (delete_rank != 79) {
        for (i = delete_rank; i < 79; i++) {
            Taxi_BACKUP.acRanking[Game_No].ranking[i].money = Taxi_BACKUP.acRanking[Game_No].ranking[i + 1].money;
            Taxi_BACKUP.acRanking[Game_No].ranking[i].day = Taxi_BACKUP.acRanking[Game_No].ranking[i + 1].day;
        }
    }

    Taxi_BACKUP.acRanking[Game_No].ranking[79].money = 0;
    Taxi_BACKUP.acRanking[Game_No].ranking[79].day = 0;
}

/*
================
Init_Result_Standard_Sprite
================
*/
void Init_Result_Standard_Sprite(void)
{
    spr_ResStd.x = 320.0f;
    spr_ResStd.y = 240.0f;
    spr_ResStd.z = 0.2f;
    spr_ResStd.zm_x = 1.0f;
    spr_ResStd.zm_y = 1.0f;
    spr_ResStd.u0 = 0.0f;
    spr_ResStd.v0 = 0.0f;
    spr_ResStd.u1 = 1.0f;
    spr_ResStd.v1 = 1.0f;
    spr_ResStd.ang = 0;
    spr_ResStd.attr = 0xA;
    spr_ResStd.trnsl = 1.0f;
    spr_ResStd.listType = 2;
}

/*
================
Init_Result_Value

Works out the digits of the money and the class of the license. The better the class, the longer the drums turn, and the later the voice tells it.
================
*/
static void Init_Result_Value(void)
{
    int i;

    Slot_Status = 0;
    for (i = 0; i < 8; i++) {
        result[i] = 0;
    }
    Money_Array(result, *total_addr, 8);

    if (Num_Rideoff_Passenger >= 1000) {
        Num_Rideoff_Passenger = 999;
    }
    Player_Level = Level_Calc(*total_addr);
    if (Player_Level < 7) {
        RESULT_DJ_VOICE1 = (6 - Player_Level) * 10 + 265;
    } else {
        RESULT_DJ_VOICE1 = 325;
    }

    Set_DramRoll();
    Init_RS_Light();
    Init_RS_Fog();

    Result_Global_Time = 0;
    Result_Status = 0;
    Result_Skip = 0;
    Skip_to_End_Time = 0;

    // whatever stood in this loop is gone from the release
    for (i = 0; i < 6; i++) {
    }

    Voice2_Wait = 0;
    Passenger_Count = 0;
    Passenger_Count_Wait = 0;
    DStop_Count = 0;

    Result_Swing_Y = 0;
    Result_Swing_Z = 0.0f;
    Result_Swing_Amp = 0.5f;
    Result_Swing_Ang_y = 0;
    Result_Swing_Flag = 0;
}

/*
================
Set_DramRoll

How far each of the eight drums will turn, and the digit that it has to begin with so that it stops at the right one.
================
*/
static void Set_DramRoll(void)
{
    int i;
    int chk;
    int loop;

    chk = 0;
    if (Player_Level < 6) {
        loop = 20 + (5 - Player_Level) * 3;
    } else if (Player_Level == 999 || Player_Level == 99) {
        loop = 40;
    } else {
        loop = 20;
    }

    for (i = 0; i < 8; i++) {
        Dram_Round[i] = loop + i + 1;
        if (result[i] - (loop + i + 1) % 10 < 0) {
            result[i] += 10;
            chk = 1;
        }
        Dram_Number[i] = (result[i] - (loop + i + 1) % 10) % 10;
        if (chk > 0) {
            result[i] -= 10;
        }
        Dram_Stop[i] = 0;
        chk = 0;
    }
}

static int BD_Count = 0;

/*
================
Exec_Result

One frame of the results: what the player has earned, the class of the license and the place in the ranking.
================
*/
void Exec_Result(void)
{
    Result_Skip_Check();
    Result_End_Check();
    Result_DJVoice_Manager();
    Result_Light();
    Result_SetFog();
    Result_SetBackColor();
    Result_Sprite_Swing();
    Result_Put();
    Result_Global_Time++;
}

/*
================
Level_Calc

Returns the license class for the given total earnings: 999 Crazy, 99 Awesome, 0 to 5 for S through E, or 6 for no license.
================
*/
int Level_Calc(int res)
{
    int class;

    if (res >= 2000000) {
        class = 999;
    } else if (res >= 1000000) {
        class = 99;
    } else if (res >= 500000) {
        class = 0;
    } else if (res >= 400000) {
        class = 1;
    } else if (res >= 300000) {
        class = 2;
    } else if (res >= 200000) {
        class = 3;
    } else if (res >= 100000) {
        class = 4;
    } else if (res >= 1) {
        class = 5;
    } else {
        class = 6;
    }

    return class;
}

/*
================
Result_Skip_Check

The start button stops the drums at once and leads on to the next step, once.
================
*/
static void Result_Skip_Check(void)
{
    int i;

    if (Result_Global_Time < RESULT_DJ_VOICE1 + 120) {
        if ((TaxiSW[0].On & PDD_DGT_ST) && Result_Skip == 0) {
            gdc_StopStreamVoice(0);
            if (Result_Global_Time < RESULT_DJ_VOICE1) {
                Result_Global_Time = RESULT_DJ_VOICE1;
            } else if (Result_Global_Time < RESULT_DJ_VOICE1 + 121) {
                Result_Global_Time = RESULT_DJ_VOICE1 + 121;
            }
            Result_Skip = 1;
            for (i = 0; i < 8; i++) {
                Dram_Stop[i] = 1;
                Dram_Number[i] = (Dram_Number[i] + Dram_Round[i]) % 10;
                Dram_Round[i] = 0;
            }
        }
    }
}

/*
================
Result_End_Check

Leaves the results when their time is over. A license of class S or better in a game by the arcade version's rules leads to the credits.
================
*/
static void Result_End_Check(void)
{
    if ((Player_Level != 0 && Player_Level != 999 && Player_Level != 99
            && Result_Global_Time >= RESULT_DJ_VOICE1 + 390)
            || ((Player_Level == 0 || Player_Level == 999 || Player_Level == 99)
            && Result_Global_Time >= RESULT_DJ_VOICE1 + 510)
            || (Result_Skip == 1 && Skip_to_End_Time >= 120)) {
        nlPrintColor(0xFFFFFFFF);
        if ((Player_Level == 0 || Player_Level >= 99) && Game_No != GAME_CRAZY_BOX && GetMenuMode(1) == 0) {
            SubMode = 12;                                   // the credits
        } else {
            SubMode = 2;                                    // over
        }
    }
}

static int Voice_Cut_Time[] = { 125, 115, 115, 115, 125, 90, 140, 100, 80 };

/*
================
Result_DJVoice_Manager

The voice says something when the results begin, and the class when all drums stand still. In a game by other rules than the arcade version's it is
cut off after that, and the results end a second later.
================
*/
static void Result_DJVoice_Manager(void)
{
    int _level;

    if (Result_Global_Time == 0) {
        Voice_ShutUp(0);
        Voice_Request(DJ_All_Right, 0, 127, 0);
    }

    if (Result_Global_Time >= RESULT_DJ_VOICE1 && Voice2_Wait == 0) {
        if (Dram_Stop[0] == 1 && Dram_Stop[1] == 1 && Dram_Stop[2] == 1 && Dram_Stop[3] == 1
                && Dram_Stop[4] == 1 && Dram_Stop[5] == 1 && Dram_Stop[6] == 1 && Dram_Stop[7] == 1) {
            Voice_ShutUp(0);
            if (Result_Skip == 0) {
                if (Player_Level == 999) {
                    Voice_Request(Class_Crazy_License, 0, 127, 0);
                } else if (Player_Level == 99) {
                    Voice_Request(Class_Awesome_License, 0, 127, 0);
                } else {
                    Voice_Request(Driver_License[Player_Level], 0, 127, 0);
                }
            }
            Voice2_Wait = 1;
        }
    }

    if (Player_Level == 999) {
        _level = 7;
    } else if (Player_Level == 99) {
        _level = 8;
    } else {
        _level = Player_Level;
    }

    if (Game_No != GAME_CRAZY_BOX && GetMenuMode(1) != 0) {
        if (Result_Global_Time == RESULT_DJ_VOICE1 + Voice_Cut_Time[_level]) {
            gdc_StopStreamVoice(0);
        }
        if (Result_Global_Time == RESULT_DJ_VOICE1 + Voice_Cut_Time[_level] + 60) {
            SubMode = 2;
        }
    }
}

/*
================
Result_Put

Result_Status says how much is there already: 0 the headings, 1 the money, 2 the class, 3 the rank, which only games for the ranking have.
================
*/
static void Result_Put(void)
{
    if (Result_Status >= 0) {
        Result_Title_Put();
        Result_Score_Text_Put();
        Result_Class_Text_Put();
        if (ranking_vms_save_ok) {
            Result_Ranking_Text_Put();
        }
    }
    if (Result_Status > 0) {
        Result_Score_Line_Put();
        Result_Score_Put();
    }
    if (Result_Status > 1) {
        Result_Class_Line_Put();
        Result_Class_Put();
    }
    if (Result_Status > 2) {
        if (ranking_vms_save_ok) {
            Result_Ranking_Line_Put();
            Result_Ranking_Put();
        }
    }
}

/*
================
Result_Title_Put

The word RESULT comes letter by letter, one every seven frames. Then the driver and the number of passengers.
================
*/
static void Result_Title_Put(void)
{
    int i;

    spr_ResStd.y = Result_Swing_Y + 92;
    spr_ResStd.attr = 0xE;
    spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
    spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
    spr_ResStd.v0 = 0.0f;
    spr_ResStd.v1 = 1.0f;
    spr_ResStd.ang = 0;

    for (i = 0; i < 6; i++) {
        if (Result_Global_Time > i * 7) {
            if (Result_Global_Time < 43 && Result_Global_Time % 7 == 0) {
                if (Result_Global_Time % 7 == i) {                     // 0, so one sound for all letters
                    Sound_Request(0x1000005, 0);
                    Sound_Check[0]++;
                }
            }
            spr_ResStd.x = i * 64 + 80;
            spr_ResStd.sprno = Result_Logo[i];
            nlSprPut(&spr_ResStd);
        }
    }

    Result_Face_Put();
    Result_Name_Put();
    Result_Passenger_Put();
    Result_Status++;
}

/*
================
Result_Face_Put

The driver's face, once the title is complete.
================
*/
void Result_Face_Put(void)
{
    if (Result_Global_Time >= 43) {
        spr_ResStd.sprno = Result_Face[Plyr_Car];
        spr_ResStd.attr = 0xA;
        spr_ResStd.x = 528.0f;
        spr_ResStd.y = Result_Swing_Y + 190;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.ang = 0;
        nlSprPut(&spr_ResStd);
    }
}

/*
================
Result_Name_Put

The driver's name below the face.
================
*/
void Result_Name_Put(void)
{
    if (Result_Global_Time >= 43) {
        spr_ResStd.sprno = Result_Name[Plyr_Car];
        spr_ResStd.attr = 0xA;
        spr_ResStd.x = 528.0f;
        spr_ResStd.y = Result_Swing_Y + 269;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.ang = 0;
        nlSprPut(&spr_ResStd);
    }
}

/*
================
DramRoll_Anime

A drum that has turned by a part of a digit, Slot_Status quarters, shows only that part of the next one.
================
*/
void DramRoll_Anime(void)
{
    spr_ResStd.attr = 0x6;
    spr_ResStd.zm_y = Slot_Status * 0.25f + Result_Swing_Z;
    spr_ResStd.v0 = 0.0f;
    spr_ResStd.v1 = Slot_Status * 0.25f + Result_Swing_Z;
}

/*
================
Result_Score_Text_Put

The words TOTAL EARNED come letter by letter, one every three frames.
================
*/
static void Result_Score_Text_Put(void)
{
    int i;
    int j;

    j = 0;

    spr_ResStd.y = Result_Swing_Y + 154;
    spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
    spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
    spr_ResStd.v0 = 0.0f;
    spr_ResStd.v1 = 1.0f;
    spr_ResStd.attr = 0xA;
    spr_ResStd.ang = 0;

    for (i = 0; i < 11; i++) {
        if (Result_Global_Time > i * 3 + 52) {
            if (Result_Global_Time < 89 && Result_Global_Time % 3 == 0) {
                if (Result_Global_Time % 3 == i) {                     // 0, so one sound for all letters
                    Sound_Request(0x1000012, 0);
                    Sound_Check[1]++;
                }
            }
            if (i >= 5) {
                j = 16;
            }
            spr_ResStd.x = i * 33 + 64 + j;
            spr_ResStd.sprno = Result_Total[i];
            nlSprPut(&spr_ResStd);
        }
    }
}

/*
================
Result_Score_Line_Put

The line below the money.
================
*/
void Result_Score_Line_Put(void)
{
    int i;

    if (Result_Global_Time >= 89) {
        spr_ResStd.sprno = 93;
        spr_ResStd.y = Result_Swing_Y + 250;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.attr = 0xA;
        spr_ResStd.ang = 0;

        for (i = 0; i < 21; i++) {
            spr_ResStd.x = i * 17 + 64;
            nlSprPut(&spr_ResStd);
        }
    }
}

/*
================
Result_Score_Put

The money with the dollar sign, the comma and the point. The drums make a sound until the last one stands still.
================
*/
static void Result_Score_Put(void)
{
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);

    if (Result_Global_Time >= 89) {
        if (Result_Global_Time == 89) {
            Sound_Request(0x1000011, 0);
            Sound_Check[2]++;
        }

        if (Dram_Stop[7] == 1 && Sound_Stop_Flag == 0) {
            Sound_Request(0x2000011, 0);
            Sound_Check[3]++;
            Sound_Stop_Flag = 1;
        }

        spr_ResStd.sprno = txn_ST_Ascii_No_doll;
        spr_ResStd.attr = 0x200A;
        spr_ResStd.x = 80.0f;
        spr_ResStd.y = Result_Swing_Y + 216;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.ang = 0;
        nlSprPut(&spr_ResStd);

        Sprite_DramRoll();

        spr_ResStd.attr = 0x200A;
        if (result[7] != 0 || result[6] != 0 || result[5] != 0) {
            spr_ResStd.sprno = txn_ST_Ascii_No_con;
            spr_ResStd.x = 214.0f;
            spr_ResStd.y = Result_Swing_Y + 234;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);
        }

        spr_ResStd.sprno = txn_ST_Ascii_No_dot;
        spr_ResStd.x = 332.0f;
        spr_ResStd.y = Result_Swing_Y + 234;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        nlSprPut(&spr_ResStd);

        Result_Status++;
    }

    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
}

/*
================
Sprite_DramRoll

The eight drums of the money. Each turns until it has done its steps, a quarter of a digit in each frame, and stops with a sound. A turning drum shows
two digits: what is left of the old one and, above it, the part of the next one.
================
*/
static void Sprite_DramRoll(void)
{
    int i;
    int j;

    j = 0;
    Slot_Status = (Slot_Status + 1) % 4;
    if (Slot_Status == 0) {
        for (i = 0; i < 8; i++) {
            if (Dram_Round[i] > 0) {
                Dram_Round[i]--;
                Dram_Number[i] = (Dram_Number[i] + 1) % 10;
            } else if (Dram_Stop[i] == 0) {
                Sound_Request(0x100002A, 0);
                Sound_Check[4]++;
                Dram_Stop[i] = 1;
            }
        }
    }

    for (i = 0; i < 8; i++) {
        if (i >= 5) {
            j = -4;
        }
        if (i <= 4) {
            j = 16;
        }
        if (i <= 1) {
            j = 32;
        }

        if (Score_Disp_Check(i) == 1) {
            spr_ResStd.sprno = Result_Number[Dram_Number[i]];
            spr_ResStd.attr = 0x200E;
            spr_ResStd.v0 = 0.0f;
            if (Dram_Stop[i] == 0) {
                spr_ResStd.v1 = 1.0f - Slot_Status * 0.25f;
                spr_ResStd.zm_y = 1.0f - Slot_Status * 0.25f + Result_Swing_Z;
            } else {
                spr_ResStd.v1 = 1.0f;
                spr_ResStd.zm_y = 1.0f;
            }
            spr_ResStd.x = (7 - i) * 34 + 122 + j;
            spr_ResStd.y = Result_Swing_Y + 248;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);

            if (Dram_Stop[i] == 0) {
                spr_ResStd.y -= Result_Swing_Y + 64;
                spr_ResStd.sprno = Result_Number[(Dram_Number[i] + 1) % 10];
                spr_ResStd.attr = 0x2006;
                spr_ResStd.zm_y = Slot_Status * 0.25f + Result_Swing_Z;
                spr_ResStd.v0 = 1.0f - Slot_Status * 0.25f;
                spr_ResStd.v1 = 1.0f;
                nlSprPut(&spr_ResStd);
            }
        }
    }

    if (Result_Global_Time < RESULT_DJ_VOICE1 && Dram_Stop[DStop_Count] == 1) {
        DStop_Count++;
    }
}

/*
================
Score_Disp_Check

Whether digit num of the money is to be drawn: a drum that still turns always is, one that stands still not if it is a zero in front of the number.
================
*/
static int Score_Disp_Check(int num)
{
    if (Dram_Stop[num] == 0) {
        return 1;
    }

    switch (num) {
    case 0:
    case 1:
    case 2:
        return 1;
    case 3:
        if (result[3] != 0) {
            return 1;
        }
        // falls through: the digits above it count, too
    case 4:
        if (result[4] != 0) {
            return 1;
        }
    case 5:
        if (result[5] != 0) {
            return 1;
        }
    case 6:
        if (result[6] != 0) {
            return 1;
        }
    case 7:
        return result[7] != 0;
    }
}

/*
================
Result_Class_Text_Put

The word CLASS comes letter by letter, one every three frames.
================
*/
static void Result_Class_Text_Put(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (Result_Global_Time > i * 3 + 52) {
            spr_ResStd.sprno = Result_Class[i];
            spr_ResStd.x = i * 33 + 98;
            spr_ResStd.y = Result_Swing_Y + 312;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);
        }
    }
}

/*
================
Result_Class_Line_Put

The line below the class, the plate that the class stands on and the word beside it.
================
*/
static void Result_Class_Line_Put(void)
{
    int i;

    if (Result_Global_Time >= 89) {
        spr_ResStd.sprno = 93;
        spr_ResStd.y = Result_Swing_Y + 428;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.ang = 0;
        spr_ResStd.attr = 0xA;

        for (i = 0; i < 8; i++) {
            spr_ResStd.x = i * 17 + 104;
            nlSprPut(&spr_ResStd);
        }

        spr_ResStd.sprno = txn_ST_R_C_Logo;
        spr_ResStd.x = 172.0f;
        spr_ResStd.y = Result_Swing_Y + 380;
        spr_ResStd.z = 0.2f;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.attr = 0x200A;
        nlObjPutSetFadeColor(0.7f, 0.7f, 0.7f);
        nlSprPut(&spr_ResStd);

        spr_ResStd.z = 0.2f;
        spr_ResStd.attr = 0xA;
        spr_ResStd.sprno = txn_ST_R_Ascii_License;
        spr_ResStd.x = 276.0f;
        spr_ResStd.y = Result_Swing_Y + 420;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        nlSprPut(&spr_ResStd);
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    }
}

/*
================
Result_Class_Put

Waits until all drums stand still, then shows the class of the license, with a sound and a shake. The two classes above S are written in letters.
================
*/
static void Result_Class_Put(void)
{
    if (Result_Global_Time > RESULT_DJ_VOICE1) {
        if (Dram_Stop[0] == 1 && Dram_Stop[1] == 1 && Dram_Stop[2] == 1 && Dram_Stop[3] == 1
                && Dram_Stop[4] == 1 && Dram_Stop[5] == 1 && Dram_Stop[6] == 1 && Dram_Stop[7] == 1) {
            if (Result_Skip == 1) {
                Skip_to_End_Time++;
            }
            if (Result_Global_Time == RESULT_DJ_VOICE1 + 1) {
                Sound_Request(0x100002C, 0);
                Sound_Check[5]++;
                Result_Swing_Flag = 1;
            }
            if (Player_Level == 999) {
                nlObjPutSetFadeColor(0.75f, 0.0f, 0.0f);
                Result_Class_Crazy_Put();
                ResetFadeColor();
            } else {
                if (Player_Level == 99) {
                    nlObjPutSetFadeColor(0.75f, 0.0f, 0.0f);
                    Result_Class_Awesome_Put();
                    ResetFadeColor();
                } else {
                    spr_ResStd.sprno = Result_Level[Player_Level];
                    spr_ResStd.x = 164.0f;
                    spr_ResStd.y = Result_Swing_Y + 380;
                    spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
                    spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
                    spr_ResStd.v0 = 0.0f;
                    spr_ResStd.v1 = 1.0f;
                    spr_ResStd.ang = 0;
                    nlSprPut(&spr_ResStd);
                }
            }
        } else {
            Result_Global_Time = RESULT_DJ_VOICE1;
        }
    }
}

/*
================
Result_Class_Frame_Put

The dark plate behind the class.
================
*/
static void Result_Class_Frame_Put(void)
{
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    spr_ResStd.attr = 0x200A;
    spr_ResStd.sprno = txn_ST_R_C_C_01;
    spr_ResStd.x = 164.0f;
    spr_ResStd.y = Result_Swing_Y + 380;
    spr_ResStd.zm_y = spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
    spr_ResStd.v0 = 0.0f;
    spr_ResStd.v1 = 1.0f;
    spr_ResStd.ang = 0;
    nlSprPut(&spr_ResStd);
}

static int Result_Text_Crazy[] = { txn_ST_R_C_C_02, txn_ST_R_C_C_03, txn_ST_R_C_C_04, txn_ST_R_C_C_05, txn_ST_R_C_C_06 };

/*
================
Result_Class_Crazy_Put

The class CRAZY comes letter by letter with three exclamation marks, one every seven frames, each with a sound and a shake.
================
*/
static void Result_Class_Crazy_Put(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (Crz_Disp_Wait > i * 7) {
            if (Crz_Disp_Wait < 56 && Crz_Disp_Wait % 7 == 0) {
                Sound_Request(0x1000005, 0);
                ResSound_Check[1]++;
                Result_Swing_Flag = 1;
                Result_Swing_Ang_y = 0;
                Result_Swing_Amp = 0.5f;
                Result_Swing_Z = 0.0f;
            }
            if (i < 5) {
                spr_ResStd.sprno = Result_Text_Crazy[i];
                if (i >= 3) {
                    spr_ResStd.x = (i - 2) * 32 + 160 + (i - 2) * 2 - (i - 2) * 4;
                } else {
                    spr_ResStd.x = (i - 2) * 32 + 160 + (i - 2) * 2;
                }
                spr_ResStd.attr = 0x200A;
                spr_ResStd.y = Result_Swing_Y + 380;
                spr_ResStd.z = 0.15f;
                spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
                spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
                spr_ResStd.v0 = 0.0f;
                spr_ResStd.v1 = 1.0f;
                spr_ResStd.ang = 0;
                nlSprPut(&spr_ResStd);
            } else {
                spr_ResStd.attr = 0xA;
                spr_ResStd.sprno = txn_ST_R_C_CR_IO;
                spr_ResStd.x = i * 16 + 166;
                spr_ResStd.y = Result_Swing_Y + 379;
                spr_ResStd.zm_x = Result_Swing_Z + 0.4f;
                spr_ResStd.zm_y = Result_Swing_Z + 1.5f;
                spr_ResStd.u0 = 0.6f;
                spr_ResStd.u1 = 1.0f;
                spr_ResStd.ang = 0;
                nlSprPut(&spr_ResStd);
            }
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.u0 = 0.0f;
        }
    }

    if (Crz_Disp_Wait >= 61) {
        if (Crz_Disp_Wait == 61) {
            ResSound_Check[2]++;
            Sound_Request(0x1000002, 0);
            Result_Swing_Flag = 1;
            Result_Swing_Ang_y = 0;
            Result_Swing_Amp = 0.5f;
            Result_Swing_Z = 0.0f;
        }
        Result_Class_Frame_Put();
    }

    Crz_Disp_Wait++;
    spr_ResStd.z = 0.2f;
}

static int Result_Text_Awesome[] = { txn_ST_R_C_C_04, txn_ST_R_C_A_02, txn_ST_R_C_A_03, txn_ST_R_C_A_04, txn_ST_R_C_A_05, txn_ST_R_C_A_06, txn_ST_R_C_A_03 };

/*
================
Result_Class_Awesome_Put

The class AWESOME comes letter by letter, one every seven frames, each with a sound and a shake. The letters behind the W stand closer together.
================
*/
static void Result_Class_Awesome_Put(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (Awe_Disp_Wait > i * 7) {
            if (Awe_Disp_Wait < 49 && Awe_Disp_Wait % 7 == 0) {
                Sound_Request(0x1000005, 0);
                ResSound_Check[1]++;
                Result_Swing_Flag = 1;
                Result_Swing_Ang_y = 0;
                Result_Swing_Amp = 0.5f;
                Result_Swing_Z = 0.0f;
            }
            spr_ResStd.sprno = Result_Text_Awesome[i];
            if (i >= 4) {
                spr_ResStd.x = (i - 2) * 32 + 160 + (i - 2) * 2 - 17 - (i - 4) * 3;
            } else if (i == 3) {
                spr_ResStd.x = (i - 2) * 32 + 160 + (i - 2) * 2 - 10;
            } else {
                spr_ResStd.x = (i - 2) * 32 + 160 + (i - 2) * 2;
            }
            spr_ResStd.attr = 0x200A;
            spr_ResStd.y = Result_Swing_Y + 380;
            spr_ResStd.z = 0.15f;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);
        }
    }

    if (Awe_Disp_Wait >= 49) {
        if (Awe_Disp_Wait == 49) {
            ResSound_Check[2]++;
            Sound_Request(0x1000002, 0);
            Result_Swing_Flag = 1;
            Result_Swing_Ang_y = 0;
            Result_Swing_Amp = 0.5f;
            Result_Swing_Z = 0.0f;
        }
        Result_Class_Frame_Put();
    }

    spr_ResStd.z = 0.2f;
    Awe_Disp_Wait++;
}

/*
================
Result_Ranking_Text_Put

The word RANKING comes letter by letter, one every three frames.
================
*/
void Result_Ranking_Text_Put(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (Result_Global_Time > i * 3 + 67) {
            spr_ResStd.sprno = Result_Ranking[i];
            spr_ResStd.x = i * 33 + 375;
            spr_ResStd.y = Result_Swing_Y + 312;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);
        }
    }
}

/*
================
Result_Ranking_Line_Put

The line below the place in the ranking.
================
*/
void Result_Ranking_Line_Put(void)
{
    int i;

    if (Result_Global_Time >= 89) {
        spr_ResStd.sprno = 93;
        spr_ResStd.y = Result_Swing_Y + 428;
        spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
        spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
        spr_ResStd.v0 = 0.0f;
        spr_ResStd.v1 = 1.0f;
        spr_ResStd.attr = 0xA;
        spr_ResStd.ang = 0;

        for (i = 0; i < 13; i++) {
            spr_ResStd.x = i * 17 + 366;
            nlSprPut(&spr_ResStd);
        }
    }
}

static int p_rank = 0;

/*
================
Result_Ranking_Put

The place in the ranking with st, nd, rd or th behind it, two seconds after the class. Below the first hundred there is another picture instead.
================
*/
static void Result_Ranking_Put(void)
{
    if (Result_Global_Time > RESULT_DJ_VOICE1 + 120 || Result_Skip == 1) {
        if (Result_Skip == 0 && Result_Global_Time == RESULT_DJ_VOICE1 + 121) {
            Sound_Request(0x100002C, 0);
            Sound_Check[6]++;
            Result_Swing_Flag = 1;
        }

        if (Player_Rank >= 100) {
            spr_ResStd.sprno = txn_ST_Result_OR;
            spr_ResStd.x = 472.0f;
            spr_ResStd.y = Result_Swing_Y + 380;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);
        } else {
            spr_ResStd.sprno = 75;
            spr_ResStd.x = 472.0f;
            spr_ResStd.y = Result_Swing_Y + 380;
            spr_ResStd.z = 0.25f;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.attr = 0xA;
            spr_ResStd.ang = 0;
            nlSprPut(&spr_ResStd);

            nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
            spr_ResStd.z = 0.2f;
            spr_ResStd.x = 400.0f;
            spr_ResStd.y = Result_Swing_Y + 380;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.v0 = 0.0f;
            spr_ResStd.v1 = 1.0f;
            spr_ResStd.attr = 0x300A;
            nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);

            if (jun_i[2] != 0 || jun_i[1] != 0) {
                spr_ResStd.sprno = jun_i[1] + 65;
                spr_ResStd.x = 444.0f;
                nlSprPut(&spr_ResStd);
            }

            spr_ResStd.sprno = jun_i[0] + 65;
            spr_ResStd.x = 498.0f;
            nlSprPut(&spr_ResStd);

            spr_ResStd.sprno = 79;
            spr_ResStd.zm_x = Result_Swing_Z + 1.0f;
            spr_ResStd.zm_y = Result_Swing_Z + 1.0f;
            spr_ResStd.y = Result_Swing_Y + 396;
            if (jun_i[2] != 0 || jun_i[1] != 1) {                   // 11, 12 and 13 have th
                if (jun_i[0] == 1) {
                    spr_ResStd.sprno = 78;
                } else if (jun_i[0] == 2) {
                    spr_ResStd.sprno = 76;
                } else if (jun_i[0] == 3) {
                    spr_ResStd.sprno = 77;
                }
            }
            spr_ResStd.x = 554.0f;
            nlSprPut(&spr_ResStd);
        }
    }
}

/*
================
Result_Sprite_Swing

Everything on the screen of the results shakes when a new part appears: its size swings by Result_Swing_Z, less and less.
================
*/
static void Result_Sprite_Swing(void)
{
    if (Result_Swing_Flag == 1) {
        Result_Swing_Ang_y += 0x4000;
        Result_Swing_Amp *= 0.9f;
        if (Result_Skip == 0 && Result_Global_Time == RESULT_DJ_VOICE1 + 121) {
            Result_Swing_Amp = 0.5f;
            Result_Swing_Ang_y = 0;
            Result_Swing_Flag = 0;
        }
        if (Result_Swing_Amp < 0.1f) {
            Result_Swing_Z = 0.0f;
        } else {
            Result_Swing_Z = -Result_Swing_Amp * nlFastSin(Result_Swing_Ang_y);
        }
    }
}

/*
================
Init_RS_Light
================
*/
void Init_RS_Light(void)
{
    RSlight.ang.x = 0xEB00;
    RSlight.ang.y = 0xF200;
    RSlight.ambient = 0.8f;
    res_amb = 8;
    Result_SetLight();
}

/*
================
Init_RS_Fog
================
*/
void Init_RS_Fog(void)
{
    rs_fg_tbl_parm = 0.0f;
    Result_SetFog();
}

/*
================
Result_Light
================
*/
void Result_Light(void)
{
    Result_SetLight();
}

/*
================
Result_SetLight
================
*/
static void Result_SetLight(void)
{
    NLvector Z_vec = { 0.0f, 0.0f, 1.0f };

    nlPushUnitMatrix();
    nlRotateAY(RSlight.ang.y);
    nlRotateAX(RSlight.ang.x);
    nlCalcPoint(&Z_vec, &RSlight.pos);
    nlPopMatrix(1);

    nlObjPutSetLightDirectionV(&RSlight.pos);
    nlObjPutSetGlobalAmbience(RSlight.ambient);
}

/*
================
Result_SetFog

White fog, but the table stays 0 as long as rs_fg_tbl_parm is, which Init_RS_Fog sets to 0.
================
*/
void Result_SetFog(void)
{
    Float fog;
    Float fogd;
    int i;

    fog = 1.1f;
    fogd = 0.005f;
    nlSetFogColor(0xFFFFFF);
    nlSetFogVertexColor(0xFFFFFF);
    for (i = 0; i <= 128; i++) {
        fog_tbl[i] = rs_fg_tbl_parm / fog;
        fog += fogd;
        if (i > 32) {
            fogd += 0.0015f;
        }
    }
    nlSetFogTable(fog_tbl);
    nlFogDensity(0x808F);
}

/*
================
Result_SetBackColor

The background of the results: the color of the car selection, and a large picture that swings with the rest.
================
*/
void Result_SetBackColor(void)
{
    CarSel_SetBackColor();

    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    spr_ResStd.sprno = 98;
    spr_ResStd.attr = 0x2005;
    spr_ResStd.zm_x = Result_Swing_Z + 40.0f;
    spr_ResStd.zm_y = Result_Swing_Z + 30.0f;
    spr_ResStd.x = 0.0f;
    spr_ResStd.y = Result_Swing_Y + 112;
    spr_ResStd.z = 0.28f;
    spr_ResStd.ang = 0;
    nlSprPut(&spr_ResStd);
    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    spr_ResStd.z = 0.2f;
}

/*
================
Save_Result_Backup

Enters the game into the ranking at Player_Rank. The places below move down by one: the first twenty have a name and are kept in topranking, the other
eighty in ranking. Nobody is asked for a name here: it is ***.
================
*/
static void Save_Result_Backup(void)
{
    int i;
    int j;
    int TotalTime;

    TotalTime = GetDayTime_TaxiBackup();

    for (i = 99; i >= Player_Rank - 1; i--) {
        if (i == 99 && Player_Rank == 100) {
            Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].money = *total_addr;
            Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].day = TotalTime;
            continue;
        }

        if (i < 20) {
            if (i == 19) {
                Taxi_BACKUP.acRanking[Game_No].ranking[0].money = Taxi_BACKUP.acRanking[Game_No].topranking[i].money;
                Taxi_BACKUP.acRanking[Game_No].ranking[0].day = Taxi_BACKUP.acRanking[Game_No].topranking[i].day;
            } else {
                Taxi_BACKUP.acRanking[Game_No].topranking[i + 1].money = Taxi_BACKUP.acRanking[Game_No].topranking[i].money;
                Taxi_BACKUP.acRanking[Game_No].topranking[i + 1].guest = Taxi_BACKUP.acRanking[Game_No].topranking[i].guest;
                Taxi_BACKUP.acRanking[Game_No].topranking[i + 1].type = Taxi_BACKUP.acRanking[Game_No].topranking[i].type;
                Taxi_BACKUP.acRanking[Game_No].topranking[i + 1].day = Taxi_BACKUP.acRanking[Game_No].topranking[i].day;
                for (j = 0; j < 3; j++) {
                    Taxi_BACKUP.acRanking[Game_No].topranking[i + 1].name[j] = Taxi_BACKUP.acRanking[Game_No].topranking[i].name[j];
                }
            }

            if (i == Player_Rank - 1) {
                Taxi_BACKUP.acRanking[Game_No].topranking[i].money = *total_addr;
                Taxi_BACKUP.acRanking[Game_No].topranking[i].guest = Num_Rideoff_Passenger;
                Taxi_BACKUP.acRanking[Game_No].topranking[i].type = Plyr_Car;
                Taxi_BACKUP.acRanking[Game_No].topranking[i].day = TotalTime;
                for (j = 0; j < 3; j++) {
                    Taxi_BACKUP.acRanking[Game_No].topranking[i].name[j] = '*';
                }
            }
        } else {
            if (i != 99) {
                Taxi_BACKUP.acRanking[Game_No].ranking[i - 19].money = Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].money;
                Taxi_BACKUP.acRanking[Game_No].ranking[i - 19].day = Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].day;
            }
            if (i == Player_Rank - 1) {
                Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].money = *total_addr;
                Taxi_BACKUP.acRanking[Game_No].ranking[i - 20].day = TotalTime;
            }
        }
    }

    BookUpdate++;
}
