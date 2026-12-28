// camera.c -- the view from the taxi, the chase camera and views along the course

#include "common.h"
#include "nlvect.h"

int UraCam = 0;
static Float screen_ratio = 1.3333334f;
static NLpoint3 *camera_lock_pos = NULL;
static AngleR *camera_lock_ang = NULL;
static RotateVector *camera_lock_rotvec = NULL;
static Float camera_distance = 60.0f;
static NL_ANGLE camera_aim_ang = { 0 };
static int vr_mode_changed = 0;
NLpoint3 Cam_Pos;
NLpoint3 Cam_Target;
AngleR Cam_Angle;
int VR_mode;
NLmatrix cam_matrix;
Float pro_ang;
static int sp_count;
static AngleR car_angleD;
static float cam_dist;
static int camera_mode;
static NLpoint3 camera_lock_pos_bias;
static AngleR camera_lock_ang_bias;
static HomingVector camera_pos;
static HomingVector camera_tgt;
static HomingAngle camera_ang;
static int vr_mode_change_count;
static Float drift_ratio;
static Uint16 drift_ang;
static int camera_gear;
static int camera_gear_flag;

/*
================
initCamera

Starts the chase camera five units above the taxi. noCamera is the taxi's index in Car_Data
================
*/
void initCamera(int noCamera)
{
    CAR_DATA *cd = &Car_Data[noCamera];
    NLpoint3 pos = { 0.0f, 5.0f, 0.0f };

    sp_count = 7;
    pro_ang = 60.0f;

    VR_mode = 0;
    vr_mode_changed = 1;

    Cam_Pos = cd->pd.pos;
    Cam_Angle = cd->pd.ang;

    car_angleD = I_ZERO;
    cam_dist = 0.0f;

    drift_ratio = 0.0f;
    drift_ang = cd->pd.ang.y;

    camera_gear = 0;
    camera_gear_flag = 0;

    screen_ratio = 4.0f / 3.0f;
    camera_mode = 1;
    camera_distance = 60.0f;
    camera_lock_pos = &cd->pd.pos;
    camera_lock_ang = &cd->pd.ang;
    camera_lock_rotvec = NULL;
    camera_lock_pos_bias.x = 0.0f;
    camera_lock_pos_bias.y = 5.0f;
    camera_lock_pos_bias.z = 0.0f;
    camera_lock_ang_bias.x = 0;
    camera_lock_ang_bias.y = 0;
    camera_lock_ang_bias.z = 0;

    InitChangedCamera(noCamera);
    InitHomingVector(&camera_pos, (NLvector *) &ZERO_POINT);

    nlPushUnitMatrix();
    nlTranslateV(&Cam_Pos);
    nlRotateAY(Cam_Angle.y);
    nlRotateAX(Cam_Angle.x);
    nlRotateAZ(Cam_Angle.z);

    nlCalcPoint(&pos, &camera_pos.vec);
    nlInvertMatrix(NULL);
    nlGetMatrix(&cam_matrix);
    nlPopMatrix(1);
    camera_pos.aim = camera_pos.vec;
}

NLpoint3 view_tblAC[] = {
    { 8156.0f, -1130.0f, 13192.0f },
    { 10161.0f, -1130.0f, 13083.0f },
    { 8916.0f, -1100.0f, 13106.0f },
    { 8658.0f, -1280.0f, 13682.0f },
    { 9911.0f, -1275.0f, 13646.0f },
    { 13235.0f, -1115.0f, 4590.0f },
    { 9599.0f, -150.0f, -3945.0f },
    { 4146.0f, -520.0f, -6040.0f },
    { -7655.0f, -650.0f, -13257.0f },
    { -8554.0f, -600.0f, -13995.0f },
    { -9483.0f, -670.0f, -13031.0f }
};

NLpoint3 view_tblDC[] = {
    { 1520.0f, 1200.0f, 3981.0f },
    { 2548.0f, 1500.0f, 3808.0f },
    { 3878.0f, 650.0f, 590.0f },
    { 3724.0f, 650.0f, 40.0f },
    { -913.0f, 102.0f, -6434.0f },
    { -1000.0f, 160.0f, -5620.0f },
    { -2861.0f, 250.0f, -3503.0f },
    { 750.0f, 160.0f, -2074.0f },
    { 3612.0f, 10.0f, -789.0f },
    { 3450.0f, 140.0f, -2550.0f },
    { 4201.0f, 100.0f, -4905.0f }
};

NLpoint3 view_tblDCumi[] = {
    { 7253.0f, -55.0f, -450.0f },
    { 8405.0f, -55.0f, -467.0f },
    { 9072.0f, -55.0f, -1531.0f },
    { 6815.0f, -55.0f, -1521.0f },
    { 7573.0f, -55.0f, -2469.0f },
    { 8321.0f, -55.0f, -4073.0f },
    { 7502.0f, -55.0f, -5136.0f },
    { 7105.0f, -55.0f, -6007.0f },
    { 6200.0f, -55.0f, -5894.0f },
    { 5053.0f, -55.0f, -4802.0f },
    { 4482.0f, -55.0f, -5710.0f },
    { 3944.0f, -55.0f, -6003.0f },
    { 3200.0f, -55.0f, -4680.0f },
    { 2103.0f, -55.0f, -5236.0f },
    { 2262.0f, -55.0f, -6371.0f },
    { 3615.0f, -55.0f, -6844.0f },
    { 8881.0f, -55.0f, -5585.0f },
    { 9666.0f, -55.0f, -2727.0f },
    { 8088.0f, -55.0f, -6675.0f },
    { 6635.0f, -55.0f, -4831.0f },
    { 7120.0f, -55.0f, -3891.0f },
    { 5640.0f, -55.0f, -3986.0f },
    { 6202.0f, -55.0f, -4660.0f },
    { 3384.0f, -55.0f, -3333.0f },
    { 3710.0f, -55.0f, -2150.0f },
    { 4225.0f, -55.0f, -750.0f },
    { 5471.0f, -55.0f, 340.0f },
    { 5236.0f, -55.0f, -7063.0f }
};

NLpoint3 view_tblDCeki[] = {
    { 871.0f, 210.0f, -25.0f },
    { 512.0f, -10.0f, -949.0f },
    { 600.0f, -24.0f, -375.0f },
    { -2192.0f, -18.0f, -387.0f },
    { -4550.0f, -18.0f, 2030.0f },
    { -3281.0f, -90.0f, 1015.0f },
    { -4100.0f, -18.0f, -3590.0f },
    { -4482.0f, -65.0f, -3707.0f },
    { -2020.0f, -35.0f, -3600.0f },
    { -1572.0f, -145.0f, -3670.0f }
};

NLpoint3 view_tblDCMb[] = {
    { 188.0f, 20.0f, -3526.0f },
    { 68.0f, 10.0f, -2102.0f },
    { -311.0f, 15.0f, -1049.0f },
    { -585.0f, 10.0f, 141.0f },
    { -1177.0f, 20.0f, -237.0f },
    { -1250.0f, 10.0f, 1682.0f },
    { -1958.0f, 20.0f, 2071.0f },
    { -2279.0f, 5.0f, 2412.0f },
    { 163.0f, 30.0f, 5987.0f }
};

static NLpoint3 vr2_pos[5] = {
    { 0.0f, 8.8f, 10.0f },
    { 0.0f, 9.0f, 10.0f },
    { 0.0f, 8.9f, 10.0f },
    { 0.0f, 9.5f, 10.0f },
    { 0.0f, 10.9f, 10.0f }
};
static const Float vr2_dist[5] = { 11.6f, 11.1f, 11.5f, 9.4f, 6.7f };

/*
================
execCamera

Updates the view of Car_Data[noCamera] for one frame and sets the matrices for drawing.
The next frame starts with the taxi as the point to follow and a 4:3 screen
================
*/
void execCamera(int noCamera)
{
    static Float f[20] = { -1.0f, -0.1f, 0.3f, 0.3f, 0.2f, 3.0f, 4.0f };
    static Angle a[20] = { 0 };    // unused in the original as well
    NLpoint3 pos;
    CAR_DATA *cd = &Car_Data[noCamera];

    if (TaxiSW[2].New & PDD_DGT_TR) {
        UraCam = 1;
    }
    if (MainMode == 1) {
        if (UraCam) {
            if (TaxiSW[2].On & PDD_DGT_TA) {
                VR_mode = 0;
                InitChangedCamera(noCamera);
                ResetSpark();
                vr_mode_changed = 1;
            } else if (TaxiSW[2].On & PDD_DGT_TY) {
                VR_mode = 7;
                InitChangedCamera(noCamera);
                ResetSpark();
                vr_mode_changed = 1;
            } else if (TaxiSW[2].On & PDD_DGT_TB) {
                if (VR_mode == 1) {
                    VR_mode = 2;
                } else {
                    VR_mode = 1;
                }
                InitChangedCamera(noCamera);
                ResetSpark();
                vr_mode_changed = 1;
            }
        }
    }

    // Work out the shot before applying the camera's spring and inertia.
    nlPushUnitMatrix();
    {
        switch (VR_mode) {
        case 0:
            // Follow the taxi, looking a little ahead of it.
            pro_ang = 60.0f;
            if (vr_mode_changed) {
                car_angleD = cd->pd.ang;
                SetCameraAngle(cd->pd.ang.x, cd->pd.ang.y, cd->pd.ang.z, 0);

                nlPushUnitMatrix();
                nlTranslateV(&cd->pd.pos);
                nlRotateAY(car_angleD.y);
                nlRotateAX(car_angleD.x);
                pos.x = 0.0f;
                pos.y = 5.0f;
                pos.z = 17.0f;
                nlCalcPoint(&pos, &pos);
                SetCameraTarget(&pos, 0);
                SetCameraMode(1);
                nlPopMatrix(1);
                vr_mode_change_count = 40;
            }

            HomingAngle1(0.15f, cd->pd.ang.y, &car_angleD.y);

            // During a drift the camera turns towards the direction of travel.
            if (cd->super_mode == 4) {
                if (drift_ratio == 0.0f) {
                    if (cd->speed > -0.1f && cd->gear) {
                        camera_gear_flag = 1;
                    } else {
                        camera_gear_flag = 0;
                    }
                }
                drift_ratio += 0.01f;
                if (drift_ratio > 0.15f) {
                    drift_ratio = 0.15f;
                }
            } else {
                drift_ratio -= 0.01f;
                if (drift_ratio < 0.0f) {
                    drift_ratio = 0.0f;
                }
            }

            if (cd->speed > -0.1f && cd->speed < 0.1f) {
                // At low speed both directions use the same turn rate.
                if (cd->speed < 0.0f) {
                    HomingAngle1(0.15f, cd->moveY, &drift_ang);
                } else {
                    HomingAngle1(0.15f, cd->moveY, &drift_ang);
                }
            } else if (drift_ratio == 0.0f) {
                HomingAngle1(0.15f, cd->moveY, &drift_ang);
            } else {
                if (cd->speed < 0.0f && camera_gear_flag) {
                    drift_ang = cd->moveY + 0x8000;
                } else {
                    drift_ang = cd->moveY;
                }
            }

            HomingAngle1(drift_ratio, drift_ang, &car_angleD.y);
            HomingAngle1(0.1f, cd->pd.ang.x, &car_angleD.x);

            // Wait for the taxi to slow down before changing the view for reverse.
            if (drift_ratio == 0.0f) {
                if (camera_gear) {
                    if (cd->gear && cd->speed >= -0.1f) {
                        camera_gear = 0;
                    }
                } else {
                    if (!cd->gear && cd->speed < 0.1f) {
                        camera_gear = 1;
                    }
                }
            }

            if (camera_gear) {
                if (cd->speed > 0.0f) {
                    f[18] = 0.0f;
                } else {
                    f[18] = cd->speed;
                }
                cam_dist += (f[18] * -5.0f + 5.0f - cam_dist) * 0.2f;
            } else {
                static Float cam_dist_d = 0.0f;

                if (cd->speed < 0.0f) {
                    f[18] = 0.0f;
                } else {
                    f[18] = cd->speed;
                }
                cam_dist_d = cam_dist_d * f[3] + (f[18] - cam_dist) * f[4];
                cam_dist += cam_dist_d;
            }

            nlTranslate(cd->pd.pos.x, cd->pd.pos.y, cd->pd.pos.z);
            nlRotateAY(car_angleD.y);
            nlRotateAX(car_angleD.x);

            f[19] = cd->posd.y;
            if (f[19] > 0.0f) {
                f[19] = 0.0f;
            }

            pos.x = 0.0f;
            if (camera_gear) {
                pos.y = 5.0f;
                pos.z = f[18] * f[6] + 17.0f;
            } else {
                pos.y = f[19] * f[2] + 5.0f;
                pos.z = 17.0f;
            }
            nlCalcPoint(&pos, &camera_tgt.aim);

            if (camera_gear) {
                pos.y = 15.0f + cam_dist * 0.46666667f;
                pos.z = -(60.0f + cam_dist) + f[18] * f[5];
            } else {
                pos.y = 15.0f + cam_dist / 3.0f + f[19] * f[0];
                pos.z = -(60.0f + cam_dist) + f[19] * f[1];
            }
            nlCalcPoint(&pos, &pos);

            // Check the path from the point in front of the taxi back to the camera.
            {
                NLvector v;

                nlSubVector3op(&v, &pos, &camera_tgt.aim);
                pos = camera_tgt.aim;
                GetCollision(&pos, &v, 0.0f, 5.0f);
            }
            SetCameraPos(&pos, 2);
            if (vr_mode_change_count > 0) {
                if (vr_mode_change_count < 10) {
                    SetCameraPosRatio(0.2f, 0.0f);
                    SetCameraTargetRatio(0.2f, 0.0f);
                } else {
                    SetCameraPosRatio(0.1f, 0.0f);
                    SetCameraTargetRatio(0.1f, 0.0f);
                }
                vr_mode_change_count--;
            } else {
                SetCameraPosRatio(0.5f, 0.1f);
                SetCameraTargetRatio(0.8f, 0.3f);
            }

            camera_ang.aim.z = (Sint16) cd->pd.ang.z * 0.25f;
            SetCameraAngleRatio(0.125f, 0.125f);
            CalcHomingAngle(&camera_ang);
            SetCameraMode(1);
            break;

        case 1:
        case 2:
            // The two views from the cab face opposite ways.
            pro_ang = 40.0f;
            if (vr_mode_changed) {
                SetCameraAngleRatio(0.95f, 0.1f);
                SetCameraTargetRatio(1.0f, 0.1f);
                SetCameraDistance(120.0f, 0);
                SetCameraMode(2);

                if (CarType < 4) {
                    camera_distance = vr2_dist[CarType];
                } else {
                    camera_distance = vr2_dist[4];
                }
            }

            nlTranslateV(&cd->pd.pos);
            nlRotateAY(cd->pd.ang.y);
            nlRotateAX(cd->pd.ang.x);
            nlRotateAZ(cd->pd.ang.z);

            if (CarType < 4) {
                pos = vr2_pos[CarType];
            } else {
                pos = vr2_pos[4];
            }
            if (VR_mode == 2) {
                pos.z = -pos.z;
            }
            nlCalcPoint(&pos, &pos);

            if (VR_mode == 2) {
                SetCameraAngle(cd->pd.ang.x + 0xFE00, cd->pd.ang.y, cd->pd.ang.z, 2);
            } else {
                SetCameraAngle(0xFE00 - cd->pd.ang.x, cd->pd.ang.y + 0x8000, -cd->pd.ang.z, 2);
            }
            SetCameraTarget(&pos, 2);
            SetCameraMode(2);
            break;

        case 3:
            // Look down the road from high above the taxi.
            if (vr_mode_changed) {
                pro_ang = 60.0f;
                SetCameraAngleRatio(0.6f, 0.1f);
                SetCameraTargetRatio(0.8f, 0.1f);
                SetCameraDistance(600.0f, 0);
                SetCameraMode(2);
            }
            if (TaxiSW[2].New & PDD_DGT_TA) {
                camera_distance -= 5.0f;
            }
            if (TaxiSW[2].New & PDD_DGT_TB) {
                camera_distance += 5.0f;
            }
            if (camera_distance < 300.0f) {
                camera_distance = 300.0f;
            }

            nlTranslateV(&cd->pd.pos);
            nlRotateAY(cd->pd.ang.y);
            nlRotateAX(cd->pd.ang.x);
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 120.0f;
            nlCalcPoint(&pos, &pos);

            SetCameraAngle(0xCC00, cd->pd.ang.y + 0x8000, 0, 2);
            SetCameraTarget(&pos, 2);
            break;

        case 4:
            // Move the camera freely with the second controller.
            if (vr_mode_changed) {
                SetCameraDistance(60.0f, 0);
            }
            SetCameraMode(4);
            {
                static Float fc = 50.0f;
                NLvector tmp = { 0 };
                Angle ang;

                Cam_Angle.x &= 0xFF00;
                Cam_Angle.y &= 0xFF00;
                Cam_Angle.z = 0;

                if (TaxiSW[1].New & PDD_DGT_TB) {
                    if ((TaxiSW[1].New & (PDD_DGT_TX | PDD_DGT_TY)) == (PDD_DGT_TX | PDD_DGT_TY)) {
                        if (TaxiSW[1].New & PDD_DGT_KU) {
                            fc += 0.2f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KD) {
                            fc -= 0.2f;
                        }
                    } else {
                        if (TaxiSW[1].New & PDD_DGT_KR) {
                            tmp.x = 1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KL) {
                            tmp.x = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KU) {
                            tmp.y = 1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KD) {
                            tmp.y = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_TX) {
                            tmp.z = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_TY) {
                            tmp.z = 1.0f;
                        }
                    }
                } else {
                    if (TaxiSW[1].New & PDD_DGT_KU) {
                        Cam_Angle.x += 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KD) {
                        Cam_Angle.x -= 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KR) {
                        Cam_Angle.y -= 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KL) {
                        Cam_Angle.y += 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_TX) {
                        tmp.z = -10.0f;
                    }
                    if (TaxiSW[1].New & PDD_DGT_TY) {
                        tmp.z = 10.0f;
                    }
                    ang = (Sint16) Cam_Angle.x;
                    ang = ang < -0x4000 ? -0x4000 : ang > 0x4000 ? 0x4000 : ang;
                    Cam_Angle.x = ang;
                }

                if (TaxiSW[1].New & PDD_DGT_TX) {
                    if ((TaxiSW[1].New & (PDD_DGT_TR | PDD_DGT_TL)) == (PDD_DGT_TR | PDD_DGT_TL)) {
                        if (TaxiSW[1].New & PDD_DGT_KU) {
                            fc += 0.2f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KD) {
                            fc -= 0.2f;
                        }
                    } else {
                        if (TaxiSW[1].New & PDD_DGT_KR) {
                            tmp.x = 1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KL) {
                            tmp.x = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KU) {
                            tmp.y = 1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_KD) {
                            tmp.y = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_TR) {
                            tmp.z = -1.0f;
                        }
                        if (TaxiSW[1].New & PDD_DGT_TL) {
                            tmp.z = 1.0f;
                        }
                    }
                } else {
                    if (TaxiSW[1].New & PDD_DGT_KU) {
                        Cam_Angle.x += 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KD) {
                        Cam_Angle.x -= 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KR) {
                        Cam_Angle.y -= 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_KL) {
                        Cam_Angle.y += 0x100;
                    }
                    if (TaxiSW[1].New & PDD_DGT_TR) {
                        tmp.z = -10.0f;
                    }
                    if (TaxiSW[1].New & PDD_DGT_TL) {
                        tmp.z = 10.0f;
                    }
                    ang = (Sint16) Cam_Angle.x;
                    ang = ang < -0x4000 ? -0x4000 : ang > 0x4000 ? 0x4000 : ang;
                    Cam_Angle.x = ang;
                }

                nlPushUnitMatrix();
                nlRotateAY(Cam_Angle.y);
                nlRotateAX(Cam_Angle.x);
                nlCalcVector(&tmp, &tmp);
                nlPopMatrix(1);
                nlAddVector(&Cam_Pos, &tmp);
                pro_ang = fc;
            }
            break;

        case 5:
        case 6:
            // Orbit the point in world space or turn with it in view 6.
            if (vr_mode_changed) {
                pro_ang = 60.0f;
                SetCameraAngleRatio(0.4f, 0.1f);
                SetCameraTargetRatio(0.8f, 0.1f);
                SetCameraDistance(60.0f, 0);
                SetCameraMode(2);
            }
            if (TaxiSW[2].New & PDD_DGT_KU) {
                camera_aim_ang.x -= 0x100;
            }
            if (TaxiSW[2].New & PDD_DGT_KD) {
                camera_aim_ang.x += 0x100;
            }
            if (TaxiSW[2].New & PDD_DGT_KR) {
                camera_aim_ang.y -= 0x100;
            }
            if (TaxiSW[2].New & PDD_DGT_KL) {
                camera_aim_ang.y += 0x100;
            }
            if (TaxiSW[2].New & PDD_DGT_TA) {
                camera_distance -= 1.0f;
            }
            if (TaxiSW[2].New & PDD_DGT_TB) {
                camera_distance += 1.0f;
            }
            if (camera_distance < 1.0f) {
                camera_distance = 1.0f;
            }

            camera_aim_ang.x = camera_aim_ang.x < -0x4000 ? -0x4000 :
                    camera_aim_ang.x > 0x4000 ? 0x4000 : camera_aim_ang.x;

            if (camera_lock_pos) {
                if (VR_mode == 6) {
                    if (camera_lock_rotvec) {
                        MultiRot4Vec(camera_lock_rotvec);
                    } else if (camera_lock_ang) {
                        nlRotateAY(camera_lock_ang->y);
                        nlRotateAX(camera_lock_ang->x);
                        nlRotateAZ(camera_lock_ang->z);
                    }
                }
                nlRotateAY(camera_aim_ang.y);
                nlRotateAX(camera_aim_ang.x);

                camera_tgt.aim = *camera_lock_pos;
                nlAddVector(&camera_tgt.aim, &camera_lock_pos_bias);
                GetAng4Mat(&camera_ang.aim);
            }
            camera_lock_pos_bias.x = 0.0f;
            camera_lock_pos_bias.y = 5.0f;
            camera_lock_pos_bias.z = 0.0f;
            break;

        case 7:
            // Watch the taxi from fixed points along the course.
            camera_ang.ang.z = 0;
            if (CourseMode != COURSE_ID_DCM || MiniGame_No != BOX_BOWLING) {
                int i;
                int chg_flg;
                NLpoint3 pos;
                NLpoint3 v;
                float dist;
                float dist2;

                SetCameraTarget(&cd->pd.pos, 2);

                // When the taxi gets too far away, find a place ahead of it along the course.
                dist = nlLength(&camera_pos.vec, &camera_tgt.vec);
                if (dist > 980.0f) {
                    pos = cd->pd.pos;

                    v.x = nlFastSin(cd->moveY) * 950.0f;
                    v.y = 0.0f;
                    v.z = nlFastCos(cd->moveY) * 950.0f;
                    GetCollision(&pos, &v, 1.0f, 0.0f);

                    if (col2d_surface >= COL_SFC_TOSUBWAY_SLOPE) {
                        {
                            int tmp_num;
                            float tmp_len;
                            float min_len = 99999.9f;
                            NLpoint3 tmp_pos;

                            tmp_pos = pos;
                            for (i = 0; i < 2; i++) {
                                tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].csTbl,
                                        *CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].num, &tmp_num, &tmp_pos);
                                if (tmp_len < min_len) {
                                    min_len = tmp_len;
                                    pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].csTbl[tmp_num];
                                }
                            }
                        }
                    } else {
                        if (CourseMode == COURSE_ID_DC3) {
                            int tmp_num;
                            NLpoint3 tmp_pos;
                            NLpoint3 min_pos;
                            float tmp_len;
                            float min_len = 99999.9f;

                            for (i = 0; i < 2; i++) {
                                tmp_pos = pos;
                                tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl,
                                        *CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].num, &tmp_num, &tmp_pos);
                                if (tmp_len < min_len) {
                                    min_len = tmp_len;
                                    min_pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl[tmp_num];
                                }
                            }
                            getNearLineIndexAll(&pos);
                            if (min_len < nlLength(&pos, &cd->pd.pos)) {
                                pos = min_pos;
                            }
                        } else {
                            getNearLineIndexAll(&pos);
                        }
                    }

                    pos.y += 20.0f;
                    SetCameraPos(&pos, 2);
                }

                if (CourseMode == COURSE_ID_COURSE4) {
                    chg_flg = -1;
                    for (i = 0; i < 11; i++) {
                        dist2 = nlLength(&view_tblAC[i], &cd->pd.pos);
                        if (dist2 < dist) {
                            dist = dist2;
                            chg_flg = i;
                        }
                    }
                    if (chg_flg != -1) {
                        pos = view_tblAC[chg_flg];
                        SetCameraPos(&pos, 2);
                    }
                } else if (CourseMode == COURSE_ID_DC3) {
                    chg_flg = -1;
                    if (col2d_surface >= COL_SFC_TOSUBWAY_SLOPE) {
                        for (i = 0; i < 10; i++) {
                            dist2 = nlLength(&view_tblDCeki[i], &cd->pd.pos);
                            if (dist2 < dist) {
                                dist = dist2;
                                chg_flg = i;
                            }
                            if (chg_flg != -1) {
                                pos = view_tblDCeki[chg_flg];
                                SetCameraPos(&pos, 2);
                            }
                        }
                    } else if (cd->pd.pos.y < -40.0) {
                        for (i = 0; i < 28; i++) {
                            dist2 = nlLength(&view_tblDCumi[i], &cd->pd.pos);
                            if (dist2 < dist) {
                                dist = dist2;
                                chg_flg = i;
                            }
                            if (chg_flg != -1) {
                                pos = view_tblDCumi[chg_flg];
                                SetCameraPos(&pos, 2);
                            }
                        }
                    } else {
                        for (i = 0; i < 11; i++) {
                            dist2 = nlLength(&view_tblDC[i], &cd->pd.pos);
                            if (dist2 < dist) {
                                dist = dist2;
                                chg_flg = i;
                            }
                        }
                        if (chg_flg != -1) {
                            pos = view_tblDC[chg_flg];
                            SetCameraPos(&pos, 2);
                        }
                    }
                }

                dist -= 50.0f;
                if (dist > 550.0f) {
                    dist = 550.0f;
                }
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
                pro_ang = (1.0f / (550.0f * 550.0f)) * (550.0f - dist) * (550.0f - dist) * 45.0f + 6.0f;

                if (vr_mode_changed) {
                    pro_ang = 60.0f;
                    pos = cd->pd.pos;

                    v.x = nlFastSin(cd->moveY) * 300.0f;
                    v.y = 0.0f;
                    v.z = nlFastCos(cd->moveY) * 300.0f;
                    GetCollision(&pos, &v, 1.0f, 0.0f);
                    if (col2d_surface >= COL_SFC_SUBWAY_HODOU) {
                        {
                            int tmp_num;
                            float tmp_len;
                            float min_len = 99999.9f;
                            NLpoint3 tmp_pos;

                            tmp_pos = pos;
                            for (i = 0; i < 2; i++) {
                                // The search starts one line before the one used for the count and position.
                                tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_02 + i].csTbl,
                                        *CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].num, &tmp_num, &tmp_pos);
                                if (tmp_len < min_len) {
                                    min_len = tmp_len;
                                    pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_03 + i].csTbl[tmp_num];
                                }
                            }
                        }
                    } else {
                        if (CourseMode == COURSE_ID_DC3) {
                            int tmp_num;
                            NLpoint3 tmp_pos;
                            NLpoint3 min_pos;
                            float tmp_len;
                            float min_len = 99999.9f;

                            for (i = 0; i < 2; i++) {
                                tmp_pos = pos;
                                tmp_len = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl,
                                        *CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].num, &tmp_num, &tmp_pos);
                                if (tmp_len < min_len) {
                                    min_len = tmp_len;
                                    min_pos = CourseTable[CSTBL_CRAZY_DC_TRAIN_01 + i].csTbl[tmp_num];
                                }
                            }
                            getNearLineIndexAll(&pos);
                            if (min_len < nlLength(&pos, &cd->pd.pos)) {
                                pos = min_pos;
                            }
                        } else {
                            getNearLineIndexAll(&pos);
                        }
                    }

                    pos.y += 20.0f;
                    SetCameraPos(&pos, 0);
                    SetCameraTarget(&cd->pd.pos, 0);
                    SetCameraTargetRatio(0.8f, 0.1f);
                    SetCameraMode(1);
                }
            } else {
                int i;
                int chg_flg;
                NLpoint3 pos;
                NLpoint3 v;    // unused in the original as well
                float dist;
                float dist2;

                SetCameraTarget(&cd->pd.pos, 2);

                dist = nlLength(&camera_pos.vec, &camera_tgt.vec);

                // Keep the current view until another one is appreciably closer.
                chg_flg = -1;
                for (i = 0; i < 9; i++) {
                    dist2 = nlLength(&view_tblDCMb[i], &cd->pd.pos) * 1.2f;
                    if (dist2 < dist) {
                        dist = dist2;
                        chg_flg = i;
                    }
                }
                if (chg_flg != -1) {
                    pos = view_tblDCMb[chg_flg];
                    SetCameraPos(&pos, 2);
                }
                dist -= 50.0f;
                if (dist > 550.0f) {
                    dist = 550.0f;
                }
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
                pro_ang = (1.0f / (550.0f * 550.0f)) * (550.0f - dist) * (550.0f - dist) * 45.0f + 6.0f;

                if (vr_mode_changed) {
                    float min_dist = 99999.0f;

                    for (i = 0; i < 9; i++) {
                        dist = nlLength(&view_tblDCMb[i], &cd->pd.pos);
                        if (dist < min_dist) {
                            min_dist = dist;
                            // BUG: chg_flg can still be -1 when none of the views was closer.
                            pos = view_tblDCMb[chg_flg];
                        }
                    }

                    dist = min_dist - 50.0f;
                    if (dist > 550.0f) {
                        dist = 550.0f;
                    }
                    if (dist < 0.0f) {
                        dist = 0.0f;
                    }
                    pro_ang = (1.0f / (550.0f * 550.0f)) * (550.0f - dist) * (550.0f - dist) * 45.0f + 6.0f;

                    SetCameraPos(&pos, 0);
                    SetCameraTarget(&cd->pd.pos, 0);
                    SetCameraTargetRatio(0.8f, 0.1f);
                    SetCameraMode(1);
                }
            }
            break;

        case 8:
        case 9:
            // Leave the shot to the caller.
            break;

        case 10:
            KyaCamera(0);
            break;
        case 11:
            KyaCamera(1);
            break;
        }
    }
    nlPopMatrix(1);

    camera_lock_pos = &cd->pd.pos;
    camera_lock_ang = &cd->pd.ang;
    camera_lock_rotvec = NULL;
    vr_mode_changed = 0;

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspectiveX((Uint16) (pro_ang * (65536.0f / 360.0f) + 0.5f), screen_ratio, 0.3f, 300.0f);
    screen_ratio = 4.0f / 3.0f;

    // Keep position, target and angles in step even when the next shot uses a different mode.
    nlPushUnitMatrix();
    switch (camera_mode) {
    case 4:
        SetCameraPos(&Cam_Pos, 0);
        SetCameraAngle(Cam_Angle.x, Cam_Angle.y, Cam_Angle.z, 0);
        // fall through
    case 0:
        {
            NLvector v;

            CalcHomingVector(&camera_pos);
            CalcHomingAngle(&camera_ang);

            nlTranslateV(&camera_pos.vec);
            nlRotateAY(camera_ang.ang.y);
            nlRotateAX(camera_ang.ang.x);
            nlRotateAZ(camera_ang.ang.z);

            nlPushMatrix(NULL);
            nlTranslate(0.0f, 0.0f, -camera_distance);
            nlGetTranslate(&v);
            nlSubVector3op(&camera_tgt.d, &v, &camera_tgt.vec);
            camera_tgt.vec = v;
            nlPopMatrix(1);

            nlInvertMatrix(NULL);
            nlGetMatrix(&cam_matrix);
        }
        break;

    case 1:
        {
            NL_ANGLE ang;

            CalcHomingVector(&camera_pos);
            CalcHomingVector(&camera_tgt);

            nlLookAt(&camera_pos.vec, &camera_tgt.vec, camera_ang.ang.z);
            nlGetMatrix(&cam_matrix);
            nlInvertMatrix(NULL);
            GetAng4Mat(&ang);
            camera_ang.d.x = ang.x - camera_ang.ang.x;
            camera_ang.d.y = ang.y - camera_ang.ang.y;
            camera_ang.ang.x = ang.x;
            camera_ang.ang.y = ang.y;
            camera_distance = nlLength(&camera_pos.vec, &camera_tgt.vec);
        }
        break;

    case 2:
        {
            NLvector v;

            CalcHomingVector(&camera_tgt);
            CalcHomingAngle(&camera_ang);

            nlTranslateV(&camera_tgt.vec);
            nlRotateAY(camera_ang.ang.y);
            nlRotateAX(camera_ang.ang.x);
            nlRotateAZ(camera_ang.ang.z);
            nlTranslate(0.0f, 0.0f, camera_distance);
            nlGetTranslate(&v);
            nlSubVector3op(&camera_pos.d, &v, &camera_pos.vec);
            camera_pos.vec = v;

            nlInvertMatrix(NULL);
            nlGetMatrix(&cam_matrix);
        }
        break;
    }
    nlPopMatrix(1);

    Cam_Pos = camera_pos.vec;
    Cam_Target = camera_tgt.vec;
    Cam_Angle.x = camera_ang.ang.x;
    Cam_Angle.y = camera_ang.ang.y;
    Cam_Angle.z = camera_ang.ang.z;

    nlMatrixMode(MATRIX_VIEW);
    nlLoadMatrix(&cam_matrix);
    nlMatrixMode(MATRIX_MODEL);
    nlMakeModelViewMatrix();

    SetNewClippingAngle(pro_ang);
}

/*
================
SetVRMode

Selects the view for execCamera. Changing views hides the sparks for one frame
================
*/
void SetVRMode(int vr_mode)
{
    if (VR_mode != vr_mode) {
        VR_mode = vr_mode;
        ResetSpark();
        vr_mode_changed = 1;
    }
}

/*
================
SetCameraMode

Mode 0 aims the camera by its angles and mode 1 points it at the target.
Mode 2 places the camera at the given distance and angles from the target.
Mode 4 takes the position and angles directly from Cam_Pos and Cam_Angle
================
*/
void SetCameraMode(int mode)
{
    camera_mode = mode;
}

/*
================
SetCameraPos

Flag 0 moves the camera to pos at once, stops it and resets the spring and inertia.
Flag 1 starts the camera towards pos from rest. Other values change the destination and keep its velocity
================
*/
void SetCameraPos(NLpoint3 *pos, int flag)
{
    if (flag) {
        if (flag == 1) {
            camera_pos.d = ZERO_POINT;
        }
        camera_pos.aim = *pos;
    } else {
        InitHomingVector(&camera_pos, pos);
    }
}

/*
================
SetCameraPosVelocity

Gives the camera a velocity in world units per frame. Inertia determines how much it keeps on the next step
================
*/
void SetCameraPosVelocity(NLvector *vec)
{
    camera_pos.d = *vec;
}

/*
================
SetCameraPosRatio

Sets how the camera follows its destination. A spring of 1 and inertia of 0 put it there in one step
================
*/
void SetCameraPosRatio(Float spring, Float inertia)
{
    camera_pos.s = spring;
    camera_pos.i = inertia;
}

/*
================
SetCameraTarget

Flag 0 moves the target to pos at once, stops it and resets the spring and inertia.
Flag 1 starts the target towards pos from rest. Other values change the destination and keep its velocity
================
*/
void SetCameraTarget(NLpoint3 *pos, int flag)
{
    if (flag) {
        if (flag == 1) {
            camera_tgt.d = ZERO_POINT;
        }
        camera_tgt.aim = *pos;
    } else {
        InitHomingVector(&camera_tgt, pos);
    }
}

/*
================
SetCameraTargetVelocity

Sets the target's velocity in world units per frame
================
*/
void SetCameraTargetVelocity(NLvector *vec)
{
    camera_tgt.d = *vec;
}

/*
================
SetCameraTargetRatio

Sets how quickly the view follows a moving target. Inertia carries part of the target's last step into the next one
================
*/
void SetCameraTargetRatio(Float spring, Float inertia)
{
    camera_tgt.s = spring;
    camera_tgt.i = inertia;
}

/*
================
SetCameraAngle

Flag 0 turns the camera at once and resets the spring and inertia, keeping the stored angular velocity.
Flag 1 starts the turn from rest. Other values change only the desired angles
================
*/
void SetCameraAngle(Angle x, Angle y, Angle z, int flag)
{
    camera_ang.aim.x = x;
    camera_ang.aim.y = y;
    camera_ang.aim.z = z;
    if (flag == 1) {
        camera_ang.d = ZERO_ANGLE;
    }
    if (!flag) {
        camera_ang.ang = camera_ang.aim;
        camera_ang.s = 1.0f;
        camera_ang.i = 0.0f;
    }
}

/*
================
SetCameraAngleVelocity

Sets how far the camera turns about each axis per frame. A full turn is 65536 units
================
*/
void SetCameraAngleVelocity(Angle x, Angle y, Angle z)
{
    camera_ang.d.x = x;
    camera_ang.d.y = y;
    camera_ang.d.z = z;
}

/*
================
SetCameraAngleRatio

The spring turns the camera towards the desired angles. Inertia carries part of the last turn into the next one
================
*/
void SetCameraAngleRatio(Float spring, Float inertia)
{
    camera_ang.s = spring;
    camera_ang.i = inertia;
}

/*
================
SetCameraDistance

Sets the distance between the camera and its target at once. Camera mode 1 measures it again each frame.
The flag is ignored
================
*/
void SetCameraDistance(Float distance, int flag)
{
    camera_distance = distance;
}

/*
================
AddCameraDistance

In camera mode 2 a positive amount backs the camera away from its target. The flag is ignored
================
*/
void AddCameraDistance(Float add, int flag)
{
    camera_distance += add;
}

/*
================
GetCameraDistance

Returns the stored distance to the target. In mode 1 this is the distance measured during the last frame
================
*/
Float GetCameraDistance(void)
{
    return camera_distance;
}

/*
================
SetCameraLookPtr

VR modes 5 and 6 follow pos for one frame, with the usual offset above it. Keep pos valid until execCamera runs
================
*/
void SetCameraLookPtr(NLpoint3 *pos)
{
    camera_lock_pos = pos;
}

/*
================
SetCameraLookAnglePtr

VR mode 6 uses these angles for one frame unless a rotation vector takes precedence.
Keep ang valid until execCamera runs
================
*/
void SetCameraLookAnglePtr(AngleR *ang)
{
    camera_lock_ang = ang;
}

/*
================
SetCameraLookRotVecPtr

VR mode 6 uses rotvec in place of the target's angles for one frame. Keep rotvec valid until execCamera runs
================
*/
void SetCameraLookRotVecPtr(RotateVector *rotvec)
{
    camera_lock_rotvec = rotvec;
}

/*
================
SetScreenRatio

Sets the aspect ratio for one frame. Call before each execCamera to keep a ratio other than 4:3
================
*/
void SetScreenRatio(Float ratio)
{
    screen_ratio = ratio;
}

/*
================
InitChangedCamera

Starts the new view at the taxi with the current camera angles and no motion.
noCamera is the taxi's index in Car_Data
================
*/
void InitChangedCamera(int noCamera)
{
    CAR_DATA *cd = &Car_Data[noCamera];
    NL_ANGLE tmp;

    InitHomingVector(&camera_tgt, &cd->pd.pos);
    InitHomingVector(&camera_pos, &cd->pd.pos);
    tmp.x = Cam_Angle.x;
    tmp.y = Cam_Angle.y;
    tmp.z = Cam_Angle.z;
    InitHomingAngle(&camera_ang, &tmp);

    ResetSpark();
    vr_mode_changed = 1;
}
