// car.c -- how the ordinary cars move: tires, weight, steering, rolling over, and drawing them

#include "common.h"

const int CourseCarGroupTable[6][2] = {
    { 1, 9 },
    { 10, 1 },
    { 11, 1 },
    { 1, 7 },
    { 8, 2 },
    { 4, 3 }
};
static const int compactColorListTable[] = {
    1, 5, 11, 19, 23, 1, 5, 11, 19, 23, 1, 5, 11, 19, 23, 0, 2, 4, 8, 13, 16, 26, 31, 0, 2, 4, 8, 13, 16, 17, 21,
    22
};
static const int wagonColorListTable[] = {
    3, 5, 7, 10, 12, 16, 24, 29, 3, 5, 7, 10, 12, 16, 24, 29, 3, 5, 7, 1, 4, 9, 20, 25, 1, 4, 9, 20, 25, 14, 27,
    28
};
static const int sedanColorListTable[] = {
    0, 2, 4, 24, 29, 31, 0, 2, 4, 24, 29, 31, 0, 2, 4, 24, 29, 31, 1, 3, 20, 25, 26, 28, 1, 3, 20, 25, 7, 9, 14,
    18
};
static const int sedanBColorListTable[] = {
    7, 9, 10, 15, 16, 25, 27, 7, 9, 10, 15, 16, 25, 27, 7, 9, 10, 15, 16, 25, 27, 0, 2, 4, 28, 30, 0, 2, 8, 13, 24,
    29
};
static const int jeepColorListTable[] = {
    3, 20, 29, 31, 3, 20, 29, 31, 3, 20, 29, 31, 3, 20, 29, 31, 3, 20, 29, 31, 0, 5, 9, 12, 0, 5, 9, 12, 0, 5, 9,
    12
};
static const int picupColorListTable[] = {
    0, 5, 11, 21, 27, 31, 0, 5, 11, 21, 27, 31, 0, 5, 11, 21, 27, 31, 2, 8, 19, 23, 26, 30, 2, 8, 19, 23, 13, 18,
    24, 28
};
static const int boxColorListTable[] = {
    1, 4, 6, 10, 15, 18, 22, 30, 1, 4, 6, 10, 15, 18, 22, 30, 1, 4, 6, 10, 15, 18, 22, 30, 1, 4, 6, 10, 15, 18, 22,
    30
};
static const int sedanCColorListTable[] = {
    0, 1, 31, 0, 1, 31, 0, 1, 31, 0, 1, 31, 0, 1, 31, 0, 1, 31, 0, 1, 31, 2, 20, 27, 2, 20, 27, 2, 20, 27, 2, 20
};
const MODEL_ABILITY carTbl[] = {
    {
        { (int *) 0xE8, (int *) 0xE7 }, { (int *) 0xB9, NULL }, { NULL },
        { NULL, (int *) 0xBF, (int *) 0xBA, (int *) 0xBC, NULL, (int *) 0xE5, (int *) 0xE1, (int *) 0xE3 },
        { NULL, (int *) 0xC0, (int *) 0xBB, (int *) 0xBD, NULL, (int *) 0xE6, (int *) 0xE2, (int *) 0xE4 },
        { (int *) 0xBE, NULL, (int *) 0xBE },
        {
            { 0.0f, 3.2f, 14.9f },
            { 0.0f, 3.2f, -14.9f }
        }, 2000.0f, 28.0f, NULL, 2,
        "E_Taxi        "
    },
    {
        { (int *) 0x78, (int *) 0x77 }, { (int *) 0x79, NULL }, { NULL },
        { NULL, (int *) 0x7F, (int *) 0x7A, (int *) 0x7C, NULL, (int *) 0x85, (int *) 0x81, (int *) 0x83 },
        { NULL, (int *) 0x80, (int *) 0x7B, (int *) 0x7D, NULL, (int *) 0x86, (int *) 0x82, (int *) 0x84 },
        { (int *) 0x7E, NULL, (int *) 0x7E },
        {
            { 0.0f, 3.1f, 13.5f },
            { 0.0f, 3.1f, -13.5f }
        }, 1600.0f, 26.0f,
        compactColorListTable, 1, "P_Compact     "
    },
    {
        { (int *) 0xEE, (int *) 0xED }, { (int *) 0xEF, NULL }, { NULL },
        { NULL, (int *) 0xF5, (int *) 0xF0, (int *) 0xF2, NULL, (int *) 0xFB, (int *) 0xF7, (int *) 0xF9 },
        { NULL, (int *) 0xF6, (int *) 0xF1, (int *) 0xF3, NULL, (int *) 0xFC, (int *) 0xF8, (int *) 0xFA },
        { (int *) 0xF4, NULL, (int *) 0xF4 },
        {
            { 0.0f, 3.2f, 14.0f },
            { 0.0f, 3.2f, -14.0f }
        }, 1800.0f, 28.0f,
        wagonColorListTable, 7, "P_Wagon       "
    },
    {
        { (int *) 0xB8, (int *) 0xB7 }, { (int *) 0xB9, NULL }, { NULL },
        { NULL, (int *) 0xBF, (int *) 0xBA, (int *) 0xBC, NULL, (int *) 0xE5, (int *) 0xE1, (int *) 0xE3 },
        { NULL, (int *) 0xC0, (int *) 0xBB, (int *) 0xBD, NULL, (int *) 0xE6, (int *) 0xE2, (int *) 0xE4 },
        { (int *) 0xBE, NULL, (int *) 0xBE },
        {
            { 0.0f, 3.2f, 14.9f },
            { 0.0f, 3.2f, -14.9f }
        }, 2000.0f, 28.0f,
        sedanColorListTable, 2, "P_Sedan_A     "
    },
    {
        { (int *) 0xC2, (int *) 0xC1 }, { (int *) 0xC3, NULL }, { NULL },
        { NULL, (int *) 0xC9, (int *) 0xC4, (int *) 0xC6, NULL, (int *) 0xCF, (int *) 0xCB, (int *) 0xCD },
        { NULL, (int *) 0xCA, (int *) 0xC5, (int *) 0xC7, NULL, (int *) 0xD0, (int *) 0xCC, (int *) 0xCE },
        { (int *) 0xC8, NULL, (int *) 0xC8 },
        {
            { 0.0f, 3.4f, 15.9f },
            { 0.0f, 3.4f, -15.9f }
        }, 2000.0f, 28.0f,
        sedanBColorListTable, 3, "P_Sedan_B     "
    },
    {
        { (int *) 0x96, (int *) 0x95 }, { (int *) 0x98, NULL }, { (int *) 0x97, (int *) 0xA0 },
        { NULL, (int *) 0x9E, (int *) 0x99, (int *) 0x9B, NULL, (int *) 0xA5, (int *) 0xA1, (int *) 0xA3 },
        { NULL, (int *) 0x9F, (int *) 0x9A, (int *) 0x9C, NULL, (int *) 0xA6, (int *) 0xA2, (int *) 0xA4 },
        { (int *) 0x9D, NULL, (int *) 0x9D },
        {
            { 0.0f, 4.0f, 14.8f },
            { 0.0f, 4.0f, -14.8f }
        }, 2400.0f, 28.0f,
        jeepColorListTable, 6, "P_JEEP        "
    },
    {
        { (int *) 0xA8, (int *) 0xA7 }, { (int *) 0xA9, NULL }, { NULL },
        { NULL, (int *) 0xAF, (int *) 0xAA, (int *) 0xAC, NULL, (int *) 0xB5, (int *) 0xB1, (int *) 0xB3 },
        { NULL, (int *) 0xB0, (int *) 0xAB, (int *) 0xAD, NULL, (int *) 0xB6, (int *) 0xB2, (int *) 0xB4 },
        { (int *) 0xAE, NULL, (int *) 0xAE },
        {
            { 0.0f, 3.2f, 15.8f },
            { 0.0f, 3.2f, -15.8f }
        }, 2000.0f, 28.0f,
        picupColorListTable, 5, "P_Picup       "
    },
    {
        { (int *) 0x3B, (int *) 0x3A }, { (int *) 0x3C, NULL }, { NULL },
        { NULL, (int *) 0x42, (int *) 0x3D, (int *) 0x3F, NULL, (int *) 0x48, (int *) 0x44, (int *) 0x46 },
        { NULL, (int *) 0x43, (int *) 0x3E, (int *) 0x40, NULL, (int *) 0x49, (int *) 0x45, (int *) 0x47 },
        { (int *) 0x41, NULL, (int *) 0x41 },
        {
            { 0.0f, 3.6f, 14.8f },
            { 0.0f, 3.6f, -14.8f }
        }, 2500.0f, 30.0f,
        boxColorListTable, 8, "P_Box         "
    },
    {
        { (int *) 0xD2, (int *) 0xD1 }, { (int *) 0xD3, NULL }, { NULL },
        { NULL, (int *) 0xD9, (int *) 0xD4, (int *) 0xD6, NULL, (int *) 0xDF, (int *) 0xDB, (int *) 0xDD },
        { NULL, (int *) 0xDA, (int *) 0xD5, (int *) 0xD7, NULL, (int *) 0xE0, (int *) 0xDC, (int *) 0xDE },
        { (int *) 0xD8, NULL, (int *) 0xD8 },
        {
            { 0.0f, 3.4f, 21.9f },
            { 0.0f, 3.4f, -21.9f }
        }, 2200.0f, 32.0f,
        sedanCColorListTable, 4, "P_Sedan_C     "
    },
    {
        { (int *) 0x88, (int *) 0x87 }, { (int *) 0x89, NULL }, { NULL },
        { NULL, (int *) 0x8D, (int *) 0x8F, (int *) 0x8A, NULL, (int *) 0x93, (int *) 0x8F, (int *) 0x91 },
        { NULL, (int *) 0x8E, (int *) 0x90, (int *) 0x8B, NULL, (int *) 0x94, (int *) 0x90, (int *) 0x92 },
        { (int *) 0x8C, NULL, (int *) 0x8C },
        {
            { 0.0f, 4.0f, 20.0f },
            { 0.0f, 4.0f, -20.0f }
        }, 4000.0f, 32.0f, NULL, 9,
        "P_IceBox      "
    },
    {
        { (int *) 0x4B, (int *) 0x4A }, { (int *) 0x51, (int *) 0x51 }, { NULL },
        { NULL, (int *) 0x5A, (int *) 0x56, (int *) 0x58, NULL, (int *) 0x5A, (int *) 0x56, (int *) 0x58 },
        { NULL, (int *) 0x5B, (int *) 0x57, (int *) 0x59, NULL, (int *) 0x5B, (int *) 0x57, (int *) 0x59 },
        { (int *) 0x4E, NULL, (int *) 0x4E },
        {
            { 0.0f, 5.7f, 36.7f },
            { 0.0f, 5.7f, -36.7f }
        }, 8000.0f, 40.0f, NULL,
        12, "P_Bus         "
    },
    {
        { (int *) 0x63, (int *) 0x5C }, { (int *) 0x6A, (int *) 0x6A }, { NULL },
        { NULL, (int *) 0x66, (int *) 0x6B, (int *) 0x64, NULL, (int *) 0x5F, (int *) 0x6B, (int *) 0x5D },
        { NULL, (int *) 0x67, (int *) 0x6C, (int *) 0x65, NULL, (int *) 0x60, (int *) 0x6C, (int *) 0x5E },
        { (int *) 0x73, NULL, (int *) 0x74, NULL, (int *) 0x74, NULL },
        {
            { 0.0f, 6.3f, 30.0f },
            { 0.0f, 6.3f, -23.0f },
            { 0.0f, 6.3f, -37.0f }
        },
        10000.0f, 38.0f, NULL, 10, "P_Convoy      "
    },
    {
        { (int *) 0x68, (int *) 0x61 }, { (int *) 0x6E, (int *) 0x6E }, { NULL },
        { NULL, (int *) 0x75, (int *) 0x6F, (int *) 0x71, NULL, (int *) 0x75, (int *) 0x6F, (int *) 0x71 },
        { NULL, (int *) 0x76, (int *) 0x70, (int *) 0x72, NULL, (int *) 0x76, (int *) 0x70, (int *) 0x72 },
        { NULL, NULL, (int *) 0x74, NULL, (int *) 0x74, NULL },
        {
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 6.3f, 7.7f },
            { 0.0f, 6.3f, -7.7f }
        },
        10000.0f, 40.0f, NULL, 11, "P_Convoy_TLR  "
    },
    {
        { (int *) 0x69, (int *) 0x62 }, { (int *) 0x6D, (int *) 0x6D }, { NULL },
        { NULL, (int *) 0x75, (int *) 0x6F, (int *) 0x71, NULL, (int *) 0x75, (int *) 0x6F, (int *) 0x71 },
        { NULL, (int *) 0x76, (int *) 0x70, (int *) 0x72, NULL, (int *) 0x76, (int *) 0x70, (int *) 0x72 },
        { NULL, NULL, (int *) 0x74, NULL, (int *) 0x74, NULL },
        {
            { 0.0f, 0.0f, 0.0f },
            { 0.0f, 6.3f, 7.7f },
            { 0.0f, 6.3f, -7.7f }
        },
        10000.0f, 40.0f, NULL, 11, "P_Convoy_TLR2 "
    },
    {
        { (int *) 0x1E, (int *) 0x1E }, { (int *) 0xB9, NULL }, { NULL }, { NULL }, { NULL },
        { (int *) 0x1F, (int *) 0x20, (int *) 0x21, (int *) 0x22 },
        {
            { 6.93f, 3.0f, 14.35f },
            { 6.93f, 3.0f, -14.35f }
        }, 1000.0f, 28.0f,
        NULL, 0, "P_Mercury     "
    },
    {
        { NULL }, { (int *) 0x1, (int *) 0x1 }, { NULL }, { NULL }, { NULL }, { NULL }, { { 0.0f } }, 10000.0f,
        38.0f, NULL, 13, "P_Cable       "
    },
    {
        { (int *) 0x869, (int *) 0x869 }, { (int *) 0x866, (int *) 0x866 }, { NULL }, { NULL, (int *) 0x86C },
        { NULL }, { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f },
            { 0.0f, 20.8f, 86.2f }
        },
        10000.0f, 45.0f, NULL, 14, "P_RailRoad_A  "
    },
    {
        { (int *) 0x86A, (int *) 0x86A }, { (int *) 0x867, (int *) 0x867 }, { NULL }, { NULL }, { NULL },
        { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f }
        }, 10000.0f, 45.0f, NULL,
        14, "P_RailRoad_B  "
    },
    {
        { (int *) 0x86B, (int *) 0x86B }, { (int *) 0x868, (int *) 0x868 }, { NULL }, { NULL }, { NULL },
        { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f }
        }, 10000.0f, 45.0f, NULL,
        14, "P_RailRoad_C  "
    },
    {
        { (int *) 0x863, (int *) 0x863 }, { (int *) 0x866, (int *) 0x866 }, { NULL }, { NULL, (int *) 0x86C },
        { NULL, (int *) 0x86C }, { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f },
            { 6.8f, 12.65f, 80.2f }
        },
        10000.0f, 45.0f, NULL, 14, "P_Cable       "
    },
    {
        { (int *) 0x864, (int *) 0x864 }, { (int *) 0x867, (int *) 0x867 }, { NULL }, { NULL }, { NULL },
        { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f }
        }, 10000.0f, 45.0f, NULL,
        14, "P_Cable       "
    },
    {
        { (int *) 0x865, (int *) 0x865 }, { (int *) 0x868, (int *) 0x868 }, { NULL }, { NULL }, { NULL },
        { (int *) 0x86D, NULL, (int *) 0x86D },
        {
            { 0.0f, 5.0f, 45.0f },
            { 0.0f, 5.0f, -45.0f }
        }, 10000.0f, 45.0f, NULL,
        14, "P_Cable       "
    }
};
int *carBusPublicTable[] = { (int *) 0x52, (int *) 0x53, (int *) 0x54, (int *) 0x55 };
static const NLpoint3 carColorTable[32] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 0.95f, 0.87f },
    { 0.7f, 0.72f, 0.75f },
    { 0.6f, 0.6f, 0.6f },
    { 0.6f, 0.54f, 0.43f },
    { 1.0f, 0.0f, 0.0f },
    { 1.0f, 0.2f, 0.15f },
    { 0.5f, 0.0f, 0.1f },
    { 0.8f, 0.2f, 0.0f },
    { 0.4f, 0.16f, 0.0f },
    { 0.6f, 0.47f, 0.26f },
    { 0.03f, 0.5f, 0.16f },
    { 0.03f, 0.25f, 0.0f },
    { 0.2f, 0.55f, 0.45f },
    { 0.03f, 0.26f, 0.21f },
    { 0.3f, 0.35f, 0.05f },
    { 0.0f, 0.1f, 0.7f },
    { 0.51f, 0.73f, 0.82f },
    { 0.02f, 0.09f, 0.25f },
    { 0.34f, 0.3f, 0.7f },
    { 0.0f, 0.07f, 0.3f },
    { 0.16f, 0.0f, 0.3f },
    { 0.73f, 0.64f, 0.76f },
    { 0.0f, 0.65f, 0.76f },
    { 0.4f, 0.4f, 0.4f },
    { 0.2f, 0.0f, 0.0f },
    { 0.15f, 0.15f, 0.15f },
    { 0.03f, 0.06f, 0.13f },
    { 0.0f, 0.17f, 0.08f },
    { 0.12f, 0.12f, 0.0f },
    { 0.09f, 0.12f, 0.02f },
    { 0.06f, 0.04f, 0.0f }
};
static const int sndCrushTable[] = { 16777219, 16777221, 16777220, 16777220, 16777218, 16777217, 16777217 };
Uint CarEntryNum;
int CameraTargetNo;
NLpoint3 CameraTargetPt;
NLpoint3 SetPoint;
static Uint carEntryNum;
static CAR_ENTRY_BUF carEntryBuf[100];
static NLpoint3 carBodyPointTable[21][8];

/*
================
selectCar

Steps through the traffic car types with controller 2's up and down buttons, wrapping around at the ends.
================
*/
int selectCar(int no)
{
    no += ((TaxiSW[1].On & PDD_DGT_KD) ? 1 : 0) + ((TaxiSW[1].On & PDD_DGT_KU) ? -1 : 0);
    if (no < 0) {
        no = sizeof(carTbl) / sizeof(carTbl[0]) - 1;
    } else if (no >= sizeof(carTbl) / sizeof(carTbl[0])) {
        no = 0;
    }

    return no;
}

/*
================
getSteering

Computes the steering adjustment toward the car's target point and writes the target yaw angle to targetY.
================
*/
int getSteering(CAR *ev, int *targetY)
{
    NLpoint3 vt;
    int dr;

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    vt = ev->tp;
    nlSubVector(&vt, &ev->p);
    nlCalcVector(&vt, &vt);
    nlPopMatrix(1);
    *targetY = (Sint16) nlArcTan2(vt.x, vt.z);

    dr = *targetY * 0.6f;
    if (dr < -0x1400) {
        dr = -0x1400;
    } else if (dr > 0x1400) {
        dr = 0x1400;
    }
    dr = (dr - ev->steer) * 0.4f;
    if (dr < -0x40) {
        dr = -0x40;
    } else if (dr > 0x40) {
        dr = 0x40;
    }

    return dr;
}

/*
================
carSteering

Turns the car around its rear axle from its steering angle and speed, updates its rotation,
and adds forward acceleration to its velocity.
================
*/
void carSteering(CAR *ev)
{
    float d;
    float rr = 0.0f;
    int RR;
    NLvector vt;

    nlPushUnitMatrix();
    nlRotateAY(ev->r.y);
    nlRotateAX(ev->r.x);
    nlRotateAZ(ev->r.z);

    if (ev->steer != 0) {
        float wb = carTbl[ev->carNo].wheelBase;

        nlTranslate(0.0f, 0.0f, -wb);
        rr = wb / nlTan(ev->steer);
        d = nlSqrt(rr * rr + ev->speedV * ev->speedV);
        d = 1.0f / d;
        RR = nlArcTan2(ev->speedV * d, nlAbs(rr) * d);
        if (rr < 0.0f) {
            RR = -RR;
        }
        nlRotateAY(RR);
        nlTranslate(0.0f, 0.0f, wb);
    }

    getYXZrot(&ev->r);
    vt.x = vt.y = 0.0f;
    vt.z = ev->accel;
    nlCalcVector(&vt, &vt);
    nlPopMatrix(1);
    nlAddVector(&ev->v, &vt);
}

/*
================
carResistance

Applies braking, lateral tire grip, and drag to a traffic car's velocity,
with heavier drag and no tire grip while the car is flipped on its side or roof.
================
*/
void carResistance(CAR *ev)
{
    float d;
    float dx;
    NLvector vt;
    NLvector dv;

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->v, &vt);
    nlPopMatrix(1);

    dv = vt;
    dv.y = 0.0f;
    if ((d = nlScalor(&dv)) <= 0.0f) {
        return;
    }

    dv = F3_gZERO;
    if (!(ev->calcFlag & 0x20)) {
        if (d < 0.01f) {
            dv = vt;
            vt = F3_gZERO;
        } else if (ev->brake != 0.0f) {
            if (ev->brake < d) {
                nlScaleUnitVector(&dv, &vt, ev->brake);
            } else {
                dv = vt;
                vt = F3_gZERO;
            }
        }

        dx = nlAbs(vt.x);
        if (ev->weight < 5000.0f) {
            d = 0.5f;
        } else {
            d = 1.0f;
        }

        if (dx < d) {
            dv.x += vt.x * 0.9f;
        } else {
            dv.x += MIN(dx * 0.4f, 0.1f) * (vt.x > 0.0f ? 1.0f : (vt.x < 0.0f ? -1.0f : 0.0f));
        }

        d = 0.015f;
    } else {
        // BUG: misplaced parenthesis passes the comparison result to nlAbs instead of ev->momentRz
        if (nlAbs(ev->momentRz < 0.00000001f) && d < 0.4f) {
            dv = vt;
            vt = F3_gZERO;
        }
        d = 0.05f;
    }

    dv.x += vt.x * d;
    dv.z += vt.z * d;

    nlPushUnitMatrix();
    nlRotateAY(ev->r.y);
    nlRotateAX(ev->r.x);
    nlRotateAZ(ev->r.z);
    nlCalcVector(&dv, &dv);
    nlPopMatrix(1);
    nlSubVector(&ev->v, &dv);
}

/*
================
carMultiCollision

Samples the ground height and surface normal ahead of and behind the car by length,
averaging both when the front sample also hits.
================
*/
void carMultiCollision(CAR *ev, float length)
{
    ColliData *CD;
    NLvector vt;
    NLvector vt2;

    nlPushUnitMatrix();
    nlSetTranslate(&ev->p);
    nlRotateAY(ev->r.y);
    nlRotateAX(ev->r.x);
    nlRotateAZ(ev->r.z);
    vt = vt2 = F3_gZERO;
    vt.z = -length;
    vt2.z = length;
    nlCalcPoint(&vt, &vt);
    nlCalcPoint(&vt2, &vt2);
    nlPopMatrix(1);

    CD = GetCollision2D(&vt, 10.0f);
    if (CD->surface != COL_SFC_NONE) {
        ev->h = CD->normal;
        ev->groundY = CD->t;
    }

    CD = GetCollision2D(&vt2, 10.0f);
    if (CD->surface != COL_SFC_NONE) {
        nlGetAverageVector(&ev->h, &CD->normal, 0.5f, 0.5f, &ev->h);
        ev->groundY = (CD->t + ev->groundY) * 0.5f;
    }
}

/*
================
carColliReflection

Reflects the car's velocity along its ground normal with 0.3 restitution.
================
*/
void carColliReflection(CAR *ev)
{
    NLvector vt;

    nlPushUnitMatrix();
    vt.x = vt.z = 0.0f;
    vt.y = 1.0f;
    nlRotateV(&ev->h, &vt);
    nlCalcVector(&ev->v, &ev->v);
    ev->v.y = -(ev->v.y * 0.3f);
    nlUnitMatrix();
    nlRotateV(&vt, &ev->h);
    nlCalcVector(&ev->v, &ev->v);
    nlPopMatrix(1);
}

/*
================
carSideCrushInit

Builds the eight bounding-box corners of each traffic vehicle collision box
from ColliObjBoxSimpleTbl into carBodyPointTable.
================
*/
static void carSideCrushInit(void)
{
    int i;
    int j;
    float *boxTbl;
    NLpoint3 p;
    NLpoint3 *tp;

    for (i = 0; i < 15; i++) {
        boxTbl = ColliObjBoxSimpleTbl[i];
        tp = carBodyPointTable[i];
        for (j = 0; j < 2; j++) {
            p.y = boxTbl[1] * j;
            p.x = -boxTbl[0];
            p.z = boxTbl[3];
            *tp++ = p;
            p.x = boxTbl[0];
            *tp++ = p;
            p.z = boxTbl[2];
            *tp++ = p;
            p.x = -boxTbl[0];
            *tp++ = p;
        }
    }
}

/*
================
carSideCrush

Simulates a traffic car rolling onto its side or roof, lifting the body off the ground
from its lowest bounding-box corner and playing impact sounds as it bounces to rest.
================
*/
static void carSideCrush(CAR *ev)
{
    int i;
    int dr;
    int dr2;
    NLpoint3 vt;
    float ip;

    if (ev->roll.z < 0x3000) {
        i = 0;
    } else if (ev->roll.z < 0x4800) {
        i = 0x4000;
    } else if (ev->roll.z < 0xB800) {
        i = 0x8000;
    } else if (ev->roll.z < 0xD000) {
        i = 0xC000;
    } else {
        i = 0;
    }

    if (i == 0) {
        ev->calcFlag &= ~0x20;
    } else {
        ev->calcFlag |= 0x20;
    }

    dr = convergeRot(ev->roll.z, i, 1.0f);
    if (nlAbs(ev->momentRz) < 0.00001f && (dr < 0 ? -dr : dr) < 0x400) {
        ev->roll.z = i;
        ev->momentRz = 0.0f;
        if (i == 0) {
            ev->biasY = 0.0f;
            ev->calcFlag &= ~0x60;
        }
        return;
    } else {
        NLpoint3 *cp;

        ev->roll.z += (int) (ev->momentRz * (50.0f * (65536.0f / (2.0f * PI))) + 0.5f);
        dr2 = convergeRot(ev->roll.z, i, 1.0f);

        nlPushUnitMatrix();
        nlSetTranslate(&ev->p);
        nlRotateAZ(-ev->groundR.z);
        nlRotateAX(-ev->groundR.x);
        nlRotateAY(-ev->groundR.y);
        nlRotateAY(ev->r.y);
        nlRotateAX(ev->r.x);
        nlRotateAZ(ev->r.z);
        nlRotateAX(ev->roll.x);
        nlRotateAZ(ev->roll.z);

        cp = carBodyPointTable[carTbl[ev->carNo].colliID];
        ip = ev->groundY;
        for (i = 0; i < 8; i++) {
            nlCalcPoint(cp++, &vt);
            if (vt.y < ip) {
                ip = vt.y;
            }
        }

        ip = ev->groundY - ip;
        if (ip > 0.0f) {
            ev->biasY = ip;
            if ((dr2 > 0 ? 1 : (dr2 >= 0 ? 0 : -1)) != (dr > 0 ? 1 : (dr >= 0 ? 0 : -1))) {
                if (nlAbs(ev->momentRz) < 0.0001f) {
                    ev->momentRz = 0.0f;
                } else {
                    ev->momentRz *= 0.3f;
                    if (ev->colliobj.distance < 100.0f) {
                        i = ev->momentRz * 8000.0f;
                        if (i >= sizeof(sndCrushTable) / sizeof(sndCrushTable[0])) {
                            i = sizeof(sndCrushTable) / sizeof(sndCrushTable[0]) - 1;
                        }
                        Sound_Request(sndCrushTable[i], 1);
                    }
                }
            } else {
                if (dr < 0) {
                    ev->momentRz -= ev->weight * 0.00000001f;
                } else {
                    ev->momentRz += ev->weight * 0.00000001f;
                }
            }
        } else {
            ev->momentRz *= 0.98f;
        }
    }

    nlPopMatrix(1);
}

/*
================
carBalance

Aligns a traffic car's orientation to the ground slope or settles it in midair,
applies yaw spin, and tilts the body in roll and pitch from acceleration a.
================
*/
void carBalance(CAR *ev, NLvector *a)
{
    AngleR tgtR;
    NLvector n;
    NLvector at;

    nlPushUnitMatrix();
    nlRotateAZ(-ev->r.z);
    nlRotateAX(-ev->r.x);
    nlRotateAY(-ev->r.y);
    nlCalcVector(&ev->h, &n);
    nlCalcVector(a, &at);
    nlPopMatrix(1);

    tgtR.x = -nlArcTan2(n.z, n.y);
    tgtR.z = nlArcTan2(n.x, n.y);

    nlPushUnitMatrix();
    nlRotateAY(ev->r.y);
    nlRotateAX(ev->r.x);
    nlRotateAZ(ev->r.z);
    nlPushMatrix(NULL);
    nlRotateAX(-tgtR.x);
    nlRotateAZ(-tgtR.z);
    getYXZrot(&ev->groundR);
    nlPopMatrix(1);

    if (ev->touch) {
        nlPushMatrix(NULL);
        nlRotateAX(convergeRot(tgtR.x, 0, 0.35f));
        nlRotateAZ(convergeRot(tgtR.z, 0, 0.35f));
        getYXZrot(&ev->r);
        nlPopMatrix(1);
    } else {
        if (tgtR.x < 0x3000 || tgtR.x > 0xD000) {
            ev->r.x += 0x40;
        }
        ev->r.z += convergeRot(ev->r.z, ev->groundR.z, 0.2f);
    }
    nlPopMatrix(1);

    ev->r.y += (int) (ev->rotvec.moment.y * (8.0f * (65536.0f / (2.0f * PI))) + 0.5f);
    ev->rotvec.moment.y *= 0.95f;

    if (!(ev->calcFlag & 0x40)) {
        ev->roll.z += (int) (at.x * (0.1f * (65536.0f / (2.0f * PI))) + 0.5f);
        ev->roll.z += convergeRot(ev->roll.z, 0, 0.15f);
        if (ev->roll.z > 0x400 && ev->roll.z < 0x8000) {
            ev->roll.z = 0x400;
        } else if (ev->roll.z > 0x8000 && ev->roll.z < 0xFC00) {
            ev->roll.z = 0xFC00;
        }

        if (nlAbs(ev->momentRz) > 0.0015f) {
            ev->calcFlag |= 0x40;
        }
    } else {
        carSideCrush(ev);
    }

    ev->roll.x -= (int) (at.z * (0.02f * (65536.0f / (2.0f * PI))) + 0.5f);
    ev->roll.x += convergeRot(ev->roll.x, 0, 0.15f);
    if (ev->roll.x > 0x200 && ev->roll.x < 0x8000) {
        ev->roll.x = 0x200;
    } else if (ev->roll.x > 0x8000 && ev->roll.x < 0xFE00) {
        ev->roll.x = 0xFE00;
    }
}

/*
================
putCarModel

Draws a traffic car at detail level 0 (near) or 1 (far): its ground shadow,
body, optional bus ad or undercarriage, turn and brake lamps, and spinning tires.
================
*/
void putCarModel(CAR *ev, int level)
{
    MODEL_ABILITY *pCar = (MODEL_ABILITY *) &carTbl[ev->carNo];
    NLpoint3 *pp;
    int i;
    int j;

    nlPushMatrix(NULL);
    if (pCar->shadowNo[level]) {
        nlPushUnitMatrix();
        nlTranslate(ev->p.x, ev->groundY, ev->p.z);
        nlRotateAY(ev->groundR.y);
        nlRotateAX(ev->groundR.x);
        nlRotateAZ(ev->groundR.z);
        nlObjPutMvClosedVolumeUseViewMatrix(pCar->shadowNo[level]);
        nlPopMatrix(1);
    }

    nlTranslate(0.0f, ev->sus + ev->biasY, 0.0f);
    nlRotateAX(ev->roll.x);
    nlRotateAZ(ev->roll.z);

    Ps2_ObjPutClutUseViewMatrix(pCar->bodyNo[level], ev->colorNo);
    if (ev->publicModel) {
        nlObjPutUseViewMatrix((NLint *) ev->publicModel);
    }
    if (pCar->soleNo[level]) {
        nlObjPutUseViewMatrix(pCar->soleNo[level]);
    }

    if (pCar->lampL[1]) {
        i = j = 0;
        if (GlbCntr & 0x10) {
            if (ev->calcFlag & 0x2400) {
                i = 1;
            }
            if (ev->calcFlag & 0x4800) {
                j = 1;
            }
        }
        if (ev->brake > 0.01f) {
            i += 2;
            j += 2;
        }
        if (i) {
            nlObjPutUseViewMatrix(pCar->lampL[i + level * 4]);
        }
        if (j) {
            nlObjPutUseViewMatrix(pCar->lampR[j + level * 4]);
        }
    }

    if (level == 0 && pCar->tireNo[2]) {
        ev->tireR += ev->speedV * 0.2f;
        if (pCar->tireNo[0]) {
            pp = &pCar->tireBias[0];
            nlPushMatrix(NULL);
            nlTranslateV(pp);
            nlRotateRX(ev->tireR);
            nlObjPutUseViewMatrix(pCar->tireNo[0]);
            nlPopMatrix(1);
            if (pCar->tireNo[1]) {
                nlPushMatrix(NULL);
                nlTranslate(-pp->x, pp->y, pp->z);
                nlRotateRX(ev->tireR);
                nlObjPutUseViewMatrix(pCar->tireNo[1]);
                nlPopMatrix(1);
            }
        }

        pp = &pCar->tireBias[1];
        nlPushMatrix(NULL);
        nlTranslateV(pp);
        nlRotateRX(ev->tireR);
        nlObjPutUseViewMatrix(pCar->tireNo[2]);
        nlPopMatrix(1);
        if (pCar->tireNo[3]) {
            nlPushMatrix(NULL);
            nlTranslate(-pp->x, pp->y, pp->z);
            nlRotateRX(ev->tireR);
            nlObjPutUseViewMatrix(pCar->tireNo[3]);
            nlPopMatrix(1);
        }

        if (pCar->tireNo[4]) {
            pp = &pCar->tireBias[2];
            nlPushMatrix(NULL);
            nlTranslateV(pp);
            nlRotateRX(ev->tireR);
            nlObjPutUseViewMatrix(pCar->tireNo[4]);
            nlPopMatrix(1);
            if (pCar->tireNo[5]) {
                nlPushMatrix(NULL);
                nlTranslate(-pp->x, pp->y, pp->z);
                nlRotateRX(ev->tireR);
                nlObjPutUseViewMatrix(pCar->tireNo[5]);
                nlPopMatrix(1);
            }
        }
    }

    nlPopMatrix(1);
}

/*
================
putTrainModel

Draws a railroad or subway car at detail level 0 or 1, skipping hidden subway sections,
along with its shadow, headlight glare aimed toward the camera, and pivoting wheel trucks.
================
*/
void putTrainModel(CAR *ev, int level)
{
    MODEL_ABILITY *pCar = (MODEL_ABILITY *) &carTbl[ev->carNo];
    NLpoint3 *pp;
    NLpoint3 vt;
    NLpoint3 vt2;
    float scale;
    float d;
    int rz;

    if (ev->carNo == CAR_SUBWAY_A && !SubwayCamera) {
        return;
    }
    if ((playerEV.cd->gr_num == 56 || playerEV.cd->gr_num == 65)
            && ((ev->courseNo == 315 && ev->csTblPt > 250 && ev->csTblPt < 400)
                    || (ev->courseNo == 316 && ev->csTblPt > 450 && ev->csTblPt < 600))) {
        return;
    }

    nlPushMatrix(NULL);
    if (pCar->shadowNo[level]) {
        nlPushUnitMatrix();
        nlTranslate(ev->p.x, ev->groundY, ev->p.z);
        nlRotateAY(ev->groundR.y);
        nlRotateAX(ev->groundR.x);
        nlRotateAZ(ev->groundR.z);
        nlObjPutMvClosedVolumeUseViewMatrix(pCar->shadowNo[level]);
        nlPopMatrix(1);
    }

    nlTranslate(0.0f, ev->sus + ev->biasY, 0.0f);
    nlRotateAX(ev->roll.x);
    nlRotateAZ(ev->roll.z);
    nlObjPutUseViewMatrix(pCar->bodyNo[level]);

    if (pCar->lampL[1]) {
        NLpoint2 sp;    // unused in the original as well: the debug info lists it

        pp = &pCar->tireBias[2];
        vt = *pp;
        vt.x = 0.0f;
        nlCalcPoint(&vt, &vt);
        nlSubVector3op(&vt2, &Cam_Pos, &vt);
        nlUnitVector(&vt2);

        vt.x = vt.y = 0.0f;
        vt.z = 1.0f;
        nlCalcVector(&vt, &vt);
        d = nlInnerProduct(&vt, &vt2);
        if (d > 0.0f) {
            scale = d * d * 2.0f;
            rz = scale * 32768.0f;
        } else {
            scale = 0.0f;
            rz = 0;
        }

        d = 1.0f;
        if (!(nlRand() & 7)) {
            d = nlRandom();
            scale *= d * 0.2f + 0.8f;
            d = d * 0.5f + 0.5f;
        }
        if (!pCar->lampR[1]) {
            scale *= 1.5f;
        }

        nlPushMatrix(NULL);
        nlTranslateV(pp);
        nlRotateAZ(rz);
        if (ev->carNo == CAR_SUBWAY_A) {
            scale *= 0.6f;
        }
        if (ev->carNo == CAR_RAILROAD_A) {
            scale *= 0.7f;
        }
        nlScale(scale, scale, scale);
        if (scale > 1.0f) {
            nlSetScaleFactor(scale);
        }
        nlObjPutUseViewMatrixTrnsl(pCar->lampL[1], d);
        nlPopMatrix(1);

        if (pCar->lampR[1]) {
            nlPushMatrix(NULL);
            nlTranslate(-pp->x, pp->y, pp->z);
            nlRotateAZ(rz);
            nlScale(scale, scale, scale);
            if (scale > 1.0f) {
                nlSetScaleFactor(scale);
            }
            nlObjPutUseViewMatrixTrnsl(pCar->lampR[1], d);
            nlPopMatrix(1);
        }
    }

    if (pCar->tireNo[0]) {
        pp = &pCar->tireBias[0];
        nlPushMatrix(NULL);
        nlTranslateV(pp);
        nlRotateAY(ev->steer);
        nlObjPutUseViewMatrix(pCar->tireNo[0]);
        nlPopMatrix(1);
    }

    if (pCar->tireNo[2]) {
        pp = &pCar->tireBias[1];
        nlPushMatrix(NULL);
        nlTranslateV(pp);
        nlRotateAY(ev->roll.y);
        nlObjPutUseViewMatrix(pCar->tireNo[2]);
        nlPopMatrix(1);
    }

    nlPopMatrix(1);
}

/*
================
carEntry

Adds a traffic car to the list of vehicles to draw this frame, up to the buffer limit of 100.
================
*/
void carEntry(CAR *cEv)
{
    if (carEntryNum < 100) {
        carEntryBuf[carEntryNum++].carEv = cEv;
    }
}

/*
================
entryCarPut

When init is 0, resets the draw list, camera target, course occupancy table, and box corners.
Otherwise updates course occupancy for entered vehicles, draws those in view at high or low detail,
and clears the list unless replay playback is stopped.
================
*/
void entryCarPut(int init)
{
    int i;
    CAR *ev;
    NLpoint3 vt;
    int level;
    int csNo;
    int tblPt;

    if (init == 0) {
        carEntryNum = 0;
        CarEntryNum = 0;
        for (i = 0; i < 100; i++) {
            carEntryBuf[i].carEv = NULL;
        }

        CameraTargetNo = 0;
        CameraTargetPt = F3_gZERO;
        SetPoint.x = 0.0f;
        SetPoint.y = 20.0f;
        SetPoint.z = -100.0f;

        courseStatusInit(STATUS_INIT);
        carSideCrushInit();
        return;
    }

    courseStatusInit(STATUS_CLEAR);

    for (i = 0; i < carEntryNum; i++) {
        ev = carEntryBuf[i].carEv;
        if (!(ev->calcFlag & 0x10)) {
            courseStatusEntry(ev->courseNo, ev->csTblPt);
            if (ev->carNo >= 10) {
                csNo = ev->courseNo;
                tblPt = ev->csTblPt - 1;
                getCoursePointMove(&csNo, &tblPt, CS_CHAIN_1);
                courseStatusEntry(csNo, tblPt);
            }
        }

        nlProjectScreen3D(&ev->p, &vt);
        if (CheckClippingProject3D(&vt, ev->colliR) && vt.z > -1800.0f) {
            ev->calcFlag |= 0x10000;
            level = 1;
            if (vt.z > -400.0f && nlAbs(vt.x) < 400.0f) {
                level = 0;
            }
            if (pro_ang < 40.0f) {
                level = 0;
            }

            nlPushMatrix(NULL);
            nlTranslateV(&ev->p);
            nlRotateAY(ev->r.y);
            nlRotateAX(ev->r.x);
            nlRotateAZ(ev->r.z);
            if (ev->carNo < 16) {
                putCarModel(ev, level);
            } else {
                putTrainModel(ev, level);
            }
            nlPopMatrix(1);
        } else {
            ev->calcFlag &= ~0x10000;
        }
    }

    if (replay(REPLAY_MODE) != REPLAY_PLAY_STOP) {
        carEntryNum = 0;
    }
}
