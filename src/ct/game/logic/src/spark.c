// spark.c -- the sparks that fly when a car scrapes along something

#include "common.h"

static Uint32 argb_tbl[30] = {
    0xF0800000, 0xF0801000, 0xF0802000, 0xF0A03000, 0xF0C04000, 0xF0E05000, 0xF0E06000, 0xF0E07000, 0xF0E08008,
    0xF0E09010, 0xF0E0A018, 0xF0E0B020, 0xF0E0C028, 0xF0E0C030, 0xF0E0C038, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040,
    0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040, 0xF0E0C040,
    0xF0E0C040, 0xF0E0C040, 0xF0E0C040
};
static Line line[91];
static Spark spark[90];
static int line_num;
static int topline;
static int endline;
int pingpong;
static int spark_reset;

/*
================
InitSpark

Puts out all sparks.
================
*/
void InitSpark(void)
{
    int i;

    for (i = 0; i < 90; i++) {
        spark[i].num = -1;
    }

    line_num = topline = endline = pingpong = spark_reset = 0;

    nlLineBlendFunc(1, 4);
    nlLineSetThickness(2.0f);
    nlLineSetDiv(128.0f);
}

/*
================
ExecSpark

Moves all sparks by one frame and draws each as a line from its last place to the new one. They fall, and bounce off the course.
================
*/
void ExecSpark(void)
{
    Spark *ptr;
    int num;
    int i;

    if (line_num <= 0) {
        return;
    }

    nlPushUnitMatrix();
    nlMultiViewMatrix();

    // the sparks are a ring: the oldest is topline, the next free one endline
    for (num = topline, ptr = &spark[num], i = line_num; i; i--) {
        if (--ptr->num < 0) {
            line_num--;
            if (++topline >= 90) {
                topline = 0;
            }
        } else {
            ColliData *collidata;

            collidata = GetCollisionFirst(&ptr->pos, &ptr->vec, 0.0f);
            if (collidata->surface == COL_SFC_NONE) {
                nlAddVector(&ptr->pos, &ptr->vec);
            } else {
                NLvector v;

                nlScaleVector(&v, &ptr->vec, collidata->t);
                nlAddVector(&ptr->pos, &v);
                nlScaleVector(&v, &collidata->normal, nlInnerProduct(&ptr->vec, &collidata->normal) * -1.8f);
                nlAddVector(&ptr->vec, &v);
            }

            line[num].pos[pingpong] = ptr->pos;
            ptr->vec.y -= 0.1366666f;
            nlScaleVector(&ptr->vec, &ptr->vec, 0.95f);
            line[num].argb = argb_tbl[ptr->num];
        }

        ptr++;
        if (++num >= 90) {
            num = 0;
            ptr = spark;
        }
    }

    nlPopMatrix(1);

    // line[90] only ends the list, as a line with the number 0 does
    if (line_num > 0) {
        if (!spark_reset) {
            nlLineBlendFunc(1, 4);
            nlLineSetThickness(2.0f);
            nlLineSetDiv(128.0f);

            if (line_num == 90) {
                line[90].num = 0;
                nlMultiLineTrnsl((NLuint32 *) line);
            } else {
                line[endline].num = 0;
                if (endline < topline) {
                    line[90].num = 0;
                    nlMultiLineTrnsl((NLuint32 *) line);
                }
                nlMultiLineTrnsl((NLuint32 *) &line[topline]);
            }
        }
    } else {
        line_num = topline = endline = 0;
    }

    pingpong ^= 1;
    spark_reset = 0;
}

/*
================
SetSpark

num new sparks fly off from pos, more or less in the direction of vec, but none if vec is short. When there are too many, half as many come, and the
oldest go.
================
*/
void SetSpark(NLpoint3 *pos, NLvector *vec, int num)
{
    NLpoint3 tmp;
    Float l;
    int i;

    i = 90 - line_num;
    l = nlScalor(vec) * 0.5f;
    if (l < 0.2f) {
        return;
    }

    if (i < num) {
        num = (num + 1) >> 1;
    }
    if (i < num) {
        line_num = 90;
        topline += num - i;
        if (topline >= 90) {
            topline -= 90;
        }
    } else {
        line_num += num;
    }

    nlPushUnitMatrix();
    nlMultiViewMatrix();

    for (i = num; i; i--) {
        spark[endline].pos = *pos;
        spark[endline].vec.x = vec->x + (nlRandom() - 0.5f) * l;
        spark[endline].vec.y = vec->y + (nlRandom() - 0.5f) * l;
        spark[endline].vec.z = vec->z + (nlRandom() - 0.5f) * l;
        spark[endline].num = 30;

        tmp = *pos;
        line[endline].num = 1;
        line[endline].pos[0] = line[endline].pos[1] = tmp;
        if (++endline >= 90) {
            endline = 0;
        }
    }

    nlPopMatrix(1);
}

/*
================
ResetSpark

Lets the next ExecSpark leave out the drawing.
================
*/
void ResetSpark(void)
{
    spark_reset = 1;
}
