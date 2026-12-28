// qtn.h -- quaternions
//
// The debug info has the lines and the variables of these functions, not their names: no copy of one stands in the program. The names are those
// of the same functions in later games of the studio.

#ifndef QTN_H
#define QTN_H

#include "maths.h"
#include "mathtrig.h"

/*
================
Qtn_Set

Sets a quaternion
================
*/
static inline void Qtn_Set(sQtn *q, float w, float x, float y, float z)
{
    q->w = w;
    q->x = x;
    q->y = y;
    q->z = z;
}

/*
================
Qtn_Mult
================
*/
static inline void Qtn_Mult(sQtn *q, sQtn *q1, sQtn *q2)
{
    q->w = q1->w * q2->w - q1->x * q2->x - q1->y * q2->y - q1->z * q2->z;
    q->x = q1->w * q2->x + q1->x * q2->w + q1->y * q2->z - q1->z * q2->y;
    q->y = q1->w * q2->y + q1->y * q2->w + q1->z * q2->x - q1->x * q2->z;
    q->z = q1->w * q2->z + q1->z * q2->w + q1->x * q2->y - q1->y * q2->x;
}

/*
================
Qtn_Dot

The dot product
================
*/
static inline float Qtn_Dot(sQtn *q1, sQtn *q2)
{
    return q1->x * q2->x + q1->y * q2->y + q1->z * q2->z + q1->w * q2->w;
}

/*
================
Qtn_RotPoint
================
*/
static inline void Qtn_RotPoint(sVec3 *res_p, sVec3 *p, sQtn *q)
{
    sQtn q3;

    q3.w = -(q->x * p->x) - q->y * p->y - q->z * p->z;
    q3.x = q->w * p->x + q->y * p->z - q->z * p->y;
    q3.y = q->w * p->y + q->z * p->x - q->x * p->z;
    q3.z = q->w * p->z + q->x * p->y - q->y * p->x;

    res_p->x = q3.x * q->w - q3.w * q->x - q3.y * q->z + q3.z * q->y;
    res_p->y = q3.y * q->w - q3.w * q->y - q3.z * q->x + q3.x * q->z;
    res_p->z = q3.z * q->w - q3.w * q->z - q3.x * q->y + q3.y * q->x;
}

/*
================
Qtn_FromMat

The quaternion of a matrix
================
*/
static inline void Qtn_FromMat(sQtn *q, sMat33 *mat_p)
{
    float tr, s;
    int i, j, k;
    register float (*mat)[3];
    register float *qtn;

    mat = (float (*)[3]) mat_p;

    // the trace of the matrix
    tr = mat[0][0] + mat[1][1] + mat[2][2];

    if (tr > 0.0f) {
        s = Math_Sqrt(tr + 1.0f);
        q->w = s * 0.5f;
        s = 0.5f / s;

        q->x = (mat[1][2] - mat[2][1]) * s;
        q->y = (mat[2][0] - mat[0][2]) * s;
        q->z = (mat[0][1] - mat[1][0]) * s;
    } else {
        // start from the largest element of the diagonal
        qtn = (float *) q;
        i = 0;

        if (mat[1][1] > mat[0][0]) {
            i = 1;
        }
        if (mat[2][2] > mat[i][i]) {
            i = 2;
        }

        j = gaQtnNxt[i];
        k = gaQtnNxt[j];

        s = Math_Sqrt(mat[i][i] - (mat[j][j] + mat[k][k]) + 1.0f);

        qtn[i + 1] = s * 0.5f;
        s = 0.5f / s;

        qtn[0] = (mat[j][k] - mat[k][j]) * s;
        qtn[j + 1] = (mat[i][j] + mat[j][i]) * s;
        qtn[k + 1] = (mat[i][k] + mat[k][i]) * s;
    }
}

/*
================
Qtn_ToMat

The matrix of a quaternion
================
*/
static inline void Qtn_ToMat(sMat33 *mat_p, sQtn *q)
{
    register float (*mat)[3];
    float x2, y2, z2;
    float xx, yy, zz;
    float wx, wy, wz;
    float xy, yz, xz;

    mat = (float (*)[3]) mat_p;

    x2 = q->x + q->x;
    y2 = q->y + q->y;
    z2 = q->z + q->z;

    xx = q->x * x2;
    yy = q->y * y2;
    zz = q->z * z2;
    wx = q->w * x2;
    wy = q->w * y2;
    wz = q->w * z2;
    xy = q->x * y2;
    yz = q->y * z2;
    xz = q->x * z2;

    mat[0][0] = 1.0f - (yy + zz);
    mat[1][1] = 1.0f - (xx + zz);
    mat[2][2] = 1.0f - (xx + yy);

    mat[0][1] = xy + wz;
    mat[1][0] = xy - wz;

    mat[0][2] = xz - wy;
    mat[2][0] = xz + wy;

    mat[1][2] = yz + wx;
    mat[2][1] = yz - wx;
}

/*
================
Qtn_Slerp

A quaternion between two, the shorter way round. t is 0 for q1 and 1 for q2
================
*/
static inline void Qtn_Slerp(sQtn *q, sQtn *q1, sQtn *q2, float t)
{
    sQtn q2near;
    double theta;
    float costheta;
    float sintheta;
    float alpha;
    float beta;

    costheta = Qtn_Dot(q1, q2);

    if (costheta < 0.0f) {
        costheta = -costheta;

        q2near.x = -q2->x;
        q2near.y = -q2->y;
        q2near.z = -q2->z;
        q2near.w = -q2->w;
    } else {
        q2near = *q2;
    }

    if (1.0f - costheta > 1e-05f) {
        theta = acos(costheta);
        sintheta = 1.0 / sin(theta);

        alpha = sintheta * sin((1.0f - t) * (float) theta);
        beta = sintheta * sin(t * (float) theta);
    } else {
        alpha = 1.0f - t;
        beta = t;
    }

    q->x = alpha * q1->x + beta * q2near.x;
    q->y = alpha * q1->y + beta * q2near.y;
    q->z = alpha * q1->z + beta * q2near.z;
    q->w = alpha * q1->w + beta * q2near.w;
}

#endif
