// nd_sprite_adv.c -- what lies on top of the picture while nobody plays: Sega's logo, the title, the ranking, coins and credits

#include "common.h"

// Bits of adv_spr_flag: what is shown. Our names, after the functions that switch it on and off
#define ADV_SPR_TITLE_LOGO 0x1
#define ADV_SPR_RANKING 0x8

static void Put_Adv_Title_LOGO(void);
static void Put_StartWait_Fade(void);
static void Put_Credits(int credits, int child, int parent);
static void Put_Adv_Rating(void);
static void Put_Ranking(void);
static void Ranking_Title_Bar_Put(void);
static void Rank_Sprite_Swing(void);
static int Zero_Blind_Check(int *value, int num);
static void SEGA_LOGO_Set_Light(void);
static void Adv_Set_Fog(Uint32 color);

int *SEGA_LOGO_Tbl[] = {
    (int *) 288, (int *) 289, (int *) 282, (int *) 283, (int *) 284, (int *) 285, (int *) 286,
    (int *) 281, (int *) 290, (int *) 287
};
int Title_Tbl[] = { 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112 };
Uint16 adv_fgu = 32768;
Uint16 adv_fgd = 127;
Float adv_fg_tbl_parm = 0.1f;
Uint16 sg_ang = 0;
static const NLmatrix ese_spr = { {
        0.003125f, 0.0f, 0.0f, 0.0f, 0.0f, 0.004166667f, 0.0f, 0.0f, 0.0f, 0.0f, -0.00667334f, 0.0f, 0.0f, 0.0f,
        -1.002002f, 1.0f
    } };
VOICEENTRY DJ_Crazy_Taxi[] = {
    { 183, 0, 2147483647 },
    { 0, 0, 0 }
};
VOICEENTRY DJ_Hey_Hey_Crazy[] = {
    { 179, 0, 2147483647 },
    { 0, 0, 0 }
};
Float Red;
Float Gre;
static NLsprarg spr_Rank;
Uint16 adv_spr_flag;
static NLsprarg spr_title;
static NLsprarg spr_Cre;
static NLsprarg spr_AdvStd;
static int Start_Wait_Flag;
static int title_mv_x;
static int title_country;
static int title_voice;
SEGALOGO logo[10];
int Logo_2D_Wait_Time;
NLpoint3 Logo_Mv;
static int Rank_Money[20][8];
static int Rank_Disp_Time;
static int rank_mv;
static int Rank_Bar_mv;
static int Rank_Score_mv[5];
static int Rank_Status;
static int Rank_Swing_Flag;
static Uint16 Rank_Swing_Ang_y;
static float Rank_Swing_Amp;
static float Rank_Swing_Z;
static int Rank_Swing;
static int Rank_Wait_Time;
static int Rank_Disp_Count;
static float Free_Play_X;
static float Insert_Coins_X;
static float Insert_More_Coins_X;
static float Press_Start_X;
static float Rating1_X;
static float Rating2_X;
static float Rating3_X;

/*
================
Init_Adv_Sprite
================
*/
void Init_Adv_Sprite(void)
{
    Init_Adv_Title_LOGO();
    Init_Adv_Global_Parm();
    Init_Adv_Standard();
    Init_Ranking();
}

/*
================
Init_Adv_Global_Parm

Works out where the texts have to begin to stand in the middle.
================
*/
void Init_Adv_Global_Parm(void)
{
    float len;                                              // our name

    adv_spr_flag = 0;
    Start_Wait_Flag = 0;

    pfSetFont(1);
    pfSize(1.0f, 1.0f);
    len = pfLength("FREE PLAY");
    Free_Play_X = nlRoundOff(320.0 - len * 0.5);
    len = pfLength("INSERT COIN(S)");
    Insert_Coins_X = nlRoundOff(320.0 - len * 0.5);
    len = pfLength("INSERT MORE COIN(S)");
    Insert_More_Coins_X = nlRoundOff(320.0 - len * 0.5);
    len = pfLength("Press START button");
    Press_Start_X = nlRoundOff(320.0 - len * 0.5);

    pfSize(1.0f, 1.0f);
    len = pfLength("Parental Advisory Warning");
    Rating1_X = nlRoundOff(320.0 - len * 0.5);
    pfSize(1.0f, 1.0f);
    len = pfLength("This game is classified");
    Rating2_X = nlRoundOff(320.0 - len * 0.5);
    pfSize(1.5f, 1.5f);
    len = pfLength("SUITABLE FOR ALL AGES");
    Rating3_X = nlRoundOff(320.0 - len * 0.5);
}

/*
================
Init_Adv_Title_LOGO
================
*/
void Init_Adv_Title_LOGO(void)
{
    spr_title.x = 0.0f;
    spr_title.y = 0.0f;
    spr_title.z = 500.0f;
    spr_title.zm_x = 1.0f;
    spr_title.zm_y = 1.0f;
    spr_title.u0 = 0.0f;
    spr_title.v0 = 0.0f;
    spr_title.u1 = 1.0f;
    spr_title.v1 = 1.0f;
    spr_title.ang = 0;
    spr_title.attr = 0xA;
    spr_title.trnsl = 1.0f;
    spr_title.listType = 2;

    title_mv_x = 640;
    title_country = 0;
    title_voice = -1;
}

/*
================
Init_Adv_Standard
================
*/
void Init_Adv_Standard(void)
{
    spr_AdvStd.x = 0.0f;
    spr_AdvStd.y = 0.0f;
    spr_AdvStd.z = 0.15f;
    spr_AdvStd.zm_x = 1.0f;
    spr_AdvStd.zm_y = 1.0f;
    spr_AdvStd.u0 = 0.0f;
    spr_AdvStd.v0 = 0.0f;
    spr_AdvStd.u1 = 1.0f;
    spr_AdvStd.v1 = 1.0f;
    spr_AdvStd.ang = 0;
    spr_AdvStd.attr = 0xA;
    spr_AdvStd.trnsl = 1.0f;
    spr_AdvStd.listType = 2;
}

/*
================
Init_SEGA_LOGO

Sets up the camera, fog, light and starting positions for the ten-part Sega logo animation.
================
*/
void Init_SEGA_LOGO(void)
{
    int i;
    SEGALOGO *sgl;

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    sgl = logo;
    for (i = 0; i < 10; i++, sgl++) {
        sgl->pos.x = 320.0f;
        sgl->pos.y = 240.0f;
        sgl->pos.z = 0.0f;
        sgl->ang.x = 0;
        sgl->ang.y = 0;
        sgl->ang.z = 0;
    }

    Logo_2D_Wait_Time = 0;
    Logo_Mv.x = 0.0f;
    Logo_Mv.z = 0.0f;
    Logo_Mv.y = 36.0f;

    SEGA_LOGO_Set_Light();
    Adv_Set_Fog(0xFFFFFF);

    nlObjPutSetLightDirectionF(0.0f, 0.6f, 0.8f);
    nlObjPutSetLightDirectionF(0.732f, 0.732f, 0.732f);
}

/*
================
Init_Ranking

Resets the ranking screen's sprite settings, score digits, slide offsets and timers.
================
*/
void Init_Ranking(void)
{
    int i;
    int j;

    spr_Rank.z = 0.2f;
    spr_Rank.zm_x = 1.0f;
    spr_Rank.zm_y = 1.0f;
    spr_Rank.u0 = 0.0f;
    spr_Rank.v0 = 0.0f;
    spr_Rank.u1 = 1.0f;
    spr_Rank.v1 = 1.0f;
    spr_Rank.ang = 0;
    spr_Rank.attr = 0xA;
    spr_Rank.trnsl = 1.0f;
    spr_Rank.listType = 2;

    for (i = 0; i < 20; i++) {
        if (i < 5) {
            Rank_Score_mv[i] = 0;
        }
        // BUG: Rank_Money has 8 columns, so j = 8 writes past the end of each row
        for (j = 8; j >= 0; j--) {
            Rank_Money[i][j] = 0;
        }
    }

    Rank_Disp_Time = 0;
    rank_mv = 400;
    Rank_Bar_mv = 640;
    Rank_Status = 0;
    Rank_Swing_Flag = 0;
    Rank_Swing_Ang_y = 0;
    Rank_Swing_Amp = 0.5f;
    Rank_Swing_Z = 0.0f;
    Rank_Swing = 0;
    Rank_Wait_Time = 0;
    Rank_Disp_Count = 0;
}

/*
================
Start_Ranking
================
*/
void Start_Ranking(void)
{
    adv_spr_flag = ADV_SPR_RANKING;
    Init_Ranking();
}

/*
================
End_Ranking
================
*/
void End_Ranking(void)
{
    adv_spr_flag = 0;
}

/*
================
execAdvSprite

Draws what is switched on in adv_spr_flag.
================
*/
void execAdvSprite(void)
{
    if (adv_spr_flag & ADV_SPR_TITLE_LOGO) {
        Put_Adv_Title_LOGO();
    }
    if (adv_spr_flag & ADV_SPR_RANKING) {
        Put_Ranking();
    }
}

/*
================
Start_Adv_Title_LOGO

Starts the title logo on its yellow background and plays the Crazy Taxi voice, or shows it dimmed and stationary when voice is -1.
================
*/
void Start_Adv_Title_LOGO(int voice, int country)
{
    nlSetBackColor(0xFFFFC500, 0xFFFFC500, 0xFFFFC500);
    Init_Adv_Title_LOGO();
    title_country = country;
    adv_spr_flag |= ADV_SPR_TITLE_LOGO;
    if (voice == 0) {
        Voice_Request(DJ_Crazy_Taxi, 0, 127, 0);
    } else if (voice == -1) {
        Start_Wait_Flag = 1;
        title_mv_x = 0;
    }
    title_voice = voice;
}

/*
================
End_Adv_Title_LOGO
================
*/
void End_Adv_Title_LOGO(void)
{
    nlSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    adv_spr_flag &= ~ADV_SPR_TITLE_LOGO;
}

/*
================
Put_Adv_Title_LOGO

Slides the Crazy Taxi title logo in from the right, dims the screen behind it when waiting for start,
and prints the Australian version notice when set.
================
*/
static void Put_Adv_Title_LOGO(void)
{
    int i;

    if (Start_Wait_Flag == 1) {
        Put_StartWait_Fade();
    }
    if (title_mv_x > 0) {
        title_mv_x -= 128;
    }

    spr_title.attr = 0xA;
    spr_title.ang = 0;
    for (i = 0; i < 4; i++) {
        nd_SprPut(&spr_title, Title_Tbl[i], (i - 2) * 128 + 368 + title_mv_x, 208.0f);
    }
    nd_SprPut(&spr_title, Title_Tbl[4], title_mv_x + 592, 176.0f);
    nd_SprPut(&spr_title, Title_Tbl[5], title_mv_x + 592, 240.0f);
    for (i = 0; i < 7; i++) {
        nd_SprPut(&spr_title, Title_Tbl[i + 6], (i - 4) * 64 + 336 + title_mv_x, 304.0f);
    }

    spr_title.v0 = 0.0f;
    spr_title.u0 = 0.0f;
    spr_title.v1 = 1.0f;
    spr_title.u1 = 1.0f;
    spr_title.zm_x = 1.0f;
    spr_title.zm_y = 1.0f;
    spr_title.attr = 0;
    nd_SprPut(&spr_title, txn_ST_copyright, title_mv_x + 344, 408.0f);

    spr_title.v0 = 0.0f;
    spr_title.v1 = 1.0f;
    spr_title.zm_y = 1.0f;
    if (title_country == 1) {
        if (title_voice != -1) {
            pfSetFont(1);
            pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
            pfSize(1.0f, 1.0f);
            pfLocate(380.0f, 320.0f);
            pfPuts("AUSTRALIAN VERSION");
        }
    }
}

/*
================
Put_StartWait_Fade

Draws a translucent black rectangle across the screen behind the title logo while waiting for the player to start.
================
*/
static void Put_StartWait_Fade(void)
{
    static int ARed;
    static int AGre;
    static int ABlu;

    spr_AdvStd.sprno = 98;
    spr_AdvStd.attr = 0x2005;
    spr_AdvStd.zm_x = 40.0f;
    spr_AdvStd.zm_y = 30.0f;
    spr_AdvStd.z = 490.0f;
    spr_AdvStd.trnsl = 0.5f;

    nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
    nlSprPut(&spr_AdvStd);
}

/*
================
Put_FreePlay
================
*/
void Put_FreePlay(void)
{
    pfSetFont(1);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfLocate(Free_Play_X, 424.0f);
    pfPuts("FREE PLAY");
}

/*
================
Put_Insert_Coins
================
*/
void Put_Insert_Coins(void)
{
    pfSetFont(1);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfLocate(Insert_Coins_X, 376.0f);
    pfPuts("INSERT COIN(S)");
}

/*
================
Put_Insert_More_Coins
================
*/
void Put_Insert_More_Coins(void)
{
    pfSetFont(1);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfLocate(Insert_More_Coins_X, 376.0f);
    pfPuts("INSERT MORE COIN(S)");
}

/*
================
Put_Press_Start
================
*/
void Put_Press_Start(void)
{
    pfSetFont(1);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfLocate(Press_Start_X, 362.0f);
    pfPuts("Press START button");
}

/*
================
Put_Credits

Draws the centered CREDIT(S) line at the bottom of the screen, clamping credits to 99 and the partial coin fraction to 9/9.
================
*/
static void Put_Credits(int credits, int child, int parent)
{
    float len;                                              // our name

    if (credits > 99) {
        credits = 99;
    }
    if (child > 9) {
        child = 9;
    }
    if (parent > 9) {
        parent = 9;
    }

    pfCleanString();
    pfSetFont(1);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfAddString("CREDIT(S)  ");
    if (credits != 0 || child == 0) {
        pfAddNumber(credits, 0);
    }
    if (child != 0) {
        pfAddString("  ");
        pfAddNumber(child, 0);
        pfAddString("/");
        pfAddNumber(parent, 0);
    }

    len = pfLength(PF_STRING);
    pfLocate(nlRoundOff(320.0 - len * 0.5), 422.0f);
    pfPuts(PF_STRING);
}

/*
================
Put_Adv_Rating

The arcade version's notice of the age that the game is meant for. Nothing calls it here.
================
*/
static void Put_Adv_Rating(void)
{
    AngleR ag = { 0 };

    pfSetFont(1);
    pfColor(0xFF00FF00, 0xFF00FF00, 0xFF00FF00, 0xFF00FF00);
    pfSize(1.0f, 1.0f);
    pfLocate(Rating1_X, 70.0f);
    pfPuts("Parental Advisory Warning");
    pfSize(1.0f, 1.0f);
    pfLocate(Rating2_X, 200.0f);
    pfPuts("This game is classified");
    pfSize(1.5f, 1.5f);
    pfLocate(Rating3_X, 250.0f);
    pfPuts("SUITABLE FOR ALL AGES");

    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfSize(1.0f, 1.0f);
    pfLocate(239.0f, 386.0f);
    pfPutSEGALogo();

    nlObjPutSetFadeColor(0.0f, 0.0f, 1.0f);
    ResetFadeColor();
}

/*
================
Put_Ranking

The twenty best places, five at a time: place and number come one after the other, then name, money and driver. After that the lines slide out to both
sides and the next five begin; after the fourth page the ranking ends.
================
*/
static void Put_Ranking(void)
{
    int i;
    int j;
    int k;
    int score_tbl[8] = { 0 };
    int rank10;                                             // our name
    char ch;                                                // our name

    if (Rank_Status == 2) {
        Rank_Score_mv[0] -= 64;
        Rank_Score_mv[1] += 64;
        Rank_Score_mv[2] -= 64;
        Rank_Score_mv[3] += 64;
        Rank_Score_mv[4] -= 64;
        if (Rank_Score_mv[0] == -640) {
            Rank_Status = 3;
        }
    }
    if (Rank_Status == 3) {
        if (++Rank_Wait_Time >= 60) {
            Rank_Score_mv[0] = 0;
            Rank_Score_mv[1] = 0;
            Rank_Score_mv[2] = 0;
            Rank_Score_mv[3] = 0;
            Rank_Score_mv[4] = 0;
            Rank_Status = 1;
            Rank_Wait_Time = 0;
            Rank_Disp_Time = 10;
            Rank_Disp_Count++;
        }
    }
    if (Rank_Status == 4) {
        if (++Rank_Wait_Time >= 60) {
            End_Ranking();
        }
    }

    Ranking_Title_Bar_Put();
    Rank_Sprite_Swing();
    if (Rank_Status > 0) {
        for (i = 0; i < 5; i++) {
            if (Rank_Disp_Time - 10 >= i * 10) {
                if (Rank_Disp_Time - 10 < 60 && (Rank_Disp_Time - 10) % 10 == 0) {
                    Rank_Swing_Flag = 1;
                    Rank_Swing_Ang_y = 0;
                    Rank_Swing_Amp = 0.5f;
                    Rank_Swing_Z = 0.0f;
                    Rank_Swing++;
                }

                spr_Rank.sprno = txn_ST_R_R_Base;
                if (Rank_Disp_Time - 10 < 60 && (Rank_Disp_Time - 10) / 10 == i) {
                    spr_Rank.zm_x = Rank_Swing_Z + 0.5 + Rank_Score_mv[i];          // the offset in pixels, too; it is 0 here
                    spr_Rank.zm_y = Rank_Swing_Z + 0.5;
                } else {
                    spr_Rank.zm_x = 0.5f;
                    spr_Rank.zm_y = 0.5f;
                }
                spr_Rank.x = Rank_Score_mv[i] + 78;
                spr_Rank.y = i * 60 + 96;
                spr_Rank.z = 0.25f;
                spr_Rank.attr = 0xA;
                spr_Rank.ang = 0;
                nlSprPut(&spr_Rank);

                rank10 = (i + 1 + Rank_Disp_Count * 5) / 10;
                j = (i + 1 + Rank_Disp_Count * 5) % 10;
                nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
                spr_Rank.z = 0.125f;
                if (rank10 != 0) {
                    spr_Rank.sprno = NumericRes[rank10];
                    spr_Rank.x = Rank_Score_mv[i] + 54;
                    nlSprPut(&spr_Rank);
                }
                spr_Rank.sprno = NumericRes[j];
                spr_Rank.x = Rank_Score_mv[i] + 86;
                nlSprPut(&spr_Rank);

                spr_Rank.sprno = txn_ST_R_R_th;
                spr_Rank.x = Rank_Score_mv[i] + 114;
                spr_Rank.y = i * 60 + 100;
                if (rank10 == 0) {
                    if (j == 1) {
                        spr_Rank.sprno = txn_ST_R_R_st;
                    } else if (j == 2) {
                        spr_Rank.sprno = txn_ST_R_R_nd;
                    } else if (j == 3) {
                        spr_Rank.sprno = txn_ST_R_R_rd;
                    }
                }
                nlSprPut(&spr_Rank);
                ResetFadeColor();

                if (Rank_Disp_Time >= 70 && (Rank_Disp_Time - 70) / 10 >= i) {
                    spr_Rank.attr = 0xA;
                    spr_Rank.zm_x = 1.0f;
                    spr_Rank.zm_y = 1.0f;
                    for (j = 0; j < 3; j++) {
                        ch = Taxi_BACKUP.acRanking[CourseMode].topranking[i + Rank_Disp_Count * 5].name[j] - ' ';
                        if (Ranking_Ascii_Table[ch] != 99999999) {
                            spr_Rank.x = j * 34 + 164 + Rank_Score_mv[i];
                            spr_Rank.y = i * 60 + 96;
                            nd_SprPut(&spr_Rank, Ranking_Ascii_Table[ch], spr_Rank.x, spr_Rank.y);
                        }
                    }

                    Money_Array(score_tbl, Taxi_BACKUP.acRanking[CourseMode].topranking[i + Rank_Disp_Count * 5].money, 8);
                    nd_SprPut(&spr_Rank, txn_ST_R_TE_doll, Rank_Score_mv[i] + 274, i * 60 + 96);
                    for (j = 0; j < 8; j++) {
                        k = 0;
                        if (j <= 4) {
                            k += 8;
                        }
                        if (j <= 1) {
                            k += 8;
                        }
                        if (Zero_Blind_Check(score_tbl, j) == 1) {
                            spr_Rank.x = (8 - j) * 26 + Rank_Score_mv[i] + 278 + k;
                            spr_Rank.y = i * 60 + 96;
                            nd_SprPut(&spr_Rank, NumericRank[score_tbl[j]], spr_Rank.x, spr_Rank.y);
                        }
                    }
                    if (score_tbl[5] != 0 || score_tbl[6] != 0 || score_tbl[7] != 0) {
                        nd_SprPut(&spr_Rank, txn_ST_R_TE_con, Rank_Score_mv[i] + 374, i * 60 + 114);
                    }
                    nd_SprPut(&spr_Rank, txn_ST_R_TE_dot, Rank_Score_mv[i] + 460, i * 60 + 114);

                    spr_Rank.attr = 0xA;
                    spr_Rank.sprno = Rank_DrvrName[Taxi_BACKUP.acRanking[CourseMode].topranking[i + Rank_Disp_Count * 5].type];
                    spr_Rank.x = Rank_Score_mv[i] + 588;
                    spr_Rank.y = i * 60 + 96;
                    spr_Rank.zm_x = 1.0f;
                    spr_Rank.zm_y = 1.0f;
                    nlSprPut(&spr_Rank);
                    spr_Rank.attr = 0xA;
                }
            }
        }
        if (Rank_Status == 1 && Rank_Disp_Time >= 290) {
            if (Rank_Disp_Count == 3) {                                         // the last page
                Rank_Status = 4;
            } else {
                Rank_Status = 2;
            }
        }
    }
    Rank_Disp_Time++;
}

/*
================
Ranking_Title_Bar_Put

The bar with the title above the ranking. It comes in from the right; when it has arrived, the ranking itself may begin.
================
*/
static void Ranking_Title_Bar_Put(void)
{
    if (Rank_Bar_mv > 0) {
        Rank_Bar_mv -= 64;
    }
    if (Rank_Status == 0 && Rank_Bar_mv == 0) {
        Rank_Status = 1;
    }

    spr_Rank.sprno = txn_ST_R_B_Ber;
    spr_Rank.x = Rank_Bar_mv + 8;
    spr_Rank.y = 50.0f;
    spr_Rank.z = 0.1f;
    spr_Rank.zm_x = 1.4f;
    spr_Rank.zm_y = 1.0f;
    spr_Rank.attr = 0xA;
    spr_Rank.ang = 0;
    nlSprPut(&spr_Rank);

    spr_Rank.sprno = txn_ST_R_B_Rank;
    spr_Rank.zm_x = 1.0f;
    spr_Rank.x = Rank_Bar_mv + 83;
    nlSprPut(&spr_Rank);

    spr_Rank.sprno = txn_ST_R_B_Name;
    spr_Rank.x = Rank_Bar_mv + 211;
    nlSprPut(&spr_Rank);

    spr_Rank.sprno = txn_ST_R_B_TE;
    spr_Rank.x = Rank_Bar_mv + 326;
    nlSprPut(&spr_Rank);

    spr_Rank.sprno = txn_ST_R_B_Ber;
    spr_Rank.zm_x = 8.5f;
    spr_Rank.x = Rank_Bar_mv + 458;
    nlSprPut(&spr_Rank);

    spr_Rank.zm_x = 1.0f;
    spr_Rank.sprno = txn_ST_R_B_Cab;
    spr_Rank.x = Rank_Bar_mv + 588;
    nlSprPut(&spr_Rank);
}

/*
================
Rank_Sprite_Swing
================
*/
static void Rank_Sprite_Swing(void)
{
    if (Rank_Swing_Flag == 1) {
        Rank_Swing_Z = 0.0f;
    }
}

/*
================
Zero_Blind_Check

Whether digit num of an eight-digit score is to be drawn: the lowest three always, a higher one only when it or one above it isn't 0.
================
*/
static int Zero_Blind_Check(int *value, int num)
{
    switch (num) {
    case 0:
    case 1:
    case 2:
        return 1;
    case 3:
        if (value[3] != 0) {
            return 1;
        }
        // falls through: the digits above it count, too
    case 4:
        if (value[4] != 0) {
            return 1;
        }
    case 5:
        if (value[5] != 0) {
            return 1;
        }
    case 6:
        if (value[6] != 0) {
            return 1;
        }
    case 7:
        return value[7] != 0;
    }
}

/*
================
Model_Put_Sprite

Draws an object of the course as a flat picture on the screen: (pix_x, pix_y) is its middle in pixels, scale the pixels for one unit of the object.
================
*/
void Model_Put_Sprite(int pix_x, int pix_y, AngleR ang, Float scale, int *obj)
{
    nlMatrixMode(MATRIX_PROJECTION);
    nlPushMatrix(&ese_spr);
    nlMatrixMode(MATRIX_VIEW);
    nlPushUnitMatrix();
    nlMatrixMode(MATRIX_MODEL);

    nlPushUnitMatrix();
    nlTranslate(pix_x - 320, 240 - pix_y, -0.3f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);

    nlMatrixMode(MATRIX_VIEW);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_PROJECTION);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_MODEL);
}

/*
================
Model_Put_Sprite2

As Model_Put_Sprite, but at another depth.
================
*/
void Model_Put_Sprite2(int pix_x, int pix_y, AngleR ang, Float scale, int *obj)
{
    nlMatrixMode(MATRIX_PROJECTION);
    nlPushMatrix(&ese_spr);
    nlMatrixMode(MATRIX_VIEW);
    nlPushUnitMatrix();
    nlMatrixMode(MATRIX_MODEL);

    nlPushUnitMatrix();
    nlTranslate(pix_x - 320, 240 - pix_y, 10.0f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, 1.0f);
    nlObjPut(obj);
    nlPopMatrix(1);

    nlMatrixMode(MATRIX_VIEW);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_PROJECTION);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_MODEL);
}

/*
================
Model_Put_Sprite3D

As Model_Put_Sprite, but seen in perspective: the caller has set the projection.
================
*/
void Model_Put_Sprite3D(int pix_x, int pix_y, AngleR ang, Float scale, int *obj)
{
    nlPushUnitMatrix();
    nlTranslate((pix_x - 320) * 0.001, (240 - pix_y) * 0.001, -0.6f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    nlScale(scale * 0.001, scale * 0.001, scale * 0.001);
    nlSetScaleFactor(scale * 0.001);
    nlScale(1.2f, 1.2f, 1.2f);
    nlObjPut(obj);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_MODEL);
}

/*
================
Put_Motion2D

Draws the character CharID in frame `frame` of the movement m_name, on the screen as Model_Put_Sprite does it.
================
*/
void Put_Motion2D(int pix_x, int pix_y, AngleR ang, Float scale, Uint32 m_name, int CharID, int frame)
{
    nlMatrixMode(MATRIX_PROJECTION);
    nlPushMatrix(&ese_spr);
    nlMatrixMode(MATRIX_VIEW);
    nlPushUnitMatrix();
    nlMatrixMode(MATRIX_MODEL);

    nlPushUnitMatrix();
    nlTranslate(pix_x - 320, 240 - pix_y, -0.3f);
    nlRotateAY(ang.y);
    nlRotateAX(ang.x);
    nlRotateAZ(ang.z);
    nlScale(scale, scale, scale);
    VSklPlay(gAnimList[m_name].pHead, CharID, frame, 0);
    nlPopMatrix(1);

    nlMatrixMode(MATRIX_VIEW);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_PROJECTION);
    nlPopMatrix(1);
    nlMatrixMode(MATRIX_MODEL);
}

u32 gPut2DLogo = 0;

/*
================
Put_SEGA_LOGO2

Sega's logo at the start: its ten parts turn and fly together from a circle, and after two seconds the finished logo stands on white. That one is
drawn only twice; the caller has to leave it on the screen.
================
*/
void Put_SEGA_LOGO2(void)
{
    int i;
    NLpoint3 Pos[10];

    nlPushMatrix(NULL);
    nlTranslate(0.0f, 0.0f, -50.0f);
    if (Logo_2D_Wait_Time < 120) {
        for (i = 0; i < 10; i++) {
            nlPushUnitMatrix();
            nlRotateAZ(i * (65536 / 10));
            nlCalcPoint(&Logo_Mv, &Pos[i]);
            nlPopMatrix(1);

            if (Logo_Mv.y > 0.0f) {
                if (i < 3 || i > 7) {
                    logo[i].ang.x -= 546;
                } else {
                    logo[i].ang.x += 546;
                }
            }

            nlPushMatrix(NULL);
            nlTranslateV(&Pos[i]);
            nlRotateAX(logo[i].ang.x);
            nlObjPutCheapEnvMap(SEGA_LOGO_Tbl[i]);
            nlObjPut(SEGA_LOGO_Tbl[i]);
            nlPopMatrix(1);
        }

        if (Logo_Mv.y > 0.0f) {
            Logo_Mv.y -= 0.3;
        }
        Logo_2D_Wait_Time++;
        nlSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    } else if (gPut2DLogo < 2) {
        nlObjPut((int *) 267);                              // SEGAlogo2D.shp
        spr_AdvStd.attr = 0x200A;
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nd_SprPut(&spr_AdvStd, txn_ST_presented, 340.0f, 176.0f);
        nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
        nlSetBackColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        gPut2DLogo++;
    }
    nlPopMatrix(1);
}

/*
================
SEGA_LOGO_Set_Light

Fills in a white light, but never switches it on.
================
*/
static void SEGA_LOGO_Set_Light(void)
{
    NLlight sg_light;

    sg_light.ambient[0] = 0.0f;
    sg_light.ambient[1] = 1.0f;
    sg_light.ambient[2] = 1.0f;
    sg_light.ambient[3] = 1.0f;
    sg_light.diffuse[0] = 0.0f;
    sg_light.diffuse[1] = 1.0f;
    sg_light.diffuse[2] = 1.0f;
    sg_light.diffuse[3] = 1.0f;
}

/*
================
Adv_Set_Fog

Sets the fog color, fills the fog table and applies the attract-mode fog density.
================
*/
static void Adv_Set_Fog(Uint32 color)
{
    Float fog = 1.1f;
    Float fogd = 0.005f;
    int i;

    nlSetFogColor(color);
    nlSetFogVertexColor(0xFFFFFF);
    adv_fg_tbl_parm = 0.0f;

    for (i = 0; i <= 128; i++) {
        fog_tbl[i] = adv_fg_tbl_parm / fog;
        fog += fogd;
        if (i > 32) {
            fogd += 0.0015;
        }
    }

    nlSetFogTable(fog_tbl);
    kmSetFogDensity(0x808F);
}
