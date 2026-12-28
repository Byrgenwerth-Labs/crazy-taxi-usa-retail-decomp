// colli_obj.c -- cars and other things that run into each other: the lists of them, and what happens when two touch

#include "common.h"
#include "nlvect.h"

void SetSpark(NLpoint3 *pos, NLvector *vec, int num);
static Bool CO_Normal(ColliObj *ptr1, ColliObj *ptr2);
static Bool CO_Box2Box(ColliObj *ptr1, ColliObj *ptr2);
static Bool CO_Box2Sphere(ColliObj *ptr1, ColliObj *ptr2);

ColliObjData ColliObjDataTbl[] = {
    { 45.0f, 0.0f, 2500.0f, 1.0f, 1.0f, 0.7f, 3 },
    { 80.0f, 0.0f, 1500.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 80.0f, 0.0f, 1600.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 80.0f, 0.0f, 1600.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 90.0f, 0.0f, 1600.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 85.0f, 0.0f, 1700.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 85.0f, 0.0f, 2400.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 80.0f, 0.0f, 1600.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 85.0f, 0.0f, 2500.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 90.0f, 0.0f, 4000.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 100.0f, 0.0f, 8000.0f, 0.8f, 1.0f, 0.333333f, 2 },
    { 80.0f, 0.0f, 8000.0f, 0.8f, 1.0f, 0.333333f, 1 },
    { 120.0f, 0.0f, 8000.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 100.0f, 0.0f, 8000.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 160.0f, 0.0f, 8000.0f, 0.8f, 1.0f, 0.333333f, 65539 },
    { 0.0f, 0.4f, 60.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 0.0f, 6.0f, 30.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 0.0f, 12.0f, 60.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 0.0f, 9.0f, 1000.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 0.0f, 21.0f, 3000.0f, 0.8f, 1.0f, 0.333333f, 3 },
    { 0.0f, 4.0f, 30.0f, 0.8f, 1.0f, 0.333333f, 3 }
};
Float ColliObjBoxSimpleTbl[][4] = {
    { 10.0f, 11.0f, 23.5f, -30.0f },
    { 8.0f, 14.0f, 19.7f, -20.3f },
    { 9.05f, 14.21f, 23.97f, -26.45f },
    { 9.4f, 15.1f, 24.65f, -29.35f },
    { 9.4f, 15.1f, 30.65f, -35.35f },
    { 9.3f, 15.0f, 22.5f, -24.5f },
    { 9.4f, 19.0f, 23.0f, -27.0f },
    { 9.02f, 14.96f, 23.1f, -25.08f },
    { 9.4f, 18.87f, 21.47f, -24.57f },
    { 11.55f, 28.0f, 30.3f, -34.7f },
    { 16.0f, 45.0f, 43.0f, -44.2f },
    { 16.0f, 44.0f, 112.3f, -24.7f },
    { 12.53f, 32.96f, 55.17f, -70.93f },
    { 13.0f, 35.0f, 42.0f, -42.0f },
    { 12.5f, 36.0f, 80.0f, -80.0f }
};
static Float ColliObjBoxPlayerTbl[][4] = {
    { 10.0f, 11.0f, 23.5f, -30.0f },
    { 9.5f, 10.5f, 23.5f, -29.5f },
    { 9.3f, 10.5f, 22.5f, -27.4f },
    { 9.5f, 11.7f, 22.6f, -28.0f },
    { 9.0f, 8.5f, 20.0f, -21.0f },
    { 9.0f, 8.5f, 20.0f, -21.0f },
    { 9.0f, 8.5f, 20.0f, -21.0f },
    { 9.0f, 8.5f, 20.0f, -21.0f }
};
static Bool (*ColliObjFuncTbl[21][21])();
static ColliObjLink *CO_top[22];
static ColliObjLink *CO_end[22];
static int CO_num[22];
static int CO_num_all;
static int ID1;
static int ID2;
static Float L;
static Float R;
static Float CR;
static Float JR1;
static Float JR2;
static Float RATE;
static ColliObjBox *BOX1;
static ColliObjBox *BOX2;
ColliObjBox ColliObjBoxTbl[15];
static ColliObjLink ColliObjLinkBuffer[256];

/*
================
SetColliObjBoxData

Works out the box of one kind of car from its half width, its height, and how far it reaches to the front and back
================
*/
static void SetColliObjBoxData(int num, Float *tbl)
{
    static const NLvector VecTbl[8] = {
        { 1.0f, 0.0f, 1.0f },
        { -1.0f, 0.0f, 1.0f },
        { -1.0f, 0.0f, -1.0f },
        { 1.0f, 0.0f, -1.0f },
        { 1.0f, 1.0f, 1.0f },
        { -1.0f, 1.0f, 1.0f },
        { -1.0f, 1.0f, -1.0f },
        { 1.0f, 1.0f, -1.0f }
    };
    NLvector vec;
    Float r;
    int i;

    ColliObjBoxTbl[num].wx = tbl[0];
    ColliObjBoxTbl[num].wy = tbl[1];
    ColliObjBoxTbl[num].wz = (tbl[2] - tbl[3]) * 0.5f;

    ColliObjBoxTbl[num].o.x = 0.0f;
    if (num == 0) {
        ColliObjBoxTbl[num].o.y = -3.0f;
    } else {
        ColliObjBoxTbl[num].o.y = 0.0f;
    }
    ColliObjBoxTbl[num].o.z = (tbl[2] + tbl[3]) * 0.5f;

    vec.x = ColliObjBoxTbl[num].wx - 2.0f;
    vec.y = ColliObjBoxTbl[num].wy;
    vec.z = ColliObjBoxTbl[num].wz - 2.0f;
    for (i = 0; i < 8; i++) {
        ColliObjBoxTbl[num].point[i].x = vec.x * VecTbl[i].x;
        ColliObjBoxTbl[num].point[i].y = vec.y * VecTbl[i].y;
        ColliObjBoxTbl[num].point[i].z = vec.z * VecTbl[i].z;
    }

    // the circle around it
    ColliObjDataTbl[num].cr = 0.0f;
    for (i = 0; i < 8; i++) {
        nlAddVector3op(&vec, &ColliObjBoxTbl[num].point[i], &ColliObjBoxTbl[num].o);
        r = nlScalor(&vec);
        if (ColliObjDataTbl[num].cr < r) {
            ColliObjDataTbl[num].cr = r;
        }
    }
    ColliObjDataTbl[num].I /= ColliObjDataTbl[num].m;
}

/*
================
InitColliObj

Empties the lists of all things that others can run into, at the start of a game. The number is that of the player's car.
================
*/
void InitColliObj(int car_type)
{
    // by whether the first and the second are cars, which are boxes; everything else is a sphere
    static Bool (*FuncTbl[2][2])() = {
        { CO_Normal, CO_Box2Sphere },
        { CO_Box2Sphere, CO_Box2Box }
    };
    static int flag_1st = 1;
    int i;
    int j;

    if (flag_1st) {
        for (i = 0; i < 15; i++) {
            SetColliObjBoxData(i, ColliObjBoxSimpleTbl[i]);
        }
        for (i = 0; i < 21; i++) {
            for (j = 0; j < 21; j++) {
                ColliObjFuncTbl[i][j] = FuncTbl[i < 15][j < 15];
            }
        }
        flag_1st = 0;
    }
    SetColliObjBoxData(0, ColliObjBoxPlayerTbl[car_type]);

    for (i = 0; i < 22; i++) {
        CO_top[i] = CO_end[i] = NULL;
        CO_num[i] = 0;
    }
    CO_num_all = 0;

    for (i = 0; i < 256; i++) {
        ColliObjLinkBuffer[i].ID = -1;
    }
}

/*
================
CleanColliObj

Takes everything out of the lists
================
*/
void CleanColliObj(void)
{
    ColliObjLink *ptr;
    ColliObjLink *next;
    int i;

    for (i = 0; i < 22; i++) {
        ptr = CO_top[i];
        while (ptr) {
            next = ptr->next;
            ptr->colliobj->link_address = NULL;
            // BUG: the links lie in ColliObjLinkBuffer, not in memory from nlMalloc
            nlFree(ptr);
            ptr = next;
        }
    }

    for (i = 0; i < 22; i++) {
        CO_top[i] = CO_end[i] = NULL;
        CO_num[i] = 0;
    }
    CO_num_all = 0;
}

/*
================
GetNextColliObjLink

A link that isn't in use, or NULL when all 256 are
================
*/
ColliObjLink *GetNextColliObjLink(void)
{
    int i;
    ColliObjLink *link = ColliObjLinkBuffer;

    for (i = 256; i; i--) {
        if (link->ID == -1) {
            return link;
        }
        link++;
    }
    return NULL;
}

/*
================
ExecColliObj

Lets everything that is close enough run into each other, once in each frame. First the player's car with all others, then
the others by their kinds, then those of one kind among themselves, and at last all cars with the walls. In flag the bit of
each kind that was touched is set, and the highest one for a wall.
================
*/
void ExecColliObj(void)
{
    Uint32 flag;
    ColliObjLink *ptr1;
    ColliObjLink *ptr2;
    ColliObjLink *next;
    ColliObj *colliobj;
    Bool (*func)();

    for (ID1 = 0; ID1 < 22; ID1++) {
        if (CO_num[ID1]) {
            for (ptr1 = CO_top[ID1]; ptr1; ptr1 = ptr1->next) {
                ptr1->colliobj->flag = ptr1->colliobj->flag_j = 0;
            }
        }
    }

    if (CO_num[0]) {
        ID1 = 0;
        BOX1 = &ColliObjBoxTbl[0];
        colliobj = CO_top[0]->colliobj;
        for (ID2 = 1; ID2 < 21; ID2++) {
            if (CO_num[ID2]) {
                flag = ColliObjDataTbl[ID1].flag & ColliObjDataTbl[ID2].flag;
                if (!(flag & 0xFFFF0000) && (flag & 0xFFFF)) {
                    BOX2 = &ColliObjBoxTbl[ID2];
                    JR1 = ColliObjDataTbl[0].jr + ColliObjDataTbl[ID2].cr;
                    JR2 = ColliObjDataTbl[ID2].jr + ColliObjDataTbl[0].cr;
                    if (JR1 > JR2) {
                        R = JR1;
                    } else {
                        R = JR2;
                    }
                    CR = ColliObjDataTbl[ID1].cr + ColliObjDataTbl[ID2].cr;
                    if (R < CR) {
                        R = CR;
                    }
                    RATE = ColliObjDataTbl[ID2].m / (ColliObjDataTbl[ID1].m + ColliObjDataTbl[ID2].m);
                    func = ColliObjFuncTbl[ID1][ID2];
                    for (ptr2 = CO_top[ID2]; ptr2; ptr2 = ptr2->next) {
                        L = nlLength(&colliobj->pos, &ptr2->colliobj->pos);
                        if (L < R) {
                            func(colliobj, ptr2->colliobj);
                        }
                        ptr2->colliobj->distance = L;
                    }
                }
            }
        }

        // things of the last kind only want to know how far away the player is
        for (ptr2 = CO_top[21]; ptr2; ptr2 = ptr2->next) {
            ptr2->colliobj->distance = nlLength(&colliobj->pos, &ptr2->colliobj->pos);
        }
    }

    for (ID1 = 1; ID1 < 21; ID1++) {
        if (CO_num[ID1]) {
            BOX1 = &ColliObjBoxTbl[ID1];
            for (ID2 = ID1 + 1; ID2 < 21; ID2++) {
                if (CO_num[ID2]) {
                    flag = ColliObjDataTbl[ID1].flag & ColliObjDataTbl[ID2].flag;
                    if (!(flag & 0xFFFF0000) && (flag & 0xFFFF)) {
                        BOX2 = &ColliObjBoxTbl[ID2];
                        JR1 = ColliObjDataTbl[ID1].jr + ColliObjDataTbl[ID2].cr;
                        JR2 = ColliObjDataTbl[ID2].jr + ColliObjDataTbl[ID1].cr;
                        if (JR1 > JR2) {
                            R = JR1;
                        } else {
                            R = JR2;
                        }
                        CR = ColliObjDataTbl[ID1].cr + ColliObjDataTbl[ID2].cr;
                        if (R < CR) {
                            R = CR;
                        }
                        RATE = ColliObjDataTbl[ID2].m / (ColliObjDataTbl[ID1].m + ColliObjDataTbl[ID2].m);
                        func = ColliObjFuncTbl[ID1][ID2];
                        for (ptr1 = CO_top[ID1]; ptr1; ptr1 = ptr1->next) {
                            for (ptr2 = CO_top[ID2]; ptr2; ptr2 = ptr2->next) {
                                L = nlLength(&ptr1->colliobj->pos, &ptr2->colliobj->pos);
                                if (L < R) {
                                    func(ptr1->colliobj, ptr2->colliobj);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    for (ID1 = 1; ID1 < 21; ID1++) {
        if (CO_num[ID1] > 1 && !(ColliObjDataTbl[ID1].flag & 0xFFFF0000)) {
            BOX1 = BOX2 = &ColliObjBoxTbl[ID1];
            JR1 = JR2 = ColliObjDataTbl[ID1].jr + ColliObjDataTbl[ID1].cr;
            CR = ColliObjDataTbl[ID1].cr + ColliObjDataTbl[ID1].cr;
            R = JR1;
            if (R < CR) {
                R = CR;
            }
            RATE = 0.5f;
            func = ColliObjFuncTbl[ID1][ID1];
            ID2 = ID1;
            for (ptr1 = CO_top[ID1]; (next = ptr1->next) != NULL; ptr1 = next) {
                for (ptr2 = next; ptr2; ptr2 = ptr2->next) {
                    L = nlLength(&ptr1->colliobj->pos, &ptr2->colliobj->pos);
                    if (L < R) {
                        func(ptr1->colliobj, ptr2->colliobj);
                    }
                }
            }
        }
    }

    for (ID1 = 0; ID1 < 15; ID1++) {
        if (CO_num[ID1]) {
            R = ColliObjDataTbl[ID1].cr;
            for (ptr1 = CO_top[ID1]; ptr1; ptr1 = ptr1->next) {
                if (CheckColliWallBox(ptr1->colliobj, ID1, R)) {
                    ptr1->colliobj->flag |= 0x80000000;
                }
            }
        }
    }
}

/*
================
SetColliObj

Enters a thing that others can run into. ID is its kind: 0 is the player's car, 1 to 14 are other cars. 0 when there is no
room left.
================
*/
Bool SetColliObj(ColliObj *ptr, int ID)
{
    ColliObjLink *link;

    link = GetNextColliObjLink();
    if (!link) {
        ptr->link_address = NULL;
        ptr->distance = FLT_MAX;
        ptr->flag = ptr->flag_j = 0;
        return 0;
    }

    if (!CO_end[ID]) {
        CO_end[ID] = link;
        link->prev = link->next = NULL;
        CO_top[ID] = link;
    } else {
        link->prev = CO_end[ID];
        link->next = NULL;
        CO_end[ID]->next = link;
        CO_end[ID] = link;
    }

    link->colliobj = ptr;
    link->ID = ID;
    ptr->link_address = link;
    ptr->flag = ptr->flag_j = 0;
    CO_num[ID]++;
    CO_num_all++;
    return 1;
}

/*
================
KillColliObj

Takes a thing out again. It doesn't matter if it wasn't entered.
================
*/
void KillColliObj(ColliObj *ptr)
{
    ColliObjLink *p = ptr->link_address;
    int ID;

    if (p) {
        ID = p->ID;
        if (!p->prev) {
            CO_top[ID] = p->next;
        } else {
            p->prev->next = p->next;
        }
        if (!p->next) {
            CO_end[ID] = p->prev;
        } else {
            p->next->prev = p->prev;
        }

        p->ID = -1;
        ptr->link_address = NULL;
        ptr->distance = FLT_MAX;
        ptr->flag = ptr->flag_j = 0;
        CO_num[ID]--;
        CO_num_all--;
    }
}

/*
================
ChangeColliObj

Makes a thing one of another kind
================
*/
void ChangeColliObj(ColliObj *ptr, int ID)
{
    ColliObjLink *p = ptr->link_address;
    int old_ID;    // our name

    if (p && p->ID != ID) {
        old_ID = p->ID;
        if (!p->prev) {
            CO_top[old_ID] = p->next;
        } else {
            p->prev->next = p->next;
        }
        if (!p->next) {
            CO_end[old_ID] = p->prev;
        } else {
            p->next->prev = p->prev;
        }

        if (!CO_end[ID]) {
            CO_end[ID] = p;
            p->prev = p->next = NULL;
            CO_top[ID] = p;
        } else {
            p->prev = CO_end[ID];
            p->next = NULL;
            CO_end[ID]->next = p;
            CO_end[ID] = p;
        }

        p->ID = ID;
        ptr->flag = ptr->flag_j = 0;
        CO_num[old_ID]--;
        CO_num[ID]++;
    }
}

/*
================
CheckJudgeBox2Box

Do any corners of the second car lie in the box of the first one? 0 when the boxes are apart, 1 when they may overlap and no
corner does, 2 with pack filled in: where it is, how deep, and which side is hit. With flag the current matrix is still that
of the test the other way round, and is only turned over.
================
*/
static int CheckJudgeBox2Box(ColliObj *ptr1, ColliObjBox *box1, ColliObj *ptr2, ColliObjBox *box2, BoxPack *pack, int flag)
{
    NLpoint3 pos;
    NLpoint3 hit_pos;
    NLpoint3 o;
    RotateVector *rotv1 = ptr1->etc;
    RotateVector *rotv2 = ptr2->etc;
    NLvector vec;
    NLvector *n;
    Float xp;
    Float xm;
    Float yp;
    Float ym;
    Float zp;
    Float zm;
    Float t;
    int hit_num;
    int i;    // our name

    if (flag) {
        nlQuickInvertMatrix();
    } else {
        nlTranslateV(&ptr1->pos);
        MultiRot4Vec(rotv1);
        nlTranslateV(&box1->o);
        nlQuickInvertMatrix();
        nlTranslateV(&ptr2->pos);
        MultiRot4Vec(rotv2);
        nlTranslateV(&box2->o);
    }

    // the second box as the first one sees it
    xp = yp = zp = -FLT_MAX;
    xm = ym = zm = FLT_MAX;
    for (i = 0; i < 8; i++) {
        nlCalcPoint(&box2->point[i], &pos);
        if (pos.x > xp) {
            xp = pos.x;
        } else if (pos.x < xm) {
            xm = pos.x;
        }
        if (pos.y > yp) {
            yp = pos.y;
        } else if (pos.y < ym) {
            ym = pos.y;
        }
        if (pos.z > zp) {
            zp = pos.z;
        } else if (pos.z < zm) {
            zm = pos.z;
        }
    }
    if (xm > box1->wx || xp < -box1->wx || ym > box1->wy || yp < -box1->wy || zm > box1->wz || zp < -box1->wz) {
        return 0;
    }

    // the middle of the corners that are inside
    hit_pos = ZERO_POINT;
    hit_num = 0;
    for (i = 0; i < 8; i++) {
        nlCalcPoint(&box2->point[i], &pos);
        if (pos.x <= box1->wx && pos.x >= -box1->wx && pos.z <= box1->wz && pos.z >= -box1->wz) {
            pos.y = pos.y < 0.0f ? 0.0f : MIN(pos.y, box1->wy);
            nlAddVector(&hit_pos, &pos);
            hit_num++;
        }
    }

    n = &ZERO_POINT;
    if (hit_num) {
        nlScaleVector(&hit_pos, &hit_pos, 1.0f / hit_num);
        nlGetTranslate(&o);
        nlSubVector3op(&vec, &hit_pos, &o);

        // the side through which they came in, on the line from the second box's middle
        pack->t = -FLT_MAX;
        if (vec.x > 0.0f) {
            t = (-box1->wx - o.x) / vec.x;
            if (t > pack->t) {
                pack->t = t;
                n = &Exm;
            }
        } else if (vec.x < 0.0f) {
            t = (box1->wx - o.x) / vec.x;
            if (t > pack->t) {
                pack->t = t;
                n = &Exp;
            }
        }
        if (vec.z > 0.0f) {
            t = (-box1->wz - o.z) / vec.z;
            if (t > pack->t) {
                pack->t = t;
                n = &Ezm;
            }
        } else if (vec.z < 0.0f) {
            t = (box1->wz - o.z) / vec.z;
            if (t > pack->t) {
                pack->t = t;
                n = &Ezp;
            }
        }
        pack->t = nlInnerProduct(n, &vec) * (1.0f - pack->t);

        nlPushUnitMatrix();
        nlTranslateV(&ptr1->pos);
        MultiRot4Vec(rotv1);
        nlTranslateV(&box1->o);
        nlCalcPoint(&hit_pos, &pack->pos);
        nlCalcVector(n, &pack->n);
        nlCalcVector(&vec, &pack->vec);
        nlPopMatrix(1);
        return 2;
    }
    return 1;
}

/*
================
CheckJudgeVector

Notes in flag_j that a thing of the kind ID is near and right in front of the first car
================
*/
static void CheckJudgeVector(ColliObj *ptr1, ColliObj *ptr2, int ID)
{
    NLvector v;
    RotateVector *rotv = ptr1->etc;

    nlSubVector3op(&v, &ptr2->pos, &ptr1->pos);
    nlUnitVector(&v);
    if (nlInnerProduct(&v, &rotv->vz) > 0.939f) {
        ptr1->flag_j |= 1 << ID;
    }
}

/*
================
CO_Normal

Two spheres: both are pushed apart by their weights, and bounce
================
*/
static Bool CO_Normal(ColliObj *ptr1, ColliObj *ptr2)
{
    Float l;
    Float t;
    NLvector n;

    if (L == 0.0f) {
        ptr1->pos.x += ColliObjDataTbl[ID1].cr;
        ptr2->pos.x -= ColliObjDataTbl[ID2].cr;
    } else if (L < CR) {
        nlSubVector3op(&n, &ptr2->pos, &ptr1->pos);
        nlUnitVector(&n);

        l = CR - L;
        t = RATE * l;
        ptr1->pos.x -= n.x * t;
        ptr1->pos.y -= n.y * t;
        ptr1->pos.z -= n.z * t;
        t -= l;
        ptr2->pos.x -= n.x * t;
        ptr2->pos.y -= n.y * t;
        ptr2->pos.z -= n.z * t;

        t = nlInnerProduct(&n, &ptr1->vec) - nlInnerProduct(&n, &ptr2->vec);
        if (t > 0.0f) {
            t *= ColliObjDataTbl[ID1].reflect + ColliObjDataTbl[ID2].reflect;
            nlGetAverageVector(&ptr1->vec, &n, 1.0f, -t * RATE, &ptr1->vec);
            nlGetAverageVector(&ptr2->vec, &n, 1.0f, t * (1.0f - RATE), &ptr2->vec);
        }
        ptr1->flag |= 1 << ID2;
        ptr2->flag |= 1 << ID1;
    } else {
        if (L < JR1) {
            ptr1->flag_j |= 1 << ID2;
        }
        if (L < JR2) {
            ptr2->flag_j |= 1 << ID1;
        }
    }
    return 1;
}

/*
================
CO_Box2Box

Two cars: both are pushed apart, and their speed and turn change. If one is the player's, sparks fly, and the other one
notes how fast it is passed and at which angle it is hit. Its ColliObjBrush has to lie behind the RotateVector in etc.
================
*/
static Bool CO_Box2Box(ColliObj *ptr1, ColliObj *ptr2)
{
    static BoxPack pack1;
    static BoxPack pack2;
    int flag1;
    int flag2;

    if (ID1 == 0) {
        RotateVector *rotv = ptr2->etc;
        ColliObjBrush *brush = (ColliObjBrush *) (rotv + 1);

        if (L < ColliObjDataTbl[0].jr) {
            NLvector v;

            brush->flag = 1;
            brush->relative_sp = nlUnitVectorsd(&ptr1->vec, &v);
            brush->relative_sp -= nlInnerProduct(&v, &ptr2->vec);
        } else {
            brush->flag = 0;
        }
    }

    if (L < CR) {
        nlPushUnitMatrix();
        flag1 = CheckJudgeBox2Box(ptr1, BOX1, ptr2, BOX2, &pack1, 0);
        if (flag1) {
            flag2 = CheckJudgeBox2Box(ptr2, BOX2, ptr1, BOX1, &pack2, 1);
        } else {
            flag2 = 0;
        }
        nlPopMatrix(1);

        if (flag1 && flag2) {
            Float t;
            RotateVector *rotv;
            NLpoint3 pos;
            NLpoint3 p1;
            NLpoint3 p2;
            NLvector vec1;
            NLvector vec2;
            NLvector n;
            NLvector mv;
            NLvector v;

            pos = n = mv = ZERO_POINT;
            if (flag1 == 2) {
                nlAddVector(&n, &pack1.n);
                nlScaleVector(&v, &pack1.n, pack1.t);
                nlAddVector(&mv, &v);
                nlAddVector(&pos, &pack1.pos);
            }
            if (flag2 == 2) {
                nlSubVector(&n, &pack2.n);
                nlScaleVector(&v, &pack2.n, pack2.t);
                nlSubVector(&mv, &v);
                nlAddVector(&pos, &pack2.pos);
            }
            if (flag1 == 2 && flag2 == 2) {
                nlScaleVector(&mv, &mv, 0.5f);
                nlScaleVector(&pos, &pos, 0.5f);
                nlUnitVector(&n);
            }

            nlSubVector3op(&p1, &pos, &ptr1->pos);
            nlSubVector3op(&p2, &pos, &ptr2->pos);
            vec1 = ptr1->vec;
            vec2 = ptr2->vec;
            t = nlInnerProduct(&n, &vec1) - nlInnerProduct(&n, &vec2);
            if (t > 0.0f) {
                t *= ColliObjDataTbl[ID1].reflect + ColliObjDataTbl[ID2].reflect;
                nlScaleVector(&vec1, &n, t);
                if (ID1 == 0) {
                    ColliObjBrush *brush;

                    rotv = ptr2->etc;
                    brush = (ColliObjBrush *) (rotv + 1);
                    ptr2->force = t * RATE;
                    nlUnitVectorsd(&ptr1->vec, &v);
                    brush->ip = nlInnerProduct(&v, &n);

                    flag1 = nlAbs(ptr2->force * 2.0f);
                    if (brush->ip < 0.1f) {
                        flag1 += (int) nlAbs(brush->ip * 20.0f) + 2;
                    }
                    if (flag1 > 0) {
                        rotv = ptr1->etc;
                        nlPushUnitMatrix();
                        nlTranslateV(&ptr1->pos);
                        MultiRot4Vec(rotv);
                        nlPushMatrix(NULL);
                        nlQuickInvertMatrix();
                        nlCalcPoint(&pos, &pos);
                        nlPopMatrix(1);
                        pos.y = 5.0f;
                        nlCalcPoint(&pos, &pos);
                        nlPopMatrix(1);
                        SetSpark(&pos, &ptr1->vec, flag1);
                    }
                }

                nlScaleVector(&vec2, &vec1, RATE);
                t = nlInnerProduct(&n, &p1);
                t *= -t;
                t += nlScalor2(&p1);
                t = nlSqrt(t);
                t *= ColliObjDataTbl[ID1].rate / ColliObjDataTbl[ID1].cr;
                nlScaleVector(&v, &vec2, 1.0f - t);
                nlSubVector(&ptr1->vec, &v);
                nlOuterProduct(&p1, &vec2, &v);
                nlScaleVector(&v, &v, t * ColliObjDataTbl[ID1].I);
                rotv = ptr1->etc;
                nlSubVector(&rotv->moment, &v);

                nlScaleVector(&vec2, &vec1, 1.0f - RATE);
                t = nlInnerProduct(&n, &p2);
                t *= -t;
                t += nlScalor2(&p2);
                t = nlSqrt(t);
                t *= ColliObjDataTbl[ID2].rate / ColliObjDataTbl[ID2].cr;
                nlScaleVector(&v, &vec2, 1.0f - t);
                nlAddVector(&ptr2->vec, &v);
                nlOuterProduct(&p2, &vec2, &v);
                nlScaleVector(&v, &v, t * ColliObjDataTbl[ID2].I);
                rotv = ptr2->etc;
                nlAddVector(&rotv->moment, &v);
            }

            nlScaleVector(&v, &mv, RATE);
            nlAddVector(&ptr1->pos, &v);
            nlScaleVector(&v, &mv, 1.0f - RATE);
            nlSubVector(&ptr2->pos, &v);
            ptr1->flag |= 1 << ID2;
            ptr2->flag |= 1 << ID1;
            return 1;
        }
    }

    if (L < JR1) {
        CheckJudgeVector(ptr1, ptr2, ID2);
    }
    if (L < JR2) {
        CheckJudgeVector(ptr2, ptr1, ID1);
    }
    return 1;
}

/*
================
CO_Box2Sphere

A car and something round. Only the round thing is pushed away; both change their speed.
================
*/
static Bool CO_Box2Sphere(ColliObj *ptr1, ColliObj *ptr2)
{
    RotateVector *rotv;
    NLpoint3 pos;
    NLvector vec;
    NLvector n;
    NLvector *ptr;
    Float wx;
    Float wy;
    Float wz;
    Float t = 0.0f;
    Float r;

    if (L < CR) {
        rotv = ptr1->etc;
        r = ColliObjDataTbl[ID2].cr;
        wx = r + BOX1->wx;
        wy = r + BOX1->wy;
        wz = r + BOX1->wz;
        nlPushUnitMatrix();
        nlTranslateV(&ptr1->pos);
        MultiRot4Vec(rotv);
        nlTranslateV(&BOX1->o);
        nlPushMatrix(NULL);
        nlQuickInvertMatrix();
        nlCalcPoint(&ptr2->pos, &pos);
        nlPopMatrix(1);

        if (pos.x <= -wx || pos.x >= wx || pos.y <= 0.0f || pos.y >= wy || pos.z <= -wz || pos.z >= wz) {
            nlPopMatrix(1);
        } else {
            // the side that is the nearest, or the top if the middle is deep inside
            ptr = NULL;
            r *= 2.0f;
            if (pos.x > 0.0f) {
                wx -= pos.x;
                if (wx < r) {
                    t = wx;
                    ptr = &Exp;
                }
            } else {
                wx += pos.x;
                if (wx < r) {
                    t = wx;
                    ptr = &Exm;
                }
            }
            if (pos.z > 0.0f) {
                wz -= pos.z;
                // BUG: r where the back has t, so that the front wins although a side is nearer
                if (wz < r) {
                    t = wz;
                    ptr = &Ezp;
                }
            } else {
                wz += pos.z;
                if (wz < t) {
                    t = wz;
                    ptr = &Ezm;
                }
            }
            if (!ptr) {
                t = wy - pos.y;
                ptr = &Eyp;
            }

            nlCalcVector(ptr, &n);
            nlPopMatrix(1);
            nlScaleVector(&vec, &n, t);
            nlAddVector(&ptr2->pos, &vec);

            t = nlInnerProduct(&n, &ptr1->vec) - nlInnerProduct(&n, &ptr2->vec);
            if (t > 0.0f) {
                t *= ColliObjDataTbl[ID1].reflect + ColliObjDataTbl[ID2].reflect;
                nlGetAverageVector(&ptr1->vec, &n, 1.0f, -t * RATE, &ptr1->vec);
                nlGetAverageVector(&ptr2->vec, &n, 1.0f, t * (1.0f - RATE), &ptr2->vec);
            }
            if (ID1 == 0) {
                ptr2->force = t * RATE;
            }
            ptr1->flag |= 1 << ID2;
            ptr2->flag |= 1 << ID1;
            return 1;
        }
    }

    if (L < JR1) {
        CheckJudgeVector(ptr1, ptr2, ID2);
    }
    if (L < JR2) {
        ptr2->flag_j |= 1 << ID1;
    }
    return 1;
}
