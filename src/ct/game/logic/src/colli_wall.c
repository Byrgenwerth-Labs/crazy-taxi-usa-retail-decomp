// colli_wall.c -- cars against the walls and poles of the course

#include "common.h"

// The lowest bit of each of a wall's two heights is a flag of its own. The names are ours
#define WALL_HAS_NO_BACK(pWall) (*(int *) &(pWall)->top & 1)    // it stops only what comes from the front
#define WALL_IS_WOOD(pWall) (*(int *) &(pWall)->bottom & 1)     // another noise, and no sparks

static int CheckWall(CW_Pack *pack, ColliWall *colliwall);
static int CheckWallPoint(CW_Pack *pack, ColliWall *colliwall);
static int CheckPole(CW_Pack *pack, ColliWall *colliwall);
static int CheckPoleLine(CW_Pack *pack, ColliWall *colliwall, NLpoint3 *point, Float r);
static void CalcVecMomentXZ(ColliObj *colliobj, PointXZ *p, PointXZ *n, int ID);

CWIndex **COLLI_GlidIndexIKENAITbl[] = {
    (CWIndex **) 0x33, (CWIndex **) 0x45, (CWIndex **) 0x39, (CWIndex **) 0x37, (CWIndex **) 0x43,
    (CWIndex **) 0x35, (CWIndex **) 0x2F, (CWIndex **) 0x2B, (CWIndex **) 0x3B, (CWIndex **) 0x2D,
    (CWIndex **) 0x31, (CWIndex **) 0x2B, (CWIndex **) 0x3F, (CWIndex **) 0x41, (CWIndex **) 0x3D
};
static int Colli_Data_W_Number[] = { 18, 27, 21, 20, 26, 19, 16, 14, 22, 15, 17, 14, 24, 25, 23 };
int Check_Value = 0;
int cw_check = 0;
int gm = 0;
int gm_tbl = 0;
static CWIndex **ColliIndex;
static Grid grid;
static NLpoint3 ColliWallBoxTbl[15][6];
static CWPole ColliPoleBoxTbl[15];

/*
================
InitColliWall

Chooses the walls and poles of the current course. For a small game num is its number, otherwise it isn't used.
The first call also works out the outlines of all cars.
================
*/
void InitColliWall(int num)
{
    static int flag_1st = 1;

    switch (CourseMode) {
    default:
    case COURSE_ID_COURSE4:
        ColliIndex = (CWIndex **) colli_lookup[4];
        grid = CollisionGrid[1];
        break;
    case COURSE_ID_DC3:
        ColliIndex = (CWIndex **) colli_lookup[11];
        grid = CollisionGridDC3[1];
        break;
    case COURSE_ID_DCM:
        ColliIndex = (CWIndex **) colli_lookup[((int *) COLLI_GlidIndexIKENAITbl)[num]];
        grid = CollisionGridDCM[Colli_Data_W_Number[num]];
        break;
    case -1:
        ColliIndex = (CWIndex **) colli_lookup[6];
        // BUG: the table has only 4 entries
        grid = CollisionGrid[28];
        break;
    }

    if (flag_1st) {
        int i;
        int j;

        for (i = 0; i < 15; i++) {
            // the box's corners at half its height
            for (j = 0; j < 4; j++) {
                nlGetAverageVector(&ColliObjBoxTbl[i].point[j], &ColliObjBoxTbl[i].point[j + 4], 0.5f, 0.5f, &ColliWallBoxTbl[i][j]);
                nlAddVector(&ColliWallBoxTbl[i][j], &ColliObjBoxTbl[i].o);
            }

            // for poles the car is as round at its ends as it is wide
            for (j = 0; j < 2; j++) {
                nlGetAverageVector(&ColliWallBoxTbl[i][j * 2], &ColliWallBoxTbl[i][j * 2 + 1], 0.5f, 0.5f, &ColliPoleBoxTbl[i].point[j]);
            }
            ColliPoleBoxTbl[i].r = ColliObjBoxTbl[i].wx;
            ColliPoleBoxTbl[i].point[0].z -= ColliPoleBoxTbl[i].r;
            ColliPoleBoxTbl[i].point[1].z += ColliPoleBoxTbl[i].r;
        }
        flag_1st = 0;
    }
}

/*
================
CheckColliWall

Pushes a circle of radius r out of the walls and poles
================
*/
void CheckColliWall(NLpoint3 *pos, Float r)
{
    CW_Pack pack;
    ColliWall **colliwall;
    PointXZ side_max_n;
    PointXZ side_min_b_n;
    PointXZ pint_min_n;
    Float side_max_t = -FLT_MAX;
    Float side_min_b_t = FLT_MAX;
    Float pint_min_t = FLT_MAX;
    int gx;
    int gz;
    int idx;
    int i;

    gx = nlFloor(pos->x / grid.width);
    gz = nlFloor(pos->z / grid.width);
    gx -= grid.min_x;
    gz -= grid.min_z;
    idx = gx + grid.width_x * gz;
    if (idx >= 0 && idx < grid.max_num && ColliIndex[idx]) {
        pack.pos = pos;
        pack.r = r;
        colliwall = ColliIndex[idx]->colli;
        for (i = ColliIndex[idx]->num; i; i--) {
            switch (CheckWall(&pack, *colliwall++)) {
            case 1:
                if (pack.t > r) {
                    if (pack.t < side_min_b_t) {
                        side_min_b_t = pack.t;
                        side_min_b_n = pack.normal;
                    }
                } else if (pack.t > side_max_t) {
                    side_max_t = pack.t;
                    side_max_n = pack.normal;
                }
                break;
            case 2:
                if (pack.t < pint_min_t) {
                    pint_min_t = pack.t;
                    pint_min_n = pack.normal;
                }
                break;
            }
        }

        if (side_max_t > 0.0f) {
            pos->x += side_max_n.x * side_max_t;
            pos->z += side_max_n.z * side_max_t;
        } else if (side_min_b_t < r + r) {
            pos->x += side_min_b_n.x * side_min_b_t;
            pos->z += side_min_b_n.z * side_min_b_t;
        } else if (pint_min_t < r) {
            pos->x += pint_min_n.x * pint_min_t;
            pos->z += pint_min_n.z * pint_min_t;
        }

        for (i = ColliIndex[idx]->num_pole; i; i--) {
            if (CheckPole(&pack, *colliwall++)) {
                pos->x += pack.normal.x * pack.t;
                pos->z += pack.normal.z * pack.t;
                break;
            }
        }
    }
}

/*
================
CheckColliWallBox

Pushes a car out of walls and poles, and changes its speed and turn. 1 when it touched something. Sparks fly only for the
player's car, which has ID 0.
================
*/
Bool CheckColliWallBox(ColliObj *colliobj, int ID, Float r)
{
    static ColliWall *collitbl[16];
    CW_Pack pack;
    ColliWall **colliwall;
    int idx;
    int colli_num;
    int bf_flag;
    int i;
    int j;
    int ret;

    i = nlFloor(colliobj->pos.x / grid.width);
    j = nlFloor(colliobj->pos.z / grid.width);
    i -= grid.min_x;
    j -= grid.min_z;
    idx = i + grid.width_x * j;
    if (idx < 0 || idx >= grid.max_num || !ColliIndex[idx]) {
        return 0;
    }

    ret = 0;
    pack.pos = &colliobj->pos;
    pack.r = r;

    // the walls near the car. As soon as it stands in front of one, those that it is behind don't count any more
    colliwall = ColliIndex[idx]->colli;
    bf_flag = 0;
    colli_num = 0;
    for (i = ColliIndex[idx]->num; i; i--) {
        if (CheckWall(&pack, *colliwall)) {
            if (pack.l < 0.0f && WALL_HAS_NO_BACK(*colliwall)) {
                colliwall++;
                continue;
            }
            if (bf_flag) {
                if (pack.l < 0.0f) {
                    colliwall++;
                    continue;
                }
            } else {
                if (pack.l >= 0.0f) {
                    bf_flag = 1;
                    colli_num = 0;
                }
            }
            collitbl[colli_num++] = *colliwall;
            if (colli_num >= 16) {
                break;
            }
        }
        colliwall++;
    }

    for (i = ColliIndex[idx]->num_pole; i; i--) {
        if (CheckPole(&pack, *colliwall)) {
            NLpoint3 point[2];
            RotateVector *rotv = colliobj->etc;

            nlPushUnitMatrix();
            nlTranslateV(&colliobj->pos);
            MultiRot4Vec(rotv);
            nlCalcPoint(&ColliPoleBoxTbl[ID].point[0], &point[0]);
            nlCalcPoint(&ColliPoleBoxTbl[ID].point[1], &point[1]);
            nlPopMatrix(1);

            if (CheckPoleLine(&pack, *colliwall, point, ColliPoleBoxTbl[ID].r)) {
                PointXZ p;

                colliobj->pos.x += pack.normal.x * pack.t;
                colliobj->pos.z += pack.normal.z * pack.t;
                p.x = (*colliwall)->point.x - colliobj->pos.x + pack.normal.x * (*colliwall)->c;
                p.z = (*colliwall)->point.z - colliobj->pos.z + pack.normal.z * (*colliwall)->c;
                CalcVecMomentXZ(colliobj, &p, &pack.normal, ID);
                if (ID == 0) {
                    NLpoint3 pos;

                    pos.x = p.x + colliobj->pos.x;
                    pos.y = colliobj->pos.y;
                    pos.z = p.z + colliobj->pos.z;

                    // the same place, a little above the car's floor
                    nlPushUnitMatrix();
                    nlTranslateV(&colliobj->pos);
                    MultiRot4Vec(rotv);
                    nlPushMatrix(NULL);
                    nlQuickInvertMatrix();
                    nlCalcPoint(&pos, &pos);
                    nlPopMatrix(1);
                    pos.y = 5.0f;
                    nlCalcPoint(&pos, &pos);
                    nlPopMatrix(1);
                    PutCollisionEffect(&pos, &colliobj->vec, WALL_IS_WOOD(*colliwall));
                }
                ret = 1;
                break;
            }
        }
        colliwall++;
    }

    if (colli_num) {
        ColliWall *colliptr;
        NLpoint3 point[4];
        RotateVector *rotv = colliobj->etc;
        PointXZ n;
        Float min_l = FLT_MAX;
        int num = 0;

        nlPushUnitMatrix();
        nlTranslateV(&colliobj->pos);
        MultiRot4Vec(rotv);
        for (i = 0; i < 4; i++) {
            nlCalcPoint(&ColliWallBoxTbl[ID][i], &point[i]);
        }
        nlPopMatrix(1);

        // the corner that is the farthest behind a wall
        for (i = 0; i < 4; i++) {
            pack.pos = &point[i];
            for (j = 0; j < colli_num; j++) {
                if (CheckWallPoint(&pack, collitbl[j])) {
                    if (pack.l < min_l && pack.l < 0.0f) {
                        min_l = pack.l;
                        n = pack.normal;
                        num = i;
                        colliptr = collitbl[j];
                    }
                }
            }
        }

        if (min_l < 0.0f) {
            PointXZ p;

            colliobj->pos.x -= n.x * min_l;
            colliobj->pos.z -= n.z * min_l;
            p.x = point[num].x - colliobj->pos.x;
            p.z = point[num].z - colliobj->pos.z;
            CalcVecMomentXZ(colliobj, &p, &n, ID);
            if (ID == 0) {
                NLpoint3 pos;

                pos.x = p.x + colliobj->pos.x;
                pos.y = colliobj->pos.y;
                pos.z = p.z + colliobj->pos.z;
                nlPushUnitMatrix();
                nlTranslateV(&colliobj->pos);
                MultiRot4Vec(rotv);
                nlPushMatrix(NULL);
                nlQuickInvertMatrix();
                nlCalcPoint(&pos, &pos);
                nlPopMatrix(1);
                pos.y = 5.0f;
                nlCalcPoint(&pos, &pos);
                nlPopMatrix(1);
                PutCollisionEffect(&pos, &colliobj->vec, WALL_IS_WOOD(colliptr));
            }
            return 1;
        }
    }
    return ret;
}

/*
================
CheckWall

1 when the circle of the pack touches the wall's side, and 2 when it touches the wall's first end. normal and t then tell
where to and how far it has to be pushed.
================
*/
static int CheckWall(CW_Pack *pack, ColliWall *colliwall)
{
    NLpoint3 *pos = pack->pos;
    Float f;
    Float t;

    if (pos->y > colliwall->top || pos->y < colliwall->bottom - pack->r) {
        return 0;
    }

    f = colliwall->normal.x * pos->x + colliwall->normal.z * pos->z + colliwall->c;
    t = (colliwall->point.x - pos->x) * colliwall->normal.z - (colliwall->point.z - pos->z) * colliwall->normal.x;
    if (f < pack->r && f > -pack->r) {
        pack->l = f;
        if (t < 0.0f) {
            if (t > -pack->r) {
                Float x = pos->x - colliwall->point.x;
                Float z = pos->z - colliwall->point.z;
                Float r = nlSqrt(x * x + z * z);

                if (r < pack->r) {
                    f = 1.0f / r;
                    pack->t = pack->r - r;
                    pack->normal.x = x * f;
                    pack->normal.z = z * f;
                    return 2;
                }
            }
        } else if (t < colliwall->length) {
            pack->normal = colliwall->normal;
            pack->t = pack->r - f;
            return 1;
        }
    }
    return 0;
}

/*
================
CheckWallPoint

1 when a point lies beside the wall; normal and l are the wall's direction and the distance, negative behind it
================
*/
static int CheckWallPoint(CW_Pack *pack, ColliWall *colliwall)
{
    NLpoint3 *pos = pack->pos;
    Float t;

    if (pos->y > colliwall->top || pos->y < colliwall->bottom - pack->r) {
        return 0;
    }

    t = (colliwall->point.x - pos->x) * colliwall->normal.z - (colliwall->point.z - pos->z) * colliwall->normal.x;
    if (t > 0.0f && t < colliwall->length) {
        pack->normal = colliwall->normal;
        pack->l = colliwall->normal.x * pos->x + colliwall->normal.z * pos->z + colliwall->c;
        return 1;
    }
    return 0;
}

/*
================
CheckPole

2 when the circle of the pack touches a pole; normal and t tell where to and how far it has to be pushed
================
*/
static int CheckPole(CW_Pack *pack, ColliWall *colliwall)
{
    NLpoint3 *pos = pack->pos;
    Float f;

    if (pos->y > colliwall->top || pos->y < colliwall->bottom - pack->r) {
        return 0;
    } else {
        Float x = pos->x - colliwall->point.x;
        Float z = pos->z - colliwall->point.z;
        Float r = nlSqrt(x * x + z * z);

        if (r < pack->r + colliwall->c) {
            f = 1.0f / r;
            pack->normal.x = x * f;
            pack->normal.z = z * f;
            pack->t = pack->r + colliwall->c - r;
            return 2;
        }
    }
    return 0;
}

/*
================
CheckPoleLine

Does a pole touch a car, which is taken for the line between two points with the radius r? 2 when the pole is at one
of the ends, 1 when it is at a side. normal and t tell where to and how far the car has to be pushed.
================
*/
static int CheckPoleLine(CW_Pack *pack, ColliWall *colliwall, NLpoint3 *point, Float r)
{
    Float length;
    Float t;
    Float inv_l;
    Float x;
    Float z;

    x = point[1].x - point[0].x;
    z = point[1].z - point[0].z;
    length = nlSqrt(x * x + z * z);
    inv_l = 1.0f / length;
    t = ((colliwall->point.x - point[0].x) * x + (colliwall->point.z - point[0].z) * z) * inv_l;

    if (t <= 0.0f) {
        x = point[0].x - colliwall->point.x;
        z = point[0].z - colliwall->point.z;
        goto end;                                           // from here on it is the same for both ends of the line
    } else if (t >= length) {
        x = point[1].x - colliwall->point.x;
        z = point[1].z - colliwall->point.z;
end:
        length = nlSqrt(x * x + z * z);
        inv_l = 1.0f / length;
        pack->t = colliwall->c + r - length;
        if (pack->t <= 0.0f) {
            return 0;
        }
        pack->normal.x = x * inv_l;
        pack->normal.z = z * inv_l;
        return 2;
    } else {
        x *= inv_l;
        z *= inv_l;

        // the distance from the car's middle line
        length = colliwall->point.z * x - colliwall->point.x * z + point[0].x * z - point[0].z * x;
        if (length < 0.0f) {
            if (length <= -colliwall->c - r) {
                return 0;
            }
            pack->t = colliwall->c + r + length;
            pack->normal.x = -z;
            pack->normal.z = x;
            return 1;
        }

        if (length >= colliwall->c + r) {
            return 0;
        }
        pack->t = colliwall->c + r - length;
        pack->normal.x = z;
        pack->normal.z = -x;
        return 1;
    }
}

/*
================
CalcVecMomentXZ

Changes the car's speed and turn when it runs into something at the place p, seen from its middle, whose surface has
the direction n
================
*/
static void CalcVecMomentXZ(ColliObj *colliobj, PointXZ *p, PointXZ *n, int ID)
{
    PointXZ v;
    RotateVector *rotv = colliobj->etc;
    Float t;
    NLpoint3 p1;    // unused in the original as well: the debug info lists it
    NLpoint3 p2;    // unused in the original as well: the debug info lists it

    v.x = colliobj->vec.x;
    v.z = colliobj->vec.z;
    t = v.x * n->x + v.z * n->z;
    if (t < 0.0f) {
        PointXZ vx;
        PointXZ vz;
        PointXZ vzn;

        t *= -1.0f - ColliObjDataTbl[ID].reflect * 0.2f;
        v.x = n->x * t;
        v.z = n->z * t;

        // the blow along the car, vz, and across, vx
        vz.x = rotv->vz.x;
        vz.z = rotv->vz.z;
        t = nlSqrt(vz.x * vz.x + vz.z * vz.z);
        if (t > 0.0f) {
            t = 1.0f / t;
            vz.x *= t;
            vz.z *= t;
            vzn = vz;
            t = v.x * vz.x + v.z * vz.z;
            vz.x *= t;
            vz.z *= t;
            vx.x = v.x - vz.x;
            vx.z = v.z - vz.z;
        } else {
            vz = v;
            vx.x = vx.z = 0.0f;
            vzn = *n;
        }

        t = p->x * vzn.x + p->z * vzn.z;
        t *= -t;
        t += p->x * p->x + p->z * p->z;
        t = nlSqrt(t);
        t *= ColliObjDataTbl[ID].rate / ColliObjDataTbl[ID].cr;
        rotv->moment.y += (p->z * vx.x - p->x * vx.z) * t * ColliObjDataTbl[ID].I;

        colliobj->vec.x += vz.x + vx.x * (1.0f - t);
        colliobj->vec.z += vz.z + vx.z * (1.0f - t);
    }
}

/*
================
PutColliWall

Showed a wall while the game was being made
================
*/
static void PutColliWall(ColliWall *colliwall)
{
}

/*
================
PutColliPole
================
*/
static void PutColliPole(ColliWall *colliwall)
{
}

/*
================
ViewColliWall

Shows the walls and poles around a place. Nothing is left to be seen of it: the functions that it calls are empty.
================
*/
void ViewColliWall(Float x, Float z)
{
    ColliWall **colliwall;
    int gx;
    int gz;
    int idx;
    int i;

    gx = nlFloor(x / grid.width);
    gz = nlFloor(z / grid.width);
    gx -= grid.min_x;
    gz -= grid.min_z;
    idx = gx + grid.width_x * gz;
    if (idx >= 0 && idx < grid.max_num && ColliIndex[idx]) {
        colliwall = ColliIndex[idx]->colli;
        for (i = ColliIndex[idx]->num; i; i--) {
            PutColliWall(*colliwall++);
        }
        for (i = ColliIndex[idx]->num_pole; i; i--) {
            PutColliPole(*colliwall++);
        }
    }
}
