// collision.c -- the ground of the course: moving along it, its height, and the areas that the course is divided into

#include "colli_index.h"
#include "nlvect.h"

static int CheckCollision(NLpoint3 *pos, NLvector *vec, ColPack *hit_col, Float r);
static int CheckPolygon(VecPack *vecpack, Colli *colli, ColPack *hit_col);
static int CheckPolygon2D(NLpoint3 *pos, Colli *colli, Float *y);
static void MakeIndexList(NLpoint3 *pos, NLvector *vec);

ColliIndex **COLLI_GlidIndexTbl[] = {
    (ColliIndex **) 0x17, (ColliIndex **) 0x29, (ColliIndex **) 0x1D, (ColliIndex **) 0x1B, (ColliIndex **) 0x27,
    (ColliIndex **) 0x19, (ColliIndex **) 0x13, (ColliIndex **) 0xF, (ColliIndex **) 0x1F, (ColliIndex **) 0x11,
    (ColliIndex **) 0x15, (ColliIndex **) 0xF, (ColliIndex **) 0x23, (ColliIndex **) 0x25, (ColliIndex **) 0x21
};
static int Colli_Data_Number[] = { 4, 13, 7, 6, 12, 5, 2, 0, 8, 1, 3, 0, 10, 11, 9 };
int CValue = 0;
static ColliIndex *index_g_list[10];
static Float index_f_list[10];
static ColliIndex **CollisionIndex;
static Grid grid;

/*
================
InitCollision

Selects the collision index table, grid bounds and walls for the current course mode.
================
*/
void InitCollision(int num)
{
    switch (CourseMode) {
    case COURSE_ID_COURSE4:
    default:
        CollisionIndex = (ColliIndex **) colli_lookup[1];
        grid = CollisionGrid[0];
        InitColliWall(0);
        break;
    case COURSE_ID_DC3:
        CollisionIndex = (ColliIndex **) colli_lookup[8];
        grid = CollisionGridDC3[0];
        InitColliWall(1);
        break;
    case COURSE_ID_DCM:
        CollisionIndex = (ColliIndex **) colli_lookup[((int *) COLLI_GlidIndexTbl)[MiniGame_No]];
        grid = CollisionGridDCM[Colli_Data_Number[MiniGame_No]];
        InitColliWall(MiniGame_No);
        CValue = num;
        break;
    }
}

/*
================
GetCollision

Moves something of radius r from p along v, and lets it bounce off the ground and whatever else it meets, as often as it
has to. p and v get the place and the way to go on. The result has the first and the last contact, and in flag a bit for
each kind of surface that was touched.
================
*/
ColliPack *GetCollision(NLpoint3 *p, NLvector *v, Float reflect, Float r)
{
    static ColliPack colli_pack;
    Colli *colli;
    ColPack col_pack;
    Uint32 flag;
    NLpoint3 pos;
    NLvector vec;
    Float now_t;
    Float t;
    Float ip;
    int num;

    vec = *v;
    pos = *p;
    col_pack.t = now_t = 1.0f;
    flag = 0;
    for (num = 0;; num++) {
        if (CheckCollision(&pos, &vec, &col_pack, r)) {
            t = col_pack.t;
            colli = col_pack.colli;
            pos.x += vec.x * t;
            pos.y += vec.y * t;
            pos.z += vec.z * t;

            ip = -col_pack.ip * (1.0f + reflect * CollisionType[col_pack.colli->surface].reflect);
            if (ip != 0.0f && ip < 0.0001f) {
                ip = 0.0001f;
            }
            vec.x += ip * colli->normal.x;
            vec.y += ip * colli->normal.y;
            vec.z += ip * colli->normal.z;

            if (num == 0) {
                colli_pack.data1st.pos = pos;
                colli_pack.data1st.normal = colli->normal;
                colli_pack.data1st.t = t;
                colli_pack.data1st.surface = colli->surface;
            }
            now_t -= t;
            flag |= 1 << col_pack.colli->surface;
        } else {
            if (num) {
                t = col_pack.t;
                colli_pack.dataLast.pos = pos;
                colli_pack.dataLast.normal = col_pack.colli->normal;
                colli_pack.dataLast.t = t;
                colli_pack.dataLast.surface = col_pack.colli->surface;
            } else {
                t = 1.0f;
                colli_pack.data1st.surface = colli_pack.dataLast.surface = COL_SFC_NONE;
            }
            pos.x += vec.x * t;
            pos.y += vec.y * t;
            pos.z += vec.z * t;
            break;
        }

        col_pack.t = now_t;
        if (num > 100000) {
            pos.x += col_pack.colli->normal.x;
            pos.y += col_pack.colli->normal.y;
            pos.z += col_pack.colli->normal.z;
            break;
        }
    }

    *p = pos;
    *v = vec;
    colli_pack.flag = flag;
    return &colli_pack;
}

/*
================
GetCollisionFirst

Finds the first collision along a swept segment of radius r.
Returns a static ColliData with surface set to COL_SFC_NONE if nothing is hit.
================
*/
ColliData *GetCollisionFirst(NLpoint3 *p, NLvector *v, Float r)
{
    static ColliData colli_data;
    ColPack col_pack;
    Float t;

    col_pack.t = 1.0f;
    if (CheckCollision(p, v, &col_pack, r)) {
        t = col_pack.t;
        colli_data.pos.x = p->x + v->x * t;
        colli_data.pos.y = p->y + v->y * t;
        colli_data.pos.z = p->z + v->z * t;
        colli_data.normal = col_pack.colli->normal;
        colli_data.t = t;
        colli_data.surface = col_pack.colli->surface;
    } else {
        colli_data.surface = COL_SFC_NONE;
    }
    return &colli_data;
}

/*
================
CheckCollision

Does something of radius r hit a triangle or square on its way along vec, before the time in hit_col? The nearest one is
entered there.
================
*/
static int CheckCollision(NLpoint3 *pos, NLvector *vec, ColPack *hit_col, Float r)
{
    static const NLvector MZ_VECTOR = { 0.0f, 0.0f, -1.0f };
    ColliIndex *index;
    Colli **colli;
    VecPack vecpack;
    int i;
    int j;
    int hit;
    Float t;

    t = nlScalor(vec);
    if (t == 0.0f) {
        return 0;
    }

    vecpack.pos = *pos;
    vecpack.vec = *vec;
    vecpack.l = t;
    vecpack.vec_r = t + r;
    vecpack.r = r;

    // the matrix looks along the way, which makes the test one of two dimensions
    nlPushUnitMatrix();
    {
        NLvector tmp_vec;

        nlUnitVectorsd(vec, &tmp_vec);
        nlRotateV(&tmp_vec, &MZ_VECTOR);
        nlTranslateNV(pos);
    }

    MakeIndexList(pos, vec);
    t = hit_col->t;
    for (i = 0, hit = 0; i < 10; i++) {
        index = index_g_list[i];
        if (!index) {
            break;
        }

        colli = index->colli;
        for (j = index->num; j; j--) {
            if (nlLength2(pos, &(*colli)->point[0]) < (vecpack.vec_r + (*colli)->r) * (vecpack.vec_r + (*colli)->r)) {
                hit |= CheckPolygon(&vecpack, *colli, hit_col);
            }
            colli++;
        }
        if (hit_col->t <= index_f_list[i] * t) {
            break;
        }
    }
    nlPopMatrix(1);
    return hit;
}

/*
================
CheckPolygon

Does it hit this one, and earlier than what hit_col has? Only from the front. The current matrix looks along the way.
================
*/
static int CheckPolygon(VecPack *vecpack, Colli *colli, ColPack *hit_col)
{
    Float ip;
    Float t;

    ip = nlInnerProduct(&vecpack->vec, &colli->normal);
    if (ip >= 0.0f) {
        return 0;
    }
    t = (vecpack->r - (nlInnerProduct(&colli->normal, &vecpack->pos) + colli->d)) / ip;
    if (t >= hit_col->t || t < vecpack->r / ip) {
        return 0;
    } else {
        NLpoint3 *point;
        NLvector v0;
        NLvector v1;
        NLvector v2;

        nlCalcPoint(&colli->point[0], &v0);
        if (v0.x * v0.x + v0.y * v0.y > colli->r * colli->r) {
            return 0;
        }

        // the way has to pass all edges on the same side; type 3 has three
        point = &colli->point[1];
        nlCalcPoint(point, &v1);
        if (colli->type != 3) {
            if (v0.x * v1.y - v0.y * v1.x > 0.0f) {
                return 0;
            }
        } else {
            v0.x = v1.x;
            v0.y = v1.y;
        }
        point++;
        nlCalcPoint(point, &v2);
        if (v1.x * v2.y - v1.y * v2.x > 0.0f) {
            return 0;
        }
        point++;
        nlCalcPoint(point, &v1);
        if (v2.x * v1.y - v2.y * v1.x > 0.0f) {
            return 0;
        }
        if (v1.x * v0.y - v1.y * v0.x <= 0.0f) {
            hit_col->t = t;
            hit_col->colli = colli;
            hit_col->ip = ip;
            vecpack->vec_r = vecpack->l * t + vecpack->r;
            return 1;
        }
    }
    return 0;
}

/*
================
GetCollision2D

The ground under a place, which may be higher than that by up. If several lie above each other, it is the highest one that is
not above the place, and from there every one that is less than up higher. surface is COL_SFC_NONE where there is none.
================
*/
ColliData *GetCollision2D(NLpoint3 *p, Float up)
{
    static ColliData colli_data;
    static Colli *buffer_col[10];
    static Float buffer_y[10];
    Colli *colli;
    Colli **index;
    Float y;
    Float min;
    Float bottom;
    int gx;
    int gz;
    int idx;
    int i;
    int num;
    int hit_m = 0;
    int hit_b;

    gx = nlFloor(p->x / grid.width);
    gz = nlFloor(p->z / grid.width);
    gx -= grid.min_x;
    gz -= grid.min_z;
    idx = gx + grid.width_x * gz;
    if (idx < 0 || idx >= grid.max_num || !CollisionIndex[idx]) {
        colli_data.surface = COL_SFC_NONE;
        return &colli_data;
    }

    index = CollisionIndex[idx]->colli;
    min = -FLT_MAX;
    bottom = FLT_MAX;
    hit_b = -1;
    num = 0;
    for (i = CollisionIndex[idx]->num2d; i; i--) {
        colli = *index++;
        if (colli->surface != COL_SFC_SLOPE) {
            if (CheckPolygon2D(p, colli, &y)) {
                if (y > min) {
                    if (y <= p->y) {
                        min = y;
                        hit_m = num;
                    }
                    if (y < bottom) {
                        bottom = y;
                        hit_b = num;
                    }
                    buffer_col[num] = colli;
                    buffer_y[num++] = y;
                }
            }
        }
    }
    if (num == 0) {
        colli_data.surface = COL_SFC_NONE;
        return &colli_data;
    }

    if (min < bottom) {
        hit_m = hit_b;
    } else {
        bottom = p->y;
        hit_b = hit_m;
    }
    while (1) {
        for (i = num - 1; i >= 0; i--) {
            if (buffer_y[i] > bottom && buffer_y[i] <= bottom + up) {
                bottom = buffer_y[i];
                hit_b = i;
            }
        }
        if (hit_m == hit_b) {
            break;
        }
        hit_m = hit_b;
    }

    colli_data.pos.x = p->x;
    colli_data.pos.y = colli_data.t = buffer_y[hit_b];
    colli_data.pos.z = p->z;
    colli_data.normal = buffer_col[hit_b]->normal;
    colli_data.surface = buffer_col[hit_b]->surface;
    return &colli_data;
}

/*
================
CheckPolygon2D

Tests whether pos lies inside a collision polygon on the XZ plane and writes the plane height at pos to *y.
================
*/
static int CheckPolygon2D(NLpoint3 *pos, Colli *colli, Float *y)
{
    NLpoint3 *point;
    Float dx0;
    Float dz0;
    Float dx1;
    Float dz1;
    Float dx2;
    Float dz2;

    dx0 = colli->point[0].x - pos->x;
    dz0 = colli->point[0].z - pos->z;
    if (dx0 * dx0 + dz0 * dz0 > colli->r * colli->r) {
        return 0;
    }

    point = &colli->point[1];
    dx1 = point->x - pos->x;
    dz1 = point->z - pos->z;
    if (colli->type != 3) {
        if (dx0 * dz1 - dz0 * dx1 < 0.0f) {
            return 0;
        }
    } else {
        dx0 = dx1;
        dz0 = dz1;
    }

    point++;
    dx2 = point->x - pos->x;
    dz2 = point->z - pos->z;
    if (dx1 * dz2 - dz1 * dx2 < 0.0f) {
        return 0;
    }

    point++;
    dx1 = point->x - pos->x;
    dz1 = point->z - pos->z;
    if (dx2 * dz1 - dz2 * dx1 < 0.0f) {
        return 0;
    }
    if (dx1 * dz0 - dz1 * dx0 < 0.0f) {
        return 0;
    }

    *y = -(colli->normal.x * pos->x + colli->normal.z * pos->z + colli->d) / colli->normal.y;
    return 1;
}

/*
================
Check2DArea

Tests whether pos lies inside a convex polygon on the XZ plane.
================
*/
Bool Check2DArea(NLpoint3 *pos, NLpoint3 *point, int num)
{
    Float dx0;
    Float dz0;
    Float dx1;
    Float dz1;

    dx0 = point[num - 1].x - pos->x;
    dz0 = point[num - 1].z - pos->z;
    // BUG: overwrites num with 4, so only four edges are tested regardless of the vertex count passed in
    for (num = 4; num != 0; num--, point++) {
        dx1 = point->x - pos->x;
        dz1 = point->z - pos->z;
        if (dx0 * dz1 - dz0 * dx1 < 0.0f) {
            return 0;
        }
        dx0 = dx1;
        dz0 = dz1;
    }
    return 1;
}

/*
================
CheckVertexCross

Tests a +X ray from pos on the XZ plane against the edge from point1 to point2.
Returns 0 if it misses, 1 if it crosses, and 2 if pos lies on the edge.
================
*/
static int CheckVertexCross(NLpoint3 *pos, NLpoint3 *point1, NLpoint3 *point2)
{
    static const int cross_tbl[9][9] = {
        { 0, 0, 0, 0, 2, 0, 0, 0, 3 },
        { 0, 0, 0, 0, 2, 0, 0, 2, 1 },
        { 0, 0, 0, 0, 2, 0, 3, 1, 1 },
        { 0, 0, 0, 0, 2, 2, 0, 0, 0 },
        { 2, 2, 2, 2, 2, 2, 2, 2, 2 },
        { 0, 0, 0, 2, 2, 0, 1, 1, 1 },
        { 0, 0, 3, 0, 2, 1, 0, 0, 0 },
        { 0, 2, 1, 0, 2, 1, 0, 0, 0 },
        { 3, 1, 1, 0, 2, 1, 0, 0, 0 }
    };
    int flag1;
    int flag2;

    flag1 = (pos->x > point1->x) ? 0 : (pos->x < point1->x) ? 2 : 1;
    flag1 += (pos->z > point1->z) ? 0 : (pos->z < point1->z) ? 6 : 3;
    flag2 = (pos->x > point2->x) ? 0 : (pos->x < point2->x) ? 2 : 1;
    flag2 += (pos->z > point2->z) ? 0 : (pos->z < point2->z) ? 6 : 3;

    flag1 = cross_tbl[flag1][flag2];
    if (flag1 == 3) {
        Float x;

        x = point1->x + (point2->x - point1->x) * (pos->z - point1->z) / (point2->z - point1->z);
        flag1 = (pos->x > x) ? 0 : (pos->x < x) ? 1 : 2;
    }
    return flag1;
}

/*
================
Check2DAreaDX

Tests whether pos lies inside or on the boundary of an arbitrary num-vertex polygon on the XZ plane.
================
*/
Bool Check2DAreaDX(NLpoint3 *pos, NLpoint3 *point, int num)
{
    NLpoint3 *p0;
    NLpoint3 *p1;
    NLpoint3 *p2;
    int flag;
    int hit = 0;

    p0 = p1 = point;
    for (num--; num != 0; num--) {
        p2 = p1++;
        flag = CheckVertexCross(pos, p1, p2);
        if (flag == 2) {
            return 1;
        }
        hit += flag;
    }
    flag = CheckVertexCross(pos, p0, p1);
    if (flag == 2) {
        return 1;
    }
    hit += flag;

    if (hit & 1) {
        return 1;
    }
    return 0;
}

/*
================
Check2DXZ

Tests whether pos lies inside a convex quad defined by four PointXZ vertices.
================
*/
Bool Check2DXZ(NLpoint3 *pos, PointXZ *point)
{
    Float dx0;
    Float dz0;
    Float dx1;
    Float dz1;
    int num;

    dx0 = point[3].x - pos->x;
    dz0 = point[3].z - pos->z;
    for (num = 4; num != 0; num--, point++) {
        dx1 = point->x - pos->x;
        dz1 = point->z - pos->z;
        if (dx0 * dz1 - dz0 * dx1 < 0.0f) {
            return 0;
        }
        dx0 = dx1;
        dz0 = dz1;
    }
    return 1;
}

const PointXZ grid_tbl[][4] = {
    {
        { -3807.08f, 3399.87f },
        { 4576.15f, -948.56f },
        { 6358.48f, 2372.54f },
        { 4395.27f, 2696.06f }
    },
    {
        { 6432.27f, 3619.08f },
        { 4406.9f, 3626.99f },
        { 4395.27f, 2696.06f },
        { 6358.48f, 2372.54f }
    },
    {
        { 4406.9f, 3626.99f },
        { 6432.27f, 3619.08f },
        { 6223.3f, 11634.1f },
        { 4629.9f, 14343.5f }
    },
    {
        { 4406.9f, 3626.99f },
        { 4629.9f, 14343.5f },
        { 2610.0f, 10493.3f },
        { 2726.22f, 4064.1f }
    },
    {
        { 6432.27f, 3619.08f },
        { 7767.81f, 3618.9f },
        { 7764.56f, 11512.6f },
        { 6223.3f, 11634.1f }
    },
    {
        { 4629.9f, 14343.5f },
        { 6223.3f, 11634.1f },
        { 13514.1f, 11025.7f },
        { 15612.7f, 14273.4f }
    },
    {
        { 15612.7f, 14273.4f },
        { 13514.1f, 11025.7f },
        { 12405.3f, 6350.19f },
        { 18503.3f, 6191.7f }
    },
    {
        { 18503.3f, 6191.7f },
        { 12405.3f, 6350.19f },
        { 10347.0f, 2307.44f },
        { 14385.2f, -1217.76f }
    },
    {
        { 14385.2f, -1217.76f },
        { 10347.0f, 2307.44f },
        { 6038.36f, -2930.66f },
        { 10556.1f, -5001.3f }
    },
    {
        { 10556.1f, -5001.3f },
        { 6038.36f, -2930.66f },
        { 5393.33f, -7911.5f },
        { 7851.7f, -9380.06f }
    },
    {
        { 5393.33f, -7911.5f },
        { 6038.36f, -2930.66f },
        { 2421.66f, -1665.81f },
        { -2300.69f, -7157.01f }
    },
    {
        { -2259.02f, -7164.09f },
        { -1429.82f, -6157.47f },
        { -3330.72f, -5253.52f },
        { -3903.94f, -6665.46f }
    },
    {
        { -3229.76f, -5324.0f },
        { -1549.16f, -6127.3f },
        { -662.855f, -5143.5f },
        { -1721.27f, -4371.05f }
    },
    {
        { -707.266f, -5160.58f },
        { -1518.54f, -6069.79f },
        { -442.534f, -6797.83f },
        { 417.308f, -5893.3f }
    },
    {
        { -1258.28f, -6202.16f },
        { -2594.21f, -7566.08f },
        { -1588.99f, -8452.45f },
        { -266.156f, -6841.95f }
    },
    {
        { 86.5704f, -9939.87f },
        { -4930.44f, -5448.93f },
        { -7427.14f, -10462.8f },
        { -4611.05f, -13956.1f }
    },
    {
        { -4611.05f, -13956.1f },
        { -7427.14f, -10462.8f },
        { -8700.05f, -12532.5f },
        { -7065.74f, -14813.1f }
    },
    {
        { -7065.74f, -14813.1f },
        { -8700.05f, -12532.5f },
        { -12993.6f, -12450.2f },
        { -11394.9f, -16213.0f }
    },
    {
        { -8700.05f, -12532.5f },
        { -7427.14f, -10462.8f },
        { -8388.58f, -3815.82f },
        { -12993.6f, -12450.2f }
    },
    {
        { -12993.6f, -12450.2f },
        { -8388.58f, -3815.82f },
        { -13615.7f, -2735.56f },
        { -18595.2f, -3703.15f }
    },
    {
        { -18595.2f, -3703.15f },
        { -13615.7f, -2735.56f },
        { -14116.7f, 1355.46f },
        { -15085.8f, 2821.5f }
    },
    {
        { -14116.7f, 1355.46f },
        { -8543.79f, 1326.7f },
        { -8161.81f, 2812.32f },
        { -15085.8f, 2821.5f }
    },
    {
        { -14487.3f, 4540.09f },
        { -15085.8f, 2821.5f },
        { -8161.81f, 2812.32f },
        { -8200.93f, 4497.46f }
    },
    {
        { -14116.7f, 1355.46f },
        { -13907.6f, 12.3036f },
        { -8671.61f, 10.973f },
        { -8543.79f, 1326.7f }
    },
    {
        { -8161.81f, 2812.32f },
        { -8543.79f, 1326.7f },
        { 4576.15f, -948.56f },
        { -3807.08f, 3399.87f }
    }
};

/*
================
CheckAreaGrid

Finds which arcade course area grid contains pos, searching outward in both directions from num.
Returns the grid index, or GRID_NONE if pos is outside all grids.
================
*/
int CheckAreaGrid(NLpoint3 *pos, int num)
{
    int i;
    int num_p;

    if (num < 0 || num >= GRID_NUM_MAX) {
        num = 0;
    }
    num_p = num + 1;
    if (num_p >= GRID_NUM_MAX) {
        num_p = 0;
    }

    for (i = GRID_NUM_MAX / 2 + 1; i != 0; i--) {
        if (Check2DXZ(pos, (PointXZ *) grid_tbl[num])) {
            return num;
        }
        if (Check2DXZ(pos, (PointXZ *) grid_tbl[num_p])) {
            return num_p;
        }
        if (--num < 0) {
            num = GRID_NUM_MAX - 1;
        }
        if (++num_p >= GRID_NUM_MAX) {
            num_p = 0;
        }
    }
    return GRID_NONE;
}

const PointXZ grid_dcpeople_tbl[][4] = {
    {
        { 8889.28f, 10688.3f },
        { 8989.67f, 9080.98f },
        { 11164.8f, 10018.6f },
        { 10964.0f, 11525.4f }
    },
    {
        { 8989.67f, 9080.98f },
        { 8853.44f, 7731.17f },
        { 11633.3f, 8444.75f },
        { 11164.8f, 10018.6f }
    },
    {
        { 8853.44f, 7731.17f },
        { 8925.27f, 6705.58f },
        { 11800.6f, 7339.72f },
        { 11633.3f, 8444.75f }
    },
    {
        { 8925.27f, 6705.58f },
        { 9216.38f, 5577.98f },
        { 12034.9f, 6435.6f },
        { 11800.6f, 7339.72f }
    },
    {
        { 9216.38f, 5577.98f },
        { 10624.4f, 4251.62f },
        { 12570.3f, 4895.26f },
        { 12034.9f, 6435.6f }
    },
    {
        { 10624.4f, 4251.62f },
        { 11320.7f, 2510.67f },
        { 13841.9f, 3522.34f },
        { 12570.3f, 4895.26f }
    },
    {
        { 11320.7f, 2510.67f },
        { 12031.5f, 1039.25f },
        { 14277.0f, 1848.06f },
        { 13841.9f, 3522.34f }
    },
    {
        { 12031.5f, 1039.25f },
        { 12444.2f, -1172.52f },
        { 14578.1f, -295.03f },
        { 14277.0f, 1848.06f }
    },
    {
        { 12444.2f, -1172.52f },
        { 13920.5f, -3096.37f },
        { 14712.3f, -2605.55f },
        { 14578.1f, -295.03f }
    },
    {
        { 7282.75f, 10821.6f },
        { 6546.95f, 7642.46f },
        { 8989.67f, 9080.98f },
        { 8889.28f, 10688.3f }
    },
    {
        { 6546.95f, 7642.46f },
        { 6889.54f, 6144.88f },
        { 8853.44f, 7731.17f },
        { 8989.67f, 9080.98f }
    },
    {
        { 6889.54f, 6144.88f },
        { 7267.57f, 5164.1f },
        { 8925.27f, 6705.58f },
        { 8853.44f, 7731.17f }
    },
    {
        { 7267.57f, 5164.1f },
        { 7868.15f, 4242.19f },
        { 9216.38f, 5577.98f },
        { 8925.27f, 6705.58f }
    },
    {
        { 7868.15f, 4242.19f },
        { 8645.27f, 3200.93f },
        { 10624.4f, 4251.62f },
        { 9216.38f, 5577.98f }
    },
    {
        { 8645.27f, 3200.93f },
        { 9170.82f, 1601.94f },
        { 11320.7f, 2510.67f },
        { 10624.4f, 4251.62f }
    },
    {
        { 9170.82f, 1601.94f },
        { 10264.6f, 56.98f },
        { 12031.5f, 1039.25f },
        { 11320.7f, 2510.67f }
    },
    {
        { 10264.6f, 56.98f },
        { 10834.8f, -1607.52f },
        { 12444.2f, -1172.52f },
        { 12031.5f, 1039.25f }
    },
    {
        { 10834.8f, -1607.52f },
        { 11515.0f, -3983.53f },
        { 13920.5f, -3096.37f },
        { 12444.2f, -1172.52f }
    },
    {
        { 11515.0f, -3983.53f },
        { 12135.0f, -6914.71f },
        { 14066.7f, -5215.42f },
        { 13920.5f, -3096.37f }
    },
    {
        { 4974.01f, 11457.8f },
        { 5107.9f, 9682.96f },
        { 7282.75f, 10821.6f },
        { 7182.4f, 11793.1f }
    },
    {
        { 5107.9f, 9682.96f },
        { 5341.78f, 7608.04f },
        { 6546.95f, 7642.46f },
        { 7282.75f, 10821.6f }
    },
    {
        { 5341.78f, 7608.04f },
        { 5756.7f, 5469.98f },
        { 6889.54f, 6144.88f },
        { 6546.95f, 7642.46f }
    },
    {
        { 5756.7f, 5469.98f },
        { 5165.06f, 4114.39f },
        { 7267.57f, 5164.1f },
        { 6889.54f, 6144.88f }
    },
    {
        { 5165.06f, 4114.39f },
        { 6052.78f, 2314.96f },
        { 7868.15f, 4242.19f },
        { 7267.57f, 5164.1f }
    },
    {
        { 6052.78f, 2314.96f },
        { 6788.62f, 1220.9f },
        { 8645.27f, 3200.93f },
        { 7868.15f, 4242.19f }
    },
    {
        { 6788.62f, 1220.9f },
        { 7437.36f, 41.24f },
        { 9170.82f, 1601.94f },
        { 8645.27f, 3200.93f }
    },
    {
        { 7437.36f, 41.24f },
        { 8030.72f, -1203.27f },
        { 10264.6f, 56.98f },
        { 9170.82f, 1601.94f }
    },
    {
        { 8030.72f, -1203.27f },
        { 8576.91f, -2653.97f },
        { 10834.8f, -1607.52f },
        { 10264.6f, 56.98f }
    },
    {
        { 8576.91f, -2653.97f },
        { 9360.92f, -4675.34f },
        { 11515.0f, -3983.53f },
        { 10834.8f, -1607.52f }
    },
    {
        { 9360.92f, -4675.34f },
        { 10810.4f, -7623.76f },
        { 12135.0f, -6914.71f },
        { 11515.0f, -3983.53f }
    },
    {
        { 3602.12f, 11357.1f },
        { 3602.02f, 9181.17f },
        { 5107.9f, 9682.96f },
        { 4974.01f, 11457.8f }
    },
    {
        { 3602.02f, 9181.17f },
        { 3835.81f, 6838.09f },
        { 5341.78f, 7608.04f },
        { 5107.9f, 9682.96f }
    },
    {
        { 3835.81f, 6838.09f },
        { 3809.63f, 5317.14f },
        { 5756.7f, 5469.98f },
        { 5341.78f, 7608.04f }
    },
    {
        { 3809.63f, 5317.14f },
        { 3826.05f, 3438.01f },
        { 5165.06f, 4114.39f },
        { 5756.7f, 5469.98f }
    },
    {
        { 3826.05f, 3438.01f },
        { 3983.12f, 1531.09f },
        { 6052.78f, 2314.96f },
        { 5165.06f, 4114.39f }
    },
    {
        { 3983.12f, 1531.09f },
        { 4394.76f, 79.75f },
        { 6788.62f, 1220.9f },
        { 6052.78f, 2314.96f }
    },
    {
        { 4394.76f, 79.75f },
        { 5036.1f, -1156.41f },
        { 7437.36f, 41.24f },
        { 6788.62f, 1220.9f }
    },
    {
        { 5036.1f, -1156.41f },
        { 5439.96f, -2107.36f },
        { 8030.72f, -1203.27f },
        { 7437.36f, 41.24f }
    },
    {
        { 5439.96f, -2107.36f },
        { 5701.35f, -3248.84f },
        { 8576.91f, -2653.97f },
        { 8030.72f, -1203.27f }
    },
    {
        { 5701.35f, -3248.84f },
        { 6153.04f, -5246.0f },
        { 9360.92f, -4675.34f },
        { 8576.91f, -2653.97f }
    },
    {
        { 6153.04f, -5246.0f },
        { 7127.28f, -8265.75f },
        { 10810.4f, -7623.76f },
        { 9360.92f, -4675.34f }
    },
    {
        { 1995.58f, 10922.1f },
        { 1828.4f, 8712.8f },
        { 3602.02f, 9181.17f },
        { 3602.12f, 11357.1f }
    },
    {
        { 1828.4f, 8712.8f },
        { 1794.48f, 6636.52f },
        { 3835.81f, 6838.09f },
        { 3602.02f, 9181.17f }
    },
    {
        { 1794.48f, 6636.52f },
        { 1718.06f, 4905.6f },
        { 3809.63f, 5317.14f },
        { 3835.81f, 6838.09f }
    },
    {
        { 1718.06f, 4905.6f },
        { 1702.51f, 2948.01f },
        { 3826.05f, 3438.01f },
        { 3809.63f, 5317.14f }
    },
    {
        { 1702.51f, 2948.01f },
        { 1875.93f, 1007.35f },
        { 3983.12f, 1531.09f },
        { 3826.05f, 3438.01f }
    },
    {
        { 1875.93f, 1007.35f },
        { 2232.36f, -395.92f },
        { 4394.76f, 79.75f },
        { 3983.12f, 1531.09f }
    },
    {
        { 2232.36f, -395.92f },
        { 2517.56f, -1656.75f },
        { 5036.1f, -1156.41f },
        { 4394.76f, 79.75f }
    },
    {
        { 2517.56f, -1656.75f },
        { 2778.8f, -2939.5f },
        { 5439.96f, -2107.36f },
        { 5036.1f, -1156.41f }
    },
    {
        { 2778.8f, -2939.5f },
        { 2921.21f, -4080.7f },
        { 5701.35f, -3248.84f },
        { 5439.96f, -2107.36f }
    },
    {
        { 2921.21f, -4080.7f },
        { 3396.03f, -5840.13f },
        { 6153.04f, -5246.0f },
        { 5701.35f, -3248.84f }
    },
    {
        { 3396.03f, -5840.13f },
        { 4157.02f, -8146.87f },
        { 7127.28f, -8265.75f },
        { 6153.04f, -5246.0f }
    },
    {
        { -179.44f, 10353.4f },
        { -279.83f, 8813.09f },
        { 1828.4f, 8712.8f },
        { 1995.58f, 10922.1f }
    },
    {
        { -279.83f, 8813.09f },
        { -313.29f, 6536.06f },
        { 1794.48f, 6636.52f },
        { 1828.4f, 8712.8f }
    },
    {
        { -313.29f, 6536.06f },
        { -319.92f, 4856.62f },
        { 1718.06f, 4905.6f },
        { 1794.48f, 6636.52f }
    },
    {
        { -319.92f, 4856.62f },
        { -191.44f, 2695.71f },
        { 1702.51f, 2948.01f },
        { 1718.06f, 4905.6f }
    },
    {
        { -191.44f, 2695.71f },
        { -72.63f, 888.61f },
        { 1875.93f, 1007.35f },
        { 1702.51f, 2948.01f }
    },
    {
        { -72.63f, 888.61f },
        { -25.22f, -752.31f },
        { 2232.36f, -395.92f },
        { 1875.93f, 1007.35f }
    },
    {
        { -25.22f, -752.31f },
        { 117.38f, -1870.74f },
        { 2517.56f, -1656.75f },
        { 2232.36f, -395.92f }
    },
    {
        { 117.38f, -1870.74f },
        { 188.52f, -3296.13f },
        { 2778.8f, -2939.5f },
        { 2517.56f, -1656.75f }
    },
    {
        { 188.52f, -3296.13f },
        { 354.65f, -4437.29f },
        { 2921.21f, -4080.7f },
        { 2778.8f, -2939.5f }
    },
    {
        { 354.65f, -4437.29f },
        { 521.26f, -5911.77f },
        { 3396.03f, -5840.13f },
        { 2921.21f, -4080.7f }
    },
    {
        { 521.26f, -5911.77f },
        { 1067.95f, -8265.75f },
        { 4157.02f, -8146.87f },
        { 3396.03f, -5840.13f }
    },
    {
        { -1886.1f, 6536.06f },
        { -1811.68f, 4841.78f },
        { -319.92f, 4856.62f },
        { -313.29f, 6536.06f }
    },
    {
        { -1811.68f, 4841.78f },
        { -1783.64f, 2767.0f },
        { -191.44f, 2695.71f },
        { -319.92f, 4856.62f }
    },
    {
        { -1783.64f, 2767.0f },
        { -1831.02f, 1173.44f },
        { -72.63f, 888.61f },
        { -191.44f, 2695.71f }
    },
    {
        { -1831.02f, 1173.44f },
        { -1807.28f, -681.21f },
        { -25.22f, -752.31f },
        { -72.63f, 888.61f }
    },
    {
        { -1807.28f, -681.21f },
        { -1759.73f, -2131.65f },
        { 117.38f, -1870.74f },
        { -25.22f, -752.31f }
    },
    {
        { -1759.73f, -2131.65f },
        { -1712.21f, -3486.54f },
        { 188.52f, -3296.13f },
        { 117.38f, -1870.74f }
    },
    {
        { -1712.21f, -3486.54f },
        { -1712.23f, -4651.02f },
        { 354.65f, -4437.29f },
        { 188.52f, -3296.13f }
    },
    {
        { -1712.23f, -4651.02f },
        { -2941.56f, -7942.24f },
        { 1025.76f, -7946.04f },
        { 354.65f, -4437.29f }
    },
    {
        { -3827.0f, 6201.2f },
        { -3708.22f, 4930.8f },
        { -1811.68f, 4841.78f },
        { -1886.1f, 6536.06f }
    },
    {
        { -3708.22f, 4930.8f },
        { -3636.94f, 2981.62f },
        { -1783.64f, 2767.0f },
        { -1811.68f, 4841.78f }
    },
    {
        { -3636.94f, 2981.62f },
        { -3589.41f, 1315.87f },
        { -1831.02f, 1173.44f },
        { -1783.64f, 2767.0f }
    },
    {
        { -3589.41f, 1315.87f },
        { -3613.18f, -419.43f },
        { -1807.28f, -681.21f },
        { -1831.02f, 1173.44f }
    },
    {
        { -3613.18f, -419.43f },
        { -3589.41f, -2226.25f },
        { -1759.73f, -2131.65f },
        { -1807.28f, -681.21f }
    },
    {
        { -3589.41f, -2226.25f },
        { -3684.46f, -3557.79f },
        { -1712.21f, -3486.54f },
        { -1759.73f, -2131.65f }
    },
    {
        { -3684.46f, -3557.79f },
        { -3708.22f, -4794.27f },
        { -1712.23f, -4651.02f },
        { -1712.21f, -3486.54f }
    },
    {
        { -3708.22f, -4794.27f },
        { -3684.46f, -6173.33f },
        { -1688.45f, -6054.44f },
        { -1712.23f, -4651.02f }
    },
    {
        { -5834.84f, 6134.23f },
        { -6040.46f, 5371.35f },
        { -3708.22f, 4930.8f },
        { -3827.0f, 6201.2f }
    },
    {
        { -6040.46f, 5371.35f },
        { -5775.23f, 3075.73f },
        { -3636.94f, 2981.62f },
        { -3708.22f, 4930.8f }
    },
    {
        { -5775.23f, 3075.73f },
        { -5680.39f, 1315.8f },
        { -3589.41f, 1315.87f },
        { -3636.94f, 2981.62f }
    },
    {
        { -5680.39f, 1315.8f },
        { -5609.17f, -347.98f },
        { -3613.18f, -419.43f },
        { -3589.41f, 1315.87f }
    },
    {
        { -5609.17f, -347.98f },
        { -5537.9f, -1845.81f },
        { -3589.41f, -2226.25f },
        { -3613.18f, -419.43f }
    },
    {
        { -5537.9f, -1845.81f },
        { -5585.43f, -3367.57f },
        { -3684.46f, -3557.79f },
        { -3589.41f, -2226.25f }
    },
    {
        { -5585.43f, -3367.57f },
        { -5632.95f, -4841.78f },
        { -3708.22f, -4794.27f },
        { -3684.46f, -3557.79f }
    },
    {
        { -5632.95f, -4841.78f },
        { -5585.43f, -6268.44f },
        { -3684.46f, -6173.33f },
        { -3708.22f, -4794.27f }
    },
    {
        { -7307.25f, 5464.52f },
        { -7201.18f, 2861.95f },
        { -5775.23f, 3075.73f },
        { -6040.46f, 5371.35f }
    },
    {
        { -7201.18f, 2861.95f },
        { -7129.96f, 936.17f },
        { -5680.39f, 1315.8f },
        { -5775.23f, 3075.73f }
    },
    {
        { -7129.96f, 936.17f },
        { -7234.68f, -939.22f },
        { -5609.17f, -347.98f },
        { -5680.39f, 1315.8f }
    },
    {
        { -7234.68f, -939.22f },
        { -7225.01f, -1798.25f },
        { -5537.9f, -1845.81f },
        { -5609.17f, -347.98f }
    },
    {
        { -7225.01f, -1798.25f },
        { -7177.49f, -3272.46f },
        { -5585.43f, -3367.57f },
        { -5537.9f, -1845.81f }
    },
    {
        { -7177.49f, -3272.46f },
        { -7177.49f, -4841.78f },
        { -5632.95f, -4841.78f },
        { -5585.43f, -3367.57f }
    },
    {
        { -8946.98f, 5263.6f },
        { -8980.45f, 2752.17f },
        { -7201.18f, 2861.95f },
        { -7307.25f, 5464.52f }
    },
    {
        { -8980.45f, 2752.17f },
        { -8980.45f, 910.45f },
        { -7129.96f, 936.17f },
        { -7201.18f, 2861.95f }
    },
    {
        { -8980.45f, 910.45f },
        { -8980.45f, -998.23f },
        { -7234.68f, -939.22f },
        { -7129.96f, 936.17f }
    }
};

const PointXZ grid_dc_tbl[][4] = {
    {
        { 8889.28f, 10688.3f },
        { 8694.27f, 9001.12f },
        { 11235.3f, 9595.61f },
        { 10964.0f, 11525.4f }
    },
    {
        { 8694.27f, 9001.12f },
        { 8853.44f, 7889.79f },
        { 11633.3f, 8444.75f },
        { 11235.3f, 9595.61f }
    },
    {
        { 8853.44f, 7889.79f },
        { 8925.27f, 6705.58f },
        { 11800.6f, 7339.72f },
        { 11633.3f, 8444.75f }
    },
    {
        { 8925.27f, 6705.58f },
        { 9892.43f, 5169.8f },
        { 12034.9f, 6435.6f },
        { 11800.6f, 7339.72f }
    },
    {
        { 9892.43f, 5169.8f },
        { 10372.8f, 4161.77f },
        { 12570.3f, 4895.26f },
        { 12034.9f, 6435.6f }
    },
    {
        { 10372.8f, 4161.77f },
        { 11320.7f, 2510.67f },
        { 13841.9f, 3522.34f },
        { 12570.3f, 4895.26f }
    },
    {
        { 11320.7f, 2510.67f },
        { 12031.5f, 1039.25f },
        { 14277.0f, 1848.06f },
        { 13841.9f, 3522.34f }
    },
    {
        { 12031.5f, 1039.25f },
        { 12444.2f, -1172.52f },
        { 14578.1f, -295.034f },
        { 14277.0f, 1848.06f }
    },
    {
        { 12444.2f, -1172.52f },
        { 13920.5f, -3096.37f },
        { 14712.3f, -2605.55f },
        { 14578.1f, -295.034f }
    },
    {
        { 7312.85f, 10689.2f },
        { 7147.35f, 8381.81f },
        { 8694.27f, 9001.12f },
        { 8889.28f, 10688.3f }
    },
    {
        { 7147.35f, 8381.81f },
        { 6871.92f, 6673.62f },
        { 8853.44f, 7889.79f },
        { 8694.27f, 9001.12f }
    },
    {
        { 6871.92f, 6673.62f },
        { 7267.57f, 5164.1f },
        { 8925.27f, 6705.58f },
        { 8853.44f, 7889.79f }
    },
    {
        { 7267.57f, 5164.1f },
        { 8008.46f, 3948.81f },
        { 9892.43f, 5169.8f },
        { 8925.27f, 6705.58f }
    },
    {
        { 8008.46f, 3948.81f },
        { 8528.21f, 2109.22f },
        { 10372.8f, 4161.77f },
        { 9892.43f, 5169.8f }
    },
    {
        { 8528.21f, 2109.22f },
        { 9170.82f, 1601.94f },
        { 11320.7f, 2510.67f },
        { 10372.8f, 4161.77f }
    },
    {
        { 9170.82f, 1601.94f },
        { 10264.6f, 56.9784f },
        { 12031.5f, 1039.25f },
        { 11320.7f, 2510.67f }
    },
    {
        { 10264.6f, 56.9784f },
        { 10834.8f, -1607.52f },
        { 12444.2f, -1172.52f },
        { 12031.5f, 1039.25f }
    },
    {
        { 10834.8f, -1607.52f },
        { 11515.0f, -3983.53f },
        { 13920.5f, -3096.37f },
        { 12444.2f, -1172.52f }
    },
    {
        { 11515.0f, -3983.53f },
        { 12135.0f, -6914.71f },
        { 14066.7f, -5215.42f },
        { 13920.5f, -3096.37f }
    },
    {
        { 4974.01f, 11457.8f },
        { 4984.53f, 9118.97f },
        { 7312.85f, 10689.2f },
        { 7182.4f, 11793.1f }
    },
    {
        { 4984.53f, 9118.97f },
        { 5341.78f, 7608.04f },
        { 7147.35f, 8381.81f },
        { 7312.85f, 10689.2f }
    },
    {
        { 5341.78f, 7608.04f },
        { 4381.98f, 5857.72f },
        { 6871.92f, 6673.62f },
        { 7147.35f, 8381.81f }
    },
    {
        { 4381.98f, 5857.72f },
        { 5165.06f, 4114.39f },
        { 7267.57f, 5164.1f },
        { 6871.92f, 6673.62f }
    },
    {
        { 5165.06f, 4114.39f },
        { 5340.79f, 2036.4f },
        { 8008.46f, 3948.81f },
        { 7267.57f, 5164.1f }
    },
    {
        { 5340.79f, 2036.4f },
        { 6187.97f, 845.77f },
        { 8528.21f, 2109.22f },
        { 8008.46f, 3948.81f }
    },
    {
        { 6187.97f, 845.77f },
        { 7437.36f, 41.2351f },
        { 9170.82f, 1601.94f },
        { 8528.21f, 2109.22f }
    },
    {
        { 7437.36f, 41.2351f },
        { 8030.72f, -1203.27f },
        { 10264.6f, 56.9784f },
        { 9170.82f, 1601.94f }
    },
    {
        { 8030.72f, -1203.27f },
        { 8576.91f, -2653.97f },
        { 10834.8f, -1607.52f },
        { 10264.6f, 56.9784f }
    },
    {
        { 8576.91f, -2653.97f },
        { 9360.92f, -4675.34f },
        { 11515.0f, -3983.53f },
        { 10834.8f, -1607.52f }
    },
    {
        { 9360.92f, -4675.34f },
        { 10810.4f, -7623.76f },
        { 12135.0f, -6914.71f },
        { 11515.0f, -3983.53f }
    },
    {
        { 3602.12f, 11357.1f },
        { 4113.13f, 9780.41f },
        { 4984.53f, 9118.97f },
        { 4974.01f, 11457.8f }
    },
    {
        { 4113.13f, 9780.41f },
        { 3042.7f, 6714.72f },
        { 5341.78f, 7608.04f },
        { 4984.53f, 9118.97f }
    },
    {
        { 3042.7f, 6714.72f },
        { 3014.39f, 4228.92f },
        { 4381.98f, 5857.72f },
        { 5341.78f, 7608.04f }
    },
    {
        { 3014.39f, 4228.92f },
        { 3267.99f, 3186.88f },
        { 5165.06f, 4114.39f },
        { 4381.98f, 5857.72f }
    },
    {
        { 3267.99f, 3186.88f },
        { 3773.81f, 1891.14f },
        { 5340.79f, 2036.4f },
        { 5165.06f, 4114.39f }
    },
    {
        { 3773.81f, 1891.14f },
        { 5275.34f, 1122.07f },
        { 6187.97f, 845.77f },
        { 5340.79f, 2036.4f }
    },
    {
        { 5275.34f, 1122.07f },
        { 5036.1f, -1156.41f },
        { 7437.36f, 41.2351f },
        { 6187.97f, 845.77f }
    },
    {
        { 5036.1f, -1156.41f },
        { 5439.96f, -2107.36f },
        { 8030.72f, -1203.27f },
        { 7437.36f, 41.2351f }
    },
    {
        { 5439.96f, -2107.36f },
        { 5701.35f, -3248.84f },
        { 8576.91f, -2653.97f },
        { 8030.72f, -1203.27f }
    },
    {
        { 5701.35f, -3248.84f },
        { 6153.04f, -5246.0f },
        { 9360.92f, -4675.34f },
        { 8576.91f, -2653.97f }
    },
    {
        { 6153.04f, -5246.0f },
        { 7127.28f, -8265.75f },
        { 10810.4f, -7623.76f },
        { 9360.92f, -4675.34f }
    },
    {
        { 1995.58f, 10922.1f },
        { 1828.4f, 9682.16f },
        { 4113.13f, 9780.41f },
        { 3602.12f, 11357.1f }
    },
    {
        { 1828.4f, 9682.16f },
        { 1794.48f, 6636.52f },
        { 3042.7f, 6714.72f },
        { 4113.13f, 9780.41f }
    },
    {
        { 1794.48f, 6636.52f },
        { 2317.98f, 4431.25f },
        { 3014.39f, 4228.92f },
        { 3042.7f, 6714.72f }
    },
    {
        { 2317.98f, 4431.25f },
        { 1802.63f, 2183.48f },
        { 3267.99f, 3186.88f },
        { 3014.39f, 4228.92f }
    },
    {
        { 1802.63f, 2183.48f },
        { 1875.93f, 1007.35f },
        { 3773.81f, 1891.14f },
        { 3267.99f, 3186.88f }
    },
    {
        { 1875.93f, 1007.35f },
        { 2219.1f, -435.697f },
        { 5275.34f, 1122.07f },
        { 3773.81f, 1891.14f }
    },
    {
        { 2219.1f, -435.697f },
        { 2517.56f, -1656.75f },
        { 5036.1f, -1156.41f },
        { 5275.34f, 1122.07f }
    },
    {
        { 2517.56f, -1656.75f },
        { 2778.8f, -2939.5f },
        { 5439.96f, -2107.36f },
        { 5036.1f, -1156.41f }
    },
    {
        { 2778.8f, -2939.5f },
        { 2921.21f, -4080.7f },
        { 5701.35f, -3248.84f },
        { 5439.96f, -2107.36f }
    },
    {
        { 2921.21f, -4080.7f },
        { 3396.03f, -5840.13f },
        { 6153.04f, -5246.0f },
        { 5701.35f, -3248.84f }
    },
    {
        { 3396.03f, -5840.13f },
        { 4157.02f, -8146.87f },
        { 7127.28f, -8265.75f },
        { 6153.04f, -5246.0f }
    },
    {
        { -179.437f, 10353.4f },
        { 460.406f, 7508.87f },
        { 1828.4f, 9682.16f },
        { 1995.58f, 10922.1f }
    },
    {
        { 460.406f, 7508.87f },
        { 44.7065f, 6125.02f },
        { 1794.48f, 6636.52f },
        { 1828.4f, 9682.16f }
    },
    {
        { 44.7065f, 6125.02f },
        { 1167.35f, 4532.56f },
        { 2317.98f, 4431.25f },
        { 1794.48f, 6636.52f }
    },
    {
        { 1167.35f, 4532.56f },
        { 284.037f, 3936.77f },
        { 1802.63f, 2183.48f },
        { 2317.98f, 4431.25f }
    },
    {
        { 284.037f, 3936.77f },
        { -191.961f, 716.243f },
        { 1875.93f, 1007.35f },
        { 1802.63f, 2183.48f }
    },
    {
        { -191.961f, 716.243f },
        { -25.2198f, -752.311f },
        { 2219.1f, -435.697f },
        { 1875.93f, 1007.35f }
    },
    {
        { -25.2198f, -752.311f },
        { 117.376f, -1870.74f },
        { 2517.56f, -1656.75f },
        { 2219.1f, -435.697f }
    },
    {
        { 117.376f, -1870.74f },
        { 188.523f, -3296.13f },
        { 2778.8f, -2939.5f },
        { 2517.56f, -1656.75f }
    },
    {
        { 188.523f, -3296.13f },
        { 354.648f, -4437.29f },
        { 2921.21f, -4080.7f },
        { 2778.8f, -2939.5f }
    },
    {
        { 354.648f, -4437.29f },
        { 642.348f, -6544.11f },
        { 3396.03f, -5840.13f },
        { 2921.21f, -4080.7f }
    },
    {
        { 642.348f, -6544.11f },
        { 1067.95f, -8265.75f },
        { 4157.02f, -8146.87f },
        { 3396.03f, -5840.13f }
    },
    {
        { -838.62f, 5886.36f },
        { -1147.14f, 4725.04f },
        { 1167.35f, 4532.56f },
        { 44.7065f, 6125.02f }
    },
    {
        { -1147.14f, 4725.04f },
        { -1076.5f, 3457.79f },
        { 284.037f, 3936.77f },
        { 1167.35f, 4532.56f }
    },
    {
        { -1076.5f, 3457.79f },
        { -709.654f, 890.018f },
        { -191.961f, 716.243f },
        { 284.037f, 3936.77f }
    },
    {
        { -709.654f, 890.018f },
        { -1807.28f, -681.211f },
        { -25.2198f, -752.311f },
        { -191.961f, 716.243f }
    },
    {
        { -1807.28f, -681.211f },
        { -1839.29f, -2118.39f },
        { 117.376f, -1870.74f },
        { -25.2198f, -752.311f }
    },
    {
        { -1839.29f, -2118.39f },
        { -1871.32f, -3340.69f },
        { 188.523f, -3296.13f },
        { 117.376f, -1870.74f }
    },
    {
        { -1871.32f, -3340.69f },
        { -1712.23f, -4651.02f },
        { 354.648f, -4437.29f },
        { 188.523f, -3296.13f }
    },
    {
        { -1712.23f, -4651.02f },
        { -1701.9f, -6955.86f },
        { 642.348f, -6544.11f },
        { 354.648f, -4437.29f }
    },
    {
        { -3827.0f, 6201.2f },
        { -3646.61f, 5177.25f },
        { -1147.14f, 4725.04f },
        { -838.62f, 5886.36f }
    },
    {
        { -3646.61f, 5177.25f },
        { -3279.58f, 3141.82f },
        { -1076.5f, 3457.79f },
        { -1147.14f, 4725.04f }
    },
    {
        { -3279.58f, 3141.82f },
        { -3400.63f, 712.058f },
        { -709.654f, 890.018f },
        { -1076.5f, 3457.79f }
    },
    {
        { -3400.63f, 712.058f },
        { -3588.53f, -1811.89f },
        { -1807.28f, -681.211f },
        { -709.654f, 890.018f }
    },
    {
        { -3588.53f, -1811.89f },
        { -3589.41f, -2226.25f },
        { -1839.29f, -2118.39f },
        { -1807.28f, -681.211f }
    },
    {
        { -3589.41f, -2226.25f },
        { -4175.05f, -3332.38f },
        { -1871.32f, -3340.69f },
        { -1839.29f, -2118.39f }
    },
    {
        { -4175.05f, -3332.38f },
        { -3801.03f, -4834.05f },
        { -1712.23f, -4651.02f },
        { -1871.32f, -3340.69f }
    },
    {
        { -3801.03f, -4834.05f },
        { -3830.31f, -6239.63f },
        { -1701.9f, -6955.86f },
        { -1712.23f, -4651.02f }
    },
    {
        { -5834.84f, 6134.23f },
        { -5978.85f, 4977.02f },
        { -3646.61f, 5177.25f },
        { -3827.0f, 6201.2f }
    },
    {
        { -5978.85f, 4977.02f },
        { -5775.23f, 3075.73f },
        { -3279.58f, 3141.82f },
        { -3646.61f, 5177.25f }
    },
    {
        { -5775.23f, 3075.73f },
        { -5680.39f, 1315.8f },
        { -3400.63f, 712.058f },
        { -3279.58f, 3141.82f }
    },
    {
        { -5680.39f, 1315.8f },
        { -5609.17f, -347.977f },
        { -3588.53f, -1811.89f },
        { -3400.63f, 712.058f }
    },
    {
        { -5609.17f, -347.977f },
        { -5537.9f, -1845.81f },
        { -3589.41f, -2226.25f },
        { -3588.53f, -1811.89f }
    },
    {
        { -5537.9f, -1845.81f },
        { -5519.13f, -3367.57f },
        { -4175.05f, -3332.38f },
        { -3589.41f, -2226.25f }
    },
    {
        { -5519.13f, -3367.57f },
        { -5632.95f, -4841.78f },
        { -3801.03f, -4834.05f },
        { -4175.05f, -3332.38f }
    },
    {
        { -5632.95f, -4841.78f },
        { -5585.43f, -6268.44f },
        { -3830.31f, -6239.63f },
        { -3801.03f, -4834.05f }
    },
    {
        { -7307.25f, 5464.52f },
        { -7201.18f, 2861.95f },
        { -5775.23f, 3075.73f },
        { -5978.85f, 4977.02f }
    },
    {
        { -7201.18f, 2861.95f },
        { -7129.96f, 936.168f },
        { -5680.39f, 1315.8f },
        { -5775.23f, 3075.73f }
    },
    {
        { -7129.96f, 936.168f },
        { -7234.68f, -939.216f },
        { -5609.17f, -347.977f },
        { -5680.39f, 1315.8f }
    },
    {
        { -7234.68f, -939.216f },
        { -7225.01f, -1798.25f },
        { -5537.9f, -1845.81f },
        { -5609.17f, -347.977f }
    },
    {
        { -7225.01f, -1798.25f },
        { -7177.49f, -3272.46f },
        { -5519.13f, -3367.57f },
        { -5537.9f, -1845.81f }
    },
    {
        { -7177.49f, -3272.46f },
        { -7177.49f, -4841.78f },
        { -5632.95f, -4841.78f },
        { -5519.13f, -3367.57f }
    },
    {
        { -8946.98f, 5263.6f },
        { -8980.45f, 2752.17f },
        { -7201.18f, 2861.95f },
        { -7307.25f, 5464.52f }
    },
    {
        { -8980.45f, 2752.17f },
        { -8980.45f, 910.454f },
        { -7129.96f, 936.168f },
        { -7201.18f, 2861.95f }
    },
    {
        { -8980.45f, 910.454f },
        { -8980.45f, -998.234f },
        { -7234.68f, -939.216f },
        { -7129.96f, 936.168f }
    }
};

/*
================
CheckAreaGridDC

The same for the course of the consoles
================
*/
int CheckAreaGridDC(NLpoint3 *pos, int num)
{
    int i;
    int num_p;

    if (num < 0 || num >= 96) {
        num = 0;
    }
    num_p = num + 1;
    if (num_p >= 96) {
        num_p = 0;
    }

    for (i = 96 / 2; i != 0; i--) {
        if (Check2DXZ(pos, (PointXZ *) grid_dc_tbl[num])) {
            return num;
        }
        if (Check2DXZ(pos, (PointXZ *) grid_dc_tbl[num_p])) {
            return num_p;
        }
        if (--num < 0) {
            num = 96 - 1;
        }
        if (++num_p >= 96) {
            num_p = 0;
        }
    }
    return GRID_NONE;
}

/*
================
MakeIndexList

The squares of the grid that something passes on its way from pos along vec, in their order, into index_g_list, and into
index_f_list the part of the way after which it leaves each. The list has room for ten, and ends with NULL.
================
*/
static void MakeIndexList(NLpoint3 *pos, NLvector *vec)
{
    int gx;
    int gz;
    int dgx;
    int dgz;
    int idx;
    int i;
    Float t;
    Float tx;
    Float tz;
    Float threshold_x;
    Float threshold_z;
    Float threshold_dx;
    Float threshold_dz;

    gx = nlFloor(pos->x / grid.width);
    gz = nlFloor(pos->z / grid.width);
    dgx = nlFloor((pos->x + vec->x) / grid.width) - gx;
    dgz = nlFloor((pos->z + vec->z) / grid.width) - gz;
    gx -= grid.min_x;
    gz -= grid.min_z;
    idx = gx + grid.width_x * gz;
    if (idx < 0 || idx >= grid.max_num) {
        index_g_list[0] = NULL;
        return;
    }
    if (dgx == 0 && dgz == 0) {
        index_g_list[0] = CollisionIndex[idx];
        index_f_list[0] = FLT_MAX;
        return;
    }

    // where the next line of the grid is, in both directions
    threshold_x = (gx + grid.min_x) * grid.width;
    if (dgx > 0) {
        threshold_x += grid.width;
        threshold_dx = grid.width;
    } else {
        threshold_dx = -grid.width;
    }
    threshold_z = (gz + grid.min_z) * grid.width;
    if (dgz > 0) {
        threshold_z += grid.width;
        threshold_dz = grid.width;
    } else {
        threshold_dz = -grid.width;
    }

    if (dgz == 0) {
        dgx = dgx > 0 ? 1 : dgx < 0 ? -1 : 0;
        tx = (threshold_x - pos->x) / vec->x;
        tz = FLT_MAX;
    } else if (dgx == 0) {
        dgz = dgz > 0 ? 1 : dgz < 0 ? -1 : 0;
        tx = FLT_MAX;
        tz = (threshold_z - pos->z) / vec->z;
    } else {
        dgx = dgx > 0 ? 1 : dgx < 0 ? -1 : 0;
        dgz = dgz > 0 ? 1 : dgz < 0 ? -1 : 0;
        tx = (threshold_x - pos->x) / vec->x;
        tz = (threshold_z - pos->z) / vec->z;
    }

    for (i = 0; i < 10; i++) {
        index_g_list[i] = CollisionIndex[idx];
        if (tx < tz) {
            t = tx;
            threshold_x += threshold_dx;
            gx += dgx;
            tx = (threshold_x - pos->x) / vec->x;
        } else {
            t = tz;
            threshold_z += threshold_dz;
            tz = (threshold_z - pos->z) / vec->z;
            gz += dgz;
        }
        if (t > 1.0f) {
            index_f_list[i] = FLT_MAX;
            break;
        }
        index_f_list[i] = t;
        idx = gx + grid.width_x * gz;
        if (idx < 0 || idx >= grid.max_num) {
            if (i < 9) {
                index_g_list[i + 1] = NULL;
            }
            index_f_list[i] = FLT_MAX;
            break;
        }
    }
    index_f_list[9] = FLT_MAX;
}

/*
================
PutCollisionObj

Showed the ground around a place while the game was being made: PutGridPoly and PutCollisionPoly do nothing. num gets how many
triangles and squares there are; the result is their list.
================
*/
Colli **PutCollisionObj(NLpoint3 *pos, int *num)
{
    int gx;
    int gz;
    int idx;
    int i;
    Colli **ptr;

    gx = nlFloor(pos->x / grid.width);
    gz = nlFloor(pos->z / grid.width);
    gx -= grid.min_x;
    gz -= grid.min_z;
    idx = gx + grid.width_x * gz;
    if (idx < 0 || idx >= grid.max_num || !CollisionIndex[idx]) {
        return NULL;
    }

    // BUG: this file has no prototype of the function, so three doubles are passed where it expects floats
    PutGridPoly(gx + grid.min_x, gz + grid.min_z, CollisionIndex[idx]->max, CollisionIndex[idx]->min, grid.width);

    ptr = CollisionIndex[idx]->colli;
    i = CollisionIndex[idx]->num;
    for (*num = i; i; i--) {
        PutCollisionPoly(*ptr++);
    }
    return CollisionIndex[idx]->colli;
}

/*
================
PutGrid

Shows the areas of the arcade version's course as a map in lines, with the one that pos lies in enlarged and in another
color, and pos as a dot
================
*/
void PutGrid(NLpoint3 *pos)
{
    static int num = -1;
    NLpoint3 po;
    NLpoint3 p;
    Uint32 color;
    Float z;
    Float bi;
    int i;
    int j;

    num = CheckAreaGrid(pos, num);
    p.x = pos->x * 0.00001f;
    p.z = -0.5f;
    p.y = -pos->z * 0.00001f;
    nlSingleLine(&p, &p, 0xFF00FF00);

    for (i = 0; i < GRID_NUM_MAX; i++) {
        if (i == num) {
            color = 0xFFFF0000;
            z = -0.5f;
            bi = 0.00001f;
        } else {
            color = 0xFF00FF00;
            z = -1.0f;
            bi = 0.00002f;
        }

        po.x = grid_tbl[i][3].x * bi;
        po.y = -grid_tbl[i][3].z * bi;
        po.z = z;
        for (j = 0; j < 4; j++) {
            p.x = grid_tbl[i][j].x * bi;
            p.z = z;
            p.y = -grid_tbl[i][j].z * bi;
            nlSingleLine(&po, &p, color);
            po = p;
        }
    }
}
