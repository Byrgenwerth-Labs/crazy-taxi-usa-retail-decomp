// nd_course_obj.c -- animated and placed course objects: fountains, river, car transporters, policemen, building patches and shadow volumes

#include "common.h"
#include "nlvect.h"

static void Put_Fountain(void);
static void Put_PoliceMan(void);

static int *Fountain_Obj[] = {
    (int *) 0x737, (int *) 0x738, (int *) 0x739, (int *) 0x73A, (int *) 0x73B, (int *) 0x73C, (int *) 0x73D,
    (int *) 0x73E, (int *) 0x73F, (int *) 0x740, (int *) 0x741, (int *) 0x742, (int *) 0x743, (int *) 0x744,
    (int *) 0x745, (int *) 0x746, (int *) 0x747, (int *) 0x748, (int *) 0x749, (int *) 0x74A, (int *) 0x74B,
    (int *) 0x74C, (int *) 0x74D, (int *) 0x74E, (int *) 0x74F, (int *) 0x750, (int *) 0x751, (int *) 0x752,
    (int *) 0x753, (int *) 0x754
};
int MAX_FOUNTAIN_OBJ = 30;
static int *Fountain_Obj_DC3[] = {
    (int *) 0x913, (int *) 0x914, (int *) 0x915, (int *) 0x916, (int *) 0x917, (int *) 0x918, (int *) 0x919,
    (int *) 0x91A, (int *) 0x91B, (int *) 0x91C, (int *) 0x91D, (int *) 0x91E, (int *) 0x91F, (int *) 0x920,
    (int *) 0x921, (int *) 0x922, (int *) 0x923, (int *) 0x924, (int *) 0x925, (int *) 0x926, (int *) 0x927,
    (int *) 0x928, (int *) 0x929, (int *) 0x92A, (int *) 0x92B, (int *) 0x92C, (int *) 0x92D, (int *) 0x92E,
    (int *) 0x92F, (int *) 0x930
};
int MAX_FOUNTAIN_OBJ_DC3 = 30;
static int *River_Obj_DC3[] = {
    (int *) 0x931, (int *) 0x932, (int *) 0x933, (int *) 0x934, (int *) 0x935, (int *) 0x936, (int *) 0x937,
    (int *) 0x938, (int *) 0x939, (int *) 0x93A, (int *) 0x93B, (int *) 0x93C, (int *) 0x93D, (int *) 0x93E,
    (int *) 0x93F, (int *) 0x940, (int *) 0x941, (int *) 0x942, (int *) 0x943, (int *) 0x944, (int *) 0x945,
    (int *) 0x946, (int *) 0x947, (int *) 0x948, (int *) 0x949, (int *) 0x94A, (int *) 0x94B, (int *) 0x94C,
    (int *) 0x94D, (int *) 0x94E
};
int MAX_RIVER_OBJ_DC3 = 30;
static TRANSPORTER Transporter_Data[] = {
    { { 3341.624f, 1522.45f, 1839.222f }, { 0.0f, 94.3089f } },
    { { 6914.002f, -1200.03f, 12298.88f }, { 0.0f, 90.0f } },
    { { 9751.791f, -1160.0f, 12564.26f }, { 0.0f, 106.7192f } },
    { { 14377.67f, -1200.05f, 11864.08f }, { 0.0f, 106.9595f } },
    { { 15461.98f, -1200.0f, 11151.59f }, { 0.0f, 132.1696f } },
    { { 15113.32f, -1200.0f, 3822.417f }, { 0.0f, 180.0f } },
    { { 6829.915f, -614.445f, -6169.78f }, { 4.4691f, -44.9199f } },
    { { -4340.19f, -648.0f, -9661.42f }, { 0.0f, 135.0f } },
    { { -3356.6f, -650.0f, -11258.7f }, { 0.0f, 180.0f } },
    { { -6266.28f, -650.0f, -11084.9f }, { 0.0f, 165.3324f } },
    { { -8098.38f, -650.0f, -10533.7f }, { 0.0f, 0.0f } },
    { { -13586.0f, -670.0f, -4453.3f }, { 0.0f, -45.0f } },
    { { -15244.9f, -690.0f, -1180.09f }, { 0.0f, 4.8128f } },
    { { -15198.5f, -641.449f, 474.7565f }, { -6.6463f, 0.0f } }
};
static int Num_Transpo_Data = 14;
static int Fountain_Flag;
static int River_Flag;
static int Fountain_Frame;
static int River_Frame;
static int Fountain_SE;
static int River_SE;
static int MvTbl_Min;
static int MvTbl_Max;
static int Transpo_WTime[30];
static int Transpo_Winker[30];

/*
================
CourseObj_Init

Resets the animations, sound states and blinker timers of the course objects, and selects the shadow volume range for the current course
================
*/
void CourseObj_Init(void)
{
    int i;

    Fountain_Frame = 0;
    Fountain_Flag = 0;
    Fountain_SE = 0;

    River_Frame = 0;
    River_Flag = 0;
    River_SE = 0;

    for (i = 0; i < 14; i++) {
        Transpo_WTime[i] = 0;
        Transpo_Winker[i] = 0;
    }

    if (CourseMode == COURSE_ID_COURSE4) {
        MvTbl_Min = 0;
        MvTbl_Max = 10;
    } else if (CourseMode == COURSE_ID_DC3) {
        MvTbl_Min = 10;
        MvTbl_Max = 19;
    }
}

/*
================
Put_Course_Obj_Dist

Draws the animated and placed course objects that belong to the current course
================
*/
void Put_Course_Obj_Dist(void)
{
    if (CourseMode != COURSE_ID_DCM) {
        Put_Fountain();
    }

    if (CourseMode == COURSE_ID_COURSE4) {
        Put_Transporter();
        Put_PoliceMan();
    }
}

static int *MvShadow_Table[] = {
    (int *) 0x75A, (int *) 0x75B, (int *) 0x75C, (int *) 0x75D, (int *) 0x75E, (int *) 0x75F, (int *) 0x760,
    (int *) 0x761, (int *) 0x762, (int *) 0x763, (int *) 0x94F, (int *) 0x950, (int *) 0x951, (int *) 0x952,
    (int *) 0x953, (int *) 0x954, (int *) 0x955, (int *) 0x956, (int *) 0x957
};
static int Num_Mv_Shadow = 19;

/*
================
Put_MvShadow

Draws the course's shadow volumes within range of the camera. Nothing calls it here
================
*/
static void Put_MvShadow(void)
{
    int i;

    nlObjPutMvSetClosingMode(-1);

    for (i = MvTbl_Min; i < MvTbl_Max; i++) {
        // BUG: on this console the table holds object numbers rather than pointers to Naomi object data
        if (nlLength((NLpoint3 *) (MvShadow_Table[i] + 2), &Cam_Pos) < 3000.0f) {
            nlObjPutMvClosedVolumeUseViewMatrix(MvShadow_Table[i]);
        }
    }
}

NLpoint3 obj_ANIME_FUNSUI_001_pos = { -14202.0f, -676.5f, -3602.0f };
NLpoint3 obj_ANIME_funsuiDC3B_01_pos = { -999.995f, 76.00552f, -5770.7803f };
NLpoint3 obj_river_ani01_pos = { 5599.755f, 1042.35f, 6521.01f };

/*
================
Put_Fountain

Draws the animated fountains and, on the Dreamcast course, the river when near the camera, and starts or stops their water sound with distance
================
*/
static void Put_Fountain(void)
{
    float distance;

    if (CourseMode == COURSE_ID_COURSE4) {
        distance = nlLength(&obj_ANIME_FUNSUI_001_pos, &Cam_Pos);
        if (distance < 3000.0f) {
            nlObjPutUseViewMatrix(Fountain_Obj[Fountain_Frame]);
            if (distance < 400.0f) {
                if (Fountain_SE == 0) {
                    Fountain_SE = 1;
                    Sound_Request(0x1000042, 0);
                }
            } else {
                if (Fountain_SE == 1) {
                    Fountain_SE = 0;
                    Sound_Request(0x2000042, 0);
                }
            }
        }

        Fountain_Flag = (Fountain_Flag + 1) % 2;
        if (Fountain_Flag == 1) {
            Fountain_Frame = (Fountain_Frame + 1) % 30;
        }
    } else if (CourseMode == COURSE_ID_DC3) {
        distance = nlLength(&obj_ANIME_funsuiDC3B_01_pos, &Cam_Pos);
        if (distance < 3000.0f) {
            nlObjPutUseViewMatrix(Fountain_Obj_DC3[Fountain_Frame]);
            nlPushMatrix(NULL);
            nlTranslate(300.0f, 0.0f, 0.0f);
            nlObjPutUseViewMatrix(Fountain_Obj_DC3[Fountain_Frame]);
            nlPopMatrix(1);
            if (distance < 400.0f) {
                if (Fountain_SE == 0) {
                    Fountain_SE = 1;
                    Sound_Request(0x1000042, 0);
                }
            } else {
                if (Fountain_SE == 1) {
                    Fountain_SE = 0;
                    Sound_Request(0x2000042, 0);
                }
            }
        }

        Fountain_Flag = (Fountain_Flag + 1) % 2;
        if (Fountain_Flag == 1) {
            Fountain_Frame = (Fountain_Frame + 1) % 30;
        }

        distance = nlLength(&obj_river_ani01_pos, &Cam_Pos);
        if (distance < 3000.0f) {
            nlObjPutUseViewMatrix(River_Obj_DC3[River_Frame]);
            nlPushMatrix(NULL);
            nlObjPutUseViewMatrix(River_Obj_DC3[River_Frame]);
            nlPopMatrix(1);
            if (distance < 400.0f) {
                if (River_SE == 0) {
                    River_SE = 1;
                    Sound_Request(0x1000042, 0);
                }
            } else {
                if (River_SE == 1) {
                    River_SE = 0;
                    Sound_Request(0x2000042, 0);
                }
            }
        }

        River_Flag = (River_Flag + 1) % 2;
        if (River_Flag == 1) {
            River_Frame = (River_Frame + 1) % 30;
        }
    }
}

/*
================
Put_Transporter

Draws the parked car transporters within range of the camera, switching to a simpler model further away and blinking their warning lights
================
*/
void Put_Transporter(void)
{
    int i;                                                  // our name
    float distance;                                         // our name

    for (i = 0; i < 14; i++) {
        distance = nlLength(&Transporter_Data[i].pos, &Cam_Pos);
        if (distance < 3000.0f) {
            nlPushUnitMatrix();
            nlTranslateV(&Transporter_Data[i].pos);
            nlRotateAY((Uint16) (Transporter_Data[i].ang.y * (65536.0f / 360.0f) + 0.5f));
            nlRotateAX((Uint16) (Transporter_Data[i].ang.x * (65536.0f / 360.0f) + 0.5f));
            if (distance > 500.0f) {
                nlObjPutUseViewMatrix((int *) 233);         // tranpo200.shp
                if (Transpo_Winker[i] == 1) {
                    nlObjPutUseViewMatrix((int *) 234);     // tranpo200_wON.shp
                }
            } else {
                nlObjPutUseViewMatrix((int *) 235);         // tranpo500.shp
                if (Transpo_Winker[i] == 1) {
                    nlObjPutUseViewMatrix((int *) 236);     // tranpo500_wON.shp
                }
            }
            nlPopMatrix(1);

            Transpo_WTime[i]++;
            if (Transpo_WTime[i] > 50) {
                Transpo_Winker[i] = (Transpo_Winker[i] + 1) % 2;
                Transpo_WTime[i] = 0;
            }
        }
    }
}

static const NLpoint3 Police_A_Pos = { -1484.2f, -648.0f, -7876.8f };
static const NLpoint3 Police_B_Pos = { -1545.8f, -648.0f, -7938.2f };
static Uint16 Police_A_Ang = 32768;
static Uint16 Police_B_Ang = 16384;
static int Police_Frame = 0;

/*
================
Put_PoliceMan

Draws the two animated policemen on the arcade course when the camera is in range
================
*/
static void Put_PoliceMan(void)
{
    if (nlLength((NLpoint3 *) &Police_A_Pos, &Cam_Pos) < 1500.0f) {
        nlPushUnitMatrix();
        nlTranslateV((NLvector *) &Police_A_Pos);
        nlTranslate(12.0f, 7.0f, -23.0f);
        nlRotateAY(0x8000);
        FcvPlay(gAnimList[273].pHead, 14, Police_Frame);    // FCV_PO_standing_5ira
        nlPopMatrix(1);

        nlPushUnitMatrix();
        nlTranslateV((NLvector *) &Police_B_Pos);
        nlTranslate(-285.0f, 0.0f, -118.0f);
        nlRotateAY(0x4000);
        FcvPlay(gAnimList[275].pHead, 15, Police_Frame);    // FCV_PO_tired
        nlPopMatrix(1);
    }

    Police_Frame = (Police_Frame + 1) % 10000;
}

static float Patch_Trans_Z[] = { -3827.0f, -3883.0f, -3939.0f };

/*
================
Put_Build_Patch

Draws four scaled signboard models on the Dreamcast course. guess: patches a building
================
*/
void Put_Build_Patch(void)
{
    int i;

    nlPushMatrix(NULL);
    nlTranslate(-3666.0f, 103.5f, -3888.0f);
    nlRotateAY(0xC000);
    nlRotateAX(0x4AAA);
    nlScale(25.0f, 25.0f, 25.0f);
    nlSetScaleFactor(25.0f);
    nlObjPutUseViewMatrix((int *) 1527);                    // OZ_kanban01_B.shp
    nlPopMatrix(1);

    for (i = 0; i < 3; i++) {
        nlPushMatrix(NULL);
        nlTranslate(-3845.01f, 118.6682f, Patch_Trans_Z[i]);
        nlRotateAY(0xC000);
        nlRotateAX(0xAAA);
        nlScale(7.0f, 3.5f, 3.5f);
        nlSetScaleFactor(7.0f);
        nlObjPutUseViewMatrix((int *) 1545);                // OZ_kanban10_B.shp
        nlPopMatrix(1);
    }
}
