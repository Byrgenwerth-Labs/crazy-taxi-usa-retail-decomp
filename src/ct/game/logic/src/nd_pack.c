// nd_pack.c -- small helpers of the arcade version: angles and ways to a target, a text search, a choice with the gear buttons

#include "common.h"

// BUG: mloop.c defines it as numbers of 16 bits, `unsigned short ad[256]`, not as addresses. Set_AD reads from wherever two of them together point to
extern Uint16 *ad[];

Uint8 nd_ADBuf[8];
int skip[256];

/*
================
Set_AD

Prints the eight analog inputs of the arcade board. Nothing calls it here.
================
*/
void Set_AD(void)
{
    nd_ADBuf[0] = *ad[0];
    nd_ADBuf[1] = *ad[1];
    nd_ADBuf[2] = *ad[2];
    nd_ADBuf[3] = *ad[3];
    nd_ADBuf[4] = *ad[4];
    nd_ADBuf[5] = *ad[5];
    nd_ADBuf[6] = *ad[6];
    nd_ADBuf[7] = *ad[7];

    nlLocate(55, 52);
    nlPrintf("AD %d %d %d %d\n", nd_ADBuf[0], nd_ADBuf[1], nd_ADBuf[2], nd_ADBuf[3]);
    nlLocate(55, 53);
    nlPrintf("AD %d %d %d %d\n", nd_ADBuf[4], nd_ADBuf[5], nd_ADBuf[6], nd_ADBuf[7]);
}

/*
================
AngleR_Set
================
*/
AngleR AngleR_Set(Uint16 x, Uint16 y, Uint16 z)
{
    AngleR vecResult;

    vecResult.x = x;
    vecResult.y = y;
    vecResult.z = z;
    return vecResult;
}

/*
================
general_spline_point

A point on the curve through four points: t is -1 at pos[0], 0 at pos[1], 1 at pos[2] and 2 at pos[3].
================
*/
NLpoint3 general_spline_point(NLpoint3 *pos, Float t)
{
    Float B1;
    Float B2;
    Float B3;
    Float B4;
    NLpoint3 Result;

    B1 = -t * ((t - 2.0f) * (t - 1.0f) / 6.0f);
    B2 = (t + 1.0f) * ((t - 2.0f) * (t - 1.0f) / 2.0f);
    B3 = (t + 1.0f) * (0.5f * -t) * (t - 2.0f);
    B4 = (t + 1.0f) * ((t - 1.0f) * t / 6.0f);

    Result.x = B1 * pos[0].x + B2 * pos[1].x + B3 * pos[2].x + B4 * pos[3].x;
    Result.y = B1 * pos[0].y + B2 * pos[1].y + B3 * pos[2].y + B4 * pos[3].y;
    Result.z = B1 * pos[0].z + B2 * pos[1].z + B3 * pos[2].z + B4 * pos[3].z;
    return Result;
}

/*
================
Current_to_Target_angleY

The angle around the y axis under which target_pos lies from current_pos. When target_pos is 0 in x and z, it counts as not set, and the result is 0.
================
*/
Uint16 Current_to_Target_angleY(NLpoint3 target_pos, NLpoint3 current_pos)
{
    Float X;
    Float Z;

    X = target_pos.x - current_pos.x;
    Z = target_pos.z - current_pos.z;
    if (target_pos.x == 0.0f && target_pos.z == 0.0f) {
        X = Z = 0.0f;
    }
    return nlArcTan2(X, Z);
}

/*
================
Current_to_Target_angleX

How far one has to look up or down from current_pos to see target_pos.
================
*/
Uint16 Current_to_Target_angleX(NLpoint3 target_pos, NLpoint3 current_pos)
{
    NLpoint3 vec;

    nlSubVector3op(&vec, &target_pos, &current_pos);
    nlUnitVector(&vec);
    return -nlArcTan2(vec.y, nlAbsSqrt(vec.x * vec.x + vec.z * vec.z));
}

/*
================
HomingPos1

Moves pos towards target_pos by the part pos_ratio of the way.
================
*/
void HomingPos1(Float pos_ratio, NLpoint3 target_pos, NLpoint3 *pos)
{
    static NLpoint3 pos1;
    static NLpoint3 pos3;

    nlSubVector3op(&pos1, &target_pos, pos);
    nlScaleUnitVector(&pos3, &pos1, pos_ratio);
    nlAddVector(pos, &pos3);
}

/*
================
HomingPosX

Moves *x towards target_x by the part pos_ratio of the way.
================
*/
void HomingPosX(Float pos_ratio, Float target_x, Float *x)
{
    Float pos1;

    pos1 = target_x - *x;
    pos1 *= pos_ratio;
    *x += pos1;
}

/*
================
HomingPosXY

As HomingPosX, for two values.
================
*/
void HomingPosXY(Float pos_ratio, Float target_x, Float *x, Float target_y, Float *y)
{
    Float pos1;

    pos1 = target_x - *x;
    *x += pos1 * pos_ratio;
    pos1 = target_y - *y;
    *y += pos1 * pos_ratio;
}

/*
================
table

Prepares `skip` for a search for key: for each character how far the search may move on when it stands at the end of the compared part of the text.
================
*/
void table(char *key)
{
    int k;
    int n;

    n = strlen(key);
    for (k = 0; k < 256; k++) {
        skip[k] = n;
    }
    for (k = 0; k < n - 1; k++) {
        skip[key[k]] = n - 1 - k;
    }
}

/*
================
search

Whether key stands somewhere in text; table(key) must have been called before. It is the method of Boyer, Moore and Horspool.
================
*/
int search(char *text, char *key)
{
    int m;
    int n;
    char *p;

    m = strlen(text);
    n = strlen(key);
    p = text + n - 1;
    while (p < text + m) {
        if (*p == key[n - 1] && strncmp(p - n + 1, key, n) == 0) {
            return 1;
        }
        p += skip[*p];
    }
    return 0;
}

/*
================
Reflection

The vector v, thrown back by a surface with this normal.
================
*/
NLvector Reflection(NLvector normal, NLvector v)
{
    NLvector vec;
    NLvector vec1;
    NLfloat dot;                                            // our name

    dot = nlInnerProduct(&normal, &v);
    nlScaleUnitVector(&vec, &normal, dot * -2.0f);
    nlAddVector3op(&vec1, &vec, &v);
    return vec1;
}

/*
================
General_Key_Control

Chooses one of `total` things with the two gear buttons, round and round. *current moves on when a button goes down, and again each time that it has
been held for more than wait_time frames.
================
*/
void General_Key_Control(int *counter, int *flag, int *current, int total, int wait_time)
{
    if (TaxiSW[0].RGear_New) {
        if (*flag == 0) {
            *current = (*current + 1) % total;
        }
        if (++*counter > wait_time) {
            *flag = 0;
        } else {
            *flag = 1;
        }
    } else if (TaxiSW[0].DGear_New) {
        if (*flag == 0) {
            if (*current == 0) {
                *current = total - 1;
            } else {
                *current = (*current - 1) % total;
            }
        }
        if (++*counter > wait_time) {
            *flag = 0;
        } else {
            *flag = 1;
        }
    } else if (!TaxiSW[0].RGear_New && !TaxiSW[0].Land_New && !TaxiSW[0].View_New) {
        *counter = 0;
        *flag = 0;
    }
}
