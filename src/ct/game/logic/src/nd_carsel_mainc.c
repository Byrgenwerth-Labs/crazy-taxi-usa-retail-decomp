// nd_carsel_mainc.c -- choosing a driver and a taxi or bicycle

#include "common.h"

static void Hundle_Control(void);
static void Hundle_Select(void);
static void Driver_Hand_Change(void);
static void InterpolatePlay(void);
static void light_config(void);
static void Init_CarSel_Sprite(void);
static void Init_CarSel_White(void);
static void Init_CarSel_CharName(void);
static void Init_CarSel_CharFace(void);
static void Init_CarSel_CharCar(void);
static void Init_CarSel_Text(void);
static void exec_CarSel_Sprite(void);
static void exec_CarSel_White(void);
static void exec_CarSel_CharName(void);
static void exec_CarSel_CharFace(void);
static void exec_CarSel_CharCar(void);
static void exec_CarSel_Text(void);

static int Name_Axel[] = { txn_ST_Select_Text_AXL01, txn_ST_Select_Text_AXL02, txn_ST_Select_Text_AXL03 };
static int Name_B_D_Joe[] = { txn_ST_Select_Text_BDJ01, txn_ST_Select_Text_BDJ02, txn_ST_Select_Text_BDJ03 };
static int Name_Gena[] = { txn_ST_Select_Text_Gena01, txn_ST_Select_Text_Gena02, txn_ST_Select_Text_Gena03 };
static int Name_Gus[] = { txn_ST_Select_Text_GUS01, txn_ST_Select_Text_GUS02 };
static int *Name_Tbl[] = { Name_Axel, Name_B_D_Joe, Name_Gena, Name_Gus };
static int Face_Axel[] = { txn_ST_Select_Chara_AXL01, txn_ST_Select_Chara_AXL02 };
static int Face_B_D_Joe[] = { txn_ST_Select_Chara_BDJ01, txn_ST_Select_Chara_BDJ02 };
static int Face_Gena[] = { txn_ST_Select_Chara_Gena01, txn_ST_Select_Chara_Gena02 };
static int Face_Gus[] = { txn_ST_Select_Chara_GS01, txn_ST_Select_Chara_GS02 };
static int *Face_Tbl[] = { Face_Axel, Face_B_D_Joe, Face_Gena, Face_Gus };
static int Car_Axel[] = {
    txn_ST_Select_Car_CADI_1_1, txn_ST_Select_Car_CADI_1_2, txn_ST_Select_Car_CADI_1_3, txn_ST_Select_Car_CADI_1_4,
    txn_ST_Select_Car_CADI_2_1, txn_ST_Select_Car_CADI_2_2, txn_ST_Select_Car_CADI_2_3, txn_ST_Select_Car_CADI_2_4,
    txn_ST_Select_Car_CADI_3_1, txn_ST_Select_Car_CADI_3_2, txn_ST_Select_Car_CADI_3_3, txn_ST_Select_Car_CADI_3_4
};
static int Car_B_D_Joe[] = {
    txn_ST_Select_Car_IMP_1_1, txn_ST_Select_Car_IMP_1_2, txn_ST_Select_Car_IMP_1_3, txn_ST_Select_Car_IMP_1_4,
    txn_ST_Select_Car_IMP_2_1, txn_ST_Select_Car_IMP_2_2, txn_ST_Select_Car_IMP_2_3, txn_ST_Select_Car_IMP_2_4,
    txn_ST_Select_Car_IMP_3_1, txn_ST_Select_Car_IMP_3_2, txn_ST_Select_Car_IMP_3_3, txn_ST_Select_Car_IMP_3_4
};
static int Car_Gena[] = {
    txn_ST_Select_Car_MUST_1_1, txn_ST_Select_Car_MUST_1_2, txn_ST_Select_Car_MUST_1_3, txn_ST_Select_Car_MUST_1_4,
    txn_ST_Select_Car_MUST_2_1, txn_ST_Select_Car_MUST_2_2, txn_ST_Select_Car_MUST_2_3, txn_ST_Select_Car_MUST_2_4,
    txn_ST_Select_Car_MUST_3_1, txn_ST_Select_Car_MUST_3_2, txn_ST_Select_Car_MUST_3_3, txn_ST_Select_Car_MUST_3_4
};
static int Car_Gus[] = {
    txn_ST_Select_Car_MERCURY_1_1, txn_ST_Select_Car_MERCURY_1_2, txn_ST_Select_Car_MERCURY_1_3,
    txn_ST_Select_Car_MERCURY_1_4, txn_ST_Select_Car_MERCURY_2_1, txn_ST_Select_Car_MERCURY_2_2,
    txn_ST_Select_Car_MERCURY_2_3, txn_ST_Select_Car_MERCURY_2_4, txn_ST_Select_Car_MERCURY_3_1,
    txn_ST_Select_Car_MERCURY_3_2, txn_ST_Select_Car_MERCURY_3_3, txn_ST_Select_Car_MERCURY_3_4
};
static int Car_Chari[] = {
    txn_ST_select_car_CHARI_1_1, txn_ST_select_car_CHARI_1_2, txn_ST_select_car_CHARI_1_3, txn_ST_select_car_CHARI_1_4,
    txn_ST_select_car_CHARI_2_1, txn_ST_select_car_CHARI_2_2, txn_ST_select_car_CHARI_2_3, txn_ST_select_car_CHARI_2_4,
    txn_ST_select_car_CHARI_3_1, txn_ST_select_car_CHARI_3_2, txn_ST_select_car_CHARI_3_3
};
static int *SprCar_Tbl[] = { Car_Axel, Car_B_D_Joe, Car_Gena, Car_Gus, Car_Chari };
static int DJVoice_Wait[] = { 20, 58, 45, 34 };
static int CharVoiceWaitFrame[] = { 21, 13, 0, 0 };
static const NLpoint3 Char_Pos = { 17.0f, 1.1f, -32.0f };
static const NLpoint3 CScamera = { 0.0f, 10.0f, 0.0f };
static NLvector vecX = { 1.0f, 0.0f, 0.0f };
static NLvector vecY = { 0.0f, 1.0f, 0.0f };
static NLvector vecZ = { 0.0f, 0.0f, -1.0f };
static Uint16 cs_fgu = 32768;
static Uint16 cs_fgd = 127;
static Float cs_fg_tbl_parm = 0.0f;
static VOICEENTRY DJ_Pickup_Driver[] = {
    { 169, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Call_Axel[] = {
    { 184, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Call_BDJoe[] = {
    { 170, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Call_Gena[] = {
    { 165, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Call_Gus[] = {
    { 185, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY *DJ_Driver_Call[] = { Driver_Call_Axel, Driver_Call_BDJoe, Driver_Call_Gena, Driver_Call_Gus };
static VOICEENTRY Driver_Appeal_Axel[] = {
    { 9, 21, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Appeal_BDJoe[] = {
    { 83, 13, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Appeal_Gena[] = {
    { 139, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Driver_Appeal_Gus[] = {
    { 97, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY *Driver_Appeal[] = { Driver_Appeal_Axel, Driver_Appeal_BDJoe, Driver_Appeal_Gena, Driver_Appeal_Gus };
int NoEro_Mode;
int NoArrow_Mode;
static NLsprarg spr_white;
static NLsprarg spr_name;
static NLsprarg spr_face;
static NLsprarg spr_car;
static NLsprarg spr_text;
static Float car_center_x;
static Float car_center_y;
static Float char_center_x;
static Float name_center_x;
static int CarSelMode;
static int cam_mode;
int CarSel_Status;
static int *CarSel_No;
static NLvector drv_pos;
static Uint16 drv_angY;
static int no_bk;
static int CarSel_No_Bk;
int driver_frame[4];
static NLpoint3 cs_cam_pos;
static AngleR cs_cam_ang;
static CSLight CSlight;
static int amb;
static int CountDown_Time;
static int end_count;
static Uint8 AD_Start_Status;
static int CarSel_Key;
static int CarSel_Key_Bk;
static int CarSel_Inter;
static int CarSel_KeyWait;
static int CarSel_Count;
static int Select_Pattern;
static int CharVoice_Wait;
static int MotionMode;
static int DJVoice_Frame;
static int Loop_Frame;
static int Interpolate_Base;
static int ADc0_Back;
static int Chari_Command_Status;
static int Rev_Command_Status;
static int Chari;
static int DC_Chari_Flag;

/*
================
nd_CarSelInit

Opens the driver selection screen and starts the countdown and the DJ's introduction.
The buttons held on entry decide whether the player sees the arrow and the destination mark during the game
================
*/
void nd_CarSelInit(void)
{
    int i;

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    CSlight.ang.x = 0xEB00;
    CSlight.ang.y = 0xF200;
    CSlight.ambient = 0.8f;
    amb = 8;
    CarSel_SetLight();
    CarSel_SetFog();

    cs_cam_pos = CScamera;
    cs_cam_ang.x = 0;
    cs_cam_ang.y = 0;
    cs_cam_ang.z = 0;

    for (i = 0; i < 4; i++) {
        driver_frame[i] = 0;
    }

    CarSelMode = 0;
    cam_mode = 0;

    drv_pos = Char_Pos;
    drv_angY = CSDrv_Tbl[0].angY;

    no_bk = 9;
    CarSel_No_Bk = 9;
    Chari = 0;
    cs_fg_tbl_parm = 0.0f;

    Init_nd_Sprite();
    Init_CarSel_Sprite();
    CountDown_Time = 959;                                   // Whole seconds on the clock start at 15
    Start_Time_Count(&CountDown_Time, 0);
    CarSel_Status = 0;
    end_count = 0;
    Select_Pattern = 2;
    CarSel_Inter = 0;
    CarSel_KeyWait = 0;

    AD_Start_Status = 0;
    CarSel_Key = 0;
    CarSel_Count = 0;

    CharVoice_Wait = 0;
    MotionMode = 0;
    DJVoice_Frame = 0;
    Loop_Frame = 0;
    Interpolate_Base = 0;

    mptbl_plyrA_sl[5] = HandTbl_plyrA_sl[1];
    mptbl_plyrB_sl[5] = HandTbl_plyrB_sl[3];
    mptbl_plyrB_sl[2] = HandTbl_plyrB_sl[6];
    mptbl_plyrC_sl[5] = HandTbl_plyrC_sl[1];
    mptbl_plyrD_sl[5] = HandTbl_plyrD_sl[3];

    Voice_ShutUp(0);
    Voice_Request(DJ_Pickup_Driver, 0, 127, 0);

    ADc0_Back = (int) STR_ADc;
    Chari_Command_Status = 0;
    Rev_Command_Status = 0;

    if ((TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_ST)) == (PDD_DGT_TL | PDD_DGT_ST)) {
        NoEro_Mode = 1;
    } else {
        NoEro_Mode = 0;
    }
    if ((TaxiSW[0].New & (PDD_DGT_TR | PDD_DGT_ST)) == (PDD_DGT_TR | PDD_DGT_ST)) {
        NoArrow_Mode = 1;
    } else {
        NoArrow_Mode = 0;
    }
    ReverseMode = 0;

    car_center_x = 0.0f;
    car_center_y = 0.0f;
    DC_Chari_Flag = 0;
}

/*
================
nd_CarSelMain

Runs one frame of driver selection. The results and name entry screens still read the driver's number through select_car
================
*/
void nd_CarSelMain(int *select_car)
{
    nlUnitMatrix();
    CarSel_No = select_car;

    light_config();
    CarSel_SetFog();
    CarSel_SetBackColor();

    if (CarSel_Status == 0) {
        if (CountDown_Time < 944) {                         // Steering starts after the first 16 frames
            Hundle_Control();
        }
        CarSel_Time_Count();
        CarSel_IO();
    }
    execSprite();
    exec_CarSel_Sprite();
    CarSel_Select();
    CarSel_Camera();

    if (CountDown_Time > 0) {
        CountDown_Time--;
    }
    ADc0_Back = (int) STR_ADc;
}

/*
================
CarSel_SetBackColor

Gives each driver the same background color in a taxi and on the bicycle
================
*/
void CarSel_SetBackColor(void)
{
    switch (*CarSel_No % 4) {
    case 0:
        nlSetBackColor(0xFFE64023, 0xFFE64023, 0xFFE64023);
        break;
    case 1:
        nlSetBackColor(0xFF8AA028, 0xFF8AA028, 0xFF8AA028);
        break;
    case 2:
        nlSetBackColor(0xFF762075, 0xFF762075, 0xFF762075);
        break;
    case 3:
        nlSetBackColor(0xFFF3A028, 0xFFF3A028, 0xFFF3A028);
        break;
    }
}

/*
================
CarSel_Time_Count

Once the player unlocks the bicycle, up selects it and down brings back the taxi.
The DJ announces the driver when the player confirms or time runs out
================
*/
void CarSel_Time_Count(void)
{
    int flag = 0;

    if (CarSel_Status == 0) {
        if (CountDown_Time < 944) {
            DC_Chari_Command_Check();
            if (Chari == 4) {
                flag = 1;
            }
            DC_Reverse_Command_Check();
            if (ReverseMode == 1 && flag == 0) {
                flag = 1;
            }
        }

        if (Taxi_BACKUP.setup.flag & 1) {
            if ((TaxiSW[0].On & PDD_DGT_KU) && !DC_Chari_Flag) {
                DC_Chari_Flag = 1;
                car_center_y = 480.0f;
            } else if ((TaxiSW[0].On & PDD_DGT_KD) && DC_Chari_Flag) {
                DC_Chari_Flag = 0;
                car_center_y = 480.0f;
            }
            if (DC_Chari_Flag && (TaxiSW[0].On & PDD_DGT_TA) && CountDown_Time < 944) {
                Chari = 4;
                flag = 1;
            } else if (DC_Chari_Flag && CountDown_Time == 0) {
                Chari = 4;
            }
        }

        if (CountDown_Time == 0 || (TaxiSW[0].On & PDD_DGT_TA)) {
            flag = 1;
        }
        if (flag) {
            End_Time_Count(0);
            CarSel_Status = 1;
            MotionMode++;

            gdc_FadeStopStreamSong(60, 240);
            Voice_ShutUp(0);
            Voice_Request(DJ_Driver_Call[*CarSel_No], 0, 127, 0);
        }
    }
}

/*
================
DC_Chari_Command_Check

Recognizes the bicycle command. The player holds both triggers, releases left then right, then presses and releases both again before confirming
================
*/
void DC_Chari_Command_Check(void)
{
    if (Chari_Command_Status == 0
            && (TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR)) == (PDD_DGT_TL | PDD_DGT_TR)) {
        Chari_Command_Status = 1;
    }
    if (Chari_Command_Status == 1) {
        if ((TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR)) == PDD_DGT_TR) {
            Chari_Command_Status = 2;
        } else if (!(TaxiSW[0].New & PDD_DGT_TR)) {
            Chari_Command_Status = 0;
        }
    }
    if (Chari_Command_Status == 2) {
        if (!(TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR))) {
            Chari_Command_Status = 3;
        } else if (TaxiSW[0].New & PDD_DGT_TL) {
            Chari_Command_Status = 0;
        }
    }
    if (Chari_Command_Status == 3
            && (TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR)) == (PDD_DGT_TL | PDD_DGT_TR)) {
        Chari_Command_Status = 4;
    }
    if (Chari_Command_Status == 4 && !(TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR))) {
        Chari_Command_Status = 5;
    }
    if (Chari_Command_Status == 5 && (TaxiSW[0].On & PDD_DGT_TA)) {
        Chari = 4;
    }
}

/*
================
DC_Reverse_Command_Check

Selects "another day" when the player presses and releases the right trigger, then holds it again while confirming the driver
================
*/
void DC_Reverse_Command_Check(void)
{
    if (Rev_Command_Status == 0 && (TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR)) == PDD_DGT_TR) {
        Rev_Command_Status = 1;
    }
    if (Rev_Command_Status == 1 && !(TaxiSW[0].New & PDD_DGT_TR)) {
        Rev_Command_Status = 2;
    }
    if (Rev_Command_Status == 2 && (TaxiSW[0].New & (PDD_DGT_TL | PDD_DGT_TR)) == PDD_DGT_TR
            && (TaxiSW[0].On & PDD_DGT_TA)) {
        ReverseMode = 1;
    }
}

/*
================
CarSel_IO

Restarts the entrance animation when the player highlights a different driver
================
*/
void CarSel_IO(void)
{
    if (no_bk != *CarSel_No) {
        no_bk = *CarSel_No;
        drv_pos = Char_Pos;
        drv_angY = CSDrv_Tbl[*CarSel_No].angY;

        if (Select_Pattern == 0) {
            car_center_x = -320.0f;
        } else if (Select_Pattern == 1) {
            name_center_x = -179.0f;
            car_center_x = 322.0f;
            char_center_x = -17.0f;
        } else if (Select_Pattern == 2) {
            car_center_x = -320.0f;
            char_center_x = 9.0f;
        }
    }
}

/*
================
Hundle_Control

guess: Tracks which pedals the player has released since selection began, then checks for a change of driver
================
*/
static void Hundle_Control(void)
{
    if (ACC_ADc < 0.2) {
        AD_Start_Status |= 1;
    }
    if (BRK_ADc < 0.2) {
        AD_Start_Status |= 0x10;
    }
    Hundle_Select();
}

static int Hundle_Status = 0;
static int Hundle_KeyIn = 0;

/*
================
Hundle_Select

Moves the highlight left or right and repeats while the player keeps steering.
The driver stays put while the taxi or bicycle slides into view
================
*/
static void Hundle_Select(void)
{
    if (STR_ADc > ADc0_Back - 0.1) {
        CarSel_Key = 1;
    } else if (STR_ADc < ADc0_Back + 0.1) {
        CarSel_Key = 2;
    }

    if (CarSel_Key != CarSel_Key_Bk) {
        CarSel_Count = 0;
    } else if ((STR_ADc > 0.3 || (TaxiSW[0].On & PDD_DGT_KR)) && car_center_y == 0.0f) {
        if (Hundle_KeyIn == 0) {
            if (CarSel_Count == 0) {
                if (*CarSel_No < 3) {
                    (*CarSel_No)++;
                }
            }
            if (CarSel_Count > 70) {
                if (*CarSel_No < 3) {
                    (*CarSel_No)++;
                }
                CarSel_Count -= 35;
            }
        }
        CarSel_Count++;
        if (CarSel_Count > 40) {
            Hundle_KeyIn = 0;
        } else {
            Hundle_KeyIn = 1;
        }
    } else if ((STR_ADc < -0.3 || (TaxiSW[0].On & PDD_DGT_KL)) && car_center_y == 0.0f) {
        if (Hundle_KeyIn == 0) {
            if (CarSel_Count == 0) {
                if (*CarSel_No > 0) {
                    (*CarSel_No)--;
                }
            }
            if (CarSel_Count > 70) {
                if (*CarSel_No > 0) {
                    (*CarSel_No)--;
                }
                CarSel_Count -= 35;
            }
        }
        CarSel_Count++;
        if (CarSel_Count > 40) {
            Hundle_KeyIn = 0;
        } else {
            Hundle_KeyIn = 1;
        }
    } else {
        Hundle_KeyIn = 0;
        CarSel_Count = 0;
    }
    CarSel_Key_Bk = CarSel_Key;
}

/*
================
CarSel_Select

Draws the highlighted driver. Only the first camera mode starts the driver's response to the DJ
================
*/
void CarSel_Select(void)
{
    if (cam_mode == 0) {
        CarSel_GotoMotion();
    }
    Put_SelectDriver(*CarSel_No);
}

/*
================
CarSel_GotoMotion

Waits for the DJ to call the driver's name, then saves the idle pose to blend into the driver's response
================
*/
void CarSel_GotoMotion(void)
{
    if (CarSel_Status == 1) {
        if (DJVoice_Frame > DJVoice_Wait[*CarSel_No]) {
            Loop_Frame = driver_frame[*CarSel_No];
            if (*CarSel_No == 0) {
                Interpolate_Base = 15;
            } else if (*CarSel_No == 2) {
                Interpolate_Base = 3;
            } else {
                Interpolate_Base = 8;
            }
            driver_frame[*CarSel_No] = 0;
            CarSel_Status = 2;
        } else {
            DJVoice_Frame++;
        }
    }
}

/*
================
Put_SelectDriver

Loops the driver's idle motion until the DJ calls their name. When the response ends, the selection number
includes the bicycle choice
================
*/
void Put_SelectDriver(int no)
{
    nlPushUnitMatrix();
    nlTranslateV(&drv_pos);

    if (Select_Pattern == 1 || Select_Pattern == 2) {
        nlTranslate(char_center_x, 0.0f, 0.0f);
    }
    nlRotateAY(drv_angY);

    if (CarSel_Status < 2) {
        VSklPlay(gAnimList[CSDrv_Tbl[no].mottypeL].pHead, CSDrv_Tbl[no].Char, driver_frame[no], 0);

        if (driver_frame[no] < ((VSKLHEAD *) gAnimList[CSDrv_Tbl[no].mottypeL].pHead)->numFrames - 1) {
            driver_frame[no]++;
        } else {
            driver_frame[no] = 0;
        }
    } else {
        Driver_Hand_Change();
        InterpolatePlay();

        if (CarSel_Status == 3) {
            if (driver_frame[*CarSel_No] < ((VSKLHEAD *) gAnimList[CSDrv_Tbl[*CarSel_No].mottypeD].pHead)->numFrames - 1) {
                if (*CarSel_No == no) {
                    driver_frame[*CarSel_No]++;
                    // On the bicycle, the "another day" sound waits until frame 30
                    if (driver_frame[*CarSel_No] == 30) {
                        if (ReverseMode && Chari == 4) {
                            Sound_Request(0x100000C, 0);
                        }
                    }
                }
            }
        } else if (CarSel_Status >= 2) {
            driver_frame[*CarSel_No]++;
        }

        if (driver_frame[*CarSel_No] >= ((VSKLHEAD *) gAnimList[CSDrv_Tbl[*CarSel_No].mottypeD].pHead)->numFrames - 1) {
            CarSel_Status = 4;
            *CarSel_No += Chari;
        }
    }

    nlPopMatrix(1);
}

/*
================
Driver_Hand_Change

Chooses the hand models to match each driver's gestures during the response
================
*/
static void Driver_Hand_Change(void)
{
    switch (*CarSel_No) {
    case 0:
        if (driver_frame[*CarSel_No] > 85) {
            mptbl_plyrA_sl[5] = HandTbl_plyrA_sl[1];
        } else if (driver_frame[*CarSel_No] >= 50) {
            mptbl_plyrA_sl[5] = HandTbl_plyrA_sl[3];
        } else {
            mptbl_plyrA_sl[5] = HandTbl_plyrA_sl[1];
        }
        break;

    case 1:
        if (driver_frame[*CarSel_No] > 110) {
            mptbl_plyrB_sl[5] = HandTbl_plyrB_sl[3];
        } else if (driver_frame[*CarSel_No] >= 23) {
            mptbl_plyrB_sl[5] = HandTbl_plyrB_sl[5];
        } else {
            mptbl_plyrB_sl[5] = HandTbl_plyrB_sl[3];
        }

        if (driver_frame[*CarSel_No] >= 124) {
            mptbl_plyrB_sl[2] = HandTbl_plyrB_sl[6];
        } else if (driver_frame[*CarSel_No] >= 89) {
            mptbl_plyrB_sl[2] = HandTbl_plyrB_sl[0];
        } else if (driver_frame[*CarSel_No] >= 23) {
            mptbl_plyrB_sl[2] = HandTbl_plyrB_sl[4];
        } else {
            mptbl_plyrB_sl[2] = HandTbl_plyrB_sl[6];
        }
        break;

    case 2:
        mptbl_plyrC_sl[5] = HandTbl_plyrC_sl[1];
        break;

    case 3:
        mptbl_plyrD_sl[5] = HandTbl_plyrD_sl[3];
        mptbl_plyrD_sl[2] = HandTbl_plyrD_sl[2];
        break;
    }
}

/*
================
InterpolatePlay

Blends the idle pose into the first pose of the driver's response, then plays the response.
The driver's line is queued when the blend ends
================
*/
static void InterpolatePlay(void)
{
    Float blend;                                            // our name

    switch (MotionMode) {
    case 1:
        blend = (Float) driver_frame[*CarSel_No] / Interpolate_Base;
        VSklIpPlay(gAnimList[CSDrv_Tbl[*CarSel_No].mottypeL].pHead, Loop_Frame,
                gAnimList[CSDrv_Tbl[*CarSel_No].mottypeD].pHead, 0, blend, CSDrv_Tbl[*CarSel_No].Char, 0);

        if (driver_frame[*CarSel_No] == Interpolate_Base - 1) {
            MotionMode++;
            driver_frame[*CarSel_No] = 0;
            CarSel_Status = 3;
            Voice_ShutUp(0);
            Voice_Request(Driver_Appeal[*CarSel_No], 0, 127, 0);

            if (Chari == 4) {
                Sound_Request(0x1000035, 0);
            }
            if (ReverseMode && Chari != 4) {
                Sound_Request(0x100000C, 0);
            }
        }
        break;

    case 2:
        VSklPlay(gAnimList[CSDrv_Tbl[*CarSel_No].mottypeD].pHead, CSDrv_Tbl[*CarSel_No].Char,
                driver_frame[*CarSel_No], 0);
        break;
    }
}

/*
================
Hidden_Command_Check

Tracks the bicycle command once it starts. The player selects drive with both pedals down,
releases both pedals and then selects reverse
================
*/
static void Hidden_Command_Check(void)
{
    if (Chari_Command_Status == 1) {
        if (TaxiSW[0].DGear_New && ACC_ADc >= 0.2 && BRK_ADc >= 0.2) {
            Chari_Command_Status = 2;
        }
    }
    if (Chari_Command_Status == 2) {
        if (ACC_ADc < 0.2 && BRK_ADc < 0.2) {
            Chari_Command_Status = 3;
        }
    }
    if (Chari_Command_Status == 3) {
        if (TaxiSW[0].RGear_New && ACC_ADc < 0.2 && BRK_ADc < 0.2) {
            Chari_Command_Status = 4;
        }
    }

    if (Chari_Command_Status == 1) {
        if (ACC_ADc < 0.2 || BRK_ADc < 0.2) {
            Chari_Command_Status = 0;
        }
    }
    if (Chari_Command_Status == 2) {
        if (TaxiSW[0].RGear_New && (ACC_ADc >= 0.2 || BRK_ADc >= 0.2)) {
            Chari_Command_Status = 0;
        }
    }
    if (Chari_Command_Status == 3) {
        if (TaxiSW[0].DGear_New && ACC_ADc < 0.2 && BRK_ADc < 0.2) {
            Chari_Command_Status = 0;
        }
    }
}

/*
================
light_config

guess: Applies the selection screen lighting for this frame
================
*/
static void light_config(void)
{
    CarSel_SetLight();
}

/*
================
CarSel_SetLight

Lights the highlighted driver from the angles set when selection begins
================
*/
void CarSel_SetLight(void)
{
    NLvector Z_vec = { 0.0f, 0.0f, 1.0f };

    nlPushUnitMatrix();
    nlRotateAY(CSlight.ang.y);
    nlRotateAX(CSlight.ang.x);
    nlCalcPoint(&Z_vec, &CSlight.pos);
    nlPopMatrix(1);

    nlObjPutSetLightDirectionV(&CSlight.pos);
    nlObjPutSetGlobalAmbience(CSlight.ambient);
}

/*
================
CarSel_SetFog

Sets up white fog for driver selection. With cs_fg_tbl_parm at zero, all 129 entries are zero
================
*/
void CarSel_SetFog(void)
{
    Float fog = 1.1f;
    Float fogd = 0.005f;
    int i;

    nlSetFogColor(0xFFFFFF);
    nlSetFogVertexColor(0xFFFFFF);

    for (i = 0; i <= 128; i++) {
        fog_tbl[i] = cs_fg_tbl_parm / fog;
        fog += fogd;
        if (i > 32) {
            fogd += 0.0015;
        }
    }

    nlSetFogTable(fog_tbl);
    kmSetFogDensity(0x808F);
}

/*
================
CarSel_Camera

Uses the same fixed view for every driver
================
*/
void CarSel_Camera(void)
{
    cs_Fixed_Camera();
}

/*
================
cs_Fixed_Camera

Sets the view of the driver and leaves the model matrix stack selected
================
*/
void cs_Fixed_Camera(void)
{
    NLpoint3 cm = { 5.0f, 0.0f, 0.0f };
    NLpoint3 tg = { 0.0f, 0.0f, -1.0f };

    nlAddVector(&cm, &cs_cam_pos);
    nlMatrixMode(MATRIX_VIEW);
    nlUnitMatrix();

    nlRotateAZ(-cs_cam_ang.z);
    nlRotateAX(-cs_cam_ang.x);
    nlRotateAY(-cs_cam_ang.y);
    nlTranslateNV(&cm);

    nlMatrixMode(MATRIX_MODEL);
    nlMakeModelViewMatrix();
}

/*
================
cs_Free_Camera

Prepares the axes for a free camera but leaves the view unchanged
================
*/
void cs_Free_Camera(void)
{
    NLvector unit = { 0.0f, 0.0f, -1.0f };
    NLvector vec_x = { 1.0f, 0.0f, 0.0f };
    NLvector vec_y = { 0.0f, 1.0f, 0.0f };
    NLvector vec_z = { 0.0f, 0.0f, 1.0f };
}

/*
================
Init_CarSel_Sprite

Prepares the pictures and lettering for the driver selection screen
================
*/
static void Init_CarSel_Sprite(void)
{
    Init_CarSel_White();
    Init_CarSel_CharName();
    Init_CarSel_CharFace();
    Init_CarSel_CharCar();
    Init_CarSel_Text();
}

/*
================
Init_CarSel_White

Stretches the white tile into a strip across the top of the screen
================
*/
static void Init_CarSel_White(void)
{
    spr_white.sprno = txn_ST_Select_White;
    spr_white.z = 501.0f;
    spr_white.x = 0.0f;
    spr_white.y = 0.0f;
    spr_white.zm_x = 40.0f;
    spr_white.zm_y = 8.5f;
    spr_white.u0 = 0.0f;
    spr_white.v0 = 0.0f;
    spr_white.u1 = 1.0f;
    spr_white.v1 = 1.0f;
    spr_white.ang = 0;
    spr_white.attr = 0x5;
    spr_white.trnsl = 1.0f;
    spr_white.listType = 2;
}

/*
================
Init_CarSel_CharName

Lines up the drivers' names on the white strip. The picture and horizontal position are set when the name is drawn
================
*/
static void Init_CarSel_CharName(void)
{
    spr_name.y = 72.0f;
    spr_name.z = 500.9f;
    spr_name.zm_x = 1.0f;
    spr_name.zm_y = 1.0f;
    spr_name.u0 = 0.0f;
    spr_name.v0 = 0.0f;
    spr_name.u1 = 1.0f;
    spr_name.v1 = 1.0f;
    spr_name.ang = 0;
    spr_name.attr = 0xA;
    spr_name.trnsl = 1.0f;
    spr_name.listType = 2;
}

/*
================
Init_CarSel_CharFace

Prepares the sprite shared by all four driver portraits
================
*/
static void Init_CarSel_CharFace(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        spr_face.x = 0.0f;
        spr_face.y = 0.0f;
        spr_face.z = 500.8f;
        spr_face.zm_x = 1.0f;
        spr_face.zm_y = 1.0f;
        spr_face.u0 = 0.0f;
        spr_face.v0 = 0.0f;
        spr_face.u1 = 1.0f;
        spr_face.v1 = 1.0f;
        spr_face.ang = 0;
        spr_face.attr = 0xA;
        spr_face.trnsl = 1.0f;
        spr_face.listType = 2;
    }
}

/*
================
Init_CarSel_CharCar

Prepares the sprite used for each tile of the taxi or bicycle
================
*/
static void Init_CarSel_CharCar(void)
{
    spr_car.x = 0.0f;
    spr_car.y = 0.0f;
    spr_car.z = 500.0f;
    spr_car.zm_x = 1.0f;
    spr_car.zm_y = 1.0f;
    spr_car.u0 = 0.0f;
    spr_car.v0 = 0.0f;
    spr_car.u1 = 1.0f;
    spr_car.v1 = 1.0f;
    spr_car.ang = 0;
    spr_car.attr = 0xA;
    spr_car.trnsl = 1.0f;
    spr_car.listType = 2;
}

/*
================
Init_CarSel_Text

Sets the selection screen lettering in front of the vehicle
================
*/
static void Init_CarSel_Text(void)
{
    spr_text.z = 499.5f;
    spr_text.zm_x = 1.0f;
    spr_text.zm_y = 1.0f;
    spr_text.u0 = 0.0f;
    spr_text.v0 = 0.0f;
    spr_text.u1 = 1.0f;
    spr_text.v1 = 1.0f;
    spr_text.ang = 0;
    spr_text.attr = 0xA;
    spr_text.trnsl = 1.0f;
    spr_text.listType = 2;
}

/*
================
exec_CarSel_Sprite

Draws the driver selection screen's pictures and lettering for one frame
================
*/
static void exec_CarSel_Sprite(void)
{
    exec_CarSel_White();
    exec_CarSel_CharName();
    exec_CarSel_CharFace();
    exec_CarSel_CharCar();
    exec_CarSel_Text();
}

/*
================
exec_CarSel_White

Draws the white strip behind the driver's name and the four portraits
================
*/
static void exec_CarSel_White(void)
{
    spr_white.ang = 0;
    nlSprPut(&spr_white);
}

/*
================
exec_CarSel_CharName

Draws the highlighted driver's name one tile at a time. Only Gus's name fits in two tiles
================
*/
static void exec_CarSel_CharName(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (*CarSel_No == 3 && i == 2) {
            break;
        }

        if (Select_Pattern == 1) {
            if (name_center_x < 0.0f) {
                name_center_x += 30.0f;
            } else {
                HomingPosX(0.6f, 0.0f, &name_center_x);
            }
        }

        spr_name.x = i * 128 + 80 + name_center_x;
        spr_name.sprno = Name_Tbl[*CarSel_No][i];
        spr_name.ang = 0;
        nlSprPut(&spr_name);
    }
}

/*
================
exec_CarSel_CharFace

Draws the row of portraits, using a different picture at half scale for the highlighted driver
================
*/
static void exec_CarSel_CharFace(void)
{
    int i;
    int mychar;

    for (i = 0; i < 4; i++) {
        if (i == *CarSel_No) {
            mychar = 0;
            spr_face.zm_x = 0.5f;
            spr_face.zm_y = 0.5f;
        } else {
            mychar = 1;
            spr_face.zm_x = 1.0f;
            spr_face.zm_y = 1.0f;
        }
        spr_face.x = i * 72 + 376;
        spr_face.y = 42.0f;
        spr_face.sprno = Face_Tbl[i][mychar];
        spr_face.ang = 0;
        nlSprPut(&spr_face);
    }
}

/*
================
exec_CarSel_CharCar

Slides the driver and vehicle into view and draws the taxi or bicycle in tiles.
When the player switches vehicles, the new one slides up from below
================
*/
static void exec_CarSel_CharCar(void)
{
    int i;
    int j;
    int car_locate_y;
    NLpoint3 tmp_pos = { 1.0f, 0.0f, 0.0f };
    static int Car_Y_Minus[4] = { 16, 24, 24, 8 };

    if (Select_Pattern == 0) {
        if (car_center_x < 0.0f) {
            car_center_x += 90.0f;
        } else {
            HomingPosX(0.6f, 0.0f, &car_center_x);
        }
    } else if (Select_Pattern == 1) {
        if (car_center_x > 0.0f) {
            car_center_x -= 60.0f;
        } else {
            HomingPosX(0.6f, 0.0f, &car_center_x);
        }
        if (char_center_x < 0.0f) {
            char_center_x += 2.0f;
        } else {
            HomingPosX(0.6f, 0.0f, &char_center_x);
        }
    }
    if (Select_Pattern == 2) {
        if (car_center_x < 0.0f) {
            car_center_x += 30.0f;
        } else {
            HomingPosX(0.6f, 0.0f, &car_center_x);
        }
        if (char_center_x > 0.0f) {
            char_center_x -= 1.0f;
        } else {
            char_center_x = 0.0f;
        }

        if (car_center_x >= 0.0f && car_center_x < 0.01) {
            if (car_center_y > 0.0f) {
                car_center_y -= 49.0f;
            } else if (car_center_y < 0.0f) {
                car_center_y += 10.0f;
            } else {
                car_center_y = 0.0f;
            }
        }
    }

    car_locate_y = *CarSel_No == 3 ? -24 : 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            // The bicycle has no bottom right tile
            if (i == 3 && j == 2 && DC_Chari_Flag == 1) {
                continue;
            }

            spr_car.x = (int) ((i - 2) * 128 + 334 + car_center_x);
            spr_car.y = (int) ((j - 1) * 128 + 280 - Car_Y_Minus[*CarSel_No] + car_locate_y + car_center_y);
            spr_car.ang = 0;
            if (DC_Chari_Flag == 0) {
                spr_car.sprno = SprCar_Tbl[*CarSel_No][j * 4 + i];
            } else {
                spr_car.sprno = SprCar_Tbl[4][j * 4 + i];
            }
            nlSprPut(&spr_car);
        }
    }
}

/*
================
exec_CarSel_Text

Shows how to move left or right and confirm the choice of driver
================
*/
static void exec_CarSel_Text(void)
{
    static int Maesetu[3] = { txn_ST_Maesetu_01, txn_ST_mode_sousa02b, txn_ST_mode_sousa03b };

    PutHowToSelect(0.0f, 416.0f, _HOWTO_LR_A);
}
