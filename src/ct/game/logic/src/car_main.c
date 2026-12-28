// car_main.c -- the player's car: controls, engine, tires, suspension, crazy moves, falling off the course, sound and drawing

#include "common.h"
#include "nlvect.h"

int gdc_CoursePointLoadReq(NLpoint3 pos, float r);

static int CarJumpCount = 0;
static int CarFallCount = 0;
static int *car_modelXDX[] =
        { (int *) 0x11, (int *) 0x11, (int *) 0x12, (int *) 0x12, (int *) 0x10, (int *) 0x16, (int *) 0x17 };
static const NLvector car_modelX_bias[] = {
    { 6.5f, 3.6f, 13.5f },
    { -6.5f, 3.6f, 13.5f },
    { 6.5f, 3.6f, -15.5f },
    { -6.5f, 3.6f, -15.5f },
    { 0.0f, 3.6f, 0.0f }
};
static const NLvector car_colliX_bias[] = {
    { 7.3f, 4.0f, 14.0f },
    { -7.3f, 4.0f, 14.0f },
    { 7.3f, 4.0f, -14.0f },
    { -7.3f, 4.0f, -14.0f }
};
static int *car_model3DX[] = {
    (int *) 0x3, (int *) 0x4, (int *) 0x5, (int *) 0x6, (int *) 0x2, (int *) 0xE, (int *) 0xF, (int *) 0xC,
    (int *) 0xD, (int *) 0x7, (int *) 0x8, (int *) 0xA, (int *) 0xB, (int *) 0x9
};
static const NLvector car_model3_bias[] = {
    { 6.9f, 2.84f, 15.5f },
    { -6.9f, 2.84f, 15.5f },
    { 6.5f, 2.84f, -15.5f },
    { -6.5f, 2.84f, -15.5f },
    { 0.0f, 2.84f, 0.0f }
};
static const NLvector car_colli3_bias[] = {
    { 7.4f, 4.0f, 16.0f },
    { -7.4f, 4.0f, 16.0f },
    { 7.0f, 4.0f, -20.0f },
    { -7.0f, 4.0f, -20.0f }
};
static int *car_model4DX[] = {
    (int *) 0x3, (int *) 0x4, (int *) 0x5, (int *) 0x6, (int *) 0x18, (int *) 0x1C, (int *) 0x1D, (int *) 0x1A,
    (int *) 0x1B, (int *) 0x7, (int *) 0x8, (int *) 0xA, (int *) 0xB, (int *) 0x19
};
static const NLvector car_model4_bias[] = {
    { 6.9f, 2.84f, 15.25f },
    { -6.9f, 2.84f, 15.25f },
    { 6.5f, 2.84f, -15.25f },
    { -6.5f, 2.84f, -15.25f },
    { 0.0f, 2.84f, 0.0f }
};
static const NLvector car_colli4_bias[] = {
    { 7.4f, 4.0f, 16.25f },
    { -7.4f, 4.0f, 16.25f },
    { 7.0f, 4.0f, -19.75f },
    { -7.0f, 4.0f, -19.75f }
};
static int *car_model5DX[] = {
    (int *) 0x2D, (int *) 0x2E, (int *) 0x2F, (int *) 0x30, (int *) 0x2C, (int *) 0x38, (int *) 0x39, (int *) 0x36,
    (int *) 0x37, (int *) 0x31, (int *) 0x32, (int *) 0x34, (int *) 0x35, (int *) 0x33
};
static const NLvector car_model5_bias[] = {
    { 6.6f, 2.84f, 14.6f },
    { -6.6f, 2.84f, 14.6f },
    { 6.9f, 2.84f, -14.6f },
    { -6.9f, 2.84f, -14.6f },
    { 0.0f, 2.84f, 0.0f }
};
static const NLvector car_colli5_bias[] = {
    { 6.9f, 4.0f, 15.0f },
    { -6.9f, 4.0f, 15.0f },
    { 6.9f, 4.0f, -17.0f },
    { -6.9f, 4.0f, -17.0f }
};
static int *car_model6DX[] = {
    (int *) 0x1F, (int *) 0x20, (int *) 0x21, (int *) 0x22, (int *) 0x1E, (int *) 0x2A, (int *) 0x2B, (int *) 0x28,
    (int *) 0x29, (int *) 0x23, (int *) 0x24, (int *) 0x26, (int *) 0x27, (int *) 0x25
};
static const NLvector car_model6_bias[] = {
    { 6.8f, 2.84f, 14.5f },
    { -6.8f, 2.84f, 14.5f },
    { 7.1f, 2.84f, -14.5f },
    { -7.1f, 2.84f, -14.5f },
    { 0.0f, 3.84f, 0.0f }
};
static const NLvector car_colli6_bias[] = {
    { 7.1f, 4.0f, 15.0f },
    { -7.1f, 4.0f, 15.0f },
    { 7.1f, 4.0f, -17.5f },
    { -7.1f, 4.0f, -17.5f }
};
static int **car_modelsDX[] = { car_model3DX, car_model4DX, car_model5DX, car_model6DX, car_modelXDX };
static NLvector *car_models_bias[] =
        { car_model3_bias, car_model4_bias, car_model5_bias, car_model6_bias, car_modelX_bias };
static NLvector *car_collis_bias[] =
        { car_colli3_bias, car_colli4_bias, car_colli5_bias, car_colli6_bias, car_colliX_bias };
static const NLvector car_tire_bias[] = {
    { 1.0f, -1.5f, 0.0f },
    { -1.0f, -1.5f, 0.0f },
    { 1.0f, -1.5f, 0.0f },
    { -1.0f, -1.5f, 0.0f }
};
int CREQ_flag;
CAR_DATA Car_Data[1];
int CarType;
int ReverseMode;
int col2d_surface;
int _Grid_74_82;
NLint Lang_y;
NLint Lang_x;
char fgu;
char fgd;
static float SLIP;
static char slip_flag;
static int ICS_FRAME;
float BANE_F;
float BANE_R;
float DUMP_F;
float DUMP_R;
float SUS_MAX;
float SUS_MID;
float SUS_MIN;
int gSmallerAgain;

/*
================
CarPut

Draws the player's taxi: body, lights, shadow and four wheels. While the camera and the car point in about
opposite directions, the body and the wheels have other models.
================
*/
static void CarPut(int car_no)
{
    CAR_DATA *cd;
    CAR_TIRE *ct;
    NLvector *m_bias;
    int **model;
    int mabi;
    int mabi2;
    int i;    // our name

    cd = &Car_Data[car_no];
    if (!VR_mode
            && ((Uint16) (Cam_Angle.y - cd->pd.ang.y) > 0x6800 && (Uint16) (Cam_Angle.y - cd->pd.ang.y) < 0x9800)
            && ((Uint16) (Cam_Angle.x - cd->pd.ang.x) < 0x380 || (Uint16) (Cam_Angle.x - cd->pd.ang.x) > 0xD000)
            && ((Uint16) (Cam_Angle.z - cd->pd.ang.z) < 0x1800 || (Uint16) (Cam_Angle.z - cd->pd.ang.z) > 0xE800)) {
        mabi = 1;
    } else {
        mabi = 0;
    }

    if (!VR_mode
            && ((Uint16) (Cam_Angle.y - cd->pd.ang.y) > 0x6800 && (Uint16) (Cam_Angle.y - cd->pd.ang.y) < 0x9800)
            && ((Uint16) (Cam_Angle.z - cd->pd.ang.z) < 0x2000 || (Uint16) (Cam_Angle.z - cd->pd.ang.z) > 0xE000)) {
        mabi2 = 1;
    } else {
        mabi2 = 0;
    }

    nlPushMatrix(NULL);
    nlSetTranslate(&cd->pd.pos);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);

    nlPushMatrix(NULL);
    nlRotateAX(cd->body_bias.ang.x);
    nlRotateAZ(cd->body_bias.ang.z);
    nlTranslate(0.0f, -2.3f, 0.0f);
    nlGetMatrix(&cd->body_mat);
    if (mabi == 1) {
        nlObjPutUseViewMatrix(cd->model[13]);
    } else {
        nlObjPutUseViewMatrix(cd->model[4]);
    }

    if (cd->brake == 0.0f) {
        nlObjPutUseViewMatrix(cd->model[5]);
    } else {
        nlObjPutUseViewMatrix(cd->model[6]);
    }

    if (cd->CKflag == 0) {
        nlObjPutUseViewMatrix(cd->model[8]);
    } else {
        nlObjPutUseViewMatrix(cd->model[7]);
    }
    SetMVShadow(CarType);
    GetRotVec(&cd->RVec);
    nlPopMatrix(1);

    ct = cd->ct;
    m_bias = cd->model_bias;
    if (mabi2 == 1) {
        model = &cd->model[9];
    } else {
        model = cd->model;
    }

    for (i = 0; i < 4; i++) {
        if (i < 2) {
            ct->ang_x += (int) (cd->TrpmF * (65535.0f / 3600.0f));
        } else {
            ct->ang_x += (int) (cd->TrpmR * (65535.0f / 3600.0f));
        }
        nlPushMatrix(NULL);
        nlTranslate(m_bias->x, cd->wr - ct->sl - 0.7f, m_bias->z);
        nlRotateAY(ct->ang_y);
        nlCalcPoint((NLvector *) &car_tire_bias[i], &ct->pos);
        nlRotateAX(ct->ang_x);
        nlObjPutUseViewMatrix(*model);
        nlPopMatrix(1);
        ct++;
        model++;
        m_bias++;
    }

    nlPopMatrix(1);
}

/*
================
ChariPut

Draws the player's bicycle cab, its shadow, its centered front wheel, and its
tilted rear axle, updating all four tire contact positions.
================
*/
static void ChariPut(int car_no)
{
    CAR_DATA *cd;
    CAR_TIRE *ct;
    NLvector *m_bias;
    Uint16 rang;

    cd = &Car_Data[car_no];
    nlPushMatrix(NULL);
    nlSetTranslate(&cd->pd.pos);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);

    nlPushMatrix(NULL);
    nlRotateAX(cd->body_bias.ang.x);
    nlRotateAZ(cd->body_bias.ang.z);
    nlTranslate(0.0f, -1.2f, 0.0f);
    nlGetMatrix(&cd->body_mat);
    nlObjPutUseViewMatrix(cd->model[4]);

    if (cd->CKflag == 0) {
        nlObjPutUseViewMatrix(cd->model[6]);
    } else {
        nlObjPutUseViewMatrix(cd->model[5]);
    }
    SetMVShadow(CarType);
    GetRotVec(&cd->RVec);
    nlPopMatrix(1);

    ct = cd->ct;
    m_bias = cd->model_bias;
    ct[0].ang_x += (int) (cd->TrpmF * (65535.0f / 3600.0f));
    ct[2].ang_x += (int) (cd->TrpmF * (65535.0f / 3600.0f));

    nlPushMatrix(NULL);
    nlTranslate(0.0f, cd->wr - 0.7f - (ct[0].sl + ct[1].sl) * 0.5f, m_bias[0].z);
    nlRotateAY((cd->ct[0].ang_y + cd->ct[1].ang_y) / 2);
    nlCalcPoint((NLvector *) &car_tire_bias[0], &cd->ct[0].pos);
    nlCalcPoint((NLvector *) &car_tire_bias[1], &cd->ct[1].pos);
    nlRotateAX(cd->ct[0].ang_x);
    nlObjPutUseViewMatrix(cd->model[0]);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(m_bias[2].x, cd->wr - ct[2].sl - 0.7f, m_bias[2].z);
    nlCalcPoint((NLvector *) &car_tire_bias[2], &cd->ct[2].pos);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(m_bias[3].x, cd->wr - ct[3].sl - 0.7f, m_bias[3].z);
    nlCalcPoint((NLvector *) &car_tire_bias[3], &cd->ct[3].pos);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlTranslate(0.0f, cd->wr - 0.7f - (ct[2].sl + ct[3].sl) * 0.5f, m_bias[3].z);
    TOANG2(ct[2].sl - ct[3].sl, m_bias[2].x - m_bias[3].x, &rang);
    nlRotateAZ(rang);
    nlRotateAX(ct[0].ang_x);
    nlObjPutUseViewMatrix(cd->model[3]);
    nlPopMatrix(1);
    nlPopMatrix(1);
}

/*
================
CheckCrazyCommand

Detects Crazy Dash and Crazy Drift inputs from the gear switches and accelerator, or from the fishing controller's motion, and updates the
taxi's boost state.
================
*/
static void CheckCrazyCommand(CAR_DATA *cd)
{
    int fish_flag;

    fish_flag = (TaxiSW[0].PeriType == PERI_FISHING && MainMode != 0);
    switch (cd->super_mode) {
    case 0:
        if (fish_flag) {
            if ((int) nlAbs(TaxiSW[0].Y2_New - TaxiSW[0].Y2_Old) > 64) {
                cd->super_mode = 2;
                cd->super_timer = 90;
                Sound_Request(0x1000033, 0);
                ndPuru2Start(TaxiSW[0].Puru2Port, 0x100000, 0);
                break;
            }
            if ((int) nlAbs(TaxiSW[0].X2_New - TaxiSW[0].X2_Old) > 64) {
                cd->super_mode = 4;
                Sound_Request(0x100000E, 0);
                break;
            }
        }
        if (TaxiSW[0].DGear_On) {
            cd->super_timer = 8;
            cd->super_buf = cd->acc;
            cd->super_mode = 1;
        } else if (TaxiSW[0].RGear_On) {
            cd->super_timer = 10;
            cd->super_mode = 3;
        }
        break;
    case 3:
        if (cd->super_timer > 0) {
            if (TaxiSW[0].DGear_On) {
                cd->super_mode = 4;
                Sound_Request(0x100000E, 0);
            }
            cd->super_timer--;
        } else {
            cd->super_mode = 0;
        }
        break;
    case 4:
        if (fish_flag) {
            if (TaxiSW[0].AD_H >= 126 && TaxiSW[0].AD_H <= 130) {
                cd->super_mode = 0;
            }
        } else {
            if (!TaxiSW[0].DGear_New && !TaxiSW[0].RGear_New) {
                cd->super_mode = 0;
            }
        }
        break;
    case 1:
        if (cd->super_timer > 0) {
            if (cd->super_timer >= 4) {
                float diff;

                if (fish_flag) {
                    diff = 0.2f;
                } else {
                    diff = 0.8f;
                }
                if (cd->acc - cd->super_buf > diff) {
                    cd->super_mode = 2;
                    cd->super_timer = 90;
                    Sound_Request(0x1000033, 0);
                    ndPuru2Start(TaxiSW[0].Puru2Port, 0x100000, 3);
                    break;
                }
            }
            if (TaxiSW[0].RGear_New) {
                cd->super_mode = 4;
                Sound_Request(0x100000E, 0);
            }
            cd->super_timer--;
        } else {
            cd->super_mode = 0;
        }
        break;
    case 2:
        cd->super_timer--;
        if (cd->super_timer <= 0) {
            cd->super_mode = 0;
        }
        break;
    }
}

/*
================
init_CarSound

Sets up the continuous sound channels for the engine (or bicycle), brake squeal and off-road sliding with the configured SE volume.
================
*/
static void init_CarSound(void)
{
    ICS_FRAME = 0;
    if (CarType < 4) {
        nlsndIcsControl(0, 0xA5, 0x10000004);
        nlsndIcsControl(0, 0x10A5, (Sint8) (Taxi_BACKUP.setup.SE_volume * (55.0f / 8.0f)));
    } else {
        nlsndIcsControl(0, 0xA5, 0x10000002);
        nlsndIcsControl(0, 0x10A5, (Sint8) (Taxi_BACKUP.setup.SE_volume * (120.0f / 8.0f)));
        nlsndIcsControl(3, 0xA5, 0x10000003);
        nlsndIcsControl(3, 0x10A5, (Sint8) (Taxi_BACKUP.setup.SE_volume * (120.0f / 8.0f)));
    }
    nlsndIcsControl(1, 0xA5, 0x10000000);
    nlsndIcsControl(1, 0x10A5, (Sint8) (Taxi_BACKUP.setup.SE_volume * (103.0f / 8.0f)));
    nlsndIcsControl(2, 0xA5, 0x10000001);
    nlsndIcsControl(2, 0x10A5, (Sint8) (Taxi_BACKUP.setup.SE_volume * (85.0f / 8.0f)));
    slip_flag = 0;
    SLIP = 0.0f;
}

/*
================
exec_CarSound

Updates the engine, brake squeal and off-road tire slip sounds each frame from the taxi's RPM, wheel slip and road surface. Mutes them while paused.
================
*/
static void exec_CarSound(CAR_DATA *cd)
{
    Sint32 RPM;
    Sint32 BRK;
    float slp1;
    float slp2;
    CAR_TIRE *ct;
    int flag;
    int i;
    float rpm;

    if (CarType < 4) {
        rpm = nlAbs(cd->rpm);
        if (rpm < 4500.0f) {
            RPM = rpm * 0.004f;
        } else {
            RPM = (Sint32) ((rpm - 4500.0f) * 0.0225f) + 18;
        }
        if (RPM < 1) {
            RPM = 2;
        }
        if (RPM > 98) {
            RPM = 98;
        }
        RPM += (Sint32) nlFastSin((GlbCntr << 12) & 0xFFFF);
        if (PauseDC == 1) {
            nlsndIcsControl(0, 0xA6, 0);
        } else if (ICS_FRAME & 1) {
            nlsndIcsControl(0, 0xA6, RPM);
        }
    } else {
        if (cd->action == 0 || cd->action == 3) {
            nlsndIcsControl(0, 0xA6, 0);
            nlsndIcsControl(3, 0xA6, 0);
        } else {
            RPM = nlAbs(cd->rpm * 0.015f) + 1.8f - nlFastSin((GlbCntr << 13) & 0xFFFF) * 0.8f;
            if (RPM < 1) {
                RPM = 1;
            }
            if (RPM > 127) {
                RPM = 127;
            }
            if (PauseDC == 1) {
                nlsndIcsControl(0, 0xA6, 0);
                nlsndIcsControl(3, 0xA6, 0);
            } else if (ICS_FRAME & 1) {
                nlsndIcsControl(0, 0xA6, RPM);
            } else {
                nlsndIcsControl(3, 0xA6, RPM);
            }
        }
    }

    ct = cd->ct;
    flag = 0;
    for (i = 0; i < 4; i++) {
        if (ct->flag == COL_SFC_GRASS || ct->flag == COL_SFC_SUNA || ct->flag == COL_SFC_TUTI) {
            flag = 1;
            break;
        }
        ct++;
    }

    if (flag == 1) {
        if (cd->slipF_ratioR > 0.3f || cd->slipR_ratioR > 0.2f) {
            switch (slip_flag) {
            case 0:
                SLIP = 0.0f;
                slip_flag++;
            case 1:
                if (SLIP < 35.0f) {
                    SLIP += 0.25f;
                } else {
                    slip_flag++;
                }
                break;
            case 2:
                SLIP -= 1.0f;
                if (SLIP <= 5.0f) {
                    slip_flag++;
                    SLIP = 5.0f;
                }
                break;
            }
        } else {
            SLIP -= 1.0f;
            if (SLIP <= 0.0f) {
                SLIP = 0.0f;
                slip_flag = 0;
            }
        }
        BRK = 0;
    } else {
        slip_flag = 0;
        SLIP = 0.0f;
        if (cd->slipF_ratioR > 0.5f || cd->slipR_ratioR > 0.35f) {
            slp1 = (cd->slipF_ratioR - 0.5f) / 0.5f;
            slp2 = (cd->slipR_ratioR - 0.35f) / 0.65f;
            if (slp1 > slp2) {
                BRK = slp1 * 90.0f;
            } else {
                BRK = slp2 * 90.0f;
            }
            if (BRK > 127) {
                BRK = 127;
            }
        } else {
            BRK = 0;
        }
    }

    if (PauseDC == 1) {
        nlsndIcsControl(1, 0xA6, 0);
        nlsndIcsControl(2, 0xA6, 0);
    } else if (ICS_FRAME & 1) {
        nlsndIcsControl(1, 0xA6, BRK);
    } else {
        nlsndIcsControl(2, 0xA6, (Sint32) SLIP);
    }
    ICS_FRAME++;
}

static const float gear_ratio[] = { -11.505f, 13.5227995f, 8.3544f, 6.3012f, 4.6373997f, 3.54f };

/*
================
Car_EnginTorque

Returns the engine torque for the given RPM, using a slightly lower curve for
the fifth vehicle than for the four standard taxis.
================
*/
static float Car_EnginTorque(float rpm)
{
    float torque;

    if (CarType < 4) {
        if (rpm <= 2000.0f) {
            torque = rpm * 12.0f / 2000.0f;
        } else if (rpm <= 6000.0f) {
            torque = (rpm - 2000.0f) * 3.0f / 4000.0f + 12.0f;
        } else {
            torque = 15.0f - (rpm - 6000.0f) * 15.0f / 2500.0f;
        }
    } else {
        if (rpm <= 2000.0f) {
            torque = rpm * 11.0f / 2000.0f;
        } else if (rpm <= 5500.0f) {
            torque = (rpm - 2000.0f) * 3.0f / 3500.0f + 11.0f;
        } else {
            torque = 14.0f - (rpm - 5500.0f) * 14.0f / 2500.0f;
        }
    }
    return torque;
}

/*
================
Car_EnginMain

Computes the engine's driving torque, handles reverse and automatic gear shifting, and updates the engine RPM.
================
*/
static void Car_EnginMain(CAR_DATA *cd)
{
    float gear;
    float T0;
    float T1;
    float rpm_buf1;

    gear = gear_ratio[cd->gear];
    if (cd->rpm < 2900.0f) {
        cd->eTf = cd->acc * (Car_EnginTorque(2900.0f) + 3.0f);
    } else {
        cd->eTf = cd->acc * (Car_EnginTorque(cd->rpm) + 3.0f);
    }
    if (cd->eTf < 0.0f) {
        cd->eTf = 0.0f;
    }
    cd->eTf -= cd->rpm * 11.0f / 8000.0f;

    if (cd->gear != 0) {
        if (TaxiSW[0].RGear_New) {
            cd->gear = 0;
        }
    }
    if (cd->gear == 0) {
        if (TaxiSW[0].DGear_New) {
            cd->gear = 1;
        }
    } else {
        if (cd->clutch == 0 || cd->TrpmR < 0.0f) {
            cd->gear = 1;
        } else {
            rpm_buf1 = nlAbs(cd->TrpmR);
            T0 = Car_EnginTorque(rpm_buf1 * gear);
            T0 -= rpm_buf1 * gear * 11.0f / 8000.0f;
            if (cd->gear > 1) {
                T1 = Car_EnginTorque(rpm_buf1 * gear_ratio[cd->gear - 1]);
                T1 -= rpm_buf1 * gear_ratio[cd->gear - 1] * 11.0f / 8000.0f;
                if (T0 < T1 * 1.6f) {
                    cd->gear--;
                }
            }
            if (CarType < 4) {
                if (cd->super_mode == 2) {
                    if (cd->gear < 4) {
                        T1 = Car_EnginTorque(rpm_buf1 * gear_ratio[cd->gear + 1]);
                        T1 -= rpm_buf1 * gear_ratio[cd->gear + 1] * 11.0f / 8000.0f;
                        if (T0 < T1 * 0.4f) {
                            cd->gear++;
                        }
                    } else {
                        cd->gear = 4;
                    }
                } else {
                    if (cd->gear < 5) {
                        T1 = Car_EnginTorque(rpm_buf1 * gear_ratio[cd->gear + 1]);
                        T1 -= rpm_buf1 * gear_ratio[cd->gear + 1] * 11.0f / 8000.0f;
                        if (T0 < T1 * 0.4f) {
                            cd->gear++;
                        }
                    }
                }
            } else {
                if (cd->super_mode == 2) {
                    if (cd->gear < 3) {
                        T1 = Car_EnginTorque(rpm_buf1 * gear_ratio[cd->gear + 1]);
                        T1 -= rpm_buf1 * gear_ratio[cd->gear + 1] * 11.0f / 8000.0f;
                        if (T0 < T1 * 0.4f) {
                            cd->gear++;
                        }
                    } else {
                        cd->gear = 3;
                    }
                } else {
                    if (cd->gear < 4) {
                        T1 = Car_EnginTorque(rpm_buf1 * gear_ratio[cd->gear + 1]);
                        T1 -= rpm_buf1 * gear_ratio[cd->gear + 1] * 11.0f / 8000.0f;
                        if (T0 < T1 * 0.4f) {
                            cd->gear++;
                        }
                    }
                }
            }
        }
    }

    if (cd->clutch == 0) {
        cd->rpm += cd->eTf * 9.358318f;
        cd->eTf = 0.0f;
    } else {
        if (nlAbs(cd->speed) < 14.0f) {
            cd->rpm += (cd->TrpmR * gear - cd->rpm) * 0.0343f;
        } else {
            cd->rpm += (cd->TrpmR * gear - cd->rpm) * 0.0315f;
        }
    }
}

/*
================
Car_TireSteer

Sets each tire's steering angle from the car's steering input and drive type.
================
*/
static void Car_TireSteer(CAR_DATA *cd)
{
    CAR_TIRE *ct;

    ct = cd->ct;
    if (cd->type != 3) {
        ct->ang_y = cd->steer;
        ct++;
        ct->ang_y = cd->steer;
        ct++;
        if (cd->steer > -0x600 && cd->steer < 0x600) {
            ct->ang_y = cd->steer * 0.37f;
            ct++;
            ct->ang_y = cd->steer * 0.37f;
        } else if (cd->steer > 0) {
            ct->ang_y = 0x600 * 0.37f - (cd->steer - 0x600) * 0.16f;
            ct++;
            ct->ang_y = 0x600 * 0.37f - (cd->steer - 0x600) * 0.16f;
        } else {
            ct->ang_y = -0x600 * 0.37f - (cd->steer + 0x600) * 0.16f;
            ct++;
            ct->ang_y = -0x600 * 0.37f - (cd->steer + 0x600) * 0.16f;
        }
    } else {
        cd->ct[0].ang_y = cd->ct[1].ang_y = cd->steer * 0.1f;
        cd->ct[2].ang_y = cd->ct[3].ang_y = -cd->steer;
    }
}

static const float mu_tbl[24] = {
    0.0f, 1.1f, 1.05f, 1.0f, 0.94f, 1.1f, 0.94f, 1.1f, 0.92f, 0.96f, 0.94f, 1.02f, 0.98f, 1.1f, 1.02f, 0.97f,
    0.28f, 1.1f, 1.02f, 1.02f, 1.02f, 1.02f, 1.1f
};

static const float Rr_tbl[24] = {
    0.0f, 0.01f, 0.023f, 0.04f, 0.025f, 0.1f, 0.031f, 0.1f, 0.03f, 0.028f, 0.028f, 0.022f, 0.024f, 0.01f, 0.023f,
    0.04f, 0.0005f, 0.01f, 0.023f, 0.023f, 0.022f, 0.022f, 0.01f
};

/*
================
Car_SetWeight

Distributes extra weight across the player car's four tires according to
normalized left-right (x_bias) and front-rear (z_bias) ratios.
================
*/
void Car_SetWeight(float x_bias, float z_bias, float weight)
{
    CAR_TIRE *ct;

    ct = Car_Data[0].ct;
    (ct++)->weight_plus = (1.0f - x_bias) * (1.0f - z_bias) * weight;
    (ct++)->weight_plus = x_bias * (1.0f - z_bias) * weight;
    (ct++)->weight_plus = (1.0f - x_bias) * z_bias * weight;
    ct->weight_plus = x_bias * z_bias * weight;
}

/*
================
Car_TireCond

Updates per-tire load transfer, grip coefficient, rolling resistance, and
maximum traction from the car's acceleration, surface types, and speed, and
triggers controller vibration on sharp velocity changes.
================
*/
static void Car_TireCond(CAR_DATA *cd)
{
    CAR_TIRE *ct;
    float dwz;
    float dwx;
    int i;
    NLvector vec1;
    NLvector vec2;

    ct = cd->ct;
    nlPushMatrix(NULL);
    nlRotateAY(-cd->pd.ang.y);
    nlSubVector3op(&vec1, &cd->posd, &cd->old_posd);
    nlCalcVector(&vec1, &vec2);
    nlPopMatrix(1);
    if (cd->QColli.flag & 0x801F7FFE) {
        vec2.x *= 0.195f;
        vec2.y *= 0.195f;
        vec2.z *= 0.195f;
    }

    {
        float f;
        int pow;

        f = nlScalor(&vec1);
        if (f > 0.5f) {
            if (f < 1.0f) {
                pow = 3;
            } else if (f < 1.5f) {
                pow = 5;
            } else {
                pow = 7;
            }
            ndPuru2Start(TaxiSW[0].Puru2Port, 0x10000000, pow);
        }
    }

    dwz = cd->weight * vec2.z * cd->height / (cd->lf + cd->lr);
    if (dwz > 120.0f) {
        dwz = 120.0f;
    }
    if (dwz < -180.0f) {
        dwz = -180.0f;
    }

    if (dwz >= 0.0f) {
        cd->lc = cd->lr * (dwz / cd->weight);
        if (cd->lc > cd->lr * 0.55f) {
            cd->lc = cd->lr * 0.55f;
        }
    } else {
        cd->lc = cd->lf * (dwz / cd->weight);
        if (cd->lc < -cd->lf * 0.55f) {
            cd->lc = -cd->lf * 0.55f;
        }
    }

    dwx = cd->weight * vec2.x * cd->height / cd->wide;
    if (dwx > 180.0f) {
        dwx = 180.0f;
    }
    if (dwx < -180.0f) {
        dwx = -180.0f;
    }

    cd->old_posd = cd->posd;
    if (cd->action == 0 || cd->action == 3) {
        dwz = dwx = 0.0f;
    }

    ct[0].weight = cd->weight * 0.25f - dwz * 1.5f - dwx * 0.4f;
    ct[1].weight = cd->weight * 0.25f - dwz * 1.5f + dwx * 0.4f;
    ct[2].weight = cd->weight * 0.25f + dwz * 1.5f - dwx * 0.4f;
    ct[3].weight = cd->weight * 0.25f + dwz * 1.5f + dwx * 0.4f;

    ct[0].W = cd->weight * 0.25f - dwz * 0.89f - dwx * 0.1f;
    ct[1].W = cd->weight * 0.25f - dwz * 0.89f + dwx * 0.1f;
    ct[2].W = cd->weight * 0.25f + dwz * 0.89f - dwx * 0.1f;
    ct[3].W = cd->weight * 0.25f + dwz * 0.89f + dwx * 0.1f;
    cd->mu_ave = 0.0f;

    for (i = 0; i < 4; i++, ct++) {
        ct->weight += ct->weight_plus;
        ct->weight_plus = 0.0f;
        if (i < 2) {
            ct->mu = mu_tbl[ct->flag + 1] * cd->slipF_mu;
        } else {
            ct->mu = mu_tbl[ct->flag + 1] * cd->slipR_mu;
        }
        cd->mu_ave += ct->mu;
        ct->Rr = Rr_tbl[ct->flag + 1] * ct->W * cd->wr;
        if (i < 2) {
            ct->f_max = ct->mu * (cd->wr * 0.1775f) * ct->W;
        } else {
            ct->f_max = ct->mu * (cd->wr * 0.1775f) * ct->W * 1.12f;
        }
        if (nlAbs(cd->speed) > 11.0f) {
            float stop;

            stop = nlAbs(cd->speed) / 11.0f;
            ct->Rr = ct->Rr * stop * (stop * stop);
            stop = 11.0f / nlAbs(cd->speed);
            ct->f_max = ct->f_max * stop * (stop * stop);
        }
    }

    cd->mu_ave *= 0.25f;
}

/*
================
Car_TireSF

Computes a tire's lateral cornering force from its slip angle and vertical load.
================
*/
static void Car_TireSF(CAR_TIRE *ct, Sint16 Sang)
{
    float SF;
    float C1;

    if (Sang >= 0) {
        if (Sang < 0x480) {
            SF = Sang * 0.00022494652f;
        } else {
            SF = (1.0f - nlArcTan((Sang - 0x500) / 5888.0f) / 16384.0f)
                    * (Sang - 0x500) * 0.000091049784f + 0.28793153f;
        }

        if (ct->W < 300.0f / 9.8f) {
            C1 = ct->W * 0.19999999f;
        } else if (ct->W < 500.0f / 9.8f) {
            C1 = (ct->W - 300.0f / 9.8f) * 0.19999999f
                    * (1.0f - nlArcTan((ct->W - 300.0f / 9.8f) * 0.049f) / 16384.0f)
                    + 6.1224484f;
        } else {
            C1 = 80.0f / 9.8f - (ct->W - 500.0f / 9.8f) * 0.19999999f;
        }

        C1 *= 0.995f;
        if (C1 < 0.2f) {
            C1 = 0.2f;
        }
        ct->sf = SF * C1;
    } else {
        if (Sang > -0x480) {
            SF = Sang * 0.00022494652f;
        } else {
            SF = (1.0f - nlArcTan((Sang + 0x500) / -5888.0f) / 16384.0f)
                    * (Sang + 0x500) * 0.000091049784f + -0.28793153f;
        }

        if (ct->W < 300.0f / 9.8f) {
            C1 = ct->W * 0.19999999f;
        } else if (ct->W < 500.0f / 9.8f) {
            C1 = (ct->W - 300.0f / 9.8f) * 0.19999999f
                    * (1.0f - nlArcTan((ct->W - 300.0f / 9.8f) * 0.049f) / 16384.0f)
                    + 6.1224484f;
        } else {
            C1 = 80.0f / 9.8f - (ct->W - 500.0f / 9.8f) * 0.19999999f;
        }

        C1 *= 0.995f;
        if (C1 < 0.2f) {
            C1 = 0.2f;
        }
        ct->sf = SF * C1;
    }
}

/*
================
Car_TireSlipRatio

Computes the tire slip ratio in [0, 1] from wheel RPM and ground-speed RPM,
damping the result at low speeds.
================
*/
static float Car_TireSlipRatio(float tire_rpm, float speed_rpm)
{
    float slip_ratio;

    if (tire_rpm >= speed_rpm) {
        if (tire_rpm != 0.0f) {
            slip_ratio = nlAbs((tire_rpm - speed_rpm) / tire_rpm);
            if (nlAbs(tire_rpm) < 80.0f) {
                slip_ratio *= nlAbs(tire_rpm / 75.0f);
            }
        } else {
            if (speed_rpm == 0.0f) {
                slip_ratio = 0.0f;
            } else {
                slip_ratio = nlAbs(speed_rpm / 75.0f);
            }
        }
    } else {
        if (speed_rpm != 0.0f) {
            slip_ratio = nlAbs((speed_rpm - tire_rpm) / speed_rpm);
            if (nlAbs(speed_rpm) < 80.0f) {
                slip_ratio *= nlAbs(speed_rpm / 75.0f);
            }
        } else {
            if (tire_rpm == 0.0f) {
                slip_ratio = 0.0f;
            } else {
                slip_ratio = nlAbs(tire_rpm / 75.0f);
            }
        }
    }

    if (slip_ratio > 1.0f) {
        slip_ratio = 1.0f;
    }
    return slip_ratio;
}

/*
================
Car_RollingR

Returns the rolling resistance multiplier for the given car speed.
================
*/
static float Car_RollingR(float speed)
{
    float rr;

    speed *= 0.006f;
    if (speed <= 100.0f) {
        rr = speed * 0.2f / 100.0f + 1.0f;
    } else if (speed <= 170.0f) {
        rr = (speed - 100.0f) * 0.5f / 70.0f + 1.2f;
    } else {
        rr = (speed - 170.0f) * 0.1f / 70.0f + 1.7f;
    }
    return rr;
}

/*
================
Car_TireSlipMu

Returns the tire grip coefficient for the given slip ratio, floored at 0.72.
================
*/
static float Car_TireSlipMu(float slip_ratio)
{
    float mu;

    if (slip_ratio < 0.01f) {
        mu = 1.07f - slip_ratio * 21.0f;
    } else if (slip_ratio < 0.06f) {
        mu = (slip_ratio - 0.01f) * 2.0f + 0.86f;
    } else if (slip_ratio < 0.11f) {
        mu = (slip_ratio - 0.06f) * 2.0f + 0.96f;
    } else if (slip_ratio < 0.21f) {
        mu = 1.06f - (slip_ratio - 0.11f) * 1.5f;
    } else {
        mu = 0.91f - (slip_ratio - 0.21f) * 0.425f;
    }

    if (mu < 0.72f) {
        mu = 0.72f;
    }
    return mu;
}

/*
================
Car_TireMain

Computes drive, brake, cornering, and rolling-resistance forces for all four
tires, clamps each tire against its traction limit, and updates wheel RPMs and
car speed.
================
*/
static void Car_TireMain(CAR_DATA *cd)
{
    CAR_TIRE *ct;
    int i;
    float eTf;
    Sint16 Sang;
    float SPbrake_f;
    float Tbrake_f;
    float brake_f;
    float rr_f;
    float rr_sf;
    float tf;
    float rpm_buf;
    float rpm_sbuf;
    float Trpm_buf;
    float dTrpmF;
    float dTrpmR;
    float dSrpm;

    Car_TireSteer(cd);
    Car_TireCond(cd);

    dSrpm = dTrpmF = dTrpmR = 0.0f;

    eTf = cd->eTf * gear_ratio[cd->gear];
    ct = cd->ct;
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            brake_f = -cd->brake * 26.5f;
        } else {
            brake_f = -cd->brake * 39.75f;
        }

        ct->tf = eTf * ct->f_per;
        if (i < 2) {
            Trpm_buf = cd->TrpmF;
        } else {
            Trpm_buf = cd->TrpmR;
        }

        if (cd->speed >= 0.0f) {
            Sang = ct->ang_y + cd->pd.ang.y - cd->moveY;
        } else {
            Sang = cd->moveY - (ct->ang_y + cd->pd.ang.y);
        }
        Car_TireSF(ct, Sang);

        if (i >= 2) {
            ct->sf *= 1.02f;
        }
        if (nlAbs(cd->speed) < 0.35f) {
            ct->sf *= nlAbs(cd->speed) / 0.35f;
        }
        ct->sf *= cd->wr;

        if (cd->super_mode == 2) {
            ct->sf *= 0.8f;
            if (i >= 2) {
                ct->tf *= 3.0f;
            }
        }

        nlPushMatrix(NULL);
        nlRotateAY(cd->moveY - cd->pd.ang.y - ct->ang_y);
        nlRotateAX(cd->pd.ang.x);
        nlRotateAZ(cd->pd.ang.z);
        tmp_vec1.x = tmp_vec1.y = 0.0f;
        tmp_vec1.z = cd->sp_rpm;
        nlCalcVector(&tmp_vec1, &tmp_vec2);
        rpm_buf = tmp_vec2.z;
        rpm_sbuf = tmp_vec2.x;
        nlPopMatrix(1);

        if (Trpm_buf != 0.0f) {
            if (Trpm_buf < 0.0f) {
                Tbrake_f = -brake_f * 2.0f;
            } else {
                Tbrake_f = brake_f * 2.0f;
            }
        } else {
            Tbrake_f = 0.0f;
        }

        if (ct->flag != COL_SFC_NONE) {
            if (Trpm_buf - rpm_buf != 0.0f) {
                if (Trpm_buf - rpm_buf > 0.0f) {
                    Tbrake_f -= ct->Rr * Car_RollingR(nlAbs((Trpm_buf - rpm_buf) * cd->wr * 2.0f * 3.1415f)) * 2.0f;
                } else {
                    Tbrake_f += ct->Rr * Car_RollingR(nlAbs((Trpm_buf - rpm_buf) * cd->wr * 2.0f * 3.1415f)) * 2.0f;
                }
                Tbrake_f -= ct->W * ct->mu / 3600.0f * (Trpm_buf - rpm_buf) * cd->wr * 2.5f;
                if (cd->super_mode == 4) {
                    Tbrake_f *= 0.8f;
                }
            }
        }

        if (i < 2) {
            dTrpmF += (ct->tf + Tbrake_f) / 6.28318f;
        } else {
            dTrpmR += (ct->tf + Tbrake_f) / 6.28318f;
        }

        if (cd->super_mode == 2) {
            ct->f = ct->W * ct->mu / 3600.0f * (Trpm_buf - rpm_buf) * cd->wr * 13.0f;
        } else if (cd->super_mode == 4) {
            ct->f = ct->W * ct->mu / 3600.0f * (Trpm_buf - rpm_buf) * cd->wr * 2.5f;
        } else {
            ct->f = ct->W * ct->mu / 3600.0f * (Trpm_buf - rpm_buf) * cd->wr * 5.5f;
        }

        if (cd->gear == 0) {
            if (ct->f > 0.0f) {
                ct->f = 0.0f;
            }
        } else {
            if (ct->f < 0.0f) {
                ct->f = 0.0f;
            }
        }

        if (rpm_buf != 0.0f) {
            if (rpm_buf > 0.0f) {
                SPbrake_f = brake_f;
                rr_f = -ct->Rr * Car_RollingR(nlAbs(rpm_buf) * cd->wr * 2.0f * 3.1415f) * 1.5f;
            } else {
                SPbrake_f = -brake_f;
                rr_f = ct->Rr * Car_RollingR(nlAbs(rpm_buf) * cd->wr * 2.0f * 3.1415f) * 1.5f;
            }
        } else {
            rr_f = SPbrake_f = 0.0f;
        }

        if (rpm_sbuf != 0.0f) {
            if (cd->super_mode == 2) {
                if (rpm_sbuf > 0.0f) {
                    rr_sf = -ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f) * 32.0f;
                } else {
                    rr_sf = ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f) * 32.0f;
                }
            } else if (cd->super_mode == 4) {
                if (rpm_sbuf > 0.0f) {
                    rr_sf = -ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f);
                } else {
                    rr_sf = ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f);
                }
            } else {
                if (rpm_sbuf > 0.0f) {
                    rr_sf = -ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f) * 7.0f;
                } else {
                    rr_sf = ct->Rr * Car_RollingR(nlAbs(rpm_sbuf) * cd->wr * 2.0f * 3.1415f) * 7.0f;
                }
            }
        } else {
            rr_sf = 0.0f;
        }

        if (ct->tf != 0.0f || ct->sf != 0.0f) {
            tf = nlSqrt((ct->tf + SPbrake_f) * (ct->tf + SPbrake_f) + ct->sf * ct->sf);
        } else if (ct->tf == 0.0f) {
            tf = ct->sf;
        } else {
            tf = 0.0f;
        }

        if (ct->f_max == 0.0f) {
            ct->f = ct->sf = SPbrake_f = 0.0f;
            ct->slip_ratio = 1.0f;
        } else {
            ct->slip_ratio = (tf - ct->f_max) / ct->f_max;
            if (tf > ct->f_max) {
                if (tf != 0.0f) {
                    if (cd->super_mode == 2) {
                        ct->f *= (ct->f_max / tf) * 1.94f;
                        ct->sf *= (ct->f_max / tf) * 0.06f;
                        SPbrake_f *= (ct->f_max / tf) * 1.94f;
                    } else {
                        ct->f *= ct->f_max / tf;
                        ct->sf *= ct->f_max / tf;
                        SPbrake_f *= ct->f_max / tf;
                    }
                }
            }
        }

        cd->slip_ratio += ct->slip_ratio;

        nlPushMatrix(NULL);
        if (cd->super_mode != 2) {
            nlRotateAY(ct->ang_y);
        }
        nlRotateAX(cd->pd.ang.x);
        nlRotateAZ(cd->pd.ang.z);
        tmp_vec1.x = ct->sf;
        tmp_vec1.y = 0.0f;
        tmp_vec1.z = ct->f;
        nlCalcVector(&tmp_vec1, &ct->cfv);
        nlPopMatrix(1);

        nlPushMatrix(NULL);
        nlRotateAY(cd->pd.ang.y - cd->moveY + ct->ang_y);
        nlRotateAX(cd->pd.ang.x);
        nlRotateAZ(cd->pd.ang.z);
        tmp_vec1.x = ct->sf + rr_sf;
        tmp_vec1.y = 0.0f;
        tmp_vec1.z = ct->f + rr_f + SPbrake_f;
        nlCalcVector(&tmp_vec1, &ct->spfv);
        nlPopMatrix(1);

        dSrpm += ct->spfv.z / 6.28318f;
        ct++;
    }

    cd->slip_ratio *= 0.25f;
    if (cd->slip_ratio > 1.0f) {
        cd->slip_ratio = 1.0f;
    }

    cd->TrpmF += dTrpmF;
    cd->TrpmR += dTrpmR;

    rpm_buf = cd->sp_rpm;
    cd->sp_rpm += dSrpm;
    if ((rpm_buf > 0.0f && cd->sp_rpm < 0.0f) || (rpm_buf < 0.0f && cd->sp_rpm > 0.0f)) {
        cd->sp_rpm = 0.0f;
    }

    cd->speed = cd->sp_rpm / 3600.0f * cd->wr * 2.0f * 3.1415f;
}

/*
================
Car_TireFper

Sets each tire's share of drive force from the car's drive layout and vehicle
class.
================
*/
static void Car_TireFper(CAR_DATA *cd)
{
    switch (cd->type) {
    case 0:
    default:
        cd->ct[1].f_per = cd->ct[0].f_per = 0.0f;
        cd->ct[3].f_per = cd->ct[2].f_per = 0.5f;
        break;
    case 1:
        cd->ct[1].f_per = cd->ct[0].f_per = 0.5f;
        cd->ct[3].f_per = cd->ct[2].f_per = 0.0f;
        break;
    case 2:
        if (CarType < 4) {
            cd->ct[1].f_per = cd->ct[0].f_per = 0.115f;
            cd->ct[3].f_per = cd->ct[2].f_per = 0.385f;
        } else {
            cd->ct[1].f_per = cd->ct[0].f_per = 0.08f;
            cd->ct[3].f_per = cd->ct[2].f_per = 0.42f;
        }
        break;
    case 3:
        if (CarType < 4) {
            cd->ct[1].f_per = cd->ct[0].f_per = 0.225f;
            cd->ct[3].f_per = cd->ct[2].f_per = 0.275f;
        } else {
            cd->ct[1].f_per = cd->ct[0].f_per = 0.2f;
            cd->ct[3].f_per = cd->ct[2].f_per = 0.3f;
        }
        break;
    }
}

/*
================
Car_GripMain

Computes the front and rear tire slip ratios and friction coefficients from the taxi's speed along its heading.
================
*/
static void Car_GripMain(CAR_DATA *cd)
{
    nlPushMatrix(NULL);
    nlRotateAY(cd->pd.ang.y - cd->moveY);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    tmp_vec1.x = 0.0f;
    tmp_vec1.y = 0.0f;
    tmp_vec1.z = cd->sp_rpm;
    nlCalcVector(&tmp_vec1, &tmp_vec2);
    nlPopMatrix(1);

    if (cd->ct[1].flag != COL_SFC_NONE || cd->ct[0].flag != COL_SFC_NONE) {
        cd->slipF_ratioR = Car_TireSlipRatio(cd->TrpmF, tmp_vec2.z);
    } else {
        cd->slipF_ratioR = 0.0f;
    }

    if (cd->ct[3].flag != COL_SFC_NONE || cd->ct[2].flag != COL_SFC_NONE) {
        cd->slipR_ratioR = Car_TireSlipRatio(cd->TrpmR, tmp_vec2.z);
    } else {
        cd->slipR_ratioR = 0.0f;
    }

    cd->slipF_mu = Car_TireSlipMu(cd->slipF_ratioR);
    cd->slipR_mu = Car_TireSlipMu(cd->slipR_ratioR);
}

/*
================
Car_ResetMoveAng

Flips the travel direction and negates the speed when the taxi is moving opposite to the direction its body faces.
================
*/
static void Car_ResetMoveAng(CAR_DATA *cd)
{
    if ((Uint16) (cd->moveY - cd->pd.ang.y) > 0x4000 && (Uint16) (cd->moveY - cd->pd.ang.y) < 0xC000) {
        cd->moveY += 0x8000;
        cd->sp_rpm = -cd->sp_rpm;
        cd->speed = -cd->speed;
    }
}

/*
================
Car_IxyzCalc

Computes the inverse moments of inertia around the taxi's three axes from its mass and box dimensions.
================
*/
static void Car_IxyzCalc(CAR_DATA *cd)
{
    cd->I.y = 1.0f / (cd->weight * (cd->wide * cd->wide + cd->length * cd->length) / 12.0f);
    cd->I.x = 1.0f / (cd->weight * (cd->height * cd->height + cd->length * cd->length) / 12.0f);
    cd->I.z = 1.0f / (cd->weight * (cd->height * cd->height + cd->wide * cd->wide) / 12.0f);
}

/*
================
Car_MoveMain

Integrates the car's yaw, pitch, roll, and travel heading from the four tires'
lateral forces, clamping excessive pitch and roll angles.
================
*/
static void Car_MoveMain(CAR_DATA *cd)
{
    float cf_f;
    float cf_r;
    float dr;
    float G;
    float R;
    float slip;
    CAR_TIRE *ct;
    AngleR *pd_ang;

    ct = cd->ct;
    pd_ang = &cd->pd.ang;

    cf_f = (ct[1].cfv.x + ct[0].cfv.x) * (cd->lf + cd->lc);
    cf_r = (ct[3].cfv.x + ct[2].cfv.x) * (cd->lr - cd->lc);
    dr = (cf_f - cf_r) * cd->I.y;
    cd->yo_a += dr * (65535.0f / 6.28318f);

    if (cd->super_mode == 4) {
        slip = (1.0f - cd->mu_ave) * 0.1f;
        if (slip > 0.05f) {
            slip = 0.05f;
        }
        if (slip < 0.0f) {
            slip = 0.0f;
        }
        cd->yo_a *= slip + 0.83f;
    } else {
        slip = (1.0f - cd->mu_ave) * 0.1f;
        if (slip > 0.08f) {
            slip = 0.08f;
        }
        if (slip < 0.0f) {
            slip = 0.0f;
        }
        cd->yo_a *= slip + 0.73f;
    }

    cd->RVec.moment.y = cd->yo_a * (2.0f * PI / 65536.0f);

    if (MainMode == 1 && (cd->action == 0 || cd->action == 3)) {
        cd->yo_a = 0;
        cd->Mo.y = 0;
    }

    pd_ang->y += cd->yo_a + cd->Mo.y;
    pd_ang->x += cd->pi_a + cd->Mo.x;
    pd_ang->z += cd->ro_a + cd->Mo.z;
    cd->Mo = I_ZERO;

    if ((Sint16) pd_ang->x > 0x2100) {
        pd_ang->x = 0x2100;
        cd->pi_a = (int) (nlAbs(cd->pi_a) * -0.7f) - 8;
        cd->Mo.x = (int) (nlAbs(cd->Mo.x) * -0.7f) - 8;
    } else if ((Sint16) pd_ang->x < -0x2100) {
        pd_ang->x = -0x2100;
        cd->pi_a = (int) (nlAbs(cd->pi_a) * 0.7f) + 8;
        cd->Mo.x = (int) (nlAbs(cd->Mo.x) * 0.7f) + 8;
    }

    if ((Sint16) pd_ang->z > 0x2700) {
        pd_ang->z = 0x2700;
        cd->ro_a = (int) (nlAbs(cd->ro_a) * -0.65f) - 8;
        cd->Mo.z = (int) (nlAbs(cd->Mo.z) * -0.65f) - 8;
    } else if ((Sint16) pd_ang->z < -0x2700) {
        pd_ang->z = -0x2700;
        cd->ro_a = (int) (nlAbs(cd->ro_a) * 0.65f) + 8;
        cd->Mo.z = (int) (nlAbs(cd->Mo.z) * 0.65f) + 8;
    }

    if (MainMode != 0) {
        if ((Sint16) pd_ang->z > 0x2000) {
            cd->Mo.z -= 8;
        } else if ((Sint16) pd_ang->z < -0x2000) {
            cd->Mo.z += 8;
        }

        if ((Sint16) pd_ang->x > 0x1C00) {
            cd->Mo.x -= 8;
        } else if ((Sint16) pd_ang->x < -0x1C00) {
            cd->Mo.x += 8;
        }
    }

    if (cd->super_mode == 4) {
        cf_f = (ct[1].spfv.x + ct[0].spfv.x) * 0.78f;
        cf_r = (ct[3].spfv.x + ct[2].spfv.x) * 0.78f;
    } else {
        cf_f = ct[1].spfv.x + ct[0].spfv.x;
        cf_r = ct[3].spfv.x + ct[2].spfv.x;
    }

    G = cf_f + cf_r;
    if (G != 0.0f) {
        R = cd->speed * cd->speed * 2.15f * cd->weight / G;
        if (R >= 0.0f && R < 75.0f) {
            R = 75.0f;
        }
        if (R < 0.0f && R > -75.0f) {
            R = -75.0f;
        }
        cd->moveY += (int) (cd->speed / (R * 6.28318f) * 65535.0f);
    }
}

/*
================
Car_Collision

Tests the taxi's four corners and tires against the world geometry, spawns
surface hit effects, resolves suspension compression and rebound, and updates
the body's position, vertical velocity and pitch/roll rates.
================
*/
static void Car_Collision(CAR_DATA *cd)
{
    NLvector pos0;
    NLvector vec2;
    NLvector vec2_bk;
    NLvector vecG;
    NLvector mv_vec;
    NLvector posd;    // unused in the original as well: the debug info lists it
    CAR_TIRE *ct;
    ColliPack *cp;
    ColliData *cod;
    int i;
    float ref = 0.0f;
    float ref2 = 0.0f;
    float dref = 0.0f;
    float vec_max = 0.0f;
    float vec_len;
    float sld;

    nlPushMatrix(NULL);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    tmp_vec1.x = tmp_vec1.z = 0.0f;
    tmp_vec1.y = -0.11f;
    nlCalcVector(&tmp_vec1, &vecG);
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlSetTranslate(&cd->old_pd.pos);
    nlRotateAY(cd->old_pd.ang.y);
    nlRotateAX(cd->old_pd.ang.x);
    nlRotateAZ(cd->old_pd.ang.z);
    ct = cd->ct;
    for (i = 0; i < 4; i++) {
        nlCalcPoint(&cd->colli_bias[i], &ct->pos2);
        ct++;
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlAddVector3op(&tmp_vec1, &cd->pd.pos, &cd->posd);
    nlSetTranslate(&tmp_vec1);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    ct = cd->ct;
    mv_vec = F_ZERO;
    for (i = 0; i < 4; i++) {
        nlCalcPoint(&cd->colli_bias[i], &tmp_vec2);
        nlSubVector3op(&vec2, &tmp_vec2, &ct->pos2);
        pos0 = ct->pos2;
        vec2_bk = vec2;
        ct->flag_old = ct->flag;
        cp = GetCollision(&pos0, &vec2, 1.0f, 4.0f);
        if (cp->data1st.t < 0.0f && !(cp->flag & ((1 << COL_SFC_KABE)
                | (1 << COL_SFC_SHOUGAI) | (1 << COL_SFC_IKENAI)))) {
            Uint32 flag = cp->flag;    // our name

            pos0 = ct->pos2;
            vec2 = vec2_bk;
            cp = GetCollision(&pos0, &vec2, 1.0f, 0.0f);
            cp->flag |= flag;
        }
        if (cp->flag & ((1 << COL_SFC_ROAD) | (1 << COL_SFC_ROKATA)
                | (1 << COL_SFC_KABE) | (1 << COL_SFC_SHOUGAI)
                | (1 << COL_SFC_IKENAI) | (1 << COL_SFC_HODOU)
                | (1 << COL_SFC_ROCK) | (1 << COL_SFC_JUMP)
                | (1 << COL_SFC_SLOPE))) {
            PutCollisionEffect(&pos0, &cd->posd, 0);
        } else if (cp->flag & ((1 << COL_SFC_GRASS) | (1 << COL_SFC_WATER)
                | (1 << COL_SFC_PUDDLE) | (1 << COL_SFC_TUTI)
                | (1 << COL_SFC_SUNA))) {
            PutCollisionEffect(&pos0, &cd->posd, 1);
        }
        if (vec2_bk.y < 0.0f && vec2.y >= 0.0f) {
            ref += nlAbs(cd->posd.y) * 0.05f;
        }

        nlPushUnitMatrix();
        nlRotateAZ(-cd->pd.ang.z);
        nlRotateAX(-cd->pd.ang.x);
        nlRotateAY(-cd->pd.ang.y);
        nlSubVector3op(&tmp_vec1, &tmp_vec2, &pos0);
        nlCalcVector(&tmp_vec1, &ct->vec);
        nlPopMatrix(1);

        vec_len = nlScalor(&ct->vec);
        if (vec_len >= vec_max && vec_len < 20.0f) {
            nlSubVector3op(&mv_vec, &pos0, &ct->pos2);
            vec_max = vec_len;
        }
        ct++;
    }
    nlPopMatrix(1);

    nlPushMatrix(NULL);
    nlAddVector3op(&tmp_vec1, &cd->pd.pos, &mv_vec);
    nlSetTranslate(&tmp_vec1);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    ct = cd->ct;
    for (i = 0; i < 4; i++) {
        ct->sl += ct->sld;
        ct->sld_f = 0.0f;
        if (ct->sl > SUS_MAX) {
            ct->sl = SUS_MAX;
            ct->sld *= -0.05f;
        } else if (ct->sl < SUS_MIN) {
            if (i < 2) {
                ct->sld_f = (SUS_MIN - ct->sl) * 0.1f * BANE_F;
            } else {
                ct->sld_f = (SUS_MIN - ct->sl) * 0.1f * BANE_R;
            }
            ct->sld *= -0.1f;
            ct->sl = SUS_MIN;
        }

        tmp_vec1.x = cd->model_bias[i].x;
        tmp_vec1.y = cd->wr + 4.0f - 0.7f;
        tmp_vec1.z = cd->model_bias[i].z;
        nlCalcPoint(&tmp_vec1, &pos0);

        nlPushUnitMatrix();
        nlRotateAY(cd->pd.ang.y);
        nlRotateAX(cd->pd.ang.x);
        nlRotateAZ(cd->pd.ang.z);
        tmp_vec1.x = 0.0f;
        tmp_vec1.y = -(ct->sl + cd->wr + 1.0f + 4.0f);
        tmp_vec1.z = 0.0f;
        nlCalcVector(&tmp_vec1, &vec2);
        nlPopMatrix(1);

        cod = GetCollisionFirst(&pos0, &vec2, 0.0f);
        if (cod->surface != COL_SFC_NONE) {
            ct->slda = (ct->sl + 4.0f + cd->wr + 1.0f) * cod->t - (cd->wr + 4.0f + ct->sl);
            ct->flag = cod->surface;
        } else {
            ct->flag = COL_SFC_NONE;
            ct->slda = 0.0f;
        }
        ct++;
    }
    nlPopMatrix(1);

    ct = cd->ct;
    for (i = 0; i < 4; i++) {
        ct->sl += ct->slda;
        if (ct->sl < SUS_MIN) {
            if (i < 2) {
                ct->sld_f -= ct->slda * 0.5f * BANE_F;
            } else {
                ct->sld_f -= ct->slda * 0.5f * BANE_R;
            }
            dref += SUS_MIN - ct->sl;
            ref += (SUS_MIN - ct->sl) * 0.25f;
            ct->vec.y += SUS_MIN - ct->sl;
            ct->sl = SUS_MIN;
            ct->sld = nlAbs(ct->sld) * 0.1f;
        }

        if (i < 2) {
            if (ct->flag != COL_SFC_NONE) {
                ct->sld -= (ct->weight + (ct->sl - SUS_MID) * BANE_F) / BANE_F;
            } else {
                ct->sld -= (ct->sl - SUS_MID) * BANE_F / BANE_F;
            }
            if (ct->sld >= 0.0f) {
                ct->sld *= 0.8f * DUMP_F;
            } else {
                ct->sld *= DUMP_F;
            }
        } else {
            if (ct->flag != COL_SFC_NONE) {
                ct->sld -= (ct->weight + (ct->sl - SUS_MID) * BANE_R) / BANE_R;
            } else {
                ct->sld -= (ct->sl - SUS_MID) * BANE_R / BANE_R;
            }
            if (ct->sld >= 0.0f) {
                ct->sld *= 0.8f * DUMP_R;
            } else {
                ct->sld *= DUMP_R;
            }
        }

        if (ct->flag != COL_SFC_NONE) {
            if (i < 2) {
                ct->sld_f += ct->sld * BANE_F;
            } else {
                ct->sld_f += ct->sld * BANE_R;
            }
            ref += ct->sld * 0.25f;
        } else {
            ref2 -= 0.0275f;
            ct->sld -= vecG.y * 0.9f;
            if (i < 2) {
                ct->sld_f += vecG.y * 0.25f * cd->weight * 1.25f;
            } else {
                ct->sld_f += vecG.y * 0.25f * cd->weight;
            }
        }
        ct++;
    }

    nlPushMatrix(NULL);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    tmp_vec1.x = tmp_vec1.z = 0.0f;
    tmp_vec1.y = ref;
    nlCalcVector(&tmp_vec1, &vec2);
    cd->posd.y += vec2.y;
    tmp_vec1.y += dref;
    nlCalcVector(&tmp_vec1, &vec2);
    nlPopMatrix(1);

    cd->posd.y += ref2;
    cd->pd.pos.x += mv_vec.x + vec2.x;
    cd->pd.pos.z += mv_vec.z + vec2.z;
    cd->pd.pos.y += mv_vec.y + vec2.y;

    ct = cd->ct;
    sld = ct[1].sld_f + ct[0].sld_f;
    sld -= ct[3].sld_f + ct[2].sld_f;
    sld *= cd->model_bias[1].z - cd->model_bias[3].z;
    sld *= cd->I.x;
    cd->pi_a -= sld * (65535.0f / (2.0f * 3.14159f));
    cd->pi_a *= 0.73f;

    sld = ct[1].sld_f + ct[3].sld_f;
    sld -= ct[0].sld_f + ct[2].sld_f;
    sld *= cd->model_bias[0].x - cd->model_bias[1].x;
    sld *= cd->I.z;
    cd->ro_a -= sld * (65535.0f / (2.0f * 3.14159f));
    cd->ro_a *= 0.76f;
}

/*
================
Car_MoveSub

Adds the yaw, pitch and roll rotation increments induced by the differences between the four tires' velocities.
================
*/
static void Car_MoveSub(CAR_DATA *cd)
{
    Uint16 ang;
    CAR_TIRE *ct;

    ct = cd->ct;
    TOANG2((ct[1].vec.x + ct[0].vec.x) * 0.5f - (ct[3].vec.x + ct[2].vec.x) * 0.5f,
            cd->colli_bias[1].z - cd->colli_bias[3].z, &ang);
    cd->Mo.y += ang;
    TOANG2((ct[1].vec.y + ct[0].vec.y) * 0.5f - (ct[3].vec.y + ct[2].vec.y) * 0.5f,
            cd->colli_bias[1].z - cd->colli_bias[3].z, &ang);
    cd->Mo.x -= ang;
    TOANG2((ct[1].vec.y + ct[3].vec.y) * 0.5f - (ct[0].vec.y + ct[2].vec.y) * 0.5f,
            cd->colli_bias[0].x - cd->colli_bias[1].x, &ang);
    cd->Mo.z -= ang;
}

/*
================
Car_FallReset

Lifts the taxi back above the ground if its tires sink underneath, warps it to
the nearest course spline if all four tires leave the map, and clamps runaway
speeds.
================
*/
static void Car_FallReset(CAR_DATA *cd)
{
    ColliData *cod;
    int i;
    int err;
    int err2;
    CAR_TIRE *ct;
    float max = 0.0f;
    NLvector *m_bias;

    err = err2 = 0;
    col2d_surface = COL_SFC_NONE;
    nlPushMatrix(NULL);
    nlSetTranslate(&cd->pd.pos);
    nlRotateAY(cd->pd.ang.y);
    nlRotateAX(cd->pd.ang.x);
    nlRotateAZ(cd->pd.ang.z);
    ct = cd->ct;
    m_bias = cd->model_bias;
    for (i = 0; i < 4; i++) {
        nlPushMatrix(NULL);
        tmp_vec1.x = m_bias->x;
        tmp_vec1.y = cd->wr - ct->sl - 0.7f;
        tmp_vec1.z = m_bias->z;
        nlCalcPoint(&tmp_vec1, &tmp_vec2);
        nlPopMatrix(1);
        cod = GetCollision2D(&tmp_vec2, 20.0f);

        if (cod->surface != COL_SFC_NONE) {
            if (col2d_surface == COL_SFC_NONE) {
                col2d_surface = cod->surface;
            }
            if (cod->t > tmp_vec2.y) {
                err2++;
                if (cod->t - tmp_vec2.y > max) {
                    if (cod->t - tmp_vec2.y + 1.0f < 25.0f || CarFallCount > 30) {
                        max = cod->t - tmp_vec2.y + 1.0f;
                        cd->pi_a = cd->yo_a = cd->ro_a = 0;
                        cd->posd.y *= 0.1f;
                        cd->speed *= 0.1f;
                        CarFallCount = 0;
                    } else {
                        CarFallCount++;
                    }
                }
            }
        } else {
            err++;
        }
        ct++;
        m_bias++;
    }
    nlPopMatrix(1);

    if (err2 == 0) {
        CarFallCount = 0;
    }

    if (max > 0.0f) {
        CarFallCount = 0;
        cd->pd.pos.y += max;
        cd->old_pd.pos.y = cd->pd.pos.y;
    }

    if (err >= 4) {
        if (CourseMode != COURSE_ID_DCM) {
            if (CourseMode == COURSE_ID_DC3) {
                if (col2d_surface >= COL_SFC_SUBWAY_HODOU) {
                    {
                        int tmp_num;
                        float tmp_len;
                        float min_len = 99999.9f;
                        NLpoint3 tmp_pos;

                        tmp_pos = cd->pd.pos;
                        for (i = 0; i < 2; i++) {
                            tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].csTbl,
                                    *CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].num, &tmp_num, &tmp_pos);
                            if (tmp_len < min_len) {
                                min_len = tmp_len;
                                cd->pd.pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].csTbl[tmp_num];
                            }
                        }
                    }
                } else {
                    int tmp_num;
                    NLpoint3 tmp_pos;
                    NLpoint3 min_pos;
                    NLpoint3 pos;    // unused in the original as well: the debug info lists it
                    float tmp_len;
                    float min_len = 99999.9f;

                    for (i = 0; i < 2; i++) {
                        tmp_pos = cd->pd.pos;
                        tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl,
                                *CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].num, &tmp_num, &tmp_pos);
                        if (tmp_len < min_len) {
                            min_len = tmp_len;
                            min_pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl[tmp_num];
                        }
                    }
                    tmp_pos = cd->pd.pos;
                    getNearLineIndexAll(&tmp_pos);
                    if (min_len * min_len < nlLength2(&tmp_pos, &cd->pd.pos)) {
                        cd->pd.pos = min_pos;
                    } else {
                        cd->pd.pos = tmp_pos;
                    }
                }
            } else {
                getNearLineIndexAll(&cd->pd.pos);
            }
            cd->pd.pos.y += 30.0f;
            cd->old_pd.pos = cd->pd.pos;
        } else {
            getNearLineIndexAll(&cd->pd.pos);
            cd->pd.pos.y += 30.0f;
            cd->old_pd.pos = cd->pd.pos;
            if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_BOWLING) {
                cd->pd.ang = I_ZERO;
                cd->sp_rpm = 0.0f;
            }
        }
        cd->speed = cd->sp_rpm = 0.0f;
        cd->old_posd = cd->posd = F_ZERO;
    }

    if (nlAbs(cd->posd.y) > 16.5f) {
        if (cd->posd.y > 18.0f) {
            cd->posd.y = 18.0f;
        } else if (cd->posd.y < -18.0f) {
            cd->posd.y = -18.0f;
        } else {
            cd->posd.y *= 0.85f;
        }
        cd->old_posd.y = cd->posd.y;
    }

    if (nlAbs(cd->speed) > 14.5f) {
        if (cd->speed > 18.0f) {
            cd->speed = 18.0f;
        } else if (cd->speed < -18.0f) {
            cd->speed = -18.0f;
        } else {
            cd->speed *= 0.85f;
        }
        nlFastSinCos(cd->moveY, &cd->posd.x, &cd->posd.z);
        cd->posd.x *= cd->speed;
        cd->posd.z *= cd->speed;
        cd->old_posd = cd->posd;
        cd->sp_rpm = cd->speed * 3600.0f / (cd->wr * 2.0f * 3.1415f);
    }
}

static int SP_ON = 0;

/*
================
init_CarMain

Initializes the player taxi's model tables, suspension constants, starting
position and heading for the active course, tire state, collision object,
sound channels and effects.
================
*/
void init_CarMain(void)
{
    int i;
    CAR_DATA *cd;
    CAR_TIRE *ct;

    cd = &Car_Data[0];
    ct = cd->ct;

    SP_ON = 0;
    CarJumpCount = 0;
    CarFallCount = 0;
    CREQ_flag = 1;
    cd->action = 3;
    cd->CKflag = 0;
    cd->type = 2;
    cd->sp_num = 0;
    cd->gr_num = -1;
    cd->ef_timer = 0;

    if (CarType < 4) {
        cd->model_bias = car_models_bias[CarType];
        cd->colli_bias = car_collis_bias[CarType];
        cd->model = car_modelsDX[CarType];
        DUMP_F = 0.18f;
        DUMP_R = 0.175f;
        BANE_F = 23.0f;
        BANE_R = 24.0f;
        SUS_MAX = 4.2f;
        SUS_MID = 3.5f;
        SUS_MIN = 0.0f;
    } else {
        cd->model_bias = car_models_bias[4];
        cd->colli_bias = car_collis_bias[4];
        cd->model = car_modelsDX[4];
        DUMP_F = 0.1f;
        DUMP_R = 0.095f;
        BANE_F = 27.0f;
        BANE_R = 26.0f;
        SUS_MAX = 2.8f;
        SUS_MID = 2.3f;
        SUS_MIN = 0.0f;
    }

    cd->pd.ang = I_ZERO;
    switch (CourseMode) {
    case COURSE_ID_COURSE4:
    default:
        switch (Stage) {
        case 0:
            cd->pd.ang.y = 0x4000;
            cd->pd.pos = BcsTbl[100];
            cd->pd.pos.y += 20.0f;
            break;
        case 1:
            if (ReverseMode != 1 || MiniGame_No == BOX_ATTACK) {
                cd->pd.ang.y = 0x5000;
                cd->pd.pos = BcsTbl[BcsTblPtEnd - 1];
                cd->pd.pos.z += 135.0f;
                if (CarType < 4) {
                    cd->pd.pos.y += 0.2f;
                } else {
                    cd->pd.pos.y += 0.1f;
                }
            } else {
                cd->pd.ang.y = 0xD000;
                cd->pd.pos = BcsTbl[2];
                cd->pd.pos.z -= 140.0f;
                if (CarType < 4) {
                    cd->pd.pos.y += 0.2f;
                } else {
                    cd->pd.pos.y += 0.1f;
                }
            }
            break;
        case 2:
            cd->pd.ang.y = 0x4000;
            cd->pd.pos = getReplayPoint();
            cd->pd.pos.y += 20.0f;
            break;
        }
        break;
    case COURSE_ID_DC3:
        if (ReverseMode != 1) {
            cd->pd.pos.x = 288.46f;
            cd->pd.pos.y = 2304.12f;
            cd->pd.pos.z = 4535.49f;
            cd->pd.ang.y = 0x349F;
            cd->pd.ang.x = 0xF866;
            cd->pd.ang.z = 0xFE8C;
        } else {
            cd->pd.pos.x = -1087.71f;
            cd->pd.pos.y = 102.08f;
            cd->pd.pos.z = -6556.46f;
            cd->pd.ang.y = 0xC69;
        }
        if (CarType < 4) {
            cd->pd.pos.y += 0.2f;
        } else {
            cd->pd.pos.y += 0.1f;
        }
        cd->old_pd.pos = cd->pd.pos;
        break;
    case COURSE_ID_DCM:
        cd->pd.ang.y = 0;
        cd->pd.pos = CourseDataA[0].pos;
        cd->pd.pos.y += 50.0f;
        break;
    }

    cd->old_pd = cd->pd;
    cd->body_bias.ang = I_ZERO;
    cd->body_bias.pos = F_ZERO;
    cd->moveY = cd->pd.ang.y;
    cd->Mo = I_ZERO;
    cd->posd = F_ZERO;
    cd->old_posd = cd->posd;
    cd->brake = cd->acc = cd->steer = 0;
    cd->gear = 1;
    cd->clutch = 0;

    if (CarType < 4) {
        cd->weight = 2000.0f / 9.8f;
        cd->wr = 2.87f;
        cd->height = 15.0f;
        cd->lf = 15.5f;
        cd->lr = 17.5f;
        cd->lc = 0.0f;
        cd->length = 40.0f;
    } else {
        cd->weight = 2100.0f / 9.8f;
        cd->wr = 3.6f;
        cd->height = 11.0f;
        cd->lf = 14.5f;
        cd->lr = 13.5f;
        cd->lc = 0.0f;
        cd->length = 32.0f;
    }
    cd->wide = 25.0f;
    Car_IxyzCalc(cd);

    cd->speed = 0.0f;
    cd->eTf = cd->sp_rpm = cd->rpm = cd->Trpm = cd->TrpmF = cd->TrpmR = 0.0f;
    cd->slip_ratio = cd->slip_ratioR = 0.0f;
    cd->slip_mu = 1.0f;
    cd->slipF_ratio = cd->slipF_ratioR = 0.0f;
    cd->slipF_mu = 1.0f;
    cd->slipR_ratio = cd->slipR_ratioR = 0.0f;
    cd->slipR_mu = 1.0f;
    cd->mu_ave = 1.0f;
    cd->yo_a = cd->ro_a = cd->pi_a = 0;

    for (i = 0; i < 4; i++, ct++) {
        ct->flag_old = ct->flag = 1;
        ct->sl = SUS_MID;
        ct->sld_f = ct->slda = ct->sld = 0.0f;
        ct->W = ct->weight = cd->weight * 0.25f;
        ct->weight_plus = 0.0f;
        ct->Rr = ct->mu = ct->f_max = ct->f = ct->tf = ct->sf = 0.0f;
        ct->slip_ratio = 0.0f;
        ct->cfv = ct->spfv = ct->pos = ct->pos2 = ct->vec = F_ZERO;
        ct->ang_y = ct->ang_x = 0;
    }

    Car_TireFper(cd);

    cd->RVec.moment = F_ZERO;
    cd->QColli.pos = cd->pd.pos;
    cd->QColli.vec = cd->posd;
    cd->QColli.etc = &cd->RVec;
    cd->QColli.link_address = NULL;
    SetColliObj(&cd->QColli, COLLI_OBJ_ID_PLAYER);

    init_CarSound();
    InitEffect();
    InitSpark();

    col2d_surface = 0;
    _Grid_74_82 = 0;
}

/*
================
exec_CarMain

Runs one frame of the player taxi: draws the vehicle, reads driving inputs,
updates area grid and object-collision responses, steps engine, tire, motion
and world collision physics, and drives sound, effects and course streaming.
================
*/
void exec_CarMain(void)
{
    int i;
    CAR_DATA *cd;
    Uint16 ang;
    float ad_buf;

    cd = &Car_Data[0];

    nlUnitMatrix();
    Car_FallReset(cd);
    if (CarType < 4) {
        CarPut(0);
    } else {
        ChariPut(0);
    }

    replay(REPLAY_EXEC);

    if (STR_ADc > 0.0f) {
        ad_buf = 0.04f - STR_ADc;
        if (ad_buf > 0.0f) {
            ad_buf = 0.0f;
        }
        if (ad_buf > -0.06f) {
            ad_buf = -ad_buf * ad_buf / 0.06f;
        }
        cd->steer = ad_buf * 4500.0f;
    } else if (STR_ADc < 0.0f) {
        ad_buf = -(STR_ADc + 0.04f);
        if (ad_buf < 0.0f) {
            ad_buf = 0.0f;
        }
        if (ad_buf < 0.06f) {
            ad_buf = ad_buf * ad_buf / 0.06f;
        }
        cd->steer = ad_buf * 4500.0f;
    } else {
        cd->steer = 0;
    }

    if (cd->steer > 0x1100) {
        cd->steer = 0x1100;
    }
    if (cd->steer < -0x1100) {
        cd->steer = -0x1100;
    }

    cd->acc = ACC_ADc;
    cd->acc *= 1.2f;
    cd->acc -= 0.2f;
    if (cd->acc < 0.0f) {
        cd->acc = 0.0f;
    }
    if (cd->acc > 1.0f) {
        cd->acc = 1.0f;
    }

    cd->brake = BRK_ADc;
    cd->brake *= 1.3f;
    cd->brake -= 0.3f;
    if (cd->brake < 0.0f) {
        cd->brake = 0.0f;
    }
    if (cd->brake > 1.0f) {
        cd->brake = 1.0f;
    }

    if (cd->action == 0 || cd->action == 3) {
        cd->clutch = 0;
    }
    if (cd->action == 1) {
        cd->clutch = 1;
        cd->action = 2;
    }

    CheckCrazyCommand(cd);
    if (cd->action == 0) {
        cd->acc *= 0.01f;
    }

    getNearLineIndex(SEARCH_ALL, BcsTbl, BcsTblPtEnd, &cd->sp_num, &cd->pd.pos);

    gFastShadows = 0;
    gSmallerAgain = 0;
    if (CourseMode == COURSE_ID_COURSE4) {
        if (Car_Data[0].gr_num == 21) {
            _Grid_74_82 = 1;
        }
        if (Car_Data[0].gr_num == 7) {
            gNoHighShadows = 1;
        }
    }
    if (CourseMode == COURSE_ID_DCM && MiniGame_No == BOX_PARKING) {
        gNoHighShadows = 1;
    }
    if (CourseMode == COURSE_ID_DC3) {
        if (Car_Data[0].gr_num == 67
                || Car_Data[0].gr_num == 74
                || Car_Data[0].gr_num == 59
                || Car_Data[0].gr_num == 81) {
            gFastShadows = 1;
        }
    }

    if (CourseMode == COURSE_ID_DC3) {
        cd->gr_num = CheckAreaGridDC(&cd->pd.pos, cd->gr_num);
        if (cd->gr_num < 0) {
            cd->gr_num = 0;
        }
        if ((Car_Data[0].gr_num == 21 || Car_Data[0].gr_num == 49
                || Car_Data[0].gr_num == 50 || Car_Data[0].gr_num == 54
                || Car_Data[0].gr_num == 85 || Car_Data[0].gr_num == 73
                || Car_Data[0].gr_num == 74 || Car_Data[0].gr_num == 81
                || Car_Data[0].gr_num == 82)
                && Car_Data[0].pd.pos.y < 280.0f) {
            _Grid_74_82 = 1;
        } else {
            _Grid_74_82 = 0;
        }
        if (Car_Data[0].gr_num == 11 || Car_Data[0].gr_num == 12) {
            gSmallerAgain = 1;
        }
        navi_GetRouteDataC(&cd->pd.pos, cd->gr_num);
    } else {
        cd->gr_num = CheckAreaGrid(&cd->pd.pos, cd->gr_num);
    }

    if (cd->QColli.flag & 0x80067FFE) {
        if (nlLength2(&cd->pd.pos, &cd->QColli.pos) > 306.25f && CarJumpCount < 5) {
            cd->speed *= 0.85f;
            cd->posd.y *= 0.85f;
            nlFastSinCos(cd->moveY, &cd->posd.x, &cd->posd.z);
            cd->posd.x *= cd->speed;
            cd->posd.z *= cd->speed;
            CarJumpCount++;
        } else {
            cd->old_pd.pos.x = cd->pd.pos.x = cd->QColli.pos.x;
            cd->old_pd.pos.z = cd->pd.pos.z = cd->QColli.pos.z;
            if (nlAbs(cd->pd.pos.y - cd->QColli.pos.y) < 18.0f) {
                cd->old_pd.pos.y = cd->pd.pos.y = cd->QColli.pos.y;
            }
            if (cd->QColli.vec.x == 0.0f && cd->QColli.vec.z == 0.0f) {
                cd->speed = 0.0f;
            } else {
                float target_speed;

                TOANG2(-cd->QColli.vec.x, cd->QColli.vec.z, &ang);
                target_speed = nlSqrt(cd->QColli.vec.x * cd->QColli.vec.x
                        + cd->QColli.vec.z * cd->QColli.vec.z) * 0.975f;
                if (target_speed > 14.0f) {
                    target_speed = 14.0f;
                }
                if (cd->QColli.flag & 0x7FFE) {
                    cd->moveY = ang;
                    cd->speed = target_speed;
                } else {
                    if (cd->QColli.flag & 0x80000000) {
                        if (target_speed > 6.0f && MainMode != 0) {
                            target_speed *= 0.7f;
                        } else {
                            target_speed *= 0.85f;
                        }
                        cd->posd.y *= 0.95f;
                    }
                    if (cd->speed < 0.0f) {
                        if ((Uint16) (cd->moveY - ang) > 0x4000
                                && (Uint16) (cd->moveY - ang) < 0xC000) {
                            cd->speed = target_speed;
                        } else {
                            cd->speed = -target_speed;
                        }
                    } else {
                        if ((Uint16) (cd->moveY - ang) > 0x4000
                                && (Uint16) (cd->moveY - ang) < 0xC000) {
                            cd->speed = -target_speed;
                        } else {
                            cd->speed = target_speed;
                        }
                    }
                }
                cd->yo_a = cd->RVec.moment.y * (65535.0f / (2.0f * 3.14159f) * 0.75f);
            }
            cd->sp_rpm = cd->speed * 3600.0f / (cd->wr * 2.0f * 3.1415f);
            if (cd->QColli.flag & 0x80047FFE) {
                cd->super_mode = 0;
            }
            nlFastSinCos(cd->moveY, &cd->posd.x, &cd->posd.z);
            cd->posd.x *= cd->speed;
            cd->posd.z *= cd->speed;
        }
    } else {
        CarJumpCount = 0;
    }

    Car_ResetMoveAng(cd);
    Car_GripMain(cd);
    Car_ResetMoveAng(cd);
    Car_EnginMain(cd);
    Car_TireMain(cd);
    Car_MoveMain(cd);

    if (nlAbs(cd->speed) <= 0.05f) {
        cd->moveY = cd->pd.ang.y;
    }

    if (cd->action == 0 || cd->action == 3) {
        cd->speed = 0.0f;
        cd->posd.x = cd->posd.z = 0.0f;
        cd->TrpmF = cd->TrpmR = cd->sp_rpm = 0.0f;
    } else {
        nlFastSinCos(cd->moveY, &cd->posd.x, &cd->posd.z);
        cd->posd.x *= cd->speed;
        cd->posd.z *= cd->speed;
    }

    Car_Collision(cd);
    Car_MoveSub(cd);

    if (MainMode == 1) {
        if (UraCam && (TaxiSW[2].On & 0x400)) {
            if (SP_ON < 5) {
                SP_ON++;
            } else {
                SP_ON--;
            }
        }
    }

    if (SP_ON >= 5) {
        float spd;

        pfSetFont(0);
        pfSize(1.2f, 1.2f);
        pfCleanString();
        spd = nlAbs(cd->sp_rpm * cd->wr * 0.037698f) * 0.8f;
        if (NowLanguage == _LANG_ENGLISH) {
            pfAddNumber(spd * 0.62136f, 0);
            pfAddString("mph");
        } else {
            pfAddNumber(spd, 0);
            pfAddString("km/h");
        }
        pfLocate(540.0f - pfLength(PF_STRING), 425.0f);
        pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        pfPuts(PF_STRING);
    }

    if (CourseMode == COURSE_ID_DC3 && cd->gr_num < 52) {
        if (cd->pd.pos.y <= -35.0f && cd->old_pd.pos.y > -35.0f) {
            CAR_TIRE *ct;

            ct = cd->ct;
            for (i = 0; i < 4; i++) {
                NLvector vec;
                NLpoint3 pos;

                pos = ct->pos;
                vec = cd->posd;
                vec.y = 0.5f;
                pos.y = -35.0f;
                SetEffect(&pos, &vec, 3);
                vec.y = 1.0f;
                SetEffect(&pos, &vec, 3);
                ct++;
            }
        }
    }

    cd->QColli.pos = cd->pd.pos;
    nlSubVector3op(&cd->QColli.vec, &cd->pd.pos, &cd->old_pd.pos);
    cd->RVec.moment.x = cd->RVec.moment.z = 0.0f;
    cd->old_pd = cd->pd;

    GS_TripMetor(nlScalor(&cd->QColli.vec));

    if (MainMode == 1 && EndingFlag == 0) {
        exec_CarSound(cd);
    }

    ExecEffect(cd->ct, &cd->posd);
    ExecSpark();

    if (MainMode == 0 || EndingFlag == 1) {
        if (CREQ_flag == 1) {
            NLpoint3 pos;

            pos = cd->pd.pos;
            pos.x += nlFastSin(cd->moveY) * 200.0f;
            pos.z += nlFastCos(cd->moveY) * 200.0f;
            gdc_CoursePointLoadReq(pos, 520.0f);
        } else if (CREQ_flag == 2) {
            NLpoint3 pos;

            pos = cd->pd.pos;
            pos.x += nlFastSin(cd->moveY - 0xC00) * 220.0f;
            pos.z += nlFastCos(cd->moveY - 0xC00) * 220.0f;
            gdc_CoursePointLoadReq(pos, 560.0f);
        } else if (CREQ_flag == 3) {
            NLpoint3 pos;

            pos = cd->pd.pos;
            pos.x += nlFastSin(cd->moveY) * 30.0f;
            pos.z += nlFastCos(cd->moveY) * 30.0f;
            gdc_CoursePointLoadReq(pos, 50.0f);
        }
    } else if (CourseMode != COURSE_ID_DCM) {
        NLpoint3 pos;

        pos = cd->pd.pos;
        pos.x += nlFastSin(cd->moveY) * 600.0f;
        pos.z += nlFastCos(cd->moveY) * 600.0f;
        gdc_CoursePointLoadReq(pos, 1800.0f);
    }
}
