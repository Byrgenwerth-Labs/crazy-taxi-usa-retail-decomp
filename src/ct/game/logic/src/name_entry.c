// name_entry.c -- the three letters that a player enters for the ranking of the arcade version

#include "common.h"

static void NameEntryInputWait(void);
static void NameEntryWait(void);

int ne_spr_tbl[] = {
    txn_ST_R_Ascii_A, txn_ST_R_Ascii_B, txn_ST_R_Ascii_C, txn_ST_R_Ascii_D, txn_ST_R_Ascii_E, txn_ST_R_Ascii_F, txn_ST_R_Ascii_G,
    txn_ST_R_Ascii_H, txn_ST_R_Ascii_I, txn_ST_R_Ascii_J, txn_ST_R_Ascii_K, txn_ST_R_Ascii_L, txn_ST_R_Ascii_M, txn_ST_R_Ascii_N,
    txn_ST_R_Ascii_O, txn_ST_R_Ascii_P, txn_ST_R_Ascii_Q, txn_ST_R_Ascii_R, txn_ST_R_Ascii_S, txn_ST_R_Ascii_T, txn_ST_R_Ascii_U,
    txn_ST_R_Ascii_V, txn_ST_R_Ascii_W, txn_ST_R_Ascii_X, txn_ST_R_Ascii_Y, txn_ST_R_Ascii_Z, txn_ST_R_Ascii_n0, txn_ST_R_Ascii_n1,
    txn_ST_R_Ascii_n2, txn_ST_R_Ascii_n3, txn_ST_R_Ascii_n4, txn_ST_R_Ascii_n5, txn_ST_R_Ascii_n6, txn_ST_R_Ascii_n7, txn_ST_R_Ascii_n8,
    txn_ST_R_Ascii_n9, txn_ST_R_Ascii_dot, txn_ST_R_Ascii_and, txn_ST_R_Ascii_io, txn_ST_R_Ascii_qs, txn_ST_R_Ascii_atm,
    txn_ST_R_Ascii_Logo, txn_ST_R_Ascii_Spase, txn_ST_R_Ascii_BS, txn_ST_R_Ascii_End
};
static int face_tbl[] = {
    txn_ST_Select_Chara_AXL01, txn_ST_Select_Chara_BDJ01, txn_ST_Select_Chara_Gena01, txn_ST_Select_Chara_GS01
};
static int name_tbl[] = {
    txn_ST_R_Ascii_AX, txn_ST_R_Ascii_BDJ, txn_ST_R_Ascii_GN, txn_ST_R_Ascii_GS
};
static int ne_num;
static int ne_count;
static int lr;
static int ne_goto_end;
static int ne_ON;
static int ne_LR;
static int ne_oldON;
static int ne_oldLR;
static Float LR_max;
static int wait_time;
static int ne_input_num;
static void (*ne_func)();
static char entry[4];
static Float ne_shake;
static int ne_shake_count;

/*
================
num2char

The letter that stands at a place of ne_spr_tbl
================
*/
char num2char(int num)
{
    char ret;

    ret = ' ';
    if (num < 26) {
        return num + 'A';
    }
    if (num < 36) {
        return num - 26 + '0';
    }
    switch (num) {
    case 36:
        ret = '.';
        break;
    case 37:
        ret = '&';
        break;
    case 38:
        ret = '!';
        break;
    case 39:
        ret = '?';
        break;
    case 40:
        ret = '@';
        break;
    case 41:
        ret = '*';
        break;
    }
    return ret;
}

/*
================
char2num

The other way round. An unknown letter gives the place of the space
================
*/
int char2num(char c)
{
    int ret;

    ret = 42;
    if (c >= '0' && c <= '9') {
        return c - '0' + 26;
    } else if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    switch (c) {
    case '.':
        ret = 36;
        break;
    case '&':
        ret = 37;
        break;
    case '!':
        ret = 38;
        break;
    case '?':
        ret = 39;
        break;
    case '@':
        ret = 40;
        break;
    case '*':
        ret = 41;
        break;
    }
    return ret;
}

/*
================
CheckXWord

Puts stars in place of "SEX" and of names that are nothing but X and spaces. An empty name becomes "*CT"
================
*/
void CheckXWord(char *str)
{
    int Xflag;
    int _flag;
    int i;

    Xflag = 0;
    _flag = 0;
    if (str[0] != 'S' || str[1] != 'E' || str[2] != 'X') {
        for (i = 0; i < 3; i++) {
            if (str[i] == 'X') {
                Xflag++;
            }
            if (str[i] == ' ' || str[i] == 0) {
                _flag++;
            }
        }
        if (Xflag + _flag != 3 || Xflag < 2) {
            if (_flag == 3 && str[2] == 0) {
                str[0] = '*';
                str[1] = 'C';
                str[2] = 'T';
            }
            return;
        }
    }

    for (i = 0; i < 3; i++) {
        str[i] = '*';
    }
}

/*
================
PutNameEntryBase

The picture around the letters, with the driver's face and name
================
*/
static void PutNameEntryBase(void)
{
    NLsprarg sp;
    int i;

    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;

    sp.sprno = txn_ST_Select_White;
    sp.x = 0.0f;
    sp.y = 112.0f;
    sp.zm_x = 40.0f;
    sp.zm_y = 30.0f;
    sp.attr = 0x705;
    sp.listType = 0;
    nlSprPut(&sp);

    sp.zm_x = sp.zm_y = 1.0f;
    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x705;
    sp.listType = 2;

    sp.sprno = txn_ST_NE_AWE_01;
    sp.x = 32.0f;
    sp.y = 32.0f;
    sp.z = 2.0f;
    nlSprPut(&sp);

    sp.sprno = txn_ST_NE_AWE_02;
    sp.x = 544.0f;
    nlSprPut(&sp);

    sp.zm_x = sp.zm_y = ne_shake;

    sp.sprno = face_tbl[CarType & 3];
    sp.x = 528.0f;
    sp.y = 190.0f;
    sp.attr = 0x270A;
    nlSprPut(&sp);

    sp.sprno = name_tbl[CarType & 3];
    sp.y = 276.0f;
    nlSprPut(&sp);

    nlObjPutSetFadeColor(0.7f, 0.7f, 0.7f);

    sp.sprno = txn_ST_NE_Waku;
    sp.x = 320.0f;
    sp.y = 190.0f;
    nlSprPut(&sp);

    sp.sprno = txn_ST_R_C_Logo;
    sp.y = 320.0f;
    nlSprPut(&sp);

    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);

    sp.zm_x = sp.zm_y = 1.0f;
    sp.sprno = txn_ST_R_line;
    sp.y = 250.0f;
    for (i = 0; i < 10; i++) {
        sp.x = i * 17.0f + 38.0f;
        nlSprPut(&sp);
    }
}

/*
================
PutNameEntryRanking

The place in the ranking that the player has reached: "1st", "12th"
================
*/
static void PutNameEntryRanking(int rank)
{
    NLsprarg sp;

    sp.z = 1.0f;
    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x70A;
    sp.listType = 2;

    sp.sprno = txn_ST_R_R_Base;
    sp.x = 112.0f;
    sp.y = 206.0f;
    sp.zm_x = sp.zm_y = ne_shake * 0.75f;
    nlSprPut(&sp);

    sp.sprno = txn_ST_R_R_0 + rank % 10;
    sp.x = 120.0f;
    sp.y = 204.0f;
    nlSprPut(&sp);

    if (rank >= 10) {
        sp.sprno = txn_ST_R_R_0 + rank / 10;
        sp.x = 88.0f;
        nlSprPut(&sp);
    }

    switch (rank) {
    case 1:
        sp.sprno = txn_ST_R_R_st;
        break;
    case 2:
        sp.sprno = txn_ST_R_R_nd;
        break;
    case 3:
        sp.sprno = txn_ST_R_R_rd;
        break;
    default:
        sp.sprno = txn_ST_R_R_th;
        break;
    }
    sp.x = 168.0f;
    sp.y = 214.0f;
    nlSprPut(&sp);
}

/*
================
PutNameEntrySpr

The row of letters to choose from. count, from 0 to 1, is how far it has moved on to the next one. The letter in the middle is the largest
================
*/
static void PutNameEntrySpr(int num, Float count)
{
    NLsprarg sp;
    int i;

    sp.y = 420.0f;
    sp.z = 1.0f;
    sp.zm_x = sp.zm_y = 1.0f;
    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x70E;
    sp.listType = 2;

    for (i = -10; i < 10; i++) {
        sp.sprno = ne_spr_tbl[(num + i + 45) % 45U];
        sp.x = 336.0f + (i + count) * 32.0f;
        if (i == 0) {
            sp.x -= 16.0f - count * 16.0f;
            sp.zm_x = sp.zm_y = (2.0f - count) * ne_shake;
        } else if (i == -1) {
            sp.zm_x = sp.zm_y = 1.0f + count;
            sp.x -= 32.0f - count * 16.0f;
        } else {
            sp.zm_x = sp.zm_y = 1.0f;
            if (i < 0) {
                sp.x -= 32.0f;
            }
        }
        nlSprPut(&sp);
    }
}

/*
================
PutNameEntryName

The letters that were entered so far
================
*/
static void PutNameEntryName(void)
{
    NLsprarg sp;
    Float put_x;
    int i;

    put_x = 320.0f - ne_shake * 66.0f;
    sp.y = 190.0f;
    sp.z = 0.5f;
    sp.zm_x = sp.zm_y = ne_shake * 2.0f;
    sp.u0 = sp.v0 = 0.0f;
    sp.u1 = sp.v1 = 1.0f;
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x70A;
    sp.listType = 2;

    for (i = 0; i < 3; i++) {
        if (!entry[i]) {
            return;
        }
        sp.sprno = ne_spr_tbl[char2num(entry[i])];
        sp.x = put_x;
        nlSprPut(&sp);
        put_x += ne_shake * 66.0f;
    }
}

/*
================
NameEntryInput

Reads the button and which way the player steers: ne_ON is 1 when a letter was chosen, and ne_LR is how fast the letters move, 1, 2 or 4 to
the right and -1, -2 or -4 to the left. LR_max learns how far this wheel or stick goes.
================
*/
static void NameEntryInput(void)
{
    Float abs;
    float ADc;

    if ((TaxiSW[0].On & PDD_DGT_TA) || ACC_ADc > 0.7f || BRK_ADc > 0.7f) {
        if (!ne_oldON) {
            ne_ON = 1;
        }
        ne_oldON = 1;
    } else {
        ne_oldON = 0;
    }

    ADc = STR_ADc;
    {
        static int swTimer = 100;
        Uint32 swbf;

        swbf = TaxiSW[0].On | TaxiSW[0].New;
        if (TaxiSW[0].On) {
            swTimer = 0;
        }
        if (swbf & (PDD_DGT_KL | PDD_DGT_KR)) {
            if (swTimer <= 100) {
                swTimer++;
            }
            if (swbf & PDD_DGT_KL) {
                ADc -= swTimer * 0.01;
            } else if (swbf & PDD_DGT_KR) {
                ADc += swTimer * 0.01;
            }
            if (ADc < -1.0) {
                ADc = -1.0f;
            } else if (ADc > 1.0) {
                ADc = 1.0f;
            }
        }
    }

    abs = nlAbs(ADc);
    if (LR_max < abs) {
        LR_max = abs;
    }
    if (LR_max > abs * 1.3f) {
        LR_max = abs * 1.3f;
    }
    if (LR_max < 0.1f) {
        LR_max = 0.1f;
    }
    if (LR_max * 0.9f < abs) {
        LR_max *= 0.98f;
        if (ADc > 0.9f) {
            ne_LR = 4;
        } else if (ADc > 0.2f) {
            ne_LR = 2;
        } else if (ADc > 0.0f) {
            ne_LR = 1;
        } else if (ADc < -0.9f) {
            ne_LR = -4;
        } else if (ADc < -0.2f) {
            ne_LR = -2;
        } else if (ADc < 0.0f) {
            ne_LR = -1;
        }
    } else {
        ne_LR = 0;
    }
}

/*
================
NameEntryMain

The player chooses the letters. The last two places of the row aren't letters: 43 takes one back, 44 ends the entry. After the third letter
the row runs on to the end by itself.
================
*/
static void NameEntryMain(void)
{
    static VOICEENTRY voice[2] = { { 176, 0, 0x7FFFFFFF } };

    NameEntryInput();
    if (--wait_time <= 0) {
        wait_time = 0;
        ne_ON = ne_LR = 0;
    }

    pfLocate(560.0f, 320.0f);
    pfCleanString();
    pfAddNumber(wait_time / 60, 0);
    pfPuts(PF_STRING);

    if (lr == 0) {
        if (ne_ON) {
            if (ne_num == 44) {
                wait_time = 0;
                Sound_Request(0x100002C, 0);
                ne_func = NameEntryInputWait;
            } else if (ne_num == 43) {
                if (--ne_input_num < 0) {
                    ne_input_num = 0;
                }
                entry[ne_input_num] = 0;
                Sound_Request(0x100002C, 0);
                ne_func = NameEntryInputWait;
            } else {
                entry[ne_input_num++] = num2char(ne_num);
                if (ne_input_num >= 3) {
                    ne_goto_end = 1;
                    lr = 1;
                }
                Sound_Request(0x100002C, 0);
                ne_func = NameEntryInputWait;
            }
        } else {
            if (ne_LR > 0 && (ne_input_num < 3 || ne_num != 44)) {
                lr = -ne_LR;
                ne_count = 16;
                ne_num++;
                Sound_Request(0x1000012, 0);
            }
            if (ne_LR < 0 && (ne_input_num < 3 || ne_num != 43)) {
                lr = -ne_LR;
                Sound_Request(0x1000012, 0);
            }
        }
    } else if (ne_goto_end) {
        if (++ne_num == 44) {
            ne_goto_end = 0;
            lr = 0;
        }
        Sound_Request(0x1000012, 0);
    } else {
        ne_count += lr;
        if (ne_count <= 0 || ne_count >= 16) {
            ne_count = 0;
            if (lr > 0) {
                ne_num--;
            }
            lr = 0;
        }
        ne_num = (ne_num + 45) % 45U;
    }

    if (wait_time <= 0 && lr == 0) {
        CheckXWord(entry);
        Voice_ShutUp(0);
        Voice_Request(voice, 0, 127, 0);
        ne_func = NameEntryWait;
        wait_time = 230;
    }
}

/*
================
NameEntryInputWait

A letter was chosen: everything shakes for 16 frames
================
*/
static void NameEntryInputWait(void)
{
    NameEntryInput();
    if (--wait_time <= 0) {
        wait_time = 0;
        ne_ON = ne_LR = 0;
    }

    pfLocate(560.0f, 420.0f);
    pfCleanString();
    pfAddNumber(wait_time / 60, 0);
    pfPuts(PF_STRING);

    ne_shake *= 0.9f;
    if (ne_shake < 1.0f) {
        ne_shake = 1.5f - nlFastSin(ne_shake_count * 1024) * 0.5f;
    }
    if (++ne_shake_count > 16) {
        ne_shake_count = 0;
        ne_shake = 1.0f;
        ne_func = NameEntryMain;
        ne_ON = 0;
    }
}

/*
================
NameEntryWait

Lets the voice speak and the music fade, then puts the name into the ranking
================
*/
static void NameEntryWait(void)
{
    if (--wait_time <= 0) {
        char *ptr;
        char *src;
        int i;

        ptr = Taxi_BACKUP.acRanking[Game_No].topranking[PlayerRank - 1].name;
        src = entry;
        for (i = 3; i; i--) {
            if (!*src) {
                *src = ' ';
            }
            *ptr++ = *src++;
        }
        BookUpdate++;
        gdc_StopStreamSongAll();
        pfSetFilterMode(0);
        pfOffsetOff();
        SubMode = 2;
    } else if (wait_time == 200) {
        gdc_FadeStopStreamSong(0, 300);
    }
}

/*
================
InitNameEntry

Starts the name entry screen, its music and voice, and resets the entered letters and timer
================
*/
void InitNameEntry(void)
{
    static VOICEENTRY voice[2] = { { 193, 0, 0x7FFFFFFF } };

    Voice_ShutUp(0);
    Voice_Request(voice, 0, 127, 0);
    CarSel_SetBackColor();
    gdc_PlayStreamSong(1);
    gdc_VolStreamSong(127);

    ne_num = ne_count = lr = ne_goto_end = 0;
    ne_ON = ne_LR = ne_oldON = ne_oldLR = 0;
    LR_max = 0.4f;
    ne_shake = 1.0f;
    ne_shake_count = 0;
    wait_time = 31 * 60;
    ne_func = NameEntryMain;
    entry[0] = entry[1] = entry[2] = entry[3] = 0;
    ne_input_num = 0;

    pfSetFont(0);
    pfSetFilterMode(1);
    pfSize(2.0f, 2.0f);
    pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    pfOffsetColor(0x3F3F3F, 0x3F3F3F, 0x3F3F3F, 0x3F3F3F);
    SubMode++;
}

/*
================
ExecNameEntry

Draws the name entry screen and advances the current step for one frame
================
*/
void ExecNameEntry(void)
{
    if (PlayerRank < 1 || PlayerRank > 20) {
        PlayerRank = 1;
    }
    pfOffsetColor(0x3F3F3F, 0x3F3F3F, 0x3F3F3F, 0x3F3F3F);
    PutNameEntryBase();
    PutNameEntrySpr(ne_num, ne_count / 16.0f);
    PutNameEntryName();
    PutNameEntryRanking(PlayerRank);
    (*ne_func)();
    pfOffsetOff();
    gdc_FadeManStreamSong();
}
