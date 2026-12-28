// packm.c -- PAL screen settings, the taxi's guide arrow, sound modes and angles

#include "common.h"

const Uint16 pal_count_tbl[] = { txn_ST_palhz_count1, txn_ST_palhz_count2, txn_ST_palhz_count3, txn_ST_palhz_count4, txn_ST_palhz_count5 };
const Uint16 pal_guide_e_tbl[] = { txn_ST_palhz_guide50_e, txn_ST_palhz_guide60_e, txn_ST_palhz_guidetest_e };
const Uint16 pal_guide_f_tbl[] = { txn_ST_palhz_guide50_f, txn_ST_palhz_guide60_f, txn_ST_palhz_guidetest_f };
const Uint16 pal_guide_g_tbl[] = { txn_ST_palhz_guide50_g, txn_ST_palhz_guide60_g, txn_ST_palhz_guidetest_g };
const Uint16 pal_guide_s_tbl[] = { txn_ST_palhz_guide50_s, txn_ST_palhz_guide60_s, txn_ST_palhz_guidetest_s };

float tmp_float1;
float tmp_float2;
int tmp_int1;
int tmp_int2;
NLvector tmp_vec1;
NLvector tmp_vec2;
int PALMode;
static int pal_sel;
static int pal_count;
static NLsprarg pal_spr;
static NLpoint3 navi_posA;
static int navi_spA;
static int navi_spnumA;
static int navi_lenA;
static NLpoint3 navi_posB;
static int navi_spB;
static int navi_spnumB;
static int navi_lenB;
static NLpoint3 navi_posC;
static int navi_spC;
static int navi_spnumC;
static float navi_lenC;

/*
================
PAL_FreeTexture

Frees the pictures for the 50 or 60 Hz choice. The instructions default to English
================
*/
void PAL_FreeTexture(void)
{
    nlSetCommonTextureOffset(txn_ST_palhz_count1);
    nlSpriteFreeTexture(NL_thd_spr_pal, NULL);

    switch (NowLanguage) {
    case _LANG_GERMAN:
        nlSetCommonTextureOffset(txn_ST_palhz_guide50_g);
        nlSpriteFreeTexture(NL_thd_spr_pger, NULL);
        break;
    case _LANG_FRENCH:
        nlSetCommonTextureOffset(txn_ST_palhz_guide50_f);
        nlSpriteFreeTexture(NL_thd_spr_pfre, NULL);
        break;
    case _LANG_SPANISH:
        nlSetCommonTextureOffset(txn_ST_palhz_guide50_s);
        nlSpriteFreeTexture(NL_thd_spr_pspa, NULL);
        break;
    case _LANG_ENGLISH:
    default:
        nlSetCommonTextureOffset(txn_ST_palhz_guide50_e);
        nlSpriteFreeTexture(NL_thd_spr_peng, NULL);
        break;
    }
}

/*
================
PAL_SettingLoop

Nothing: the choice between 50 and 60 Hz isn't in this version
================
*/
void PAL_SettingLoop(void)
{
    return;

    // This part is never reached. The game has nothing left of it but the names of the files, in this order. guess: the functions that load them
    Res_LoadAll("sprites\\sprPAL.all", NULL);

    switch (NowLanguage) {
    case _LANG_GERMAN:
        Res_Load("sprPGER.BIN", NULL);
        break;
    case _LANG_FRENCH:
        Res_Load("sprPFRE.BIN", NULL);
        break;
    case _LANG_SPANISH:
        Res_Load("sprPSPA.BIN", NULL);
        break;
    case _LANG_ENGLISH:
    default:
        Res_LoadAll("sprites\\sprPENG.all", NULL);
        break;
    }
}

// Number of points on each guide, in the order of cs_crazy_DC_guide_tbl_Num
static const int route_count[] = { 42, 10, 9, 20, 9, 22, 32, 26, 10 };

// For a < b, route_tbl[a][b - a - 1] lists up to three paths from guide a to guide b.
// Each path gives the guide numbers in order, with -1 for unused places.
// The flags below give the direction on each guide. A 1 follows the points in order, a -1 in reverse.
// The second path from 0 to 5 goes through 7 even though guides 0 and 7 have no common endpoint.
static ROUTE_TBL route_tbl0[] = {
    { { { 0, 1, -1, -1, -1 },  { 0, 2, 1, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, 1 },             { 1, -1, -1 } } },
    { { { 0, 2, -1, -1, -1 },  { 0, 1, 2, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, -1 },             { -1, 1, 1 } } },
    { { { 0, 3, -1, -1, -1 },  { 0, 1, 2, 3, -1 },    { 0, 1, 8, 4, 3 } },
      { { 1, 1 },              { -1, 1, 1, 1 },       { -1, 1, -1, -1, -1 } } },
    { { { 0, 3, 4, -1, -1 },   { 0, 1, 8, 4, -1 },    { 0, 2, 8, 4, -1 } },
      { { 1, 1, 1 },           { -1, 1, -1, -1 },     { 1, -1, -1, -1 } } },
    { { { 0, 3, 5, -1, -1 },   { 0, 7, 5, -1, -1 },   { 0, 1, 8, 4, 5 } },
      { { 1, 1, 1 },           { -1, -1, -1 },        { -1, 1, -1, -1, 1 } } },
    { { { 0, 6, -1, -1, -1 },  { 0, 2, 1, 6, -1 },    { 0, 3, 5, 6, -1 } },
      { { -1, -1 },            { 1, -1, -1, -1 },     { 1, 1, 1, 1 } } },
    { { { 0, 6, 7, -1, -1 },   { 0, 1, 8, 7, -1 },    { 0, 2, 8, 7, -1 } },
      { { -1, -1, 1 },         { -1, 1, -1, -1 },     { 1, -1, -1, -1 } } },
    { { { 0, 1, 8, -1, -1 },   { 0, 2, 8, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, 1, -1 },         { 1, -1, -1 } } }
};

static ROUTE_TBL route_tbl1[] = {
    { { { 1, 2, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { 1, 1 } } },
    { { { 1, 2, 3, -1, -1 },   { 1, 8, 4, 3, -1 },    { -1, -1, -1, -1, -1 } },
      { { 1, 1, 1 },           { 1, -1, -1, -1 } } },
    { { { 1, 8, 4, -1, -1 },   { 1, 2, 3, 4, -1 },    { -1, -1, -1, -1, -1 } },
      { { 1, -1, -1 },         { 1, 1, 1, 1 } } },
    { { { 1, 8, 4, 5, -1 },    { 1, 6, 5, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, -1, -1, 1 },      { -1, -1, -1 } } },
    { { { 1, 6, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { -1, -1 } } },
    { { { 1, 6, 7, -1, -1 },   { 1, 8, 7, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, -1, 1 },         { 1, -1, -1 } } },
    { { { 1, 8, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { 1, -1 } } }
};

static ROUTE_TBL route_tbl2[] = {
    { { { 2, 3, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { 1, 1 } } },
    { { { 2, 3, 4, -1, -1 },   { 2, 8, 4, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, 1, 1 },           { -1, -1, -1 } } },
    { { { 2, 3, 5, -1, -1 },   { 2, 8, 4, 5, -1 },    { 2, 8, 7, 5, -1 } },
      { { 1, 1, 1 },           { -1, -1, -1, 1 },     { -1, -1, -1, -1 } } },
    { { { 2, 1, 6, -1, -1 },   { 2, 8, 7, 6, -1 },    { -1, -1, -1, -1, -1 } },
      { { -1, -1, -1 },        { -1, -1, -1, 1 } } },
    { { { 2, 8, 7, -1, -1 },   { 2, 1, 6, 7, -1 },    { -1, -1, -1, -1, -1 } },
      { { -1, -1, -1 },        { -1, -1, -1, 1 } } },
    { { { 2, 8, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { -1, -1 } } }
};

static ROUTE_TBL route_tbl3[] = {
    { { { 3, 4, -1, -1, -1 },  { 3, 2, 8, 4, -1 },    { -1, -1, -1, -1, -1 } },
      { { 1, 1 },              { -1, -1, -1, -1 } } },
    { { { 3, 5, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { 1, 1 } } },
    { { { 3, 5, 6, -1, -1 },   { 3, 2, 1, 6, -1 },    { 3, 4, 8, 1, 6 } },
      { { 1, 1, 1 },           { -1, -1, -1, -1 },    { 1, 1, 1, -1, -1 } } },
    { { { 3, 5, 7, -1, -1 },   { 3, 4, 7, -1, -1 },   { 3, 2, 8, 7, -1 } },
      { { 1, 1, 1 },           { 1, 1, -1 },          { -1, -1, -1, -1 } } },
    { { { 3, 4, 8, -1, -1 },   { 3, 2, 8, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, 1, 1 },           { -1, -1, -1 } } }
};

static ROUTE_TBL route_tbl4[] = {
    { { { 4, 5, -1, -1, -1 },  { 4, 7, 5, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, 1 },             { 1, -1, -1 } } },
    { { { 4, 5, 6, -1, -1 },   { 4, 7, 6, -1, -1 },   { 4, 8, 1, 6, -1 } },
      { { -1, 1, 1 },          { 1, -1, 1 },          { 1, 1, -1, -1 } } },
    { { { 4, 7, -1, -1, -1 },  { 4, 5, 7, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, -1 },             { -1, 1, 1 } } },
    { { { 4, 8, -1, -1, -1 },  { -1, -1, -1, -1, -1 }, { -1, -1, -1, -1, -1 } },
      { { 1, 1 } } }
};

static ROUTE_TBL route_tbl5[] = {
    { { { 5, 6, -1, -1, -1 },  { 5, 4, 8, 1, 6 },     { -1, -1, -1, -1, -1 } },
      { { 1, 1 },              { -1, 1, 1, -1, -1 } } },
    { { { 5, 7, -1, -1, -1 },  { 5, 4, 7, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { 1, 1 },              { -1, 1, -1 } } },
    { { { 5, 4, 8, -1, -1 },   { 5, 7, 8, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, 1, 1 },          { 1, 1, 1 } } }
};

static ROUTE_TBL route_tbl6[] = {
    { { { 6, 7, -1, -1, -1 },  { 6, 1, 8, 7, -1 },    { -1, -1, -1, -1, -1 } },
      { { -1, 1 },             { 1, 1, -1, -1 } } },
    { { { 6, 7, 8, -1, -1 },   { 6, 1, 8, -1, -1 },   { -1, -1, -1, -1, -1 } },
      { { -1, 1, 1 },          { 1, 1, -1 } } }
};

static ROUTE_TBL route_tbl7[] = {
    { { { 7, 8, -1, -1, -1 },  { 7, 6, 1, 8, -1 },    { -1, -1, -1, -1, -1 } },
      { { 1, 1 },              { -1, 1, 1, -1 } } }
};

static ROUTE_TBL *route_tbl[] = {
    route_tbl0, route_tbl1, route_tbl2, route_tbl3, route_tbl4, route_tbl5, route_tbl6, route_tbl7
};

/*
================
navi_GetRouteDataC

Records the taxi's position and its nearest guide point for the arrow. The search skips the last two guides in grid squares 44 and 55
================
*/
void navi_GetRouteDataC(NLpoint3 *pos, int gr_num)
{
    int i;
    float tmp_len;
    float min_len;
    int tmp_num;
    COURSE_TABLE *ct;

    navi_posC = *pos;
    min_len = 999999.9f;
    ct = &CourseTable[CSTBL_CRAZY_DC_GUIDE_01];
    for (i = 0; i < 9; i++) {
        if ((gr_num == 44 || gr_num == 55) && i == 7) {
            i++;
        } else {
            tmp_len = getNearLineIndex(SEARCH_ALL, ct->csTbl, *ct->num, &tmp_num, pos);
            if (tmp_len < min_len) {
                navi_lenC = min_len = tmp_len;
                navi_spC = i;
                navi_spnumC = tmp_num;
            }
        }
        ct++;
    }
}

/*
================
navi_GetRouteDataB

Records the destination and its nearest guide point for the arrow. Pass -1 to search all nine guides
================
*/
void navi_GetRouteDataB(NLpoint3 *pos, int spl_num)
{
    int i;
    float tmp_len;
    float min_len;
    int tmp_num;
    COURSE_TABLE *ct;

    navi_posB = *pos;
    if (spl_num == -1) {
        min_len = 999999.9f;
        ct = &CourseTable[CSTBL_CRAZY_DC_GUIDE_01];
        for (i = 0; i < 9; i++) {
            tmp_len = getNearLineIndex(SEARCH_ALL, ct->csTbl, *ct->num, &tmp_num, pos);
            if (tmp_len < min_len) {
                navi_lenB = min_len = tmp_len;
                navi_spB = i;
                navi_spnumB = tmp_num;
            }
            ct++;
        }
    } else {
        navi_lenB = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + spl_num].csTbl,
                *CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + spl_num].num, &navi_spnumB, pos);
        navi_spB = spl_num;
    }
}

/*
================
navi_GetRouteYa

Gives the arrow a point three steps ahead on the shortest listed route. With eight steps or fewer to go it points at the destination.
Call navi_GetRouteDataC for the taxi and navi_GetRouteDataB for the destination first
================
*/
void navi_GetRouteYa(NLpoint3 *pos)
{
    int count;
    int count_min;
    int route_num;
    int top_num;
    int i;
    int j;
    ROUTE_TBL *rtbl;

    route_num = 0;
    top_num = 0;

    if (navi_spC == navi_spB) {
        count_min = nlAbs(navi_spnumC - navi_spnumB);
        if (count_min < 9) {
            *pos = navi_posB;
        } else {
            if (navi_spnumB > navi_spnumC) {
                *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC + 3];
            } else {
                *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC - 3];
            }
        }
    } else if (navi_spC < navi_spB) {
        // Count only the part of the first and last guides that the taxi travels.
        rtbl = &route_tbl[navi_spC][navi_spB - navi_spC - 1];
        count_min = 9999;
        for (i = 0; i < 3; i++) {
            if (rtbl->route[i][0] != -1) {
                if (rtbl->flag[i][0] == 1) {
                    count = route_count[navi_spC] - navi_spnumC;
                } else {
                    count = navi_spnumC;
                }

                j = 1;
                while (rtbl->route[i][j] != navi_spB) {
                    count += route_count[rtbl->route[i][j]];
                    j++;
                }

                if (rtbl->flag[i][j] == 1) {
                    count += navi_spnumB;
                } else {
                    count += route_count[navi_spB] - navi_spnumB;
                }

                if (count < count_min) {
                    count_min = count;
                    route_num = i;
                }
            }
        }

        if (count_min < 9) {
            *pos = navi_posB;
        } else {
            if (rtbl->flag[route_num][0] == 1) {
                if (route_count[rtbl->route[route_num][0]] > navi_spnumC + 3) {
                    *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC + 3];
                } else {
                    // The first step past the junction is point zero or the last point of the next guide.
                    if (rtbl->flag[route_num][1] == 1) {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][1]].csTbl
                                + navi_spnumC + 3 - route_count[rtbl->route[route_num][0]]);
                    } else {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][1]].csTbl
                                + route_count[rtbl->route[route_num][1]]
                                - (navi_spnumC + 3 + 1 - route_count[rtbl->route[route_num][0]]));
                    }
                }
            } else {
                if (navi_spnumC - 3 >= 0) {
                    *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC - 3];
                } else {
                    if (rtbl->flag[route_num][1] == 1) {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][1]].csTbl
                                - (navi_spnumC - 3 + 1));
                    } else {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][1]].csTbl
                                + route_count[rtbl->route[route_num][1]] + (navi_spnumC - 3));
                    }
                }
            }
        }
    } else {
        // The table starts at the destination. Keep the taxi's end of the path in top_num.
        rtbl = &route_tbl[navi_spB][navi_spC - navi_spB - 1];
        count_min = 9999;
        for (i = 0; i < 3; i++) {
            if (rtbl->route[i][0] != -1) {
                if (rtbl->flag[i][0] == 1) {
                    count = route_count[navi_spB] - navi_spnumB;
                } else {
                    count = navi_spnumB;
                }

                j = 1;
                while (rtbl->route[i][j] != navi_spC) {
                    count += route_count[rtbl->route[i][j]];
                    j++;
                }

                if (rtbl->flag[i][j] == 1) {
                    count += navi_spnumC;
                } else {
                    count += route_count[navi_spC] - navi_spnumC;
                }

                if (count < count_min) {
                    count_min = count;
                    route_num = i;
                    top_num = j;
                }
            }
        }

        if (count_min < 9) {
            *pos = navi_posB;
        } else {
            if (rtbl->flag[route_num][top_num] == -1) {
                if (route_count[rtbl->route[route_num][top_num]] > navi_spnumC + 3) {
                    *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC + 3];
                } else {
                    if (rtbl->flag[route_num][top_num - 1] == -1) {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][top_num - 1]].csTbl
                                + navi_spnumC + 3 - route_count[rtbl->route[route_num][top_num]]);
                    } else {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][top_num - 1]].csTbl
                                + route_count[rtbl->route[route_num][top_num - 1]]
                                - (navi_spnumC + 3 + 1 - route_count[rtbl->route[route_num][top_num]]));
                    }
                }
            } else {
                if (navi_spnumC - 3 >= 0) {
                    *pos = CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + navi_spC].csTbl[navi_spnumC - 3];
                } else {
                    if (rtbl->flag[route_num][top_num - 1] == -1) {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][top_num - 1]].csTbl
                                - (navi_spnumC - 3 + 1));
                    } else {
                        *pos = *(CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + rtbl->route[route_num][top_num - 1]].csTbl
                                + navi_spnumC + (route_count[rtbl->route[route_num][top_num - 1]] - 3));
                    }
                }
            }
        }
    }
}

/*
================
navi_GetRouteTbl

Estimates the drive from A to B, allowing 500 units per step on the shortest listed route and the distance to the guides at both ends.
Pass -1 for spl_numB to find the nearest guide to B
================
*/
float navi_GetRouteTbl(NLpoint3 *posA, NLpoint3 *posB, int spl_numB)
{
    int i;
    int j;
    float tmp_len;
    float min_len;
    int cs_numA;
    int cs_numB;
    int sp_numA;
    int sp_numB;
    float sp_lenA;
    float sp_lenB;
    int count;
    int count_min;
    int tmp_num;
    ROUTE_TBL *rtbl;
    COURSE_TABLE *ct;

    cs_numA = 0;
    cs_numB = 0;
    sp_numA = 0;
    sp_lenB = 0.0f;
    sp_lenA = 0.0f;

    min_len = 999999.9f;
    ct = &CourseTable[CSTBL_CRAZY_DC_GUIDE_01];
    for (i = 0; i < 9; i++) {
        tmp_len = getNearLineIndex(SEARCH_ALL, ct->csTbl, *ct->num, &tmp_num, posA);
        if (tmp_len < min_len) {
            sp_lenA = min_len = tmp_len;
            cs_numA = i;
            sp_numA = tmp_num;
        }
        ct++;
    }

    if (spl_numB == -1) {
        min_len = 999999.9f;
        ct = &CourseTable[CSTBL_CRAZY_DC_GUIDE_01];
        for (i = 0; i < 9; i++) {
            tmp_len = getNearLineIndex(SEARCH_ALL, ct->csTbl, *ct->num, &tmp_num, posB);
            if (tmp_len < min_len) {
                sp_lenB = min_len = tmp_len;
                cs_numB = i;
                sp_numB = tmp_num;
            }
            ct++;
        }
    } else {
        sp_lenB = getNearLineIndex(SEARCH_ALL, CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + spl_numB].csTbl,
                *CourseTable[CSTBL_CRAZY_DC_GUIDE_01 + spl_numB].num, &sp_numB, posB);
        cs_numB = spl_numB;
    }

    if (cs_numA == cs_numB) {
        count_min = nlAbs(sp_numA - sp_numB);
    } else if (cs_numA < cs_numB) {
        rtbl = &route_tbl[cs_numA][cs_numB - cs_numA - 1];
        count_min = 9999;
        for (i = 0; i < 3; i++) {
            if (rtbl->route[i][0] != -1) {
                if (rtbl->flag[i][0] == 1) {
                    count = route_count[cs_numA] - sp_numA;
                } else {
                    count = sp_numA;
                }

                j = 1;
                while (rtbl->route[i][j] != cs_numB) {
                    count += route_count[rtbl->route[i][j]];
                    j++;
                }

                if (rtbl->flag[i][j] == 1) {
                    count += sp_numB;
                } else {
                    count += route_count[cs_numB] - sp_numB;
                }

                if (count < count_min) {
                    count_min = count;
                }
            }
        }
    } else {
        rtbl = &route_tbl[cs_numB][cs_numA - cs_numB - 1];
        count_min = 9999;
        for (i = 0; i < 3; i++) {
            if (rtbl->route[i][0] != -1) {
                if (rtbl->flag[i][0] == 1) {
                    count = route_count[cs_numB] - sp_numB;
                } else {
                    count = sp_numB;
                }

                j = 1;
                while (rtbl->route[i][j] != cs_numA) {
                    count += route_count[rtbl->route[i][j]];
                    j++;
                }

                if (rtbl->flag[i][j] == 1) {
                    count += sp_numA;
                } else {
                    count += route_count[cs_numA] - sp_numA;
                }

                if (count < count_min) {
                    count_min = count;
                }
            }
        }
    }

    tmp_len = count_min * 500.0 + sp_lenA + sp_lenB;
    return tmp_len;
}

/*
================
navi_GetRoutePos

Leaves both positions unchanged and returns no usable value
================
*/
int navi_GetRoutePos(NLpoint3 *posC, NLpoint3 *posY)
{
}

/*
================
aica_mono

Selects mono on the arcade board. On the PlayStation 2 this writes to ordinary memory
================
*/
void aica_mono(void)
{
    Uint32 n;

    n = *AICA_MASTER;
    n = (n & 0x7FF8) | AICA_MASTER_MONO;
    *AICA_MASTER = n;
}

/*
================
aica_stereo

Selects stereo on the arcade board. On the PlayStation 2 this writes to ordinary memory
================
*/
void aica_stereo(void)
{
    Uint32 n;

    n = *AICA_MASTER;
    n &= 0x7FF8;
    *AICA_MASTER = n;
}

const NLvector F_ZERO = { 0.0f };
const NLvector PF_ZERO = { 0.0f };
AngleR I_ZERO = { 0 };

/*
================
HomingAngle1

Turns toward the target by a fraction of the shorter arc. A tie goes in the negative direction
================
*/
void HomingAngle1(float angle_ratio, Uint16 target_angle, Uint16 *angle)
{
    Uint16 ang1;

    ang1 = target_angle - *angle;
    target_angle = *angle - target_angle;
    if (ang1 >= target_angle) {
        *angle -= (int) (target_angle * angle_ratio);
    } else {
        *angle += (int) (ang1 * angle_ratio);
    }
}

/*
================
Fmod

Returns the remainder after rounding x / y toward zero. The divisor must be nonzero and the quotient must fit in an int
================
*/
float Fmod(float x, float y)
{
    x -= (int) (x / y) * y;
    return x;
}

/*
================
TOANG

Gives the pitch and heading of a direction in units of 1/65536 of a turn. Heading runs from positive z toward negative x
================
*/
void TOANG(float x, float y, float z, Uint16 *xa, Uint16 *ya)
{
    *xa = nlArcTan2(y, nlSqrt(x * x + z * z));
    *ya = nlArcTan2(-x, z);
}

/*
================
TOANG2

Gives the heading in the x-z plane, measured from positive z toward negative x
================
*/
void TOANG2(float x, float z, Uint16 *ya)
{
    *ya = nlArcTan2(-x, z);
}
