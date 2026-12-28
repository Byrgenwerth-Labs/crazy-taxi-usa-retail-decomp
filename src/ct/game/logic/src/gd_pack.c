// gd_pack.c -- disc reads for course scenery, destination pictures, sprites, music and voices

#include "common.h"
#include "nlvect.h"

void *Res_PureLoad(void *pAddr, char *fileName, s32 *pLen);
void Res_PureUnloadAll(void *pAddr);
void Rdr_AANoClearEnable(int enable);
int gdc_CoursePointLoadReq(NLpoint3 pos, float r);
int gdc_CourseReq(int grid, int type, float dist);

const short pal_sp_menu[] = {
    53, 4149, 8245, 69, 4165, 20533, 16437, -28619, -8123, 24629, 12341, 24645, 12358, 16471, 28725, -32699, -4043,
    -4026, -24506, -28602, -20410, -16314, -12218, -16315, -24523, -4027, -8122, 28758, -1332, -32698, 28742,
    -20427, 20566, -1861, -1, -3464, -4010, -4009, -3993, -3736, -3191, -12235, -1588, -1331, -803, -530, -1059,
    -273, -257, -802, -2918, -3207, -786, -2662, -3463, -2117, -2935, -32715, -2133, -2390, -1075, -1604, -2389,
    -1860, -16331, -2406, -12219, -2934, -3720, -3737, -274, 20550, -28603, 8262, 20549, -16281, -32136, -20393,
    28741, 16454, -20411, -24507, -8105, -8139, -11656, 4095, 20479, -8193, -12289, -16385, 24575, 12287, -4097,
    16383, 8191, 32767, -20481, -24577, 28671, -28673, 0, 4096, 8192, -32768, -16384, -8192, -3823, 28672, -2731,
    -1366, -547, -2458, -2185, -1639, -12288, 12288, -3550, -24576, -4096, -820, -1093, -28672, 20480, -3277,
    -1912, -20480, 24576, -7919, -3004, 16384, -7646, -12015, 2816, 27392, -9472, -1280, -21760, 15104, -29952,
    -25856, -5376, -13568, -17664, 23296, 31488, 19200, 6912, 11008, -17477, -4370, 4369, 13380, 26487, 30856,
    17749, -13108, -8739, 9011, -21846, 4642, -26215, -30584, 22118, 8738, 21845, 26214, 17476, 30583, 13107, 3276,
    -990, -52, -18, -632, -956, -939, -666, -1246, -35, -325, -973, -649, -359, -615, -342, -308, -1263, -922, 0,
    0, 0, 0
};
const short pal_sp_menu2[] = { -1, 4095, -16385, 20479, -24577, 12287, 28671, -8193, 0, 0, 0, 0, 0, 0, 0, 0 };
const short pal_sp_lang[] =
        { -4096, -12288, 0, -20480, 16384, -28672, -2458, -3004, -3550, -1093, -1639, -1, 8192, 24576, -547, 0 };
const short pal_sp_game1[] = {
    4095, 12287, 16383, 24575, 8191, 32767, -12289, -1, 28671, -28673, -8193, 20479, -4097, -24577, -16385, -20481,
    -547, -1912, -819, -2182, -3000, -3545, -3529, -546, -1092, -3272, -4074, -3256, -2727, -1620, -3818, -818,
    -2455, -1091, -273, -3817, -1637, -1364, -3801, -1348, -1636, -1909, -2983, -274, -2438, -530, -2454, -1366,
    -1075, -2711, -820, -2166, -1893, -2165, -2999, -1076, -803, -802, -1365, -2184, -2440, -2457, -2729, 793,
    4889, 17177, 21273, 25369, 29465, 8985, 13081, -11495, -3303, -7399, -11479, -3287, -3031, -3015, -23783,
    -2758, -27879, -2759, -15591, -19671, -1379, -1107, -835, -562, -2742, -2470, -7383, -1652, -31975, -15575,
    -1925, -2197, -23767, -2213, -1924, -11207, -1363, -1380, -27045, -2486, -290, -17, -19687, -1908, 3276, 23756,
    31948, 27852, 15564, 7372, -9012, 19660, -29492, -25396, -4916, 11468, -17204, -13108, -21300, -5476, -7111,
    30571, -6566, -834, -15303, -6565, -19415, 809, 4905, 29481, 21289, 9001, 13097, -3304, -3560, -3576, 17193,
    -2469, -3014, 25385, -10662, -18581, -10950, -6838, 30026, 30298, -27607, 25914, -27318, -31959, -7127, -11223,
    -23511, -22405, 26475, -19399, -9299, 29753, -19126, 17738, -6021, -6004, -10678, -26228, -22677, 9273, -27863,
    -7110, -10934, 21545, 13353, -1941, -14213, -9283, -5475, -13940, -9844, 5161, 17449, -10116, 25657, 13369,
    -26773, -15319, -5203, -5187, -18036, -5732, -10389, -14196, -14485, -6309, -23238, -18309, -4658, -23222,
    -22950, -13395, -13651, -4385, -13924, -4642, -18308, -9010, -23239, -23495, -4369, -9027, -22966, -22949,
    -13668, -6582, -15030, -27591, 9530, -6854, -15046, -27046, -6037, -6293, -10661, -9828, 25641, 21834, -14774,
    -5748, -31687, 29737, -9571, -10117, -31703, 0, 8192, -4096, 20480, 12288, -24576, -12288, -20480, -32768,
    24576, 4096, -8192, 28672, -16384, -28672, 16384, 0, 0, 0, 0, 0
};
const short pal_sp_game2[] = {
    -274, -1, -1639, -547, -1366, -1912, -2185, -820, -2731, -3277, -3550, -1093, -4096, -3004, -3823, -2458, -308,
    -598, -854, -581, -291, -1758, -2304, -1468, -1741, -2031, -1451, -1178, -2048, -1144, -871, -1434, -564,
    -1724, -18, -1161, -888, -2014, 0, 17476, -31949, -6281, -8739, -30584, 16930, -32222, 20753, 8738, 16657,
    30583, -11196, -13108, 12288, -17477, 4369, 29218, 26214, -15565, -21846, 8192, -26215, 12834, -18569, -18842,
    -19115, 4096, -4370, -19661, 24849, 21845, -23757, -27853, -7100, 13107, 25395, -5735, -9285, -26761, -14200,
    16384, -31130, -31676, 20480, -6008, -32495, -22938, -10923, -6554, -31403, -30857, -27307, -14473, 8465,
    12561, -10377, 25941, 29764, -5462, 21026, 25668, -18023, -13927, -5189, 29491, 17203, -22392, -19934, -13381,
    -28126, -7373, -19388, -18296, -11382, -3154, -3771, -3788, -4078, -4079, -4061, -4080, -7030, -15276, -3207,
    -3225, -2151, -2423, -2696, -3515, -3806, -4095, -2989, -3534, -3807, -2714, -3789, -3533, -1348, -1092, -2677,
    -2404, -2421, -2695, -2679, -2951, -3224, -2968, -3242, -4062, -3244, -3278, -2442, -2459, -1351, -1624, -1350,
    -1605, -1588, -1587, -1331, -1843, -2115, -3243, -6520, -4045, -3805, -2698, -2733, -1114, -1916, -1387, -1097,
    -841, -840, -1096, -1352, -6264, 29490, -1623, -2953, -2441, -2152, -3261, -3552, -2734, -2187, -1915, -1659,
    -1642, -1369, -1606, 20752, -27581, -2732, -7102, -8176, -8192, -7920, -7631, -7101, -3535, -3808, -2716,
    -18571, 0, 0, 0, 0, 0
};
const NLpal palID_comm[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
const NLpal palID_menu[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
const NLpal palID_menu2[] = {
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48,
    48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
const NLpal palID_lang[] = {
    49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
    49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49,
    49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49, 49
};
const NLpal palID_game[] = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16
};
const NLpal palID_game1_2[] = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32
};
char gColFilename[4][16] = {
    "colDC0.bin",
    "colDC1.bin",
    "colDC2.bin",
    "colDC3.bin"
};
char gObjFilename[4][16] = {
    "objDC0.bin",
    "objDC1.bin",
    "objDC2.bin",
    "objDC3.bin"
};
char gSplFilename[4][16] = {
    "splDC0.bin",
    "splDC1.bin",
    "splDC2.bin",
    "splDC3.bin"
};
s32 playing[5] = { -1, -1, -1, -1, -1 };
CM_DATA *CourseDataA;
CM_DATA *CourseDataB;
int gdc_LnadmarkNum;
static char GDSVOL;
ADXT adxtM[4];
ADXT adxtS[1];
static char adx_workV1[67716];
static char adx_workV2[67716];
static char adx_workV3[67716];
static char adx_workV4[67716];
static char adx_workS1[233668];
static char ptinfoS[64];
static char ptinfoV[1444];
static int vol_S;
static int GDSFade_Flag;
static int GDSFade_Time1;
static int GDSFade_Time2;
static int GDSFade_TimeMax;
static int GDSD_Flag;
static int GDSD_Track;
static int GDSD_Remain;
static int GDSD_MainPort;
static int GDSD_FadeTime;
Uint32 gdfswork[1330];
Uint32 gdfscurdir[775];
static char ptinfoC[1064];
static ADXF adxfC;
static CLOAD_BHEAP *cload_block;
static int cl_num;
static int cl_mode;
static int *CTBIN_A;
static int *CTBIN_B;
int CTMAX_A;
int CTMAX_B;
static char ptinfoL[124];
static ADXF adxfL;
int gdc_LandmarkFlag;
int gdc_LnadmarkLoadNum;
int GDF_Mode;
int SpriteLoadMode;
static NLsprarg adx_spr;

/*
================
gdc_Err

Draws the two lines of the disc error message in the player's language
================
*/
void gdc_Err(void)
{
    NLsprarg spr;

    if (MainMode == 0 && SubMode == 1) {
        return;
    }

    spr.z = 0.1f;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.ang = 0;
    spr.attr = 0x80A;
    spr.trnsl = 1.0f;
    spr.listType = -1;
    spr.zm_x = spr.zm_y = 1.0f;

    switch (NowLanguage) {
    case _LANG_JAPANESE:
        spr.sprno = txn_ST_vm_046a;
        spr.x = 370.0f;
        spr.y = 335.0f;
        nlSprPut(&spr);
        spr.sprno = txn_ST_vm_046b;
        spr.x = 400.0f;
        spr.y = 360.0f;
        nlSprPut(&spr);
        break;
    case _LANG_GERMAN:
        spr.sprno = txn_ST_vmg_046a;
        spr.x = 442.0f;
        spr.y = 335.0f;
        nlSprPut(&spr);
        spr.sprno = txn_ST_vmg_046b;
        spr.x = 436.0f;
        spr.y = 360.0f;
        nlSprPut(&spr);
        break;
    case _LANG_FRENCH:
        spr.sprno = txn_ST_vmf_046a;
        spr.x = 360.0f;
        spr.y = 335.0f;
        nlSprPut(&spr);
        spr.sprno = txn_ST_vmf_046b;
        spr.x = 415.0f;
        spr.y = 360.0f;
        nlSprPut(&spr);
        break;
    case _LANG_SPANISH:
        spr.sprno = txn_ST_vms_046a;
        spr.x = 350.0f;
        spr.y = 335.0f;
        nlSprPut(&spr);
        spr.sprno = txn_ST_vms_046b;
        spr.x = 405.0f;
        spr.y = 360.0f;
        nlSprPut(&spr);
        break;
    case _LANG_ENGLISH:
    default:
        spr.sprno = txn_ST_vme_046a;
        spr.x = 355.0f;
        spr.y = 335.0f;
        nlSprPut(&spr);
        spr.sprno = txn_ST_vme_046b;
        spr.x = 385.0f;
        spr.y = 360.0f;
        nlSprPut(&spr);
        break;
    }
}

/*
================
gdc_FileLoad

Returns the number of whole 2048-byte sectors in size. Leaves the buffer untouched
================
*/
int gdc_FileLoad(char *rd_buf, char *fname, Uint32 size)
{
    return size / 2048;
}

/*
================
gdc_StreamInit

Picks the first song for driving. On PS2 the five sound streams open separately and the ADX handles stay null.
The caller must ignore the return value
================
*/
int gdc_StreamInit(void)
{
    adxtM[0] = ADXT_Create(1, adx_workV1, sizeof(adx_workV1));
    adxtM[1] = ADXT_Create(1, adx_workV2, sizeof(adx_workV2));
    adxtM[2] = ADXT_Create(1, adx_workV3, sizeof(adx_workV3));
    adxtM[3] = ADXT_Create(1, adx_workV4, sizeof(adx_workV4));

    adxtS[0] = ADXT_Create(2, adx_workS1, sizeof(adx_workS1));
    ADXT_SetReloadSct(adxtS[0], 25);
    ADXT_SetAutoRcvr(adxtS[0], 2);
    gdc_SetStreamAFS();
    gdc_InitStreamSongDisk();
}

/*
================
gdc_StreamPlayF

Asks ADX to play a file on a mono port (0 to 3) or the stereo port (0).
This has no effect on PS2. The caller must ignore the return value
================
*/
int gdc_StreamPlayF(int ch, int port, char *fname)
{
    if (ch == 1) {
        ADXT_StartFname(adxtM[port], fname);
    } else {
        ADXT_StartFname(adxtS[port], fname);
    }
}

/*
================
gdc_GetStreamStat

Checks the ADX playback state for a voice (ch equal to 1) or the music. On PS2 this always returns 0
================
*/
int gdc_GetStreamStat(int ch, int port)
{
    int adxt_st;

    if (ch == 1) {
        adxt_st = ADXT_GetStat(adxtM[port]);
    } else {
        adxt_st = ADXT_GetStat(adxtS[port]);
    }
    return adxt_st;
}

/*
================
gdc_SetStreamAFS

Retries each song and voice archive until it opens. On PS2 both calls report success without reading the disc
================
*/
void gdc_SetStreamAFS(void)
{
    int err_count;

    err_count = 0;
    while (ADXF_LoadPartition(1, "SONG01.AFS", ptinfoS, 10)) {
        err_count++;
        if (err_count > 10) {
            GDERR_COUNT++;
        }
    }

    err_count = 0;
    while (ADXF_LoadPartition(2, "VOICE01.AFS", ptinfoV, 700)) {
        err_count++;
        if (err_count > 10) {
            GDERR_COUNT++;
        }
    }
}

/*
================
gdc_PlayStreamSongNew

Starts a song on stream 0 if music is on. The caller then adjusts the volume to the player's setting
================
*/
static void gdc_PlayStreamSongNew(int port, int song)
{
    if (gMusicOn) {
        Snd_StreamPlay(gStream[0], gPs2_MusicStr[song], 0);
        Snd_StreamSetVolume(gStream[0], 200);
        playing[0] = 0;
    }
}

/*
================
gdc_StopStreamSong

Stops the music if it is on. The port is ignored
================
*/
void gdc_StopStreamSong(int port)
{
    if (gMusicOn) {
        Snd_StreamStop(gStream[0]);
        playing[0] = -1;
    }
}

/*
================
gdc_StopStreamSongAll

Stops the music if it is on and leaves the voices playing
================
*/
void gdc_StopStreamSongAll(void)
{
    if (gMusicOn) {
        Snd_StreamStop(gStream[0]);
        playing[0] = -1;
    }
}

/*
================
gdc_GetStreamSongTotalTime

Gives the song length in frames. On PS2 the ADX stream never becomes ready, so the result is always 362340
================
*/
int gdc_GetStreamSongTotalTime(int port)
{
    int ttime;

    if (ADXT_GetStat(adxtS[port]) >= 2) {
        ttime = (int) (ADXT_GetNumSmpl(adxtS[port]) * (60.0f / 44100.0f));
    } else {
        ttime = 362340;
    }
    return ttime;
}

/*
================
gdc_GetStreamSongPlayTime

Converts the elapsed sample count to frames. On PS2 the result is undefined
================
*/
int gdc_GetStreamSongPlayTime(int port)
{
    int ptime;
    int freq;

    // BUG: The PS2 stub leaves ptime uninitialized
    ADXT_GetTime(adxtS[port], (long *) &ptime, (long *) &freq);
    ptime = (int) (ptime * (60.0f / 44100.0f));
    return ptime;
}

/*
================
gdc_GetStreamSongRemainTime

Gives the number of frames left in the song. On PS2 it always reports 362340, even after playback ends
================
*/
int gdc_GetStreamSongRemainTime(int port)
{
    int rtime;
    int ttime;
    int ptime;
    int freq;

    if (ADXT_GetStat(adxtS[port]) >= 2) {
        ADXT_GetTime(adxtS[port], (long *) &ptime, (long *) &freq);
        ttime = ADXT_GetNumSmpl(adxtS[port]);
        rtime = (int) ((ttime - ptime) * (60.0f / 44100.0f));
    } else {
        rtime = 362340;
    }
    return rtime;
}

/*
================
gdc_GetVolGain

Returns gain in tenths of a decibel. Full volume (127) gives 0 and silence gives -999
================
*/
int gdc_GetVolGain(char vol)
{
    int ret;

    if (vol) {
        ret = (int) (nlLog10(vol / 127.0f) * 200.0f);
    } else {
        ret = -999;
    }
    return ret;
}

/*
================
gdc_GetVolGainMute

Returns gain in tenths of a decibel, limiting the volume to 30 while paused. Silence gives -999
================
*/
int gdc_GetVolGainMute(char vol)
{
    int ret;

    if (PauseDC == 1) {
        if (vol > 30) {
            vol = 30;
        }
    }

    if (vol) {
        ret = (int) (nlLog10(vol / 127.0f) * 200.0f);
    } else {
        ret = -999;
    }
    return ret;
}

/*
================
gdc_VolStreamSong

Scales the requested volume by the player's music setting. Later songs and fades use a base volume of 107
================
*/
void gdc_VolStreamSong(char vol)
{
    GDSVOL = (char) (vol * (Taxi_BACKUP.setup.BGM_volume / 8.0f));
    Snd_StreamSetVolume(gStream[0], GDSVOL);

    GDSVOL = (char) (Taxi_BACKUP.setup.BGM_volume * (107.0f / 8.0f));
}

/*
================
gdc_PlayStreamSong

Cancels any fade and starts the selected song at the player's music setting if music is on
================
*/
void gdc_PlayStreamSong(int index)
{
    GDSFade_Flag = 0;
    GDSVOL = (char) (Taxi_BACKUP.setup.BGM_volume * (107.0f / 8.0f));
    gdc_StopStreamSongAll();

    if (gMusicOn) {
        Snd_StreamPlay(gStream[0], gPs2_MusicStr[index], 1);
        Snd_StreamSetVolume(gStream[0], GDSVOL);
        playing[0] = 0;
    }
}

/*
================
gdc_FadeStopStreamSong

Schedules a fade to a stop. Both the delay and the fade length are in frames
================
*/
void gdc_FadeStopStreamSong(int time, int ftime)
{
    GDSFade_Flag = 1;
    GDSFade_Time1 = time;
    GDSFade_TimeMax = GDSFade_Time2 = ftime;
}

/*
================
gdc_FadeManStreamSong

Advances the delay and the fade once per frame, and stops the music at the end of it
================
*/
void gdc_FadeManStreamSong(void)
{
    if (GDSFade_Flag) {
        if (GDSFade_Time1 > 0) {
            GDSFade_Time1--;
        } else if (GDSFade_Time2 > 0) {
            ADXT_SetOutVol(adxtS[0],
                    gdc_GetVolGain((char) (GDSVOL * ((float) GDSFade_Time2 / GDSFade_TimeMax))));
            Snd_StreamSetVolume(gStream[0], (char) (GDSVOL * ((float) GDSFade_Time2 / GDSFade_TimeMax)));
            GDSFade_Time2--;
        } else {
            GDSFade_Flag = 0;
            gdc_StopStreamSongAll();
        }
    }
}

// Order of the songs during a game
static const int taxi_disk[4] = { 7, 5, 6, 4 };
int gPlayCount;

/*
================
gdc_InitStreamSongDisk

Uses the console clock to pick the first of four songs for the game
================
*/
void gdc_InitStreamSongDisk(void)
{
    GDSVOL = (char) (Taxi_BACKUP.setup.BGM_volume * (107.0f / 8.0f));

    {
        sceCdCLOCK time;
        u32 time_rand;

        sceCdReadClock(&time);
        time_rand = time.second + time.minute + time.hour;
        GDSD_Track = time_rand % 4;
    }

    GDSD_Remain = 0;
    GDSD_Flag = 0;
}

/*
================
gdc_PlayStreamSongDisk

Starts the current song in the rotation if music is on. The volume is the player's setting, and 0 during a pause, even if music is off
================
*/
void gdc_PlayStreamSongDisk(void)
{
    gdc_StopStreamSongAll();

    GDSD_MainPort = 0;
    gdc_PlayStreamSongNew(GDSD_MainPort, taxi_disk[GDSD_Track]);
    GDSD_Remain = gdc_GetStreamSongRemainTime(GDSD_MainPort);
    GDSD_Flag = 1;

    if (PauseDC == 1) {
        Snd_StreamSetVolume(gStream[0], 0);
    } else {
        Snd_StreamSetVolume(gStream[0], GDSVOL);
    }
    gPlayCount = 0;
}

/*
================
gdc_StopStreamSongDisk

Stops playback if music is on. The four-song rotation advances even when music is off
================
*/
void gdc_StopStreamSongDisk(void)
{
    gdc_StopStreamSongAll();
    GDSD_Flag = 0;

    GDSD_Track = (GDSD_Track + 1) % 4;
}

static int MuteFlag = 0;

/*
================
gdc_ExecStreamSongDisk

Mutes the music during a pause and restores the volume when play resumes. In the last three seconds of a song it fades the music out, and
one second before the end the next song begins
================
*/
void gdc_ExecStreamSongDisk(void)
{
    if (PauseDC == 1) {
        Snd_StreamSetVolume(gStream[0], 0);
        MuteFlag = 1;
    } else if (MuteFlag == 1) {
        Snd_StreamSetVolume(gStream[0], GDSVOL);
        MuteFlag = 0;
    }

    switch (GDSD_Flag) {
    case 0:
        break;
    case 1:
        GDSD_Remain = Snd_StreamGetTimeRemaining(gStream[0]) * 60 / 1000;
        if (GDSD_Remain <= 180) {
            GDSD_Flag = 2;
            GDSD_FadeTime = 180;
        } else {
            GDSD_Remain = gdc_GetStreamSongRemainTime(0);
        }
        if (GDSD_Remain <= 180) {
            GDSD_Flag = 2;
            GDSD_FadeTime = 180;
        }
        break;
    case 2:
        if (GDSD_FadeTime < 60) {
            GDSD_Track = (GDSD_Track + 1) % 4;
            gdc_PlayStreamSongDisk();
        } else if (!PauseDC) {
            Snd_StreamSetVolume(gStream[0], (char) (GDSVOL * ((float) (GDSD_FadeTime - 60) / 120.0f)));
        }
        GDSD_FadeTime--;
        break;
    }
}

/*
================
gdc_GetStreamVoiceStat

Returns 0 when the voice has stopped and 1 otherwise. An unopened stream counts as busy
================
*/
int gdc_GetStreamVoiceStat(int port)
{
    return (Snd_StreamGetMode(gStream[port + 1]) & 0xFF0000) != 0x10000;
}

/*
================
gdc_GetStreamVoiceStat2

Returns 0 when the voice manager can move on to the next recording and 1 while the port is busy
================
*/
int gdc_GetStreamVoiceStat2(int port)
{
    return (Snd_StreamGetMode(gStream[port + 1]) & 0xFF0000) != 0x10000;
}

/*
================
gdc_StopStreamVoice

Stops the recording on the given voice port if voices are on. Ports run from 0 to 3
================
*/
void gdc_StopStreamVoice(int port)
{
    if (gVoicesOn) {
        Snd_StreamStop(gStream[port + 1]);
        playing[port + 1] = -1;
    }
}

/*
================
gdc_StopStreamVoiceAll

Stops all four voices if they are on and leaves the music playing
================
*/
void gdc_StopStreamVoiceAll(void)
{
    if (gVoicesOn) {
        Snd_StreamStop(gStream[1]);
        Snd_StreamStop(gStream[2]);
        Snd_StreamStop(gStream[3]);
        Snd_StreamStop(gStream[4]);
        playing[1] = -1;
        playing[2] = -1;
        playing[3] = -1;
        playing[4] = -1;
    }
}

/*
================
gdc_GetStreamVoiceTotalTime

The voice length is unavailable on PS2. Every port reports 362340 frames
================
*/
int gdc_GetStreamVoiceTotalTime(int port)
{
    return 362340;
}

/*
================
gdc_GetStreamVoicePlayTime

Returns the elapsed time in frames, rounded down to whole seconds. The result is undefined when voices are off
================
*/
int gdc_GetStreamVoicePlayTime(int port)
{
    if (gVoicesOn) {
        u32 time;                                           // our name

        time = Snd_StreamGetTime(gStream[port + 1]);
        return (time / 1000) * 60;
    }
}

/*
================
gdc_GetStreamVoiceRemainTime

Always reports 362340 frames left, even after the voice stops
================
*/
int gdc_GetStreamVoiceRemainTime(int port)
{
    return 362340;
}

/*
================
gdc_PlayStreamVoice

If voices are on, plays the recording once on this port, at full volume in the center. On port 0 it takes the place of the one that is
playing there; on the other port nothing begins during a pause
================
*/
void gdc_PlayStreamVoice(int port, int voice)
{
    if (gVoicesOn) {
        if (port) {
            if (PauseDC) {
                return;
            }
        } else if (playing[1] != -1) {
            Snd_StreamStop(gStream[1]);
        }

        Snd_StreamPlay(gStream[port + 1], gPs2_VoiceStr[voice], 0);
        Snd_StreamSetVolume(gStream[port + 1], 255);
        Snd_StreamSetPan(gStream[port + 1], 127);
        playing[port + 1] = 0;
    }
}

/*
================
gdc_StreamVoiceVol

Scales the voice by the player's sound effects setting before doubling the volume for the stream
================
*/
void gdc_StreamVoiceVol(int port, char vol)
{
    vol = (char) (vol * (Taxi_BACKUP.setup.SE_volume / 8.0f));
    Snd_StreamSetVolume(gStream[port + 1], vol * 2);
}

/*
================
gdc_StreamVoicePan

Places a voice between the speakers. A pan of zero centers it
================
*/
void gdc_StreamVoicePan(int port, char pan)
{
    int offset;                                             // our name

    offset = pan * 8;
    Snd_StreamSetPan(gStream[port + 1], offset + 127);
}

/*
================
gdc_DriveInit

Tries up to eight times to start the disc file system. Returns 1 on success and 0 on failure.
On PS2 the first call always succeeds
================
*/
int gdc_DriveInit(void)
{
    Sint32 err;
    int i;

    for (i = 8; i > 0; i--) {
        err = gdFsInit(12, gdfswork, 70, gdfscurdir);
        if (err == -23 || err == -33) {
            return 0;
        } else if (err == 0) {
            break;
        }
    }

    if (i == 0) {
        return 0;
    }
    return 1;
}

CM_DATA CourseDataA_ORG[] = {
    { 611.2612f, { 470.82385f, 1536.495f, 1873.6399f }, 3 },
    { 798.0619f, { 513.12f, 1554.35f, 2538.5f }, 1 },
    { 762.2377f, { 1556.5715f, 1564.56f, 1996.105f }, 6 },
    { 837.5295f, { 1428.8455f, 1577.0f, 2684.01f }, 2 },
    { 700.9754f, { 2399.5698f, 1586.0f, 1987.575f }, 3 },
    { 344.08124f, { 2178.775f, 1587.0f, 2406.96f }, 1 },
    { 584.0538f, { 3477.445f, 1525.9f, 1649.8201f }, 2 },
    { 546.106f, { 4417.74f, 1516.0f, 1475.7f }, 2 },
    { 463.01373f, { 5125.56f, 1499.4551f, 1707.6699f }, 2 },
    { 743.9211f, { 5300.0f, 1435.7151f, 2493.525f }, 3 },
    { 770.18835f, { 5300.0f, 1418.5f, 3342.71f }, 3 },
    { 585.0725f, { 4114.0f, 1268.145f, 4559.5703f }, 2 },
    { 827.8007f, { 5370.0f, 1273.145f, 4405.73f }, 3 },
    { 569.6225f, { 6506.0f, 1268.2251f, 4559.5703f }, 2 },
    { 548.97314f, { 3800.0f, 1006.0005f, 5456.37f }, 2 },
    { 520.1723f, { 5300.0f, 975.853f, 5425.735f }, 1 },
    { 548.97314f, { 6800.0f, 1006.0005f, 5456.37f }, 2 },
    { 714.7138f, { 4114.0f, 616.395f, 6475.715f }, 2 },
    { 921.9079f, { 5270.0f, 616.468f, 6475.715f }, 3 },
    { 702.1224f, { 6506.0f, 616.468f, 6475.715f }, 2 },
    { 520.1723f, { 3800.0f, 260.27466f, 7525.735f }, 2 },
    { 520.1723f, { 5300.0f, 260.27466f, 7525.735f }, 2 },
    { 520.1723f, { 6800.0f, 260.27466f, 7525.735f }, 2 },
    { 699.1755f, { 4114.0f, -98.74935f, 8555.33f }, 2 },
    { 993.25275f, { 5270.0f, -98.74935f, 8555.32f }, 3 },
    { 686.3111f, { 6506.0f, -98.74935f, 8555.345f }, 2 },
    { 688.9907f, { 4114.0f, -432.021f, 9529.5f }, 2 },
    { 878.04376f, { 5320.0f, -415.2595f, 9469.575f }, 2 },
    { 683.59216f, { 6506.0f, -404.5895f, 9539.5f }, 1 },
    { 620.99677f, { 4077.645f, -732.081f, 10503.75f }, 2 },
    { 798.0124f, { 4876.165f, -810.51196f, 10488.811f }, 2 },
    { 520.1094f, { 6800.0f, -727.3175f, 10565.65f }, 1 },
    { 749.9688f, { 5106.9297f, -956.35645f, 11345.5f }, 2 },
    { 173.8794f, { 6800.0f, -927.5675f, 11165.65f }, 1 },
    { 1041.0286f, { 4963.825f, -1237.0f, 12730.5f }, 1 },
    { 619.59265f, { 5969.505f, -1122.3f, 11859.75f }, 1 },
    { 387.3188f, { 6800.0f, -1074.714f, 11625.65f }, 1 },
    { 1111.4424f, { 5465.505f, -1237.0f, 13160.2f }, 1 },
    { 1046.0201f, { 6357.6953f, -1204.0801f, 12980.051f }, 1 },
    { 351.1954f, { 6917.185f, -1145.55f, 11990.45f }, 1 },
    { 611.0407f, { 7460.505f, -1012.322f, 12538.85f }, 2 },
    { 1055.0951f, { 6971.0596f, -1248.0801f, 13236.9f }, 2 },
    { 671.9559f, { 8211.845f, -1007.1665f, 12706.15f }, 4 },
    { 1063.5195f, { 8086.335f, -1252.3301f, 13542.1f }, 2 },
    { 752.54083f, { 9280.11f, -982.32654f, 12758.4f }, 5 },
    { 1243.4362f, { 9664.314f, -1245.775f, 13541.3f }, 2 },
    { 794.5962f, { 10289.09f, -979.97754f, 12543.45f }, 4 },
    { 901.5817f, { 10437.814f, -1245.775f, 13336.1f }, 2 },
    { 730.3955f, { 11289.5f, -1072.2565f, 12215.9f }, 4 },
    { 1127.4465f, { 11694.1f, -1244.5f, 13329.551f }, 1 },
    { 612.8316f, { 12361.3f, -1220.46f, 12062.5f }, 3 },
    { 651.59375f, { 13518.15f, -1142.995f, 12081.35f }, 4 },
    { 680.2406f, { 14646.15f, -1074.0f, 11730.8f }, 3 },
    { 698.84174f, { 15395.2f, -1074.0f, 11443.8f }, 2 },
    { 481.05466f, { 16123.3f, -1074.0f, 11075.25f }, 2 },
    { 581.4587f, { 14672.3f, -1098.575f, 11244.5f }, 3 },
    { 606.29095f, { 15407.65f, -1098.575f, 11015.6f }, 4 },
    { 627.746f, { 16092.8f, -1136.0f, 10402.245f }, 6 },
    { 556.6739f, { 16053.7f, -1199.0f, 9481.705f }, 2 },
    { 476.4177f, { 15497.95f, -1112.6951f, 8791.48f }, 3 },
    { 693.2715f, { 15427.25f, -1112.825f, 7925.13f }, 4 },
    { 758.8472f, { 14617.75f, -1112.825f, 8727.25f }, 4 },
    { 451.3239f, { 15450.6f, -1112.6951f, 7052.15f }, 3 },
    { 793.70746f, { 14600.0f, -1116.67f, 7900.0f }, 6 },
    { 451.32428f, { 13749.4f, -1112.6951f, 8747.85f }, 3 },
    { 698.3889f, { 14650.1f, -1112.825f, 7072.75f }, 4 },
    { 693.27576f, { 13772.75f, -1112.825f, 7874.875f }, 4 },
    { 563.2318f, { 13639.5f, -1112.6951f, 6981.01f }, 3 },
    { 569.70795f, { 13193.75f, -1194.0f, 6281.13f }, 2 },
    { 539.67633f, { 12575.75f, -1114.0f, 6047.0947f }, 3 },
    { 502.47418f, { 13134.949f, -1100.0f, 5410.435f }, 6 },
    { 821.04706f, { 12579.0f, -1113.04f, 5592.19f }, 2 },
    { 357.86438f, { 12595.0f, -1127.5f, 4987.195f }, 1 },
    { 664.21375f, { 13328.7f, -1127.5f, 4706.7646f }, 2 },
    { 490.5935f, { 13771.0f, -1114.0f, 5321.0f }, 4 },
    { 902.4463f, { 13743.8f, -1114.0f, 4691.99f }, 4 },
    { 609.576f, { 14871.5f, -1114.0f, 4550.185f }, 3 },
    { 482.43875f, { 15357.65f, -1169.48f, 3744.68f }, 3 },
    { 444.33057f, { 15675.0f, -1174.0f, 3676.94f }, 3 },
    { 496.01456f, { 15339.9f, -1046.21f, 3001.15f }, 6 },
    { 356.0647f, { 15690.8f, -1149.0f, 3087.1348f }, 1 },
    { 527.16693f, { 15206.95f, -1149.0f, 2114.435f }, 2 },
    { 422.55087f, { 14855.35f, -1149.0f, 1475.3401f }, 2 },
    { 215.31036f, { 14533.4f, -1149.0f, 1048.1875f }, 1 },
    { 275.8325f, { 14173.75f, -1149.0f, 871.229f }, 2 },
    { 332.2128f, { 13735.301f, -1149.0f, 1046.7571f }, 2 },
    { 267.78558f, { 13292.9f, -1149.0f, 809.874f }, 1 },
    { 404.7586f, { 14246.8f, -1149.0f, 1834.345f }, 1 },
    { 290.7706f, { 13741.0f, -1149.0f, 2195.575f }, 2 },
    { 212.33159f, { 13371.051f, -1149.0f, 2054.165f }, 1 },
    { 261.01596f, { 13063.051f, -1149.0f, 1744.34f }, 1 },
    { 265.375f, { 12723.35f, -1149.0f, 1395.065f }, 1 },
    { 193.08524f, { 13086.95f, -1055.418f, 126.434746f }, 1 },
    { 424.40546f, { 12806.75f, -1056.418f, 363.72574f }, 2 },
    { 549.46857f, { 12316.9f, -1073.8265f, 908.586f }, 2 },
    { 698.23254f, { 13197.6f, -678.762f, -1028.782f }, 1 },
    { 576.3978f, { 12893.75f, -925.2225f, -598.97174f }, 1 },
    { 596.4687f, { 12411.95f, -1037.519f, -96.9355f }, 2 },
    { 688.25024f, { 11848.75f, -1007.6485f, 614.19f }, 3 },
    { 646.6668f, { 11348.25f, -825.433f, 1288.075f }, 1 },
    { 940.001f, { 12751.05f, -685.055f, -1862.675f }, 1 },
    { 805.05756f, { 12192.85f, -991.58f, -1388.1415f }, 1 },
    { 748.5895f, { 11682.449f, -1017.904f, -704.87994f }, 3 },
    { 763.2229f, { 11012.35f, -930.5375f, -41.412506f }, 2 },
    { 734.7176f, { 10631.35f, -652.31055f, 665.48834f }, 1 },
    { 902.68414f, { 12058.55f, -443.44696f, -2495.125f }, 1 },
    { 816.44135f, { 11377.25f, -651.803f, -2064.845f }, 1 },
    { 735.68555f, { 10812.0f, -655.81104f, -1403.0134f }, 1 },
    { 856.0841f, { 10227.36f, -729.026f, -765.89166f }, 3 },
    { 876.80786f, { 9598.625f, -536.727f, 269.5875f }, 2 },
    { 799.6996f, { 8985.25f, -413.76453f, 704.0575f }, 1 },
    { 707.7523f, { 10956.1f, -133.1314f, -3389.075f }, 1 },
    { 863.036f, { 10519.391f, -345.5155f, -2943.6548f }, 2 },
    { 798.5985f, { 9972.205f, -353.1745f, -2194.835f }, 3 },
    { 1062.0742f, { 9204.92f, -398.9321f, -1414.6235f }, 3 },
    { 1030.9158f, { 8747.845f, -365.94626f, -712.0695f }, 1 },
    { 808.11096f, { 8397.061f, -285.57858f, -7.809998f }, 1 },
    { 517.7782f, { 9760.471f, -253.4025f, -3282.9702f }, 1 },
    { 827.04675f, { 9099.065f, -258.5815f, -2684.87f }, 3 },
    { 726.07117f, { 8709.5205f, -234.3949f, -2293.76f }, 2 },
    { 595.0558f, { 8201.725f, -260.3f, -3409.21f }, 2 },
    { 409.64294f, { 8020.3047f, -189.882f, -2894.665f }, 1 },
    { 536.1411f, { 7626.365f, -323.77252f, -4182.67f }, 2 },
    { 411.52505f, { 7408.81f, -387.4405f, -4930.095f }, 2 },
    { 356.39972f, { 7360.42f, -425.281f, -5544.49f }, 2 },
    { 267.0683f, { 7486.09f, -438.779f, -5997.01f }, 1 },
    { 705.4435f, { 9119.25f, -457.739f, -6251.07f }, 2 },
    { 611.58215f, { 7803.5303f, -479.0f, -6563.085f }, 2 },
    { 1049.6941f, { 8933.62f, -459.163f, -7076.2354f }, 4 },
    { 736.3975f, { 7650.81f, -510.4025f, -6877.94f }, 3 },
    { 1045.2954f, { 8242.62f, -460.0075f, -7951.785f }, 6 },
    { 747.5151f, { 6946.665f, -525.744f, -6804.365f }, 2 },
    { 1285.8829f, { 6989.355f, -482.3295f, -8058.6953f }, 2 },
    { 1032.3938f, { 6957.825f, -452.0395f, -9100.355f }, 1 },
    { 888.5478f, { 5757.4854f, -535.8175f, -7493.95f }, 1 },
    { 469.61612f, { 5207.44f, -534.15f, -7695.855f }, 1 },
    { 894.9934f, { 6309.63f, -582.11597f, -6366.855f }, 2 },
    { 1132.6974f, { 5958.48f, -556.406f, -5840.7354f }, 5 },
    { 707.1003f, { 4829.63f, -608.0f, -6853.535f }, 1 },
    { 523.68823f, { 4473.135f, -608.0f, -7267.4053f }, 1 },
    { 1067.1586f, { 5372.1504f, -543.51196f, -5543.245f }, 5 },
    { 1195.2866f, { 4247.415f, -413.098f, -5874.5303f }, 8 },
    { 1058.5295f, { 3197.505f, -473.0f, -6661.375f }, 2 },
    { 913.65137f, { 5375.84f, -503.195f, -4330.04f }, 3 },
    { 1216.076f, { 3868.4902f, -537.2615f, -4754.565f }, 9 },
    { 1165.7157f, { 2800.795f, -492.5f, -5708.09f }, 3 },
    { 1170.8473f, { 5639.495f, -508.63397f, -3368.7202f }, 3 },
    { 813.97424f, { 5595.1f, -437.5645f, -2288.935f }, 1 },
    { 1925.77f, { 3724.66f, -545.317f, -3070.5398f }, 6 },
    { 1072.818f, { 4186.405f, -415.3495f, -2240.72f }, 3 },
    { 1409.7297f, { 2309.92f, -503.195f, -4027.25f }, 3 },
    { 1827.018f, { 2773.495f, -411.5f, -2363.0151f }, 5 },
    { 1422.0172f, { 1236.2684f, -463.33398f, -4733.065f }, 5 },
    { 1594.8145f, { 955.643f, -401.5f, -3323.7249f }, 2 },
    { 1382.0127f, { 516.244f, -411.5f, -5931.75f }, 5 },
    { 1763.6655f, { -713.83997f, -462.759f, -4601.76f }, 2 },
    { 523.7887f, { 415.63397f, -465.6585f, -8073.135f }, 1 },
    { 1563.9967f, { -410.882f, -458.7075f, -6973.21f }, 13 },
    { 1731.9517f, { -1514.2365f, -487.385f, -5894.165f }, 9 },
    { 957.94476f, { -133.3885f, -481.72202f, -8646.949f }, 1 },
    { 1232.5864f, { -1422.557f, -471.63852f, -8234.73f }, 4 },
    { 1432.2556f, { -2875.445f, -499.083f, -6800.9297f }, 3 },
    { 1072.8673f, { -2356.5f, -649.0f, -9126.686f }, 2 },
    { 977.9479f, { -3509.0498f, -537.882f, -7852.685f }, 2 },
    { 767.6772f, { -2356.0151f, -649.0f, -10344.355f }, 2 },
    { 1130.628f, { -3569.67f, -539.39246f, -9252.5f }, 4 },
    { 707.63f, { -4679.8047f, -649.0f, -8106.45f }, 2 },
    { 897.55096f, { -3619.185f, -544.644f, -10588.025f }, 3 },
    { 1003.4948f, { -4923.605f, -539.37646f, -9402.45f }, 3 },
    { 746.03937f, { -3822.085f, -649.0f, -11841.65f }, 2 },
    { 983.47876f, { -4889.41f, -544.57f, -10497.955f }, 2 },
    { 685.3953f, { -6142.105f, -649.0f, -9428.76f }, 2 },
    { 946.6842f, { -4856.295f, -649.0f, -11843.5f }, 2 },
    { 975.1098f, { -6093.5f, -649.0f, -10618.21f }, 2 },
    { 786.2359f, { -6023.915f, -649.0f, -11780.4f }, 2 },
    { 513.51215f, { -6465.33f, -649.0f, -12805.65f }, 2 },
    { 626.7625f, { -6983.77f, -610.331f, -13256.1f }, 4 },
    { 538.56683f, { -7874.775f, -640.0f, -13999.75f }, 1 },
    { 717.3501f, { -7466.5303f, -605.12146f, -12980.199f }, 4 },
    { 939.1913f, { -8167.61f, -541.5475f, -13323.85f }, 6 },
    { 733.812f, { -9043.471f, -537.5475f, -13592.45f }, 10 },
    { 556.93384f, { -7836.415f, -617.0315f, -12142.25f }, 3 },
    { 815.9754f, { -8351.845f, -619.828f, -12181.0f }, 2 },
    { 1040.5452f, { -9520.0f, -537.5f, -12555.15f }, 6 },
    { 460.20926f, { -10239.245f, -628.0f, -12039.75f }, 1 },
    { 638.7062f, { -8347.535f, -644.0f, -11353.199f }, 2 },
    { 812.2427f, { -9465.15f, -652.0f, -11410.7f }, 2 },
    { 828.5169f, { -8329.0f, -649.0f, -10277.885f }, 2 },
    { 816.086f, { -10422.285f, -653.0f, -11432.5f }, 2 },
    { 784.1996f, { -9445.0f, -648.0f, -10245.0f }, 5 },
    { 598.04224f, { -8228.9f, -649.0f, -9127.135f }, 2 },
    { 819.4239f, { -10516.0f, -649.0f, -10103.314f }, 2 },
    { 971.7721f, { -9449.8f, -649.0f, -9129.0f }, 2 },
    { 537.7771f, { -10639.65f, -649.0f, -9074.78f }, 1 },
    { 483.04095f, { -11809.55f, -585.0f, -8603.635f }, 1 },
    { 733.92f, { -10861.5f, -621.271f, -8386.845f }, 5 },
    { 506.71588f, { -9960.35f, -585.0f, -8376.195f }, 1 },
    { 609.64154f, { -11548.35f, -681.521f, -7474.2f }, 6 },
    { 610.327f, { -11839.35f, -687.7505f, -6647.515f }, 6 },
    { 515.34375f, { -13118.35f, -605.0f, -6510.465f }, 1 },
    { 719.7109f, { -12563.85f, -632.3105f, -5752.085f }, 5 },
    { 502.70352f, { -11776.551f, -605.0f, -4892.635f }, 1 },
    { 491.53714f, { -12963.35f, -669.0f, -4927.4404f }, 2 },
    { 725.89453f, { -13848.85f, -783.1f, -4310.15f }, 3 },
    { 525.89545f, { -13799.4f, -773.11255f, -3864.825f }, 2 },
    { 752.53906f, { -14486.85f, -783.1f, -3640.04f }, 6 },
    { 588.6804f, { -14127.85f, -768.11255f, -3406.105f }, 6 },
    { 555.24414f, { -15045.4f, -682.327f, -3014.72f }, 2 },
    { 706.8757f, { -14673.75f, -545.882f, -2633.45f }, 2 },
    { 344.7019f, { -14146.5f, -538.52997f, -2196.555f }, 1 },
    { 1322.3018f, { -16388.6f, -725.0f, -2109.9f }, 1 },
    { 1021.58856f, { -15875.0f, -683.802f, -2120.2349f }, 2 },
    { 611.78314f, { -15167.1f, -501.6705f, -2053.245f }, 3 },
    { 705.6344f, { -17100.0f, -725.0f, -902.5845f }, 1 },
    { 804.73413f, { -15967.8f, -725.0f, -902.5845f }, 1 },
    { 846.12585f, { -15135.75f, -477.37302f, -869.8776f }, 4 },
    { 883.8468f, { -17100.0f, -725.0f, 324.1555f }, 1 },
    { 1166.3325f, { -15947.7f, -676.3535f, 562.20044f }, 1 },
    { 858.9467f, { -15154.25f, -449.19202f, 568.61945f }, 4 },
    { 587.2074f, { -16996.95f, -725.0f, 1485.6951f }, 1 },
    { 691.46387f, { -15987.75f, -674.3605f, 1597.05f }, 1 },
    { 725.03345f, { -15154.4f, -528.485f, 1721.37f }, 4 },
    { 651.63434f, { -14431.2f, -575.7785f, 1609.645f }, 2 },
    { 748.5949f, { -13471.15f, -544.68896f, 3055.995f }, 2 },
    { 875.8947f, { -13580.35f, -544.9625f, 1770.001f }, 3 },
    { 651.3127f, { -13471.15f, -544.68896f, 814.0f }, 2 },
    { 520.1582f, { -12505.699f, -211.13249f, 3500.0f }, 2 },
    { 520.1582f, { -12505.699f, -211.13249f, 2000.0f }, 2 },
    { 520.1582f, { -12505.699f, -211.13249f, 500.0f }, 2 },
    { 803.9506f, { -11455.699f, 153.8824f, 3056.0f }, 3 },
    { 674.7966f, { -11455.699f, 153.8824f, 1919.995f }, 3 },
    { 747.6474f, { -11455.699f, 153.8824f, 864.0f }, 3 },
    { 520.1479f, { -10405.71f, 510.9295f, 3500.0f }, 2 },
    { 520.1479f, { -10405.71f, 510.9295f, 2000.0f }, 2 },
    { 520.1479f, { -10405.71f, 510.9295f, 500.0f }, 2 },
    { 724.801f, { -9479.545f, 824.02454f, 3056.0f }, 2 },
    { 742.67004f, { -9400.699f, 824.02454f, 1926.25f }, 3 },
    { 624.40094f, { -9479.545f, 824.02454f, 814.0f }, 2 },
    { 507.15427f, { -8455.905f, 996.94f, 1982.04f }, 2 },
    { 530.8598f, { -7512.3f, 1138.635f, 1853.4551f }, 2 },
    { 539.21576f, { -6610.235f, 1217.73f, 1939.1f }, 2 },
    { 615.9391f, { -5836.7197f, 1231.71f, 2202.9102f }, 2 },
    { 375.40012f, { -5712.34f, 1239.9651f, 1533.99f }, 1 },
    { 446.531f, { -5086.815f, 1267.425f, 2387.25f }, 2 },
    { 455.12274f, { -5079.275f, 1273.74f, 1451.25f }, 2 },
    { 477.86353f, { -4344.455f, 1319.05f, 2506.7998f }, 2 },
    { 463.1123f, { -4346.62f, 1329.77f, 1809.19f }, 2 },
    { 514.8031f, { -3569.8052f, 1381.8401f, 2442.805f }, 2 },
    { 579.3212f, { -3576.98f, 1394.885f, 1597.01f }, 2 },
    { 453.69672f, { -2799.01f, 1439.5901f, 2370.835f }, 2 },
    { 423.08954f, { -2830.1f, 1448.1799f, 1285.625f }, 2 },
    { 651.81177f, { -2061.18f, 1478.645f, 2000.2f }, 2 },
    { 306.57004f, { -2209.93f, 1480.1699f, 1466.415f }, 1 },
    { 482.39676f, { -1324.77f, 1497.315f, 1748.19f }, 2 },
    { 457.08548f, { -467.8012f, 1501.0f, 1700.0f }, 2 },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 }
};

CM_DATA CourseDataB_ORG[] = {
    { 1000.2037f, { 486.09802f, 1602.2009f, 1904.772f }, 3 },
    { 1001.7172f, { 1491.2244f, 1614.2615f, 1905.8584f }, 5 },
    { 916.6817f, { 2563.1975f, 1636.1055f, 1792.696f }, 6 },
    { 836.46405f, { 3456.1204f, 1629.0396f, 1737.7295f }, 6 },
    { 690.57404f, { 4383.735f, 1626.6145f, 1524.71f }, 2 },
    { 697.9324f, { 5216.6846f, 1574.4215f, 1590.1248f }, 6 },
    { 483.01785f, { 4748.8906f, 1525.1946f, 2305.5356f }, 7 },
    { 506.85272f, { 5819.4927f, 1512.6565f, 2303.95f }, 8 },
    { 1009.0882f, { 4685.8584f, 1480.891f, 3293.5007f }, 5 },
    { 945.8243f, { 5937.231f, 1476.6305f, 3379.5098f }, 5 },
    { 731.2189f, { 3406.5435f, 1343.3f, 4396.9336f }, 6 },
    { 411.0039f, { 4279.589f, 1361.356f, 4691.709f }, 6 },
    { 1336.7759f, { 5300.0f, 1423.2505f, 4058.5757f }, 4 },
    { 782.76044f, { 5321.845f, 1346.8833f, 4694.8135f }, 11 },
    { 782.63666f, { 6894.795f, 1382.8015f, 4249.227f }, 7 },
    { 373.92905f, { 6364.0f, 1339.2485f, 4695.084f }, 6 },
    { 657.76654f, { 3800.0f, 1035.3605f, 5439.6416f }, 13 },
    { 601.30066f, { 5300.0f, 1045.442f, 5418.2725f }, 12 },
    { 656.5807f, { 6800.0f, 1039.3975f, 5438.2812f }, 13 },
    { 796.472f, { 4024.0f, 661.2005f, 6505.962f }, 17 },
    { 940.58f, { 5278.7417f, 702.986f, 6408.4717f }, 19 },
    { 789.7077f, { 6595.9893f, 658.325f, 6515.115f }, 16 },
    { 597.0174f, { 3800.0f, 324.991f, 7523.3516f }, 9 },
    { 725.0378f, { 5295.1523f, 366.68652f, 7401.2266f }, 11 },
    { 611.63696f, { 6800.0f, 307.74802f, 7546.075f }, 9 },
    { 748.5349f, { 4028.4302f, -16.50251f, 8379.433f }, 13 },
    { 874.9847f, { 5319.8545f, -11.569496f, 8342.578f }, 15 },
    { 842.8347f, { 6639.9375f, -16.605011f, 8498.311f }, 13 },
    { 688.7857f, { 3522.7954f, -362.14902f, 9460.721f }, 3 },
    { 614.0833f, { 4247.2817f, -381.8675f, 9593.076f }, 3 },
    { 729.57996f, { 4635.9336f, -379.86304f, 9566.098f }, 4 },
    { 825.24286f, { 6045.3584f, -391.216f, 9606.836f }, 6 },
    { 558.73584f, { 6522.8164f, -357.019f, 9628.796f }, 3 },
    { 545.08185f, { 7079.5386f, -367.0f, 9643.633f }, 2 },
    { 944.1825f, { 4174.92f, -644.38794f, 10660.053f }, 5 },
    { 433.89963f, { 5026.983f, -689.315f, 10364.804f }, 3 },
    { 555.76495f, { 5668.2256f, -765.6135f, 10648.26f }, 3 },
    { 467.8672f, { 6524.909f, -676.1095f, 10577.037f }, 2 },
    { 492.48715f, { 7075.871f, -652.2475f, 10597.295f }, 3 },
    { 790.8246f, { 5058.504f, -890.5231f, 11199.697f }, 5 },
    { 632.7652f, { 6089.3945f, -1037.3154f, 11625.443f }, 2 },
    { 740.60785f, { 5304.7354f, -933.13f, 11859.846f }, 3 },
    { 543.6617f, { 6504.481f, -967.327f, 11517.899f }, 3 },
    { 463.15997f, { 7094.206f, -937.9945f, 11428.45f }, 1 },
    { 561.6867f, { 6423.6143f, -1007.745f, 12277.949f }, 2 },
    { 596.27924f, { 7278.62f, -985.004f, 11576.605f }, 1 },
    { 334.29413f, { 7574.2656f, -1128.498f, 12023.826f }, 3 },
    { 1096.4419f, { 8118.272f, -903.67554f, 11102.863f }, 1 },
    { 479.68655f, { 7960.9697f, -1127.971f, 12190.199f }, 3 },
    { 501.27603f, { 8896.193f, -1100.2925f, 12338.117f }, 4 },
    { 478.03488f, { 9843.506f, -1104.053f, 12237.208f }, 4 },
    { 555.23f, { 10778.521f, -1145.979f, 11866.9f }, 5 },
    { 512.1307f, { 11774.8955f, -1148.3601f, 11762.385f }, 4 },
    { 1040.8063f, { 11217.875f, -1253.35f, 12895.018f }, 1 },
    { 1205.0131f, { 11997.537f, -1239.0634f, 13002.343f }, 3 },
    { 1261.3206f, { 12872.301f, -1239.283f, 12955.09f }, 7 },
    { 1074.6718f, { 13769.584f, -1236.9813f, 12895.018f }, 2 },
    { 450.07303f, { 13586.184f, -1163.429f, 11767.67f }, 4 },
    { 372.70758f, { 14094.857f, -1136.2065f, 11333.661f }, 3 },
    { 420.0114f, { 14494.683f, -1138.1548f, 10872.229f }, 3 },
    { 156.9902f, { 15043.989f, -1163.0f, 10818.24f }, 2 },
    { 570.0028f, { 16182.754f, -1136.146f, 10821.58f }, 5 },
    { 326.35504f, { 16307.414f, -1161.8f, 10118.232f }, 3 },
    { 104.47043f, { 16461.898f, -1168.0f, 9791.042f }, 2 },
    { 269.93777f, { 16023.004f, -1163.0f, 9636.436f }, 3 },
    { 787.7517f, { 16262.799f, -1116.488f, 9070.595f }, 8 },
    { 182.95233f, { 15770.969f, -1150.4056f, 9304.75f }, 2 },
    { 520.21277f, { 15479.9f, -1150.4055f, 8824.953f }, 4 },
    { 552.0273f, { 15824.252f, -1135.1836f, 7895.3955f }, 5 },
    { 552.5734f, { 14576.897f, -1163.0f, 9118.75f }, 4 },
    { 523.69916f, { 15509.535f, -1154.019f, 6981.2197f }, 5 },
    { 529.2916f, { 13671.891f, -1134.0334f, 8792.987f }, 5 },
    { 593.8404f, { 14261.229f, -1127.71f, 6501.843f }, 7 },
    { 266.67645f, { 14878.683f, -1170.6294f, 6640.7207f }, 2 },
    { 410.32785f, { 13345.934f, -1132.7f, 8087.619f }, 4 },
    { 618.924f, { 13098.811f, -1097.5126f, 7380.628f }, 8 },
    { 201.39648f, { 13742.2f, -1163.468f, 6632.8633f }, 2 },
    { 355.1884f, { 13358.494f, -1129.6135f, 6360.4443f }, 3 },
    { 360.09125f, { 13101.986f, -1158.05f, 6640.214f }, 3 },
    { 322.15884f, { 13333.009f, -1159.25f, 5852.157f }, 4 },
    { 506.71432f, { 14059.383f, -1145.377f, 5668.0894f }, 4 },
    { 428.2647f, { 14492.072f, -1142.297f, 5176.1187f }, 4 },
    { 587.171f, { 14735.963f, -1133.005f, 4195.5376f }, 5 },
    { 368.83463f, { 15068.118f, -1142.297f, 4927.4673f }, 3 },
    { 609.2053f, { 15670.639f, -1113.8085f, 4538.5547f }, 6 },
    { 186.24995f, { 15027.277f, -1168.0f, 3945.254f }, 2 },
    { 470.78207f, { 16051.866f, -1115.0491f, 3835.0354f }, 4 },
    { 215.59189f, { 15046.913f, -1124.576f, 3563.4746f }, 2 },
    { 157.54527f, { 15930.928f, -1106.955f, 3319.5283f }, 2 },
    { 108.11729f, { 15067.789f, -1111.6f, 3267.8677f }, 2 },
    { 286.18607f, { 15706.02f, -1093.373f, 2969.3242f }, 3 },
    { 140.86043f, { 15068.68f, -1114.734f, 3034.7725f }, 2 },
    { 280.63626f, { 15473.754f, -1090.7905f, 2527.9438f }, 3 },
    { 293.4962f, { 15118.371f, -1092.1001f, 2614.87f }, 3 },
    { 1285.1133f, { 15660.4f, -1039.514f, 1210.5624f }, 9 },
    { 352.2992f, { 15012.206f, -1114.14f, 2006.2997f }, 3 },
    { 110.86096f, { 14847.963f, -1110.435f, 1201.3654f }, 1 },
    { 182.66309f, { 14730.376f, -1109.9976f, 1629.6025f }, 2 },
    { 646.506f, { 14045.788f, -1068.147f, 2012.5005f }, 5 },
    { 320.0922f, { 13904.73f, -1090.6096f, 1935.5564f }, 3 },
    { 307.90665f, { 14544.031f, -1111.452f, 938.5315f }, 3 },
    { 560.7023f, { 14124.453f, -1063.8531f, 1415.5085f }, 10 },
    { 305.95642f, { 13463.266f, -1114.2115f, 2098.0073f }, 4 },
    { 480.8457f, { 13857.003f, -1103.5305f, 886.1208f }, 5 },
    { 542.5963f, { 13749.219f, -1112.5596f, 1098.2131f }, 2 },
    { 384.43387f, { 13016.459f, -1097.895f, 1688.6107f }, 5 },
    { 439.85846f, { 13050.406f, -1082.0585f, 688.337f }, 6 },
    { 588.2804f, { 12449.832f, -1097.2455f, 1010.4259f }, 9 },
    { 475.51788f, { 10753.05f, -815.8065f, 233.70055f }, 3 },
    { 673.75885f, { 7806.1787f, -172.93192f, -3310.1226f }, 4 },
    { 1505.3977f, { 9355.035f, -98.812996f, -3761.3174f }, 4 },
    { 531.4533f, { 7299.5205f, -229.68399f, -4057.6006f }, 5 },
    { 460.1692f, { 7935.3315f, -262.57f, -4461.7383f }, 5 },
    { 528.079f, { 7032.37f, -291.01f, -4889.907f }, 3 },
    { 343.68927f, { 7651.9355f, -361.3635f, -5004.1313f }, 3 },
    { 490.21683f, { 7019.582f, -331.98f, -5491.7305f }, 3 },
    { 503.17914f, { 7643.698f, -373.43298f, -5339.8867f }, 3 },
    { 339.7714f, { 7160.744f, -326.77466f, -6043.09f }, 2 },
    { 527.98706f, { 7949.2383f, -391.07147f, -6071.118f }, 4 },
    { 758.4469f, { 8189.5234f, -412.69202f, -6235.105f }, 3 },
    { 1018.0134f, { 6664.465f, -503.55f, -5649.508f }, 2 },
    { 1109.955f, { 6263.5923f, -462.3654f, -7048.8945f }, 5 },
    { 1214.4685f, { 5762.5234f, -489.76257f, -7701.4004f }, 2 },
    { 651.4062f, { -1596.31f, -546.41754f, -7859.209f }, 6 },
    { 321.0089f, { -2206.2888f, -493.0f, -7586.251f }, 2 },
    { 444.20486f, { -2618.926f, -493.0f, -7642.5137f }, 3 },
    { 265.0478f, { -1995.4135f, -569.5f, -8241.586f }, 3 },
    { 641.774f, { -2735.4172f, -279.5f, -8360.627f }, 4 },
    { 397.50354f, { -2490.3145f, -480.87567f, -8887.439f }, 3 },
    { 563.85004f, { -2536.9424f, -477.0f, -9707.658f }, 4 },
    { 1070.1622f, { -1727.45f, -477.0f, -9387.324f }, 5 },
    { 722.1009f, { -3610.3235f, -477.0f, -7481.384f }, 5 },
    { 363.83817f, { -3214.234f, -477.0f, -8230.252f }, 3 },
    { 757.43195f, { -4147.9014f, -477.0f, -8383.191f }, 4 },
    { 460.24283f, { -2539.7205f, -493.0f, -10292.047f }, 2 },
    { 849.9433f, { -2288.926f, -327.0f, -10599.91f }, 5 },
    { 400.72217f, { -3075.4565f, -528.0f, -8803.035f }, 4 },
    { 687.1193f, { -4075.2036f, -477.0f, -9195.512f }, 4 },
    { 422.29837f, { -4678.339f, -479.5f, -8244.123f }, 3 },
    { 916.3659f, { -4751.4375f, -359.0f, -7828.865f }, 6 },
    { 809.90686f, { -3436.3694f, -508.0f, -9916.113f }, 5 },
    { 789.7634f, { -4063.9504f, -321.5f, -10902.301f }, 3 },
    { 300.89337f, { -3086.0059f, -529.3068f, -11098.789f }, 3 },
    { 653.18164f, { -4519.6406f, -357.0f, -9105.771f }, 4 },
    { 619.46265f, { -5062.036f, -321.5995f, -9693.1f }, 4 },
    { 503.4938f, { -5542.105f, -437.57202f, -8656.841f }, 3 },
    { 628.49414f, { -3874.2695f, -172.0f, -11667.662f }, 3 },
    { 954.71216f, { -3664.547f, -253.0f, -11953.112f }, 5 },
    { 397.60196f, { -5406.175f, -172.0f, -11134.568f }, 2 },
    { 671.59576f, { -4389.6265f, -479.5005f, -10877.293f }, 2 },
    { 721.014f, { -5060.777f, -321.5f, -10233.004f }, 4 },
    { 660.5853f, { -5930.273f, -172.09949f, -9606.348f }, 3 },
    { 931.98425f, { -6366.2427f, -279.5f, -9234.095f }, 5 },
    { 675.6354f, { -4478.426f, -252.0f, -11658.298f }, 4 },
    { 517.844f, { -5283.0625f, -252.0f, -11696.798f }, 3 },
    { 296.52393f, { -4508.4365f, -222.0f, -12479.457f }, 2 },
    { 408.55606f, { -5934.4507f, -172.0f, -11032.631f }, 3 },
    { 612.99023f, { -5929.3203f, -357.0f, -10222.086f }, 5 },
    { 816.5306f, { -6731.0425f, -223.01956f, -10540.346f }, 5 },
    { 600.40894f, { -5764.4023f, -357.0f, -11538.91f }, 3 },
    { 1230.4259f, { -5639.802f, -152.9805f, -12481.468f }, 6 },
    { 462.48206f, { -6685.8516f, -172.09949f, -11300.561f }, 2 },
    { 741.06305f, { -6769.358f, -539.36096f, -12264.863f }, 4 },
    { 597.6362f, { -6571.8555f, -252.0f, -13194.66f }, 3 },
    { 660.1552f, { -7171.374f, -547.98047f, -12166.79f }, 2 },
    { 781.8909f, { -7274.4126f, -222.11737f, -13864.875f }, 4 },
    { 156.78746f, { -7493.9907f, -569.5f, -12037.398f }, 1 },
    { 325.78668f, { -8148.8174f, -479.0f, -12196.004f }, 1 },
    { 615.8351f, { -8262.061f, -269.02f, -11952.101f }, 3 },
    { 559.6807f, { -8405.443f, -252.0f, -11106.7295f }, 3 },
    { 673.0474f, { -7723.9043f, -327.0f, -11419.1f }, 4 },
    { 603.2891f, { -8907.77f, -172.09949f, -11292.426f }, 3 },
    { 572.66504f, { -10112.5f, -172.01001f, -11299.902f }, 3 },
    { 587.8594f, { -8467.081f, -223.01001f, -10599.652f }, 3 },
    { 452.01886f, { -8481.1875f, -172.00949f, -9769.951f }, 3 },
    { 787.3396f, { -7766.99f, -252.0f, -10226.674f }, 4 },
    { 477.99435f, { -10538.873f, -279.59952f, -11020.295f }, 2 },
    { 1529.4996f, { -10677.276f, -334.7037f, -12199.59f }, 5 },
    { 701.4201f, { -9024.611f, -172.09949f, -10820.343f }, 4 },
    { 704.2832f, { -9909.283f, -252.01001f, -10820.279f }, 4 },
    { 524.76697f, { -9023.178f, -222.09949f, -9822.808f }, 2 },
    { 551.03296f, { -9945.375f, -463.0995f, -9642.636f }, 3 },
    { 578.967f, { -8355.34f, -254.48425f, -9260.164f }, 3 },
    { 1989.0077f, { -7774.632f, -252.07587f, -8931.297f }, 8 },
    { 319.3271f, { -10437.984f, -357.0995f, -10579.916f }, 3 },
    { 630.5832f, { -10499.832f, -223.37222f, -9607.731f }, 4 },
    { 1791.9326f, { -11988.479f, -507.112f, -10395.129f }, 6 },
    { 512.60394f, { -8925.384f, -279.5995f, -9329.279f }, 4 },
    { 427.00958f, { -9776.352f, -327.0f, -9113.368f }, 2 },
    { 809.38556f, { -9299.8f, -252.0f, -8566.956f }, 4 },
    { 295.6296f, { -10237.673f, -523.0f, -8606.105f }, 3 },
    { 681.4613f, { -10227.412f, -172.37311f, -9100.141f }, 4 },
    { 835.102f, { -11419.133f, -481.7895f, -8638.09f }, 4 },
    { 505.79416f, { -10784.794f, -619.2445f, -8242.467f }, 3 },
    { 589.21783f, { -11228.0f, -581.1115f, -7424.475f }, 4 },
    { 1199.5006f, { -12286.338f, -481.00403f, -7426.495f }, 3 },
    { 474.9067f, { -11741.352f, -458.77197f, -6514.6753f }, 3 },
    { 666.4592f, { -12423.139f, -581.8749f, -7065.158f }, 2 },
    { 581.0727f, { -12143.453f, -593.0f, -5748.249f }, 3 },
    { 575.8457f, { -12546.218f, -608.0045f, -5958.134f }, 5 },
    { 560.8231f, { -12799.369f, -608.0f, -4874.92f }, 3 },
    { 513.72876f, { -13084.165f, -608.009f, -5106.37f }, 3 },
    { 620.54364f, { -13351.689f, -593.0f, -3931.2256f }, 4 },
    { 672.1357f, { -13939.659f, -633.003f, -4614.081f }, 4 },
    { 807.8105f, { -14069.492f, -593.0f, -3239.3447f }, 3 },
    { 830.3525f, { -14917.896f, -614.104f, -3654.3535f }, 4 },
    { 236.62161f, { -15691.305f, -576.71765f, -698.3587f }, 2 },
    { 783.4545f, { -14789.72f, -590.57996f, 2274.542f }, 4 },
    { 870.11316f, { -13509.738f, -478.90353f, 3107.4614f }, 18 },
    { 854.87177f, { -13534.17f, -481.49548f, 1919.2908f }, 15 },
    { 803.2935f, { -13510.869f, -484.1905f, 776.5f }, 17 },
    { 864.03864f, { -12525.229f, -160.64351f, 3143.495f }, 12 },
    { 746.0357f, { -12580.447f, -178.89648f, 1869.995f }, 11 },
    { 760.9589f, { -12522.91f, -154.09952f, 726.5f }, 10 },
    { 888.8207f, { -11486.1f, 196.91551f, 3143.5f }, 16 },
    { 737.8029f, { -11472.934f, 203.7355f, 1919.995f }, 18 },
    { 831.3306f, { -11488.224f, 198.31999f, 776.5f }, 15 },
    { 626.3682f, { -10448.906f, 549.79846f, 3495.55f }, 12 },
    { 640.4104f, { -10411.947f, 567.3965f, 1994.0205f }, 10 },
    { 662.7164f, { -10481.088f, 539.1435f, 512.5f }, 11 },
    { 1212.7135f, { -8966.267f, 904.839f, 3121.7856f }, 18 },
    { 687.7384f, { -9652.968f, 887.7832f, 1859.2944f }, 12 },
    { 1159.9684f, { -9152.724f, 903.41797f, 1020.5f }, 12 },
    { 1261.3833f, { -8523.245f, 1074.5386f, 1945.7529f }, 6 },
    { 1398.2806f, { -7334.789f, 1156.9977f, 2267.3506f }, 6 },
    { 719.5958f, { -6760.3223f, 1268.549f, 1727.0145f }, 4 },
    { 1047.9083f, { -5900.3643f, 1344.9131f, 2317.6484f }, 5 },
    { 487.78882f, { -5739.825f, 1298.95f, 1403.4861f }, 3 },
    { 833.75104f, { -5076.799f, 1358.3867f, 2498.525f }, 4 },
    { 727.29333f, { -4887.8594f, 1424.776f, 1202.7595f }, 4 },
    { 669.33295f, { -4369.451f, 1388.4353f, 2498.9036f }, 4 },
    { 823.03296f, { -4127.1455f, 1425.261f, 1441.1418f }, 3 },
    { 654.26337f, { -3555.758f, 1453.5646f, 2513.25f }, 2 },
    { 650.4951f, { -3589.0295f, 1463.9744f, 1543.6945f }, 3 },
    { 800.3525f, { -2611.3076f, 1524.4158f, 2403.7207f }, 4 },
    { 682.0332f, { -2638.858f, 1540.581f, 1091.2595f }, 2 },
    { 1065.9523f, { -1995.981f, 1617.9305f, 1971.659f }, 3 },
    { 498.98434f, { -2294.001f, 1605.8875f, 1329.2535f }, 3 },
    { 784.31824f, { -1314.7891f, 1596.124f, 1716.8251f }, 4 },
    { 1119.1532f, { -486.93097f, 1605.36f, 2050.4746f }, 5 },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 }
};

const int COURSE_4_BIN[] = {
    298, 6, 299, 300, 301, 7, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318,
    319, 320, 321, 322, 323, 324, 325, 326, 8, 327, 9, 10, 11, 12, 13, 328, 14, 329, 330, 331, 332, 333, 334, 335,
    336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357,
    358, 359, 360, 15, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 16, 371, 372, 17, 18, 373, 19, 20, 21, 22,
    374, 375, 23, 24, 376, 377, 25, 26, 27, 378, 379, 28, 29, 30, 380, 381, 382, 31, 32, 383, 384, 385, 33, 34,
    386, 387, 388, 389, 35, 390, 391, 392, 36, 393, 394, 395, 396, 397, 398, 399, 59, 56, 57, 400, 401, 37, 38,
    402, 140, 403, 404, 142, 405, 406, 39, 407, 408, 409, 410, 411, 412, 413, 414, 40, 145, 147, 41, 415, 416, 417,
    418, 419, 420, 421, 422, 423, 424, 425, 426, 427, 428, 429, 430, 431, 42, 432, 433, 149, 434, 435, 436, 43,
    437, 438, 439, 440, 441, 442, 443, 444, 45, 46, 445, 446, 447, 448, 449, 450, 451, 452, 453, 454, 455, 456,
    457, 458, 58, 47, 459, 460, 48, 49, 461, 50, 51, 462, 52, 53, 463, 464, 465, 466, 467, 468, 469, 470, 471, 472,
    473, 474, 475, 476, 477, 478, 479, 480, 481, 482, 483, 54, 484, 485, 486, 487, 488, 489, 490, 491, 492, 55,
    493, 494
};

const int COURSE_4B_BIN[] = {
    5, 44, 60, 62, 64, 65, 67, 61, 69, 71, 73, 74, 76, 63, 78, 80, 66, 68, 70, 72, 75, 77, 79, 82, 84, 86, 88, 90,
    81, 83, 85, 87, 89, 91, 92, 94, 96, 98, 100, 102, 104, 106, 108, 109, 111, 113, 114, 0, 117, 119, 121, 122,
    124, 1, 127, 128, 130, 132, 134, 135, 137, 139, 141, 143, 144, 93, 146, 148, 150, 151, 152, 153, 95, 154, 155,
    97, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 99, 174, 2, 175,
    176, 177, 178, 101, 179, 180, 181, 182, 183, 103, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195,
    196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217,
    218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239,
    240, 241, 3, 4, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255, 256, 105, 257, 258, 259,
    260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 107,
    110, 112, 115, 116, 118, 120, 123, 125, 126, 129, 131, 133, 136, 138, 281, 282, 283, 284, 285, 286, 287, 288,
    289, 290, 291, 292, 293, 294, 295, 296, 297
};

CM_DATA CourseDataA_DC3[] = {
    { 465.8882f, { -1767.42f, -63.13935f, -3635.75f }, 2 },
    { 460.39047f, { -4230.2397f, 14.0f, -3635.75f }, 2 },
    { 512.58765f, { -2390.5698f, 29.0f, -403.20245f }, 2 },
    { 515.45306f, { -2096.84f, 29.0f, -116.50849f }, 2 },
    { 515.4582f, { -4603.1553f, 29.0f, 1816.51f }, 2 },
    { 512.5944f, { -4309.435f, 29.0f, 2103.2f }, 2 },
    { 292.0187f, { 836.71497f, 115.0f, -362.229f }, 2 },
    { 270.75494f, { 1004.291f, 221.0f, 68.571f }, 1 },
    { 292.84064f, { 1441.9651f, 319.0f, -64.03367f }, 2 },
    { 739.61115f, { -6822.8896f, -10.0f, 759.8504f }, 1 },
    { 614.8918f, { -6444.05f, -12.922251f, 1987.95f }, 1 },
    { 587.88715f, { -5642.855f, -42.38005f, 2696.94f }, 1 },
    { 743.5138f, { -4598.8047f, -18.5f, 2374.975f }, 2 },
    { 701.4746f, { -3864.585f, -32.7345f, 1566.5806f }, 3 },
    { 682.38f, { -3010.32f, -57.499996f, 727.9835f }, 4 },
    { 700.561f, { -2198.355f, -22.9845f, 39.598007f }, 3 },
    { 753.23425f, { -922.8115f, -42.44775f, -96.033f }, 2 },
    { 558.9675f, { 266.8485f, 1.103201f, -134.87149f }, 3 },
    { 721.8724f, { 513.9765f, 3.01535f, -1021.243f }, 3 },
    { 614.3517f, { 181.018f, -29.086998f, -2252.385f }, 1 },
    { 548.1628f, { -10.4105f, -89.1559f, -3356.05f }, 2 },
    { 688.5052f, { -837.042f, -112.9845f, -3755.0f }, 2 },
    { 617.53894f, { -2021.6901f, -112.9845f, -3755.0f }, 2 },
    { 607.17236f, { -3224.525f, -78.226654f, -3800.0f }, 1 },
    { 630.32074f, { -4443.28f, -42.3665f, -3755.0f }, 2 },
    { 641.9256f, { -5584.6904f, -43.80142f, -3544.3398f }, 1 },
    { 608.61066f, { -6483.64f, -33.882103f, -2855.49f }, 1 },
    { 632.49567f, { -6873.0996f, -20.5103f, -1792.5f }, 1 },
    { 605.3619f, { -6899.16f, -11.931351f, -566.6746f }, 1 },
    { 524.43304f, { 1843.1951f, 1616.04f, 10087.93f }, 1 },
    { 834.0109f, { 1616.905f, 1690.985f, 9143.824f }, 3 },
    { 561.6819f, { 1327.8501f, 1845.685f, 8027.07f }, 2 },
    { 616.1067f, { 1176.2166f, 2038.355f, 7055.5703f }, 2 },
    { 482.60562f, { 1060.3506f, 2237.875f, 6072.3447f }, 2 },
    { 483.76425f, { 1087.774f, 2358.895f, 5195.1797f }, 2 },
    { 294.49554f, { 748.0275f, 2369.71f, 4658.75f }, 1 },
    { 718.22534f, { 327.611f, 1750.8999f, 4458.925f }, 2 },
    { 537.15137f, { 664.79553f, 1257.125f, 3987.58f }, 4 },
    { 649.0189f, { 1313.245f, 1343.685f, 4216.495f }, 1 },
    { 854.10486f, { 1783.16f, 1347.325f, 3880.05f }, 2 },
    { 914.5668f, { 2075.09f, 1216.162f, 3455.355f }, 3 },
    { 828.8699f, { 2770.5151f, 1272.0105f, 3447.23f }, 1 },
    { 666.7871f, { 3480.445f, 1257.415f, 3416.3052f }, 2 },
    { 542.65894f, { 3044.25f, 1601.8501f, 4275.105f }, 2 },
    { 515.96735f, { 3303.2651f, 1584.36f, 4657.715f }, 2 },
    { 564.3366f, { 4122.33f, 1495.365f, 4381.49f }, 2 },
    { 597.88525f, { 4780.175f, 1332.2949f, 4927.535f }, 2 },
    { 593.6639f, { 5264.375f, 1186.88f, 5874.0303f }, 2 },
    { 455.5353f, { 5561.75f, 1098.1799f, 6691.535f }, 2 },
    { 515.7409f, { 6122.935f, 953.32446f, 7185.4697f }, 2 },
    { 657.75635f, { 6884.87f, 878.0045f, 7313.335f }, 2 },
    { 294.52118f, { 6669.955f, 940.2565f, 7927.875f }, 1 },
    { 547.09576f, { 5974.485f, 1057.572f, 8103.7646f }, 2 },
    { 692.6874f, { 5923.33f, 1163.62f, 8954.689f }, 2 },
    { 581.1494f, { 5086.42f, 1182.2f, 8495.4f }, 2 },
    { 397.9892f, { 4332.215f, 1282.21f, 8673.125f }, 1 },
    { 612.96313f, { 3614.395f, 1391.515f, 9126.471f }, 3 },
    { 656.28406f, { 2588.8f, 1541.2151f, 9441.775f }, 2 },
    { 770.6527f, { 2716.5f, 1533.975f, 10517.85f }, 2 },
    { 750.8434f, { 4024.2202f, 1403.0249f, 10673.9f }, 2 },
    { 987.17804f, { 5541.2f, 1257.93f, 10321.1f }, 3 },
    { 588.21783f, { 6984.795f, 1141.7949f, 10269.38f }, 2 },
    { 623.3529f, { 6871.205f, 1150.835f, 9394.585f }, 2 },
    { 733.7498f, { 8141.8247f, 1044.9084f, 10220.574f }, 2 },
    { 877.0718f, { 9504.23f, 912.5925f, 9580.186f }, 3 },
    { 581.54254f, { 8848.381f, 815.9355f, 8645.82f }, 2 },
    { 669.6955f, { 8376.28f, 715.834f, 7651.46f }, 2 },
    { 561.04803f, { 8284.085f, 620.5165f, 6537.525f }, 2 },
    { 540.18207f, { 8630.805f, 570.303f, 5805.3f }, 2 },
    { 540.3095f, { 9555.645f, 545.4535f, 5984.5303f }, 2 },
    { 888.24133f, { 10439.58f, 495.2695f, 5377.285f }, 2 },
    { 1018.96173f, { 11100.15f, 530.5395f, 5727.505f }, 3 },
    { 668.0496f, { 10780.2f, 647.6775f, 7226.7646f }, 2 },
    { 755.9506f, { 10453.25f, 783.307f, 8509.195f }, 2 },
    { 665.45886f, { 7372.31f, 729.888f, 6277.46f }, 2 },
    { 610.6679f, { 7843.68f, 569.913f, 5207.465f }, 2 },
    { 370.12924f, { 8075.715f, 469.0395f, 4545.84f }, 2 },
    { 629.4273f, { 8565.91f, 355.074f, 3896.29f }, 3 },
    { 480.4482f, { 9063.141f, 241.175f, 3182.83f }, 2 },
    { 775.1853f, { 9573.439f, 88.27495f, 2194.12f }, 3 },
    { 719.4318f, { 10398.71f, 238.69199f, 2966.34f }, 2 },
    { 636.3719f, { 10755.6f, 392.26f, 4121.845f }, 2 },
    { 729.5641f, { 11824.3f, 413.5415f, 4336.7397f }, 2 },
    { 1122.0518f, { 12617.551f, 153.087f, 2891.97f }, 3 },
    { 1825.711f, { 12255.699f, 121.491f, 2185.545f }, 4 },
    { 953.6143f, { 10371.645f, 64.002f, 1280.2515f }, 3 },
    { 910.6744f, { 9128.07f, -22.95f, 573.6087f }, 2 },
    { 522.58264f, { 8083.6104f, -22.95f, -33.4065f }, 3 },
    { 471.24698f, { 7322.585f, -22.95f, 189.33798f }, 3 },
    { 711.9083f, { 6767.205f, 12.583698f, 1002.455f }, 2 },
    { 639.2223f, { 6137.405f, 56.4535f, 1415.176f }, 2 },
    { 403.332f, { 5373.25f, 210.2435f, 1761.875f }, 1 },
    { 426.6588f, { 4741.87f, 503.9405f, 1931.045f }, 1 },
    { 687.68695f, { 3999.395f, 812.7145f, 2388.1199f }, 2 },
    { 824.9725f, { 3444.375f, 875.5265f, 1912.285f }, 4 },
    { 840.15344f, { 2863.025f, 762.178f, 1319.2004f }, 4 },
    { 657.6841f, { 2387.6f, 685.7995f, 969.29346f }, 2 },
    { 777.075f, { 1830.2351f, 569.362f, 511.2791f }, 4 },
    { 603.13214f, { 2774.53f, 487.4215f, 384.62512f }, 3 },
    { 743.963f, { 3445.0898f, 640.61804f, 476.55115f }, 4 },
    { 1069.1847f, { 4319.17f, 634.8368f, 952.5802f }, 5 },
    { 1061.8434f, { 4723.59f, 419.7895f, 616.0321f }, 5 },
    { 543.45636f, { 5163.04f, -29.0f, -577.3645f }, 2 },
    { 674.68115f, { 5978.9453f, 63.5f, -1194.751f }, 7 },
    { 571.24066f, { 6589.755f, -29.0f, -1904.0f }, 2 },
    { 823.7373f, { 6968.5f, 17.5f, -2784.425f }, 3 },
    { 1676.853f, { 8573.28f, -45.0f, -3459.4648f }, 1 },
    { 2047.917f, { 8723.31f, -45.0f, -942.7085f }, 3 },
    { 1568.8778f, { 10050.05f, -45.0f, -401.83997f }, 1 },
    { 2732.0906f, { 11148.15f, 1.126499f, -1143.845f }, 1 },
    { 1842.6958f, { 12544.9f, 38.1705f, 162.34003f }, 1 },
    { 1710.3572f, { 12769.199f, -45.0f, -2428.31f }, 1 },
    { 1786.2958f, { 10284.54f, -45.0f, -3355.565f }, 1 },
    { 2051.241f, { 8437.52f, -45.0f, -4939.32f }, 3 },
    { 857.4524f, { 7572.665f, -29.0f, -4551.8447f }, 3 },
    { 814.975f, { 7525.6104f, -29.0f, -3587.315f }, 2 },
    { 1448.5337f, { 6060.76f, 17.5f, -3744.705f }, 4 },
    { 804.7385f, { 5702.41f, 1.0f, -2649.345f }, 2 },
    { 711.8856f, { 5235.85f, 36.75f, -1989.4651f }, 3 },
    { 777.0642f, { 4394.5f, -29.0f, -1216.7104f }, 2 },
    { 1294.794f, { 4229.31f, 272.063f, -571.0075f }, 3 },
    { 1295.8365f, { 3064.725f, 286.8445f, -821.65753f }, 5 },
    { 756.36456f, { 1850.08f, 504.8445f, -215.52051f }, 2 },
    { 940.9996f, { 1471.588f, 109.118256f, -1901.0f }, 3 },
    { 1003.7327f, { 2932.55f, 284.8635f, -1788.419f }, 5 },
    { 896.7446f, { 3439.1401f, 42.8845f, -2204.79f }, 1 },
    { 1115.4094f, { 4069.035f, -4.0f, -3205.97f }, 2 },
    { 729.3065f, { 4561.5f, 1.0f, -3375.795f }, 2 },
    { 722.35785f, { 5111.495f, -29.0f, -4197.375f }, 3 },
    { 1380.6874f, { 3825.0f, -3.0f, -5174.295f }, 5 },
    { 756.81683f, { 3309.975f, -25.436865f, -4200.0f }, 2 },
    { 871.85443f, { 2286.185f, 24.2845f, -4459.835f }, 4 },
    { 972.15765f, { 1418.7675f, 45.196f, -4621.64f }, 6 },
    { 877.93677f, { 331.904f, 76.2165f, -4022.015f }, 3 },
    { 1020.80304f, { -766.948f, 36.1571f, -4301.745f }, 3 },
    { 683.73364f, { -1854.25f, 63.8605f, -3596.2f }, 3 },
    { 1200.1531f, { -2832.35f, 126.0f, -4292.125f }, 6 },
    { 437.4356f, { -3571.95f, 33.35715f, -5453.88f }, 2 },
    { 834.0765f, { -4780.67f, 142.14645f, -4554.425f }, 4 },
    { 783.12915f, { -4703.025f, 159.51349f, -3539.98f }, 4 },
    { 679.793f, { -3753.85f, 161.1067f, -3460.145f }, 3 },
    { 905.62537f, { -2960.565f, 163.5022f, -3154.225f }, 4 },
    { 713.67175f, { -2772.77f, 72.2957f, -1773.42f }, 3 },
    { 836.5871f, { -1762.4551f, 182.7556f, -1569.1951f }, 4 },
    { 652.80194f, { -879.8045f, 178.2612f, -1580.1401f }, 3 },
    { 1039.5173f, { 109.28049f, 139.19965f, -1869.085f }, 4 },
    { 1003.94794f, { 199.90298f, 118.22215f, -2953.81f }, 6 },
    { 538.18164f, { -799.995f, 42.68855f, -2800.0f }, 2 },
    { 467.2251f, { -1549.485f, 37.04755f, -2705.01f }, 2 },
    { 1011.97156f, { -3313.8398f, 255.0f, -601.925f }, 3 },
    { 407.62354f, { -4196.0303f, 178.5f, -887.36f }, 2 },
    { 794.4944f, { -4754.62f, 202.0905f, -554.62f }, 3 },
    { 484.1776f, { -5045.145f, 191.0f, 88.673996f }, 2 },
    { 797.6108f, { -4618.245f, 270.4725f, 597.71f }, 3 },
    { 731.794f, { -3962.03f, 298.46698f, 229.018f }, 2 },
    { 938.1306f, { -2952.545f, 271.4685f, 923.4313f }, 2 },
    { 783.72833f, { -3669.77f, 264.315f, 1558.9551f }, 2 },
    { 587.36694f, { -4554.8047f, 243.585f, 2107.025f }, 4 },
    { 436.7872f, { -5115.6104f, 196.0f, 1456.52f }, 2 },
    { 1050.1307f, { -5201.63f, 760.865f, 3199.6099f }, 3 },
    { 991.9237f, { -4583.61f, 769.5f, 3864.56f }, 3 },
    { 505.99466f, { -3875.3647f, 165.0f, 2604.2798f }, 2 },
    { 724.94653f, { -2874.56f, 193.5f, 2512.505f }, 3 },
    { 1022.5269f, { -2355.06f, 193.5f, 1796.081f }, 5 },
    { 745.6118f, { -1806.525f, 193.5f, 1340.285f }, 3 },
    { 724.18695f, { -183.79149f, 649.518f, 1299.0465f }, 3 },
    { 689.48157f, { -100.866f, 632.4765f, 1693.95f }, 5 },
    { 823.5489f, { 232.97098f, 611.72546f, 2226.805f }, 4 },
    { 908.0977f, { 60.614014f, 546.88f, 2989.3599f }, 4 },
    { 1046.4165f, { -374.42548f, 609.0355f, 3306.67f }, 6 },
    { 991.81226f, { -610.28973f, 1505.4711f, 4014.7651f }, 3 },
    { 479.5674f, { -322.8519f, 1307.23f, 5086.5947f }, 2 },
    { 618.84644f, { -1275.9445f, 1422.585f, 5429.005f }, 2 },
    { 893.14557f, { -1634.8275f, 1420.033f, 4306.6953f }, 3 },
    { 534.4319f, { -1712.46f, 531.5705f, 3631.185f }, 1 },
    { 602.9541f, { -1382.5105f, 273.552f, 2895.8f }, 2 },
    { 806.28125f, { -3226.1099f, 1129.113f, 3796.2202f }, 3 },
    { 863.1608f, { -2955.86f, 1633.4451f, 4691.935f }, 2 },
    { 853.9549f, { -2725.635f, 1497.165f, 5516.9746f }, 3 },
    { 1058.2806f, { -4583.515f, 1395.59f, 5310.615f }, 6 },
    { 926.6353f, { -4422.71f, 1472.14f, 4567.61f }, 5 },
    { 1225.2275f, { -5845.71f, 742.81f, 4049.365f }, 6 },
    { 1108.2292f, { -5976.205f, 705.235f, 4998.2646f }, 6 },
    { 669.20325f, { -7007.29f, 500.0f, 4946.26f }, 2 },
    { 985.99493f, { -7362.365f, 771.27f, 4249.6553f }, 4 },
    { 1057.0563f, { -7965.125f, 858.695f, 3275.2798f }, 5 },
    { 936.03406f, { -8040.425f, 673.784f, 1652.8285f }, 8 },
    { 808.93604f, { -7773.32f, 467.621f, 298.232f }, 6 },
    { 772.9172f, { -7340.725f, 273.9475f, -320.1115f }, 4 },
    { 499.75024f, { -6520.025f, 156.8055f, -915.659f }, 2 },
    { 731.8223f, { -5667.315f, 129.3015f, -1663.44f }, 3 },
    { 659.8824f, { -5800.0f, 110.99505f, -2370.615f }, 2 },
    { 552.6634f, { -5078.435f, 107.8555f, -2522.06f }, 2 },
    { 680.76855f, { -5790.0f, 166.1205f, -3438.19f }, 3 },
    { 435.65915f, { -6489.5f, 148.82199f, -3701.8599f }, 2 },
    { 407.60245f, { -6489.5f, 155.627f, -4259.5f }, 2 },
    { 639.88776f, { -5750.425f, 155.11151f, -4279.5f }, 4 },
    { 698.3822f, { -4026.0f, 48.3407f, -5547.855f }, 2 },
    { 1203.1143f, { -2312.6802f, 259.458f, -160.45248f }, 6 },
    { 601.53375f, { -1608.355f, 165.0f, 349.6795f }, 2 },
    { 848.8717f, { 386.84552f, 623.4785f, 521.9906f }, 4 },
    { 621.9078f, { 591.0755f, 618.993f, 1414.015f }, 3 },
    { 735.7278f, { 1276.3674f, 600.735f, 757.806f }, 5 },
    { 728.8809f, { 1733.0f, 824.3285f, 1556.717f }, 1 },
    { 761.5615f, { 2240.5352f, 938.532f, 1861.5549f }, 1 },
    { 614.13824f, { 2697.05f, 959.4875f, 2373.22f }, 2 },
    { 443.58292f, { 1376.075f, 1167.1135f, 2937.495f }, 2 },
    { 624.6003f, { 880.3745f, 587.796f, 2152.035f }, 1 },
    { 529.0917f, { 1057.749f, 1226.365f, 3297.23f }, 4 },
    { 381.5233f, { 1653.96f, 2181.24f, 4833.725f }, 1 },
    { 473.89313f, { 2275.2852f, 1906.5801f, 4640.115f }, 2 },
    { 471.7248f, { 2968.25f, 1566.9551f, 5370.76f }, 2 },
    { 794.6847f, { 2752.045f, 1522.385f, 6432.9697f }, 2 },
    { 1004.2459f, { 3015.455f, 1457.525f, 7999.2246f }, 2 },
    { 689.4395f, { 5971.705f, 968.484f, 5143.8f }, 2 },
    { 728.7823f, { 6590.58f, 656.836f, 4053.5151f }, 2 },
    { 632.54364f, { 7049.2646f, 332.9395f, 2910.365f }, 2 },
    { 746.7646f, { 7905.165f, 216.125f, 2987.995f }, 2 },
    { 623.4501f, { 7410.165f, 155.74216f, 1988.04f }, 3 },
    { 807.79346f, { 5465.8047f, 368.677f, 1020.8981f }, 1 },
    { 1157.379f, { 5700.0f, -29.0f, 121.78952f }, 1 },
    { 1755.821f, { 6450.0f, 29.499f, -913.97253f }, 4 },
    { 1714.924f, { 5700.0f, -29.0f, -5392.88f }, 3 },
    { 645.7023f, { 6817.145f, -21.5f, -5455.125f }, 3 },
    { 1985.6135f, { 6193.7f, -45.0f, -7187.025f }, 2 },
    { 1514.5608f, { 5015.505f, -37.5171f, -6366.145f }, 3 },
    { 534.896f, { 3809.5103f, -46.0f, -6963.4053f }, 1 },
    { 2124.0232f, { 3075.0f, -45.0f, -6375.0f }, 1 },
    { 1225.3922f, { 1650.0f, -29.0f, -6725.0f }, 1 },
    { 1007.944f, { 1493.949f, 100.09055f, -3047.1401f }, 4 },
    { 735.8612f, { 2599.45f, 62.0f, -3224.945f }, 2 },
    { 956.5596f, { 3274.5f, 31.0f, -3225.0f }, 1 },
    { 2257.8003f, { 9000.0f, -45.0f, -6262.565f }, 1 },
    { 2218.2385f, { 11803.42f, -45.0f, -5578.31f }, 1 },
    { 1405.7773f, { 12769.199f, -45.0f, -4125.0f }, 1 },
    { 380.94708f, { -2108.955f, 976.9135f, 3997.755f }, 2 },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 }
};

CM_DATA CourseDataB_DC3[] = {
    { 518.04083f, { 9034.058f, 990.2955f, 9456.547f }, 5 },
    { 1026.2894f, { 9761.504f, 1047.0414f, 9740.918f }, 7 },
    { 1186.7365f, { 9954.418f, 891.7385f, 8817.883f }, 11 },
    { 663.4882f, { 10728.818f, 768.8345f, 7648.2246f }, 8 },
    { 783.12933f, { 10728.249f, 657.896f, 6545.851f }, 8 },
    { 780.09937f, { 9697.469f, 616.3025f, 5978.826f }, 11 },
    { 1386.9172f, { 10835.924f, 504.174f, 4816.44f }, 21 },
    { 1157.2123f, { 12010.594f, 438.93262f, 3976.158f }, 13 },
    { 445.15036f, { 10996.62f, 446.12518f, 3913.9453f }, 5 },
    { 554.16815f, { 11725.136f, 284.41647f, 2453.7295f }, 5 },
    { 998.2943f, { 8065.0986f, 1138.3907f, 10222.854f }, 17 },
    { 838.3576f, { 6989.1084f, 1225.7327f, 9429.174f }, 8 },
    { 1210.9226f, { 8482.315f, 828.0918f, 8097.888f }, 18 },
    { 924.7367f, { 7123.552f, 1044.8798f, 7729.3086f }, 9 },
    { 447.14108f, { 7124.6274f, 1016.9441f, 7950.0684f }, 5 },
    { 741.8123f, { 8294.408f, 696.5737f, 6463.4805f }, 9 },
    { 848.43243f, { 7403.595f, 798.3375f, 6202.821f }, 11 },
    { 740.24524f, { 8537.98f, 654.6715f, 5685.117f }, 10 },
    { 965.49084f, { 7735.843f, 609.47345f, 5010.0425f }, 17 },
    { 1027.3307f, { 8803.915f, 433.1795f, 3872.358f }, 10 },
    { 326.10266f, { 9172.945f, 416.6555f, 4011.5269f }, 6 },
    { 1023.5664f, { 10469.193f, 255.358f, 2804.9326f }, 14 },
    { 1069.2335f, { 9342.335f, 253.71417f, 2653.6506f }, 11 },
    { 881.77057f, { 10728.897f, 153.37299f, 1908.3331f }, 6 },
    { 1191.2957f, { 6129.1123f, 1291.7227f, 10313.641f }, 12 },
    { 1110.2917f, { 5996.7617f, 1241.3989f, 9257.588f }, 12 },
    { 862.08966f, { 5975.545f, 1128.2534f, 8178.4067f }, 12 },
    { 568.1178f, { 6360.6963f, 1256.04f, 10085.631f }, 6 },
    { 727.8685f, { 6026.8223f, 1039.0415f, 7137.91f }, 10 },
    { 717.83264f, { 6074.9297f, 1082.8292f, 5237.6045f }, 10 },
    { 964.2193f, { 6595.1494f, 693.4324f, 3923.602f }, 16 },
    { 1027.048f, { 7576.298f, 386.438f, 3281.4868f }, 21 },
    { 949.6052f, { 7247.678f, 207.99731f, 2202.5134f }, 13 },
    { 879.126f, { 7090.8022f, 156.65732f, 818.29254f }, 8 },
    { 775.8173f, { 7388.9985f, 169.5741f, 1732.4681f }, 7 },
    { 473.87442f, { 8059.74f, 76.69036f, 307.12106f }, 5 },
    { 933.07166f, { 8963.678f, 128.0f, 1101.9429f }, 4 },
    { 1196.7767f, { 4399.538f, 1477.418f, 10737.459f }, 9 },
    { 1231.3525f, { 4524.2197f, 1338.7885f, 8473.688f }, 20 },
    { 1254.3464f, { 5599.5283f, 1104.1123f, 6147.6416f }, 17 },
    { 1009.7059f, { 4472.002f, 1469.64f, 4757.1f }, 17 },
    { 772.5198f, { 4532.733f, 657.9025f, 2012.7657f }, 11 },
    { 261.26947f, { 5963.2227f, 90.094376f, 1266.3965f }, 4 },
    { 833.6405f, { 5734.183f, 255.65456f, 1703.4055f }, 13 },
    { 269.28864f, { 5165.7256f, 81.79324f, -954.31647f }, 3 },
    { 854.7082f, { 5970.161f, 81.842865f, 899.7377f }, 5 },
    { 771.1367f, { 5773.9434f, 81.72835f, -1450.0938f }, 6 },
    { 337.3618f, { 6017.9814f, 73.690414f, -2105.442f }, 3 },
    { 333.83664f, { 5811.826f, 99.24175f, -1940.1836f }, 3 },
    { 283.2416f, { 6505.156f, 71.64169f, -2477.7249f }, 3 },
    { 379.88867f, { 6778.2705f, 77.06572f, -2359.0054f }, 4 },
    { 460.33405f, { 6633.1484f, 56.552414f, -2721.2188f }, 4 },
    { 226.2307f, { 6269.0366f, 81.72835f, -2640.85f }, 3 },
    { 535.0935f, { 5532.96f, 75.00015f, -2519.6406f }, 4 },
    { 229.13869f, { 7151.574f, 165.13297f, -5636.124f }, 2 },
    { 1171.0225f, { 2720.4722f, 1612.0015f, 10440.709f }, 16 },
    { 1093.4788f, { 2863.2666f, 1609.9651f, 9416.914f }, 17 },
    { 1387.223f, { 2982.0986f, 1635.3538f, 7910.6924f }, 11 },
    { 1230.7781f, { 2716.96f, 1674.06f, 5904.573f }, 9 },
    { 1099.255f, { 1859.064f, 1675.155f, 4351.4307f }, 2 },
    { 1129.121f, { 3201.3706f, 1579.5662f, 4253.173f }, 20 },
    { 702.7419f, { 3575.8142f, 1115.5751f, 2890.5771f }, 10 },
    { 392.6446f, { 5063.6855f, 81.76405f, -1340.6904f }, 4 },
    { 703.6518f, { 4432.98f, 99.242905f, -1611.3647f }, 5 },
    { 379.24802f, { 4706.291f, 63.47677f, -2229.6123f }, 4 },
    { 373.7952f, { 4191.9697f, 50.65804f, -2479.7646f }, 4 },
    { 550.35754f, { 4066.9702f, 118.33037f, -2033.5154f }, 4 },
    { 421.93503f, { 4961.469f, 63.483097f, -2527.0786f }, 4 },
    { 417.2395f, { 5164.415f, 63.487125f, -2813.5361f }, 4 },
    { 451.1337f, { 5109.695f, 44.032314f, -3219.3533f }, 5 },
    { 484.1944f, { 4096.8384f, 63.47336f, -3531.21f }, 4 },
    { 372.6932f, { 3692.436f, 81.3609f, -3698.3152f }, 4 },
    { 329.17883f, { 4792.8037f, 43.200493f, -3562.6084f }, 5 },
    { 603.77435f, { 5110.7114f, 63.47336f, -3634.42f }, 4 },
    { 592.8602f, { 4197.174f, 62.936916f, -4078.721f }, 5 },
    { 551.6496f, { 4175.197f, 63.47336f, -4013.842f }, 3 },
    { 1172.8958f, { 1291.6516f, 1728.5708f, 9491.288f }, 17 },
    { 1216.8093f, { 1230.1462f, 2001.9551f, 7631.6787f }, 17 },
    { 1343.161f, { 904.8243f, 2688.7183f, 5724.384f }, 20 },
    { 993.6471f, { 1808.7585f, 2156.112f, 4543.6055f }, 12 },
    { 1370.0757f, { -10.268677f, 2301.93f, 4395.325f }, 12 },
    { 685.23517f, { 1632.0964f, 534.45874f, -267.54312f }, 4 },
    { 939.62897f, { 1635.7773f, 441.023f, -1417.215f }, 7 },
    { 1110.2474f, { -25.783722f, 352.61237f, -1449.56f }, 7 },
    { 504.11545f, { 2349.8132f, 273.72095f, -2162.102f }, 4 },
    { 566.66974f, { 1579.1294f, 428.31998f, -2203.349f }, 4 },
    { 793.51373f, { 669.68005f, 249.3486f, -2221.165f }, 2 },
    { 809.6667f, { 1529.8462f, 411.08173f, -3100.9229f }, 3 },
    { 159.54552f, { 2330.261f, 185.87584f, -3103.7087f }, 2 },
    { 1153.4739f, { 1150.6643f, 310.0f, -3647.5195f }, 2 },
    { 785.12213f, { 1327.1274f, 176.20894f, -3907.8237f }, 3 },
    { 630.18115f, { 2142.72f, 237.33612f, -3752.7798f }, 7 },
    { 704.27075f, { 1054.5695f, 176.9847f, -4883.308f }, 2 },
    { 563.8694f, { 182.01134f, 211.08102f, -4186.133f }, 3 },
    { 951.38873f, { -1591.2397f, 2141.4043f, 4528.2397f }, 6 },
    { 758.1353f, { -1273.6301f, 317.0f, 2272.0015f }, 5 },
    { 823.9419f, { -1468.6328f, 657.0f, -182.88101f }, 4 },
    { 658.8292f, { -1435.1761f, 392.91205f, 1002.4826f }, 4 },
    { 866.49713f, { -1297.8683f, 155.65282f, -595.37805f }, 1 },
    { 668.0983f, { -958.39404f, 331.2403f, -2004.2551f }, 3 },
    { 946.26996f, { -392.734f, 90.1075f, -2099.84f }, 2 },
    { 818.6179f, { -600.42957f, 185.10388f, -3091.4985f }, 5 },
    { 702.7721f, { -743.7764f, 243.032f, -3278.8293f }, 4 },
    { 486.26642f, { 178.24658f, 231.96997f, -3362.7544f }, 2 },
    { 672.4879f, { -805.48096f, 329.0712f, -2510.9473f }, 3 },
    { 636.49774f, { -552.3167f, 197.03458f, -4256.993f }, 3 },
    { 484.4878f, { -1239.498f, 123.020035f, -4266.7617f }, 3 },
    { 509.14877f, { -1696.7996f, 113.372856f, -3891.498f }, 3 },
    { 510.84665f, { -1099.9991f, 120.95607f, -4967.2417f }, 2 },
    { 1783.3892f, { -559.3754f, 189.75336f, -6324.6387f }, 6 },
    { 1784.5009f, { -1561.7578f, 212.22398f, -6293.779f }, 4 },
    { 1456.4883f, { -1135.0f, 1208.7062f, -7000.0f }, 3 },
    { 890.0607f, { -879.21606f, 126.653404f, -6026.842f }, 5 },
    { 1497.67f, { -3178.5105f, 1730.8364f, 4200.6274f }, 9 },
    { 753.1994f, { -1906.9572f, 269.2705f, 3022.405f }, 3 },
    { 253.67903f, { -3756.6138f, 270.48636f, 2388.65f }, 4 },
    { 634.0379f, { -3199.8218f, 332.998f, 2768.2305f }, 5 },
    { 661.65015f, { -3717.7156f, 488.5f, 1998.0203f }, 3 },
    { 354.28955f, { -3534.9822f, 482.7226f, -202.04266f }, 1 },
    { 188.67702f, { -3421.3784f, 354.0f, -32.050575f }, 1 },
    { 508.59436f, { -2943.29f, 261.50568f, 1269.0042f }, 1 },
    { 783.45215f, { -2120.6165f, 638.0f, 470.81097f }, 7 },
    { 1596.1067f, { -3348.23f, 657.0f, 864.184f }, 3 },
    { 630.23395f, { -2964.27f, 366.92303f, -277.53522f }, 7 },
    { 482.8786f, { -2195.5522f, 292.79822f, -2028.5006f }, 2 },
    { 866.1839f, { -2532.2434f, 228.0f, -1425.4998f }, 5 },
    { 398.5085f, { -2075.9756f, 247.54794f, -1704.46f }, 6 },
    { 682.87494f, { -3112.727f, 452.998f, -1068.304f }, 3 },
    { 643.9524f, { -2163.4658f, 581.5928f, -879.0288f }, 2 },
    { 878.30536f, { -2135.391f, 519.5f, -2765.29f }, 5 },
    { 535.00464f, { -2710.8447f, 214.34479f, -2550.2651f }, 3 },
    { 942.5545f, { -3693.27f, 246.69069f, -2626.3745f }, 7 },
    { 1091.327f, { -2732.4229f, 257.93655f, -4689.4443f }, 5 },
    { 542.5361f, { -3414.4033f, 197.875f, -4607.8496f }, 4 },
    { 813.8061f, { -5021.984f, 453.0f, 1990.4852f }, 3 },
    { 851.8383f, { -4348.737f, 637.98047f, 1353.8398f }, 2 },
    { 637.6169f, { -4228.048f, 530.503f, 2732.2676f }, 3 },
    { 765.97205f, { -4825.506f, 661.503f, 3150.8047f }, 1 },
    { 666.0934f, { -5291.5674f, 312.55612f, -175.50119f }, 3 },
    { 612.02673f, { -5274.581f, 488.5f, 920.4464f }, 3 },
    { 344.94397f, { -4481.7744f, 317.0f, 811.6244f }, 2 },
    { 570.4558f, { -3766.0535f, 261.50568f, 487.9271f }, 1 },
    { 418.8639f, { -4798.577f, 370.45905f, 1260.0424f }, 5 },
    { 520.40735f, { -5154.7803f, 287.54385f, -1560.3324f }, 1 },
    { 581.3064f, { -4639.4043f, 447.8923f, -1013.29346f }, 3 },
    { 385.80115f, { -3923.918f, 333.0f, -1194.131f }, 2 },
    { 442.2574f, { -5052.909f, 309.1283f, -1540.1892f }, 4 },
    { 1017.30536f, { -4795.2646f, 467.65848f, -2662.5789f }, 5 },
    { 583.4419f, { -5395.42f, 418.0f, -3247.7344f }, 3 },
    { 597.70764f, { -5400.003f, 394.1441f, -2559.8008f }, 4 },
    { 797.0227f, { -3884.192f, 572.0f, -4321.195f }, 4 },
    { 987.23315f, { -5737.79f, 336.9226f, -4780.55f }, 4 },
    { 1123.6626f, { -4026.565f, 356.01862f, -5363.0f }, 8 },
    { 448.66116f, { -3926.9004f, 227.16f, -5158.0703f }, 3 },
    { 250.5727f, { -3973.9995f, 71.66121f, -5550.1406f }, 4 },
    { 894.09753f, { -6879.241f, 1255.624f, 4052.1f }, 6 },
    { 1091.16f, { -6049.4473f, 255.64499f, -636.74493f }, 7 },
    { 1123.792f, { -6759.581f, 325.2141f, -1741.2305f }, 5 },
    { 620.3437f, { -6191.5f, 253.21307f, -2630.895f }, 2 },
    { 956.24744f, { -6497.996f, 356.53635f, -3972.3987f }, 5 },
    { 1295.9257f, { -8451.171f, 882.9117f, 3299.5579f }, 7 },
    { 1200.3374f, { -8288.576f, 699.2783f, 1649.1234f }, 4 },
    { 1332.9596f, { -7437.093f, 405.20367f, -288.35617f }, 2 },
    { 440.66916f, { 2198.5361f, 2040.03f, 4895.462f }, 5 },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 }
};

const int COURSE_DC3_BIN[] = {
    195, 196, 197, 198, 199, 200, 201, 6, 202, 203, 7, 204, 205, 206, 207, 208, 209, 210, 211, 8, 212, 213, 214, 9,
    215, 216, 10, 11, 12, 217, 218, 219, 220, 221, 222, 13, 223, 224, 14, 225, 226, 15, 227, 228, 229, 230, 231,
    232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253,
    254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275,
    276, 277, 278, 279, 280, 281, 282, 283, 284, 285, 286, 287, 288, 289, 290, 16, 291, 17, 18, 19, 20, 21, 292,
    293, 294, 295, 296, 297, 298, 299, 300, 301, 302, 303, 22, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313,
    314, 315, 316, 317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335,
    336, 337, 338, 339, 340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 23, 352, 353, 354, 355, 356,
    357, 358, 359, 360, 361, 362, 147, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 373, 374, 375, 376, 377,
    378, 24, 25, 379, 380, 26, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390, 391, 27, 28, 392, 393, 394, 395,
    396, 29, 30, 31, 397, 398, 32, 33, 34, 35, 399
};

const int COURSE_DC3B_BIN[] = {
    37, 36, 38, 40, 42, 44, 46, 49, 39, 41, 51, 53, 55, 57, 43, 59, 61, 63, 66, 68, 45, 70, 72, 47, 74, 77, 79, 48,
    81, 83, 85, 87, 90, 92, 94, 50, 52, 96, 98, 100, 103, 105, 54, 107, 56, 58, 60, 62, 64, 65, 67, 69, 71, 73, 75,
    110, 111, 112, 113, 76, 115, 117, 78, 80, 82, 84, 86, 88, 89, 91, 93, 95, 97, 99, 101, 102, 120, 122, 124, 127,
    129, 104, 131, 106, 108, 109, 114, 116, 118, 119, 121, 133, 123, 125, 126, 128, 130, 132, 134, 136, 138, 139,
    141, 143, 144, 146, 148, 149, 150, 151, 152, 153, 154, 135, 155, 156, 157, 158, 0, 1, 2, 137, 159, 160, 161,
    162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 3, 174, 175, 176, 4, 177, 5, 178, 179, 180, 181,
    182, 183, 184, 185, 140, 186, 187, 188, 142, 189, 190, 191, 145, 192, 193, 194
};

CM_DATA CourseDataA_DCM[] = {
    { 3687.5422f, { 0.0f, 2878.4487f, -1750.0f }, 5 },
    { 3289.692f, { 0.0f, 2878.4487f, 514.64404f }, 1 },
    { 3289.705f, { 0.0f, 2878.4487f, 1514.5634f }, 1 },
    { 3246.0593f, { 0.0f, 2828.4487f, 2514.483f }, 1 },
    { 3159.319f, { 0.0f, 2728.4487f, 3514.4023f }, 1 },
    { 2988.3108f, { 0.0f, 2528.4487f, 4514.322f }, 1 },
    { 2779.992f, { 0.0f, 2278.4468f, 5514.2407f }, 1 },
    { 2539.956f, { 0.0f, 1978.4469f, 6514.161f }, 1 },
    { 2277.9485f, { 0.0f, 1628.4469f, 7514.08f }, 1 },
    { 5726.11f, { 0.0f, 2296.634f, 5000.0034f }, 2 },
    { 4751.874f, { 0.0f, 6117.656f, -2503.2075f }, 1 },
    { 4191.436f, { 0.0f, 6447.6943f, 880.2951f }, 1 },
    { 4207.872f, { 0.0f, 6266.4204f, 2640.8008f }, 1 },
    { 4218.261f, { 0.0f, 5886.243f, 4301.468f }, 1 },
    { 4205.899f, { 0.0f, 5219.914f, 5932.8027f }, 1 },
    { 4234.861f, { 0.0f, 4488.777f, 7344.1855f }, 1 },
    { 4239.446f, { 0.0f, 3703.3848f, 8581.939f }, 1 },
    { 4221.881f, { 0.0f, 2829.646f, 9594.725f }, 1 },
    { 4215.682f, { 0.0f, 1886.1697f, 10359.35f }, 1 },
    { 4324.04f, { 0.0f, 43.188354f, 10880.477f }, 1 },
    { 2794.206f, { -152.0f, 110.813995f, 0.0f }, 6 },
    { 1055.1215f, { 0.0f, 16.0f, 0.0f }, 5 },
    { 1576.4458f, { -1839.2577f, 138.36452f, -288.83838f }, 3 },
    { 1873.042f, { 25.431946f, 143.63933f, 2483.1465f }, 3 },
    { 3802.2615f, { 454.5957f, 1059.8622f, -4380.055f }, 5 },
    { 2935.773f, { 2633.8174f, 151.25f, -1373.9196f }, 6 },
    { 1554.9062f, { 168.3905f, 27.0f, -3889.605f }, 4 },
    { 898.314f, { -264.6175f, 27.0f, -1818.4795f }, 3 },
    { 812.56274f, { -230.562f, 27.0f, -453.62305f }, 3 },
    { 716.23584f, { -1115.6531f, 27.0f, 529.10803f }, 3 },
    { 764.5642f, { -1259.766f, 27.0f, 1714.175f }, 3 },
    { 825.2725f, { -2230.79f, 27.0f, 2495.505f }, 3 },
    { 1872.7336f, { -684.55f, 22.5f, 4691.92f }, 2 },
    { 1452.7878f, { 0.0f, 41.0f, -355.25f }, 4 },
    { 1276.703f, { 638.8074f, 478.08975f, -979.49084f }, 6 },
    { 1229.0494f, { -691.17126f, 292.52005f, -984.62146f }, 4 },
    { 899.5723f, { 703.8276f, 274.59073f, 611.7932f }, 2 },
    { 1065.8391f, { -626.15106f, 163.72531f, 474.6364f }, 2 },
    { 1195.2272f, { 825.8315f, 534.4462f, -1696.6064f }, 2 },
    { 1061.5598f, { 125.0011f, 542.7855f, -1780.8491f }, 4 },
    { 1132.8043f, { -864.7807f, 457.5171f, -1625.2452f }, 5 },
    { 826.088f, { 962.6368f, 30.0f, -449.99988f }, 2 },
    { 660.01886f, { 0.000137f, 355.0f, -450.0f }, 1 },
    { 1473.1891f, { -976.06104f, -469.80255f, -792.7049f }, 3 },
    { 784.7492f, { 1040.396f, 172.0451f, 554.4833f }, 7 },
    { 809.4328f, { 225.0f, 239.84375f, 600.0001f }, 1 },
    { 1217.7482f, { -649.4142f, -500.0f, 600.0001f }, 1 },
    { 2755.4688f, { 2294.4727f, -750.0f, -2664.8142f }, 1 },
    { 2785.3977f, { -602.95264f, -750.0f, -2933.0125f }, 1 },
    { 2755.4688f, { -2664.8142f, -750.0f, -2294.4727f }, 1 },
    { 2785.3977f, { -2933.0125f, -750.0f, 602.95264f }, 1 },
    { 2755.4688f, { -2294.4727f, -750.0f, 2664.8142f }, 1 },
    { 2840.099f, { 602.95264f, -750.0f, 2853.553f }, 1 },
    { 2755.4688f, { 2664.8142f, -750.0f, 2294.4727f }, 1 },
    { 2785.3977f, { 2933.0127f, -750.0f, -602.95264f }, 1 },
    { 10135.211f, { 0.000488f, -1350.0f, 0.0f }, 9 },
    { 4280.8657f, { 0.0f, -1474.95f, 0.0f }, 3 },
    { 1048.8745f, { 1802.0239f, 102.956375f, -507.12393f }, 1 },
    { 855.02625f, { -3344.5986f, 102.96054f, 380.4231f }, 1 },
    { 513.7425f, { -1806.4127f, 102.96054f, 1488.6571f }, 2 },
    { 568.3058f, { -1267.1188f, 102.956375f, 1528.3193f }, 2 },
    { 1071.7334f, { -91.140564f, 102.956375f, 3165.8633f }, 1 },
    { 2112.8293f, { 0.0f, 148.4441f, 0.0f }, 6 },
    { 1404.4708f, { -2217.6975f, 138.41081f, 275.05127f }, 3 },
    { 2022.9447f, { 97.72479f, 145.28532f, 2192.1235f }, 3 },
    { 3621.14f, { -109.41626f, 1067.3335f, -4141.6963f }, 5 },
    { 1525.02f, { 2738.5117f, 135.88678f, -143.7091f }, 7 },
    { 1009.29974f, { 2934.48f, 65.0f, -1699.3201f }, 2 },
    { 1463.7867f, { 4774.9995f, 124.0f, -1786.1696f }, 24 },
    { 1345.7177f, { 6750.65f, 80.5f, -1514.728f }, 6 },
    { 759.7004f, { 6216.475f, 50.0f, -300.0f }, 1 },
    { 1093.2153f, { 4472.974f, 97.5f, -392.20648f }, 5 },
    { 3610.1238f, { 415.625f, 156.0f, -304.91547f }, 30 },
    { 1137.7645f, { -4001.25f, 103.515f, -338.846f }, 14 },
    { 1044.8088f, { -5942.25f, 65.0f, -300.00052f }, 2 },
    { 1674.8088f, { -1596.75f, 65.0f, 1358.9551f }, 4 },
    { 1708.0701f, { -4000.0f, 1.0f, 1687.86f }, 4 },
    { 555.36395f, { -4637.45f, 62.0f, 505.55304f }, 5 },
    { 512.7509f, { -3360.3257f, 89.5f, 320.0805f }, 6 },
    { 513.1148f, { -3367.4707f, 81.97299f, 674.0f }, 9 },
    { 569.5807f, { -4639.6743f, 89.5f, 1302.5531f }, 9 },
    { 556.99005f, { -3362.55f, 62.0f, 1297.9539f }, 5 },
    { 1284.3162f, { -3999.6328f, 80.997f, 2639.794f }, 9 },
    { 1674.7788f, { -6403.25f, 65.0f, 1358.9f }, 4 },
    { 488.17462f, { 2585.7654f, 405.01056f, 1329.2085f }, 1 },
    { 827.9674f, { -2299.8618f, 502.58612f, 7326.907f }, 2 },
    { 299.89993f, { 1148.0789f, 376.4028f, 5178.5903f }, 1 },
    { 2230.699f, { -559.9585f, 349.35742f, 8206.941f }, 3 },
    { 3687.4246f, { 396.21497f, 460.4355f, -494.34998f }, 2 },
    { 4050.4714f, { 711.1549f, 487.2625f, 2581.9001f }, 4 },
    { 2841.408f, { -1148.96f, 487.2405f, 5691.065f }, 3 },
    { 2985.7676f, { 2482.7207f, 394.0985f, 5642.785f }, 4 },
    { 4007.9402f, { 905.1599f, 487.2405f, 8091.635f }, 3 },
    { 1788.3575f, { -982.82025f, 430.0f, -8360.016f }, 1 },
    { 527.47003f, { 4048.688f, 65.0f, 2391.1387f }, 1 },
    { 2117.5686f, { -1287.8811f, 8.49345f, -4335.13f }, 6 },
    { 2119.5398f, { -2868.035f, 280.9275f, -4450.775f }, 6 },
    { 2482.8174f, { -6294.145f, 263.432f, -3629.435f }, 7 },
    { 1859.0406f, { -6262.06f, 187.114f, -2578.2695f }, 6 },
    { 2647.795f, { -6267.46f, 2.137051f, -763.932f }, 4 },
    { 2105.6667f, { -2868.035f, -7.1952f, 466.18005f }, 7 },
    { 2080.5928f, { -763.71f, 2.60635f, 335.13f }, 5 },
    { 2616.989f, { 1796.65f, 1.36665f, -97.88501f }, 6 },
    { 2764.538f, { 4618.035f, 7.021351f, -597.979f }, 6 },
    { 2273.1235f, { 5000.0f, 7.467499f, -3078.79f }, 7 },
    { 2632.7004f, { 4167.205f, 23.6251f, -3489.28f }, 7 },
    { 2207.306f, { 1118.035f, 14.463501f, -3902.115f }, 7 },
    { 2108.19f, { -3250.0f, -50.0f, -3175.57f }, 1 },
    { 2376.9832f, { -3250.0f, -50.0f, -1257.444f }, 1 },
    { 2090.819f, { -631.966f, -50.0f, -3902.115f }, 1 },
    { 2090.819f, { -631.966f, -50.0f, -97.88501f }, 1 },
    { 2781.414f, { 750.0f, -50.0f, -2000.0f }, 1 },
    { 889.41077f, { 2612.095f, 3.67345f, -2969.555f }, 4 },
    { 2799.79f, { -1618.0359f, -50.0f, -7902.115f }, 1 },
    { 2980.9136f, { -4854.105f, 207.2735f, -6979.795f }, 1 },
    { 2495.7107f, { -6422.26f, 209.193f, -5526.71f }, 1 },
    { 2949.3308f, { -7000.0f, -50.0f, -1999.997f }, 1 },
    { 2482.2146f, { -6422.26f, -50.0f, 1526.711f }, 1 },
    { 2969.7896f, { -4854.105f, -50.0f, 2979.7961f }, 1 },
    { 3003.84f, { -999.99994f, -50.0f, 3902.115f }, 1 },
    { 2969.7898f, { 2854.104f, -50.0f, 2979.7952f }, 1 },
    { 2482.215f, { 4422.2603f, -50.0f, 1526.71f }, 1 },
    { 2930.5337f, { 4422.2603f, 29.1125f, -6301.0996f }, 6 },
    { 3675.5435f, { 1351.14f, 16.00235f, -7175.5703f }, 2 },
    { 1657.875f, { 0.0f, 122.937f, 189.445f }, 6 },
    { 1898.1195f, { -1555.105f, 282.9925f, 552.26495f }, 4 },
    { 2506.1638f, { 0.0f, 282.9925f, 987.655f }, 2 },
    { 1899.9136f, { 1953.9685f, 282.9925f, 544.3f }, 3 },
    { 2561.1846f, { 84.28998f, -1212.0076f, 3889.96f }, 2 },
    { 3496.0747f, { -44.099976f, -1212.0076f, 7718.4297f }, 6 },
    { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 }
};

CM_DATA CourseDataB_DCM[] = { { 0.0f, { 0.0f, 0.0f, 0.0f }, -1 } };
const int COURSE_DCM_BIN[] = {
    58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 114, 81, 82, 83, 84, 85, 74, 75, 76, 77,
    78, 79, 80, 109, 110, 111, 112, 113, 68, 69, 70, 71, 72, 73, 40, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 39,
    115, 116, 37, 117, 118, 38, 86, 87, 88, 89, 90, 119, 44, 120, 121, 122, 45, 46, 123, 124, 125, 126, 127, 47,
    48, 128, 49, 129, 50, 51, 0, 52, 53, 54, 55, 56, 57, 21, 22, 96, 97, 41, 98, 99, 42, 100, 101, 102, 103, 104,
    43, 23, 24, 25, 26, 27, 105, 28, 29, 30, 31, 32, 33, 34, 35, 36, 106, 107, 108, 91, 92, 93, 94, 95
};

const int COURSE_DCMB_BIN[] = { -1 };

/*
================
init_BlockHeap

Divides the course buffer into 8 KB blocks. A final occupied header lets the search count a free run at the end
================
*/
static void init_BlockHeap(void)
{
    int i;
    CLOAD_BHEAP *clb;

    cload_block = gCourseLoadBlockHdr;

    clb = cload_block;
    for (i = 0; i < gCSBRAM_SIZE / 8192; i++, clb++) {
        clb->chain = 0;
        clb->cnum = -1;
        clb->timer = 1000;
        clb->flag = 0;
        clb->putn = 0;
        clb->addr = gpBlockData + i * 8192;
        clb->obj = -1;
    }

    clb->flag = 4;
    clb->chain = 0;
    clb->timer = 0;
    clb->cnum = -1;
    clb->putn = 0;
    clb->addr = gpBlockData;
    clb->obj = -1;
}

/*
================
RequestBlockHeap

Finds room for a piece of scenery. Among runs of free blocks it prefers the highest average timer per piece.
Returns the first block number or -1 if no run fits
================
*/
static int RequestBlockHeap(int block)
{
    int i;
    int block_num;
    int block_count;
    int ret_num;
    int block_timer;
    int timer_count;
    int max_timer = 0;
    CLOAD_BHEAP *clb;

    block_timer = 0;
    timer_count = 0;
    block_num = ret_num = -1;
    block_count = -1;

    // Only the first block of a piece counts. Its chain gives the number of blocks that follow it
    clb = cload_block;
    for (i = 0; i <= gCSBRAM_SIZE / 8192; i++) {
        if (clb->flag == 0 && block_count <= block) {
            if (block_num == -1) {
                block_num = i;
                block_count = clb->chain + 1;
                block_timer = clb->timer;
                timer_count = 1;
            } else {
                block_count += clb->chain + 1;
                block_timer += clb->timer;
                timer_count++;
            }

            i += clb->chain;
            clb += clb->chain + 1;
        } else {
            if (block_num != -1) {
                if (block_count >= block) {
                    block_timer /= timer_count;
                    if (ret_num == -1) {
                        ret_num = block_num;
                        max_timer = block_timer;
                    } else if (block_timer > max_timer) {
                        ret_num = block_num;
                        max_timer = block_timer;
                    }
                }

                block_num = -1;
                block_count = 0;
            }

            if (clb->flag != 0) {
                i += clb->chain;
                clb += clb->chain + 1;
            } else {
                // This free chain starts the next run
                i--;
            }
        }
    }
    return ret_num;
}

static NLthd *CTthd = NULL;
static int cread_err = 0;

/*
================
gdc_CourseInit

Clears the course read state and frees all the blocks for the next course
================
*/
static void gdc_CourseInit(int course)
{
    cl_num = -1;
    cl_mode = 0;
    cread_err = 0;
    init_BlockHeap();
}

u32 cb_convert_ORG[495] = {
    1654, 1660, 1703, 1773, 1774, 1607, 1893, 1897, 1923, 1925, 1926, 1927, 1928, 1929, 1931, 1964, 1975, 1978,
    1979, 1981, 1982, 1983, 1984, 1987, 1988, 1991, 1992, 1993, 1996, 1997, 1998, 2002, 2003, 2007, 2008, 2013,
    2017, 2027, 2028, 2036, 2045, 2048, 2066, 2073, 1608, 2082, 2083, 2098, 2101, 2102, 2104, 2105, 2107, 2108,
    2130, 2140, 2143, 2144, 2145, 2146, 1609, 1614, 1610, 1620, 1611, 1612, 1623, 1613, 1624, 1615, 1625, 1616,
    1626, 1617, 1618, 1627, 1619, 1628, 1621, 1629, 1622, 1635, 1630, 1636, 1631, 1637, 1632, 1638, 1633, 1639,
    1634, 1640, 1641, 1672, 1642, 1679, 1643, 1682, 1644, 1701, 1645, 1708, 1646, 1714, 1647, 1790, 1648, 1815,
    1649, 1650, 1816, 1651, 1817, 1652, 1653, 1818, 1819, 1655, 1820, 1656, 1821, 1657, 1658, 1822, 1659, 1823,
    1824, 1661, 1662, 1825, 1663, 1826, 1664, 1827, 1665, 1666, 1828, 1667, 1829, 1668, 2030, 1669, 2033, 1670,
    1671, 2046, 1673, 2047, 1674, 2069, 1675, 1676, 1677, 1678, 1680, 1681, 1683, 1684, 1685, 1686, 1687, 1688,
    1689, 1690, 1691, 1692, 1693, 1694, 1695, 1696, 1697, 1698, 1699, 1700, 1702, 1704, 1705, 1706, 1707, 1709,
    1710, 1711, 1712, 1713, 1715, 1716, 1717, 1718, 1719, 1720, 1721, 1722, 1723, 1724, 1725, 1726, 1727, 1728,
    1729, 1730, 1731, 1732, 1733, 1734, 1735, 1736, 1737, 1738, 1739, 1740, 1741, 1742, 1743, 1744, 1745, 1746,
    1747, 1748, 1749, 1750, 1751, 1752, 1753, 1754, 1755, 1756, 1757, 1758, 1759, 1760, 1761, 1762, 1763, 1764,
    1765, 1766, 1767, 1768, 1769, 1770, 1771, 1772, 1775, 1776, 1777, 1778, 1779, 1780, 1781, 1782, 1783, 1784,
    1785, 1786, 1787, 1788, 1789, 1791, 1792, 1793, 1794, 1795, 1796, 1797, 1798, 1799, 1800, 1801, 1802, 1803,
    1804, 1805, 1806, 1807, 1808, 1809, 1810, 1811, 1812, 1813, 1814, 1830, 1831, 1832, 1833, 1834, 1835, 1836,
    1837, 1838, 1839, 1840, 1841, 1842, 1843, 1844, 1845, 1846, 1892, 1894, 1895, 1896, 1898, 1899, 1900, 1901,
    1902, 1903, 1904, 1905, 1906, 1907, 1908, 1909, 1910, 1911, 1912, 1913, 1914, 1915, 1916, 1917, 1918, 1919,
    1920, 1921, 1922, 1924, 1930, 1932, 1933, 1934, 1935, 1936, 1937, 1938, 1939, 1940, 1941, 1942, 1943, 1944,
    1945, 1946, 1947, 1948, 1949, 1950, 1951, 1952, 1953, 1954, 1955, 1956, 1957, 1958, 1959, 1960, 1961, 1962,
    1963, 1965, 1966, 1967, 1968, 1969, 1970, 1971, 1972, 1973, 1974, 1976, 1977, 1980, 1985, 1986, 1989, 1990,
    1994, 1995, 1999, 2000, 2001, 2004, 2005, 2006, 2009, 2010, 2011, 2012, 2014, 2015, 2016, 2018, 2019, 2020,
    2021, 2022, 2023, 2024, 2025, 2026, 2029, 2031, 2032, 2034, 2035, 2037, 2038, 2039, 2040, 2041, 2042, 2043,
    2044, 2049, 2050, 2051, 2052, 2053, 2054, 2055, 2056, 2057, 2058, 2059, 2060, 2061, 2062, 2063, 2064, 2065,
    2067, 2068, 2070, 2071, 2072, 2074, 2075, 2076, 2077, 2078, 2079, 2080, 2081, 2084, 2085, 2086, 2087, 2088,
    2089, 2090, 2091, 2092, 2093, 2094, 2095, 2096, 2097, 2099, 2100, 2103, 2106, 2109, 2110, 2111, 2112, 2113,
    2114, 2115, 2116, 2117, 2118, 2119, 2120, 2121, 2122, 2123, 2124, 2125, 2126, 2127, 2128, 2129, 2131, 2132,
    2133, 2134, 2135, 2136, 2137, 2138, 2139, 2141, 2142
};

u32 cb_convert_DC[400] = {
    2276, 2277, 2278, 2295, 2299, 2301, 2399, 2402, 2411, 2415, 2418, 2419, 2420, 2427, 2430, 2433, 2498, 2500,
    2501, 2502, 2503, 2504, 2517, 2566, 2595, 2596, 2599, 2611, 2612, 2618, 2619, 2620, 2623, 2624, 2625, 2626,
    2159, 2158, 2160, 2166, 2161, 2167, 2162, 2172, 2163, 2178, 2164, 2181, 2185, 2165, 2193, 2168, 2194, 2169,
    2200, 2170, 2202, 2171, 2203, 2173, 2204, 2174, 2205, 2175, 2206, 2207, 2176, 2208, 2177, 2209, 2179, 2210,
    2180, 2211, 2182, 2212, 2217, 2183, 2220, 2184, 2221, 2186, 2222, 2187, 2223, 2188, 2224, 2189, 2225, 2226,
    2190, 2227, 2191, 2228, 2192, 2229, 2195, 2230, 2196, 2231, 2197, 2232, 2233, 2198, 2239, 2199, 2241, 2201,
    2242, 2243, 2213, 2214, 2215, 2216, 2244, 2218, 2245, 2219, 2246, 2247, 2234, 2248, 2235, 2250, 2236, 2251,
    2252, 2237, 2253, 2238, 2254, 2240, 2255, 2249, 2256, 2271, 2257, 2279, 2258, 2259, 2310, 2260, 2314, 2261,
    2262, 2318, 2263, 2578, 2264, 2265, 2266, 2267, 2268, 2269, 2270, 2272, 2273, 2274, 2275, 2280, 2281, 2282,
    2283, 2284, 2285, 2286, 2287, 2288, 2289, 2290, 2291, 2292, 2293, 2294, 2296, 2297, 2298, 2300, 2302, 2303,
    2304, 2305, 2306, 2307, 2308, 2309, 2311, 2312, 2313, 2315, 2316, 2317, 2319, 2320, 2321, 2392, 2393, 2394,
    2395, 2396, 2397, 2398, 2400, 2401, 2403, 2404, 2405, 2406, 2407, 2408, 2409, 2410, 2412, 2413, 2414, 2416,
    2417, 2421, 2422, 2423, 2424, 2425, 2426, 2428, 2429, 2431, 2432, 2434, 2435, 2436, 2437, 2438, 2439, 2440,
    2441, 2442, 2443, 2444, 2445, 2446, 2447, 2448, 2449, 2450, 2451, 2452, 2453, 2454, 2455, 2456, 2457, 2458,
    2459, 2460, 2461, 2462, 2463, 2464, 2465, 2466, 2467, 2468, 2469, 2470, 2471, 2472, 2473, 2474, 2475, 2476,
    2477, 2478, 2479, 2480, 2481, 2482, 2483, 2484, 2485, 2486, 2487, 2488, 2489, 2490, 2491, 2492, 2493, 2494,
    2495, 2496, 2497, 2499, 2505, 2506, 2507, 2508, 2509, 2510, 2511, 2512, 2513, 2514, 2515, 2516, 2518, 2519,
    2520, 2521, 2522, 2523, 2524, 2525, 2526, 2527, 2528, 2529, 2530, 2531, 2532, 2533, 2534, 2535, 2536, 2537,
    2538, 2539, 2540, 2541, 2542, 2543, 2544, 2545, 2546, 2547, 2548, 2549, 2550, 2551, 2552, 2553, 2554, 2555,
    2556, 2557, 2558, 2559, 2560, 2561, 2562, 2563, 2564, 2565, 2567, 2568, 2569, 2570, 2571, 2572, 2573, 2574,
    2575, 2576, 2577, 2579, 2580, 2581, 2582, 2583, 2584, 2585, 2586, 2587, 2588, 2589, 2590, 2591, 2592, 2593,
    2594, 2597, 2598, 2600, 2601, 2602, 2603, 2604, 2605, 2606, 2607, 2608, 2609, 2610, 2613, 2614, 2615, 2616,
    2617, 2621, 2622, 2627
};

u32 cb_convert_DCM[130] = {
    2633, 2650, 2651, 2652, 2653, 2654, 2655, 2656, 2657, 2658, 2659, 2667, 2668, 2669, 2670, 2671, 2672, 2673,
    2674, 2675, 2676, 2699, 2700, 2713, 2714, 2715, 2716, 2717, 2719, 2720, 2721, 2722, 2723, 2724, 2725, 2726,
    2727, 2739, 2742, 2630, 2666, 2703, 2706, 2712, 2744, 2748, 2749, 2755, 2756, 2758, 2631, 2632, 2634, 2635,
    2636, 2637, 2638, 2639, 2640, 2641, 2642, 2643, 2644, 2645, 2646, 2647, 2648, 2649, 2660, 2661, 2662, 2663,
    2664, 2665, 2677, 2678, 2679, 2680, 2681, 2682, 2683, 2684, 2685, 2686, 2687, 2688, 2689, 2690, 2691, 2692,
    2693, 2694, 2695, 2696, 2697, 2698, 2701, 2702, 2704, 2705, 2707, 2708, 2709, 2710, 2711, 2718, 2728, 2729,
    2730, 2731, 2732, 2733, 2734, 2735, 2736, 2737, 2738, 2740, 2741, 2743, 2745, 2746, 2747, 2750, 2751, 2752,
    2753, 2754, 2757, 2759
};

u32 *cb_convert[3] = { cb_convert_ORG, cb_convert_DC, cb_convert_DCM };

/*
================
gdc_CourseExec2

Starts the next read on stream 6 as soon as a piece of scenery is ready.
The pending request with the highest positive timer goes first
================
*/
static void gdc_CourseExec2(void)
{
    int i;
    int rd_nsct;
    int max_timer = 0;
    CLOAD_BHEAP *clb;

    clb = cload_block;
    for (i = 0; i < gCSBRAM_SIZE / 8192; i++) {
        if (clb->flag == 1) {
            if (clb->timer > max_timer) {
                cl_num = i;
                max_timer = clb->timer;
            }
        }

        i += clb->chain;
        clb += clb->chain + 1;
    }

    if (cl_num != -1) {
        cl_mode = 1;
        cload_block[cl_num].flag = 2;

        clb = &cload_block[cl_num];
        adxfC = ADXF_OpenAfs(0, clb->cnum);
        if (clb->cnum != -1) {
            rd_nsct = ADXF_GetFsizeSct(adxfC);
            ADXF_ReadNw32(adxfC, rd_nsct, clb->addr);

            // On PS2 the archive number identifies a shape in the course's stream
            {
                u32 obj = cb_convert[CourseMode][clb->cnum];

                Strm_ReadSource(6, gPs2_Obj[obj].fName, clb->addr);
            }

            clb->flag = 3;
            clb->obj = cb_convert[CourseMode][clb->cnum];
        }
    } else {
        cl_mode = 0;
    }
}

/*
================
gdc_CourseExec

Advances the file reads and makes completed scenery available for drawing.
Unused pieces stay in the buffer until another read needs the space. A failed read gets another try on the next call
================
*/
static void gdc_CourseExec(void)
{
    int i;
    int rd_nsct;
    int max_timer = 0;
    CLOAD_BHEAP *clb;


    // putn counts requests since the last pass, including requests for pieces still loading
    // A chain goes from free (0) to queued (1), selected (2), reading (3) and ready to draw (4)
    clb = cload_block;
    for (i = 0; i < gCSBRAM_SIZE / 8192; i++) {
        if (clb->putn <= 0) {
            if (clb->flag == 4) {
                clb->flag = 0;
            }
            clb->timer++;
        }

        if (clb->flag == 1) {
            clb->timer++;
            if (cl_mode != 1) {
                if (clb->timer > max_timer) {
                    cl_num = i;
                    max_timer = clb->timer;
                }
            }
        }

        clb->putn = 0;
        i += clb->chain;
        clb += clb->chain + 1;
    }

    if (cl_mode != 1) {
        if (cl_num != -1) {
            cl_mode = 1;
            cload_block[cl_num].flag = 2;
        } else {
            cl_mode = 0;
        }
    }

    if (cl_mode == 1) {
        clb = &cload_block[cl_num];
        switch (clb->flag) {
        case 2:
            adxfC = ADXF_OpenAfs(0, clb->cnum);
            if (clb->cnum != -1) {
                rd_nsct = ADXF_GetFsizeSct(adxfC);
                ADXF_ReadNw32(adxfC, rd_nsct, clb->addr);

                {
                    u32 obj = cb_convert[CourseMode][clb->cnum];

                    Strm_ReadSource(6, gPs2_Obj[obj].fName, clb->addr);
                }

                clb->flag = 3;
                clb->obj = cb_convert[CourseMode][clb->cnum];
            }
            break;
        case 3:
            if (Strm_GetState(6, 0, NULL) == STRM_IDLE) {
                cread_err = 0;
                clb->flag = 4;
                clb->timer = 0;
                cl_mode = 2;
                ADXF_Close(adxfC);

                if (clb->cnum != -1) {
                    u32 obj = cb_convert[CourseMode][clb->cnum];

                    InvalidDCache(clb->addr, clb->addr + (clb->chain + 1) * (8192 / sizeof(*clb->addr)));
                    gPs2_Obj[obj].pShape = (sRdrVUShape *) clb->addr;

                    // COURSE_DC3B_004.shp and COURSE_DCM8_01.shp
                    if (obj == 2164 || obj == 2744) {
                        Rdr_StripShapeConstructSplit((sRdrVUStripShape *) gPs2_Obj[obj].pShape, gPs2_Obj[obj].fName);
                    } else {
                        Rdr_StripShapeConstruct((sRdrVUStripShape *) gPs2_Obj[obj].pShape, gPs2_Obj[obj].fName);
                    }
                }

                nlSetCommonTextureOffset(2000);
                nlObjPutLoadTexture((NLint *) clb->addr, CTthd);
                nlObjPutFreeTexture((int *) clb->addr);
                nlSetCommonTextureOffset(0);

                cl_num = -1;
                gdc_CourseExec2();
                break;
            }

            if (Strm_GetState(6, 0, NULL) < STRM_IDLE) {
                ADXF_Close(adxfC);
                clb->flag = 2;
                cread_err++;
                if (cread_err > 10) {
                    GDERR_COUNT++;
                }
            }
            break;
        }
    }
}

/*
================
gdc_CoursePut

Draws a visible piece of the course or queues it for loading. Nearby pieces get a head start over distant ones.
The caller must ignore the return value
================
*/
int gdc_CoursePut(int grid, int type, float dist)
{
    int afs_num;
    int f_num;
    CLOAD_BHEAP *clb;
    int i;
    int block;

    if (type == 0) {
        afs_num = CTBIN_A[grid];
    } else {
        afs_num = CTBIN_B[grid];
    }

    clb = cload_block;
    for (i = 0; i < gCSBRAM_SIZE / 8192; i++) {
        if (clb->cnum == afs_num) {
            if (clb->flag == 4) {
                if (clb->obj != -1) {
                    nlObjPutUseViewMatrix((NLint *) clb->obj);
                }
            } else if (clb->flag == 0) {
                // The piece is still here, but only the next call draws it
                clb->flag = 4;
                clb->timer = 0;
            }
            clb->putn++;
            return;
        }

        i += clb->chain;
        clb += clb->chain + 1;
    }

    {
        u32 obj = cb_convert[CourseMode][afs_num];

        if (gPs2_Obj[obj].fileSize == 0) {
            gPs2_Obj[obj].fileSize = Strm_GetSize(6, gPs2_Obj[obj].fName);
        }
        block = (gPs2_Obj[obj].fileSize + 8191) / 8192;
    }

    f_num = RequestBlockHeap(block);
    if (f_num == -1) {
        return;
    }

    clb = &cload_block[f_num];
    clb->flag = 1;
    clb->cnum = afs_num;
    dist = 120.0f - dist * 0.4f;
    if (dist < 0.0f) {
        dist = 0.0f;
    }
    clb->timer = (int) (dist + 90.0f);
    clb->putn++;
    clb->chain = block - 1;

    if (block > 1) {
        clb++;
        for (i = 1; i < block; i++, clb++) {
            clb->flag = 0;
            clb->timer = 1000;
            clb->putn = 0;
            clb->chain = 0;
            clb->cnum = -1;
        }
    }
}

/*
================
gdc_CourseReq

Requests scenery ahead of the car without drawing it. A new request starts below visible pieces in priority.
The caller must ignore the return value
================
*/
int gdc_CourseReq(int grid, int type, float dist)
{
    int afs_num;
    int f_num;
    CLOAD_BHEAP *clb;
    int i;
    int block;

    if (type == 0) {
        afs_num = CTBIN_A[grid];
    } else {
        afs_num = CTBIN_B[grid];
    }

    clb = cload_block;
    for (i = 0; i < gCSBRAM_SIZE / 8192; i++) {
        if (clb->cnum == afs_num) {
            if (clb->flag == 0) {
                // Reuse the piece before its space goes to another request
                clb->flag = 4;
                dist = 90.0f - dist * 0.2f;
                if (dist < 0.0f) {
                    dist = 0.0f;
                }
                clb->timer = (int) dist;
            }
            clb->putn++;
            return;
        }

        i += clb->chain;
        clb += clb->chain + 1;
    }

    {
        u32 obj = cb_convert[CourseMode][afs_num];

        if (gPs2_Obj[obj].fileSize == 0) {
            gPs2_Obj[obj].fileSize = Strm_GetSize(6, gPs2_Obj[obj].fName);
        }
        block = (gPs2_Obj[obj].fileSize + 8191) / 8192;
    }

    f_num = RequestBlockHeap(block);
    if (f_num == -1) {
        return;
    }

    clb = &cload_block[f_num];
    clb->flag = 1;
    clb->cnum = afs_num;
    clb->timer = 0;
    clb->putn++;
    clb->chain = block - 1;

    if (block > 1) {
        clb++;
        for (i = 1; i < block; i++, clb++) {
            clb->flag = 0;
            clb->timer = 1000;
            clb->putn = 0;
            clb->chain = 0;
            clb->cnum = -1;
        }
    }
}

/*
================
gdc_CourseLoadWait

Waits for the course reads to finish. Ends the current frame and starts another even if the queue is empty
================
*/
void gdc_CourseLoadWait(void)
{
    gdc_CourseExec();
    Rdr_EndFrame();
    Rdr_StartFrame();

    while (cl_mode) {
        gdc_CourseExec();
        Rdr_EndFrame();
        Rdr_StartFrame();
    }
}

/*
================
gdc_CoursePointLoadReq

Requests scenery within radius r of pos, allowing for the size of each piece and ignoring height.
The Dreamcast course demo skips pieces 9 through 28 of group A. The caller must ignore the return value
================
*/
int gdc_CoursePointLoadReq(NLpoint3 pos, float r)
{
    CM_DATA *cmd;
    NLpoint3 pos2;
    int i;
    float dist;

    pos.y = 0.0f;
    cmd = CourseDataA;
    if (MainMode == 0 && CourseMode == COURSE_ID_DC3) {
        for (i = 0; i < CTMAX_A; i++) {
            if (i < 9 || i > 28) {
                pos2 = cmd->pos;
                pos2.y = 0.0f;
                dist = nlLength(&pos2, &pos);
                if (dist < cmd->r + r) {
                    gdc_CourseReq(i, 0, dist);
                }
            }
            cmd++;
        }
    } else {
        for (i = 0; i < CTMAX_A; i++) {
            pos2 = cmd->pos;
            pos2.y = 0.0f;
            dist = nlLength(&pos2, &pos);
            if (dist < cmd->r + r) {
                gdc_CourseReq(i, 0, dist);
            }
            cmd++;
        }
    }

    cmd = CourseDataB;
    for (i = 0; i < CTMAX_B; i++) {
        pos2 = cmd->pos;
        pos2.y = 0.0f;
        dist = nlLength(&pos2, &pos);
        if (dist < cmd->r + r) {
            gdc_CourseReq(i, 1, dist);
        }
        cmd++;
    }
}

static float chk_dist = 0.0f;

/*
================
gdc_CoursePointChk

Checks which pieces of each group are in range of pos. Up and down on the second controller change the radius.
On PS2 nlPrintf drops the arguments for the radius and piece numbers
================
*/
void gdc_CoursePointChk(NLpoint3 pos)
{
    CM_DATA *cmd;
    NLpoint3 pos2;
    int i;
    float dist;

    pos.y = 0.0f;
    cmd = CourseDataA;
    if (TaxiSW[1].On & PDD_DGT_KU) {
        chk_dist += 10.0f;
    }
    if (TaxiSW[1].On & PDD_DGT_KD) {
        chk_dist -= 10.0f;
    }

    nlLocate(1, 40);
    nlPrintColor(0xFFFF0000);
    nlPrintf("R %f\n\n", chk_dist);
    nlPrintf("A :");
    for (i = 0; i < CTMAX_A; i++) {
        pos2 = cmd->pos;
        pos2.y = 0.0f;
        dist = nlLength(&pos2, &pos);
        if (dist < cmd->r + chk_dist) {
            nlPrintf(" %d ", i);
        }
        cmd++;
    }

    nlPrintf("\n\nB :");
    cmd = CourseDataB;
    for (i = 0; i < CTMAX_B; i++) {
        pos2 = cmd->pos;
        pos2.y = 0.0f;
        dist = nlLength(&pos2, &pos);
        if (dist < cmd->r + chk_dist) {
            nlPrintf(" %d ", i);
        }
        cmd++;
    }
    nlPrintColor(0xFFFFFFFF);
}

/*
================
gdc_CourseStartLoadReq

Requests scenery around the starting point. On the small Crazy Box courses it requests every piece for the selected challenge
================
*/
void gdc_CourseStartLoadReq(void)
{
    NLpoint3 pos;
    int i;

    switch (CourseMode) {
    case COURSE_ID_COURSE4:
        pos.x = 375.0f;
        pos.y = 1504.0f;
        pos.z = 1696.0f;
        gdc_CoursePointLoadReq(pos, 2000.0f);
        break;
    case COURSE_ID_DC3:
        if (ReverseMode != 1) {
            pos.x = 288.46f;
            pos.y = 2304.12f;
            pos.z = 4535.49f;
        } else {
            pos.x = -1087.71f;
            pos.y = 102.08f;
            pos.z = -6556.46f;
        }
        gdc_CoursePointLoadReq(pos, 1700.0f);
        break;
    case COURSE_ID_DCM:
        for (i = Course_Start_No[MiniGame_No]; i < Course_Start_No[MiniGame_No] + Num_GridCourse[COURSE_ID_DCM][MiniGame_No]; i++) {
            gdc_CourseReq(i, 0, 0.0f);
        }
        break;
    }
}

static int lread_err = 0;
int gLastLanguage = 1;

/*
================
gdc_LandmarkReset

Clears the record of the last destination picture and any pending request for the next one
================
*/
static void gdc_LandmarkReset(void)
{
    gdc_LnadmarkNum = -1;
    gdc_LnadmarkLoadNum = 0;
    gdc_LandmarkFlag = 0;
    lread_err = 0;
}

/*
================
gdc_LandmarkInit

Selects the course's destination pictures and marks the first one as ready.
On PS2 the archive reports success without reading any data. The caller must ignore the return value
================
*/
static int gdc_LandmarkInit(int course)
{
    int err_count = 0;

    lread_err = 0;
    if (course == COURSE_ID_COURSE4) {
        while (ADXF_LoadPartition(3, "LandDC1.AFS", ptinfoL, 41)) {
            err_count++;
            if (err_count > 10) {
                GDERR_COUNT++;
            }
        }
    } else {
        while (ADXF_LoadPartition(3, "LandDC2.AFS", ptinfoL, 41)) {
            err_count++;
            if (err_count > 10) {
                GDERR_COUNT++;
            }
        }
    }

    do {
        adxfL = ADXF_OpenAfs(3, 0);
    } while (!adxfL);
    ADXF_ReadNw32(adxfL, 16, (void *) 0xCE98000);
    while (1) {
        if (ADXF_GetStat(adxfL) == 3) {
            break;
        }
    }
    ADXF_Close(adxfL);

    nlSetCommonTextureOffset(0);
    nlCommonTextureReloadA(txn_TR_landmark, (NLuint32 *) 0xCE98000);
    gdc_LnadmarkNum = 0;
    gdc_LnadmarkLoadNum = 0;
    gdc_LandmarkFlag = 0;
}

/*
================
gdc_LandmarkReq

Requests destination picture num on stream 7, replacing any pending request.
PutLandmark checks for -1 on failure. The function leaves its return value undefined on success
================
*/
int gdc_LandmarkReq(int num)
{
    if (gdc_LandmarkFlag == 1) {
        ADXF_Close(adxfL);
    }

    adxfL = ADXF_OpenAfs(3, num);
    if (adxfL) {
        gdc_LnadmarkLoadNum = num;

        {
            char name[32];

            sprintf(name, "land%02d.tex", num + 1);
            Strm_ReadSource(7, name, gpLandmark);
        }
        gdc_LandmarkFlag = 1;
    } else {
        return -1;
    }
}

/*
================
gdc_LandmarkExec

Makes the destination picture available to PutLandmark when the read finishes.
Retries a failed read and counts each failure after the tenth as a disc error. The caller must ignore the return value
================
*/
static int gdc_LandmarkExec(void)
{
    eStrm_State state;                                      // our name

    if (gdc_LandmarkFlag == 1) {
        state = Strm_GetState(7, 0, NULL);
        if (state == STRM_IDLE) {
            Gfx_TexConstruct(gpLandmark);

            lread_err = 0;
            ADXF_Close(adxfL);
            gdc_LnadmarkNum = gdc_LnadmarkLoadNum;
            gdc_LandmarkFlag = 0;

            nlSetCommonTextureOffset(0);
            nlCommonTextureReloadA(txn_TR_landmark, (NLuint32 *) 0xCE98000);
        } else {
            if (Strm_GetState(7, 0, NULL) < STRM_IDLE) {
                lread_err++;
                gdc_LandmarkReq(gdc_LnadmarkLoadNum);
                if (lread_err > 10) {
                    GDERR_COUNT++;
                }
            }
        }
    }
}

int *objtbl_COURSE_ORG[] = {
    (int *) 0x737, (int *) 0x738, (int *) 0x739, (int *) 0x73A, (int *) 0x73B, (int *) 0x73C, (int *) 0x73D,
    (int *) 0x73E, (int *) 0x73F, (int *) 0x740, (int *) 0x741, (int *) 0x742, (int *) 0x743, (int *) 0x744,
    (int *) 0x745, (int *) 0x746, (int *) 0x747, (int *) 0x748, (int *) 0x749, (int *) 0x74A, (int *) 0x74B,
    (int *) 0x74C, (int *) 0x74D, (int *) 0x74E, (int *) 0x74F, (int *) 0x750, (int *) 0x751, (int *) 0x752,
    (int *) 0x753, (int *) 0x754, (int *) 0x759, (int *) 0x755, (int *) 0x756, (int *) 0x757, (int *) 0x758, NULL
};

int *objtbl_COURSE_DC[] = {
    (int *) 0x912, (int *) 0x913, (int *) 0x914, (int *) 0x915, (int *) 0x916, (int *) 0x917, (int *) 0x918,
    (int *) 0x919, (int *) 0x91A, (int *) 0x91B, (int *) 0x91C, (int *) 0x91D, (int *) 0x91E, (int *) 0x91F,
    (int *) 0x920, (int *) 0x921, (int *) 0x922, (int *) 0x923, (int *) 0x924, (int *) 0x925, (int *) 0x926,
    (int *) 0x927, (int *) 0x928, (int *) 0x929, (int *) 0x92A, (int *) 0x92B, (int *) 0x92C, (int *) 0x92D,
    (int *) 0x92E, (int *) 0x92F, (int *) 0x930, (int *) 0x863, (int *) 0x864, (int *) 0x865, (int *) 0x869,
    (int *) 0x86A, (int *) 0x86B, (int *) 0x86C, (int *) 0x86D, (int *) 0x931, (int *) 0x932, (int *) 0x933,
    (int *) 0x934, (int *) 0x935, (int *) 0x936, (int *) 0x937, (int *) 0x938, (int *) 0x939, (int *) 0x93A,
    (int *) 0x93B, (int *) 0x93C, (int *) 0x93D, (int *) 0x93E, (int *) 0x93F, (int *) 0x940, (int *) 0x941,
    (int *) 0x942, (int *) 0x943, (int *) 0x944, (int *) 0x945, (int *) 0x946, (int *) 0x947, (int *) 0x948,
    (int *) 0x949, (int *) 0x94A, (int *) 0x94B, (int *) 0x94C, (int *) 0x94D, (int *) 0x94E, NULL
};

int *objtbl_COURSE_BOX[] =
        { (int *) 0xA44, (int *) 0xAC8, (int *) 0xAC9, (int *) 0xACA, (int *) 0xA45, (int *) 0xACC, NULL };

/*
================
gdc_CourseObjTexSet

Requests textures for a list of course objects ending in zero. On PS2 only the change of texture offset takes effect
================
*/
static void gdc_CourseObjTexSet(int *obj_tbl)
{
    nlSetCommonTextureOffset(2000);
    while (*obj_tbl) {
        nlObjPutLoadTexture((NLint *) *obj_tbl, CTthd);
        obj_tbl++;
    }
}

/*
================
gdc_CourseObjMV

Selects the objects for shadows according to CourseMode. The PS2 ignores these shadow settings
================
*/
static void gdc_CourseObjMV(int course)
{
    switch (CourseMode) {
    case COURSE_ID_COURSE4:
        nlMvSetShadowObjPutPol((int *) 1847);               // ANIME_FUNSUI_001.shp
        nlMvSetShadowObjPutPol((int *) 1848);               // ANIME_FUNSUI_002.shp
        nlMvSetShadowObjPutPol((int *) 1849);               // ANIME_FUNSUI_003.shp
        nlMvSetShadowObjPutPol((int *) 1850);               // ANIME_FUNSUI_004.shp
        nlMvSetShadowObjPutPol((int *) 1851);               // ANIME_FUNSUI_005.shp
        nlMvSetShadowObjPutPol((int *) 1852);               // ANIME_FUNSUI_006.shp
        nlMvSetShadowObjPutPol((int *) 1853);               // ANIME_FUNSUI_007.shp
        nlMvSetShadowObjPutPol((int *) 1854);               // ANIME_FUNSUI_008.shp
        nlMvSetShadowObjPutPol((int *) 1855);               // ANIME_FUNSUI_009.shp
        nlMvSetShadowObjPutPol((int *) 1856);               // ANIME_FUNSUI_010.shp
        nlMvSetShadowObjPutPol((int *) 1857);               // ANIME_FUNSUI_011.shp
        nlMvSetShadowObjPutPol((int *) 1858);               // ANIME_FUNSUI_012.shp
        nlMvSetShadowObjPutPol((int *) 1859);               // ANIME_FUNSUI_013.shp
        nlMvSetShadowObjPutPol((int *) 1860);               // ANIME_FUNSUI_014.shp
        nlMvSetShadowObjPutPol((int *) 1861);               // ANIME_FUNSUI_015.shp
        nlMvSetShadowObjPutPol((int *) 1862);               // ANIME_FUNSUI_016.shp
        nlMvSetShadowObjPutPol((int *) 1863);               // ANIME_FUNSUI_017.shp
        nlMvSetShadowObjPutPol((int *) 1864);               // ANIME_FUNSUI_018.shp
        nlMvSetShadowObjPutPol((int *) 1865);               // ANIME_FUNSUI_019.shp
        nlMvSetShadowObjPutPol((int *) 1866);               // ANIME_FUNSUI_020.shp
        nlMvSetShadowObjPutPol((int *) 1867);               // ANIME_FUNSUI_021.shp
        nlMvSetShadowObjPutPol((int *) 1868);               // ANIME_FUNSUI_022.shp
        nlMvSetShadowObjPutPol((int *) 1869);               // ANIME_FUNSUI_023.shp
        nlMvSetShadowObjPutPol((int *) 1870);               // ANIME_FUNSUI_024.shp
        nlMvSetShadowObjPutPol((int *) 1871);               // ANIME_FUNSUI_025.shp
        nlMvSetShadowObjPutPol((int *) 1872);               // ANIME_FUNSUI_026.shp
        nlMvSetShadowObjPutPol((int *) 1873);               // ANIME_FUNSUI_027.shp
        nlMvSetShadowObjPutPol((int *) 1874);               // ANIME_FUNSUI_028.shp
        nlMvSetShadowObjPutPol((int *) 1875);               // ANIME_FUNSUI_029.shp
        nlMvSetShadowObjPutPol((int *) 1876);               // ANIME_FUNSUI_030.shp

        nlMvSetShadowObjPutPol((int *) 1881);               // CABLE_DAI.shp
        nlMvSetShadowObjPutPol((int *) 1877);               // BEACH_DAI_1.shp
        nlMvSetShadowObjPutPol((int *) 1878);               // BEACH_DAI_2.shp
        break;
    case COURSE_ID_DC3:
        nlMvSetShadowObjPutPol((int *) 2322);               // ANIME_funsuiDC3B_00.shp
        nlMvSetShadowObjPutPol((int *) 2323);               // ANIME_funsuiDC3B_01.shp
        nlMvSetShadowObjPutPol((int *) 2324);               // ANIME_funsuiDC3B_02.shp
        nlMvSetShadowObjPutPol((int *) 2325);               // ANIME_funsuiDC3B_03.shp
        nlMvSetShadowObjPutPol((int *) 2326);               // ANIME_funsuiDC3B_04.shp
        nlMvSetShadowObjPutPol((int *) 2327);               // ANIME_funsuiDC3B_05.shp
        nlMvSetShadowObjPutPol((int *) 2328);               // ANIME_funsuiDC3B_06.shp
        nlMvSetShadowObjPutPol((int *) 2329);               // ANIME_funsuiDC3B_07.shp
        nlMvSetShadowObjPutPol((int *) 2330);               // ANIME_funsuiDC3B_08.shp
        nlMvSetShadowObjPutPol((int *) 2331);               // ANIME_funsuiDC3B_09.shp
        nlMvSetShadowObjPutPol((int *) 2332);               // ANIME_funsuiDC3B_10.shp
        nlMvSetShadowObjPutPol((int *) 2333);               // ANIME_funsuiDC3B_11.shp
        nlMvSetShadowObjPutPol((int *) 2334);               // ANIME_funsuiDC3B_12.shp
        nlMvSetShadowObjPutPol((int *) 2335);               // ANIME_funsuiDC3B_13.shp
        nlMvSetShadowObjPutPol((int *) 2336);               // ANIME_funsuiDC3B_14.shp
        nlMvSetShadowObjPutPol((int *) 2337);               // ANIME_funsuiDC3B_15.shp
        nlMvSetShadowObjPutPol((int *) 2338);               // ANIME_funsuiDC3B_16.shp
        nlMvSetShadowObjPutPol((int *) 2339);               // ANIME_funsuiDC3B_17.shp
        nlMvSetShadowObjPutPol((int *) 2340);               // ANIME_funsuiDC3B_18.shp
        nlMvSetShadowObjPutPol((int *) 2341);               // ANIME_funsuiDC3B_19.shp
        nlMvSetShadowObjPutPol((int *) 2342);               // ANIME_funsuiDC3B_20.shp
        nlMvSetShadowObjPutPol((int *) 2343);               // ANIME_funsuiDC3B_21.shp
        nlMvSetShadowObjPutPol((int *) 2344);               // ANIME_funsuiDC3B_22.shp
        nlMvSetShadowObjPutPol((int *) 2345);               // ANIME_funsuiDC3B_23.shp
        nlMvSetShadowObjPutPol((int *) 2346);               // ANIME_funsuiDC3B_24.shp
        nlMvSetShadowObjPutPol((int *) 2347);               // ANIME_funsuiDC3B_25.shp
        nlMvSetShadowObjPutPol((int *) 2348);               // ANIME_funsuiDC3B_26.shp
        nlMvSetShadowObjPutPol((int *) 2349);               // ANIME_funsuiDC3B_27.shp
        nlMvSetShadowObjPutPol((int *) 2350);               // ANIME_funsuiDC3B_28.shp
        nlMvSetShadowObjPutPol((int *) 2351);               // ANIME_funsuiDC3B_29.shp
        nlMvSetShadowObjPutPol((int *) 2352);               // ANIME_funsuiDC3B_30.shp

        nlMvSetShadowObjPutPol((int *) 2147);               // CZ_subway_A.shp
        nlMvSetShadowObjPutPol((int *) 2148);               // CZ_subway_B.shp
        nlMvSetShadowObjPutPol((int *) 2149);               // CZ_subway_C.shp
        nlMvSetShadowObjPutPol((int *) 2153);               // CZ_train_A.shp
        nlMvSetShadowObjPutPol((int *) 2154);               // CZ_train_B.shp
        nlMvSetShadowObjPutPol((int *) 2155);               // CZ_train_C.shp
        nlMvSetShadowObjPutPol((int *) 2157);               // CZ_train_wheel.shp

        nlMvSetShadowObjPutPol((int *) 2353);               // river_ani01.shp
        nlMvSetShadowObjPutPol((int *) 2354);               // river_ani02.shp
        nlMvSetShadowObjPutPol((int *) 2355);               // river_ani03.shp
        nlMvSetShadowObjPutPol((int *) 2356);               // river_ani04.shp
        nlMvSetShadowObjPutPol((int *) 2357);               // river_ani05.shp
        nlMvSetShadowObjPutPol((int *) 2358);               // river_ani06.shp
        nlMvSetShadowObjPutPol((int *) 2359);               // river_ani07.shp
        nlMvSetShadowObjPutPol((int *) 2360);               // river_ani08.shp
        nlMvSetShadowObjPutPol((int *) 2361);               // river_ani09.shp
        nlMvSetShadowObjPutPol((int *) 2362);               // river_ani10.shp
        nlMvSetShadowObjPutPol((int *) 2363);               // river_ani11.shp
        nlMvSetShadowObjPutPol((int *) 2364);               // river_ani12.shp
        nlMvSetShadowObjPutPol((int *) 2365);               // river_ani13.shp
        nlMvSetShadowObjPutPol((int *) 2366);               // river_ani14.shp
        nlMvSetShadowObjPutPol((int *) 2367);               // river_ani15.shp
        nlMvSetShadowObjPutPol((int *) 2368);               // river_ani16.shp
        nlMvSetShadowObjPutPol((int *) 2369);               // river_ani17.shp
        nlMvSetShadowObjPutPol((int *) 2370);               // river_ani18.shp
        nlMvSetShadowObjPutPol((int *) 2371);               // river_ani19.shp
        nlMvSetShadowObjPutPol((int *) 2372);               // river_ani20.shp
        nlMvSetShadowObjPutPol((int *) 2373);               // river_ani21.shp
        nlMvSetShadowObjPutPol((int *) 2374);               // river_ani22.shp
        nlMvSetShadowObjPutPol((int *) 2375);               // river_ani23.shp
        nlMvSetShadowObjPutPol((int *) 2376);               // river_ani24.shp
        nlMvSetShadowObjPutPol((int *) 2377);               // river_ani25.shp
        nlMvSetShadowObjPutPol((int *) 2378);               // river_ani26.shp
        nlMvSetShadowObjPutPol((int *) 2379);               // river_ani27.shp
        nlMvSetShadowObjPutPol((int *) 2380);               // river_ani28.shp
        nlMvSetShadowObjPutPol((int *) 2381);               // river_ani29.shp
        nlMvSetShadowObjPutPol((int *) 2382);               // river_ani30.shp
        break;
    case COURSE_ID_DCM:
        nlMvSetShadowObjPutPol((int *) 2628);               // ET_beachflag.shp
        nlMvSetShadowObjPutPol((int *) 2760);               // ET_breakbal1.shp
        nlMvSetShadowObjPutPol((int *) 2629);               // pin.shp
        break;
    }
}

/*
================
gdc_CourseTexLoad

Walks the course texture list starting at texture 2000. Call gdc_CourseSet first.
On PS2 the textures come from the course files loaded by gdc_CourseLoadAll
================
*/
void gdc_CourseTexLoad(void)
{
    int index = 0;

    nlSetCommonTextureOffset(2000);
    while (CTthd[index].address != -1) {
        nlDispStripLoadTexture(2000 + index, &CTthd[index]);
        index++;
    }
}

/*
================
gdc_CourseTexFreeOnce

Tries to free one texture and returns 1 as soon as free memory increases.
On PS2 the memory count stays at zero, so all 100 tries run and the result is 0
================
*/
int gdc_CourseTexFreeOnce(int index)
{
    int count = 100;
    Uint32 free1;

    free1 = nlCommonTextureGetFreeMem();
    do {
        nlDispStripFreeTexture(index);
        if (nlCommonTextureGetFreeMem() > free1) {
            return 1;
        }
        count--;
    } while (count > 0);
    return 0;
}

/*
================
gdc_CourseTexFree

Tries to free every texture in the current course list. On PS2 the textures stay loaded
================
*/
void gdc_CourseTexFree(void)
{
    int index = 0;

    nlSetCommonTextureOffset(2000);
    if (CTthd) {
        while (CTthd[index].address != -1) {
            gdc_CourseTexFreeOnce(2000 + index);
            index++;
        }
    }
}

/*
================
gdc_CourseSet

Selects the course's texture list and the two groups of scenery used for drawing and loading.
Crazy Box uses only group A
================
*/
void gdc_CourseSet(int course)
{
    int err_count;

    switch (course) {
    case COURSE_ID_COURSE4:
        err_count = 0;
        while (ADXF_LoadPartition(0, "BINC1.AFS", ptinfoC, 505)) {
            err_count++;
            if (err_count > 10) {
                GDERR_COUNT++;
            }
        }
        CTBIN_A = (int *) COURSE_4_BIN;
        CTBIN_B = (int *) COURSE_4B_BIN;
        CTMAX_A = 255;
        CTMAX_B = 240;
        CTthd = NL_thd_texC1;
        CourseDataA = CourseDataA_ORG;
        CourseDataB = CourseDataB_ORG;
        break;
    case COURSE_ID_DC3:
        err_count = 0;
        while (ADXF_LoadPartition(0, "BINC2.AFS", ptinfoC, 505)) {
            err_count++;
            if (err_count > 10) {
                GDERR_COUNT++;
            }
        }
        CTBIN_A = (int *) COURSE_DC3_BIN;
        CTBIN_B = (int *) COURSE_DC3B_BIN;
        CTMAX_A = 236;
        CTMAX_B = 164;
        CTthd = NL_thd_texC2;
        CourseDataA = CourseDataA_DC3;
        CourseDataB = CourseDataB_DC3;
        break;
    case COURSE_ID_DCM:
        err_count = 0;
        while (ADXF_LoadPartition(0, "BINC3.AFS", ptinfoC, 505)) {
            err_count++;
            if (err_count > 10) {
                GDERR_COUNT++;
            }
        }
        CTBIN_A = (int *) COURSE_DCM_BIN;
        CTBIN_B = (int *) COURSE_DCMB_BIN;
        CTMAX_A = 130;
        CTMAX_B = 0;
        CTthd = NL_thd_texC3;
        CourseDataA = CourseDataA_DCM;
        CourseDataB = CourseDataB_DCM;
        break;
    }
}

/*
================
gdc_CourseDataInit

Records the center, radius and space needed for each piece of scenery.
On PS2 the archive calls leave the read buffer untouched and report a file size of zero
================
*/
void gdc_CourseDataInit(void)
{
    int j;
    int i;
    int rd_nsct;
    ADXF adxf;
    CM_DATA *cmda;
    CM_DATA *cmdb;

    for (j = 0; j < COURSE_ID_MAX; j++) {
        switch (j) {
        case COURSE_ID_COURSE4:
            ADXF_LoadPartition(0, "BINC1.AFS", ptinfoC, 500);
            CTBIN_A = (int *) COURSE_4_BIN;
            CTBIN_B = (int *) COURSE_4B_BIN;
            CTMAX_A = 255;
            CTMAX_B = 240;
            cmda = CourseDataA_ORG;
            cmdb = CourseDataB_ORG;

            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf("SETUP DATA C1");
            nlWaitVSync();
            nlWaitVSync();
            nlSetFontSize(8, 8);
            break;
        case COURSE_ID_DC3:
            ADXF_LoadPartition(0, "BINC2.AFS", ptinfoC, 500);
            CTBIN_A = (int *) COURSE_DC3_BIN;
            CTBIN_B = (int *) COURSE_DC3B_BIN;
            CTMAX_A = 236;
            CTMAX_B = 164;
            cmda = CourseDataA_DC3;
            cmdb = CourseDataB_DC3;

            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf("SETUP DATA C2");
            nlWaitVSync();
            nlWaitVSync();
            nlSetFontSize(8, 8);
            break;
        case COURSE_ID_DCM:
            ADXF_LoadPartition(0, "BINC3.AFS", ptinfoC, 500);
            CTBIN_A = (int *) COURSE_DCM_BIN;
            CTBIN_B = (int *) COURSE_DCMB_BIN;
            CTMAX_A = 130;
            CTMAX_B = 0;
            cmda = CourseDataA_DCM;
            cmdb = CourseDataB_DCM;

            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf("SETUP DATA C3");
            nlWaitVSync();
            nlWaitVSync();
            nlSetFontSize(8, 8);
            break;
        }

        // The first four sectors hold the model's bounding sphere
        for (i = 0; i < CTMAX_A; i++) {
            do {
                adxf = ADXF_OpenAfs(0, CTBIN_A[i]);
            } while (!adxf);
            rd_nsct = ADXF_GetFsizeSct(adxf);
            ADXF_ReadNw32(adxf, 4, (void *) 0xC640000);
            while (1) {
                if (ADXF_GetStat(adxf) == 3) {
                    break;
                }
            }
            ADXF_Close(adxf);

            cmda->pos = *(NLpoint3 *) &((NJS_CNK_MODEL *) 0xC640000)->center;
            cmda->r = ((NJS_CNK_MODEL *) 0xC640000)->r;
            cmda->block = rd_nsct / 4 + 1;
            cmda++;
        }

        cmda->pos.x = 0.0f;
        cmda->pos.y = 0.0f;
        cmda->pos.z = 0.0f;
        cmda->r = 0.0f;
        cmda->block = -1;

        for (i = 0; i < CTMAX_B; i++) {
            do {
                adxf = ADXF_OpenAfs(0, CTBIN_B[i]);
            } while (!adxf);
            rd_nsct = ADXF_GetFsizeSct(adxf);
            ADXF_ReadNw32(adxf, 4, (void *) 0xC640000);
            while (1) {
                if (ADXF_GetStat(adxf) == 3) {
                    break;
                }
            }
            ADXF_Close(adxf);

            cmdb->pos = *(NLpoint3 *) &((NJS_CNK_MODEL *) 0xC640000)->center;
            cmdb->r = ((NJS_CNK_MODEL *) 0xC640000)->r;
            cmdb->block = rd_nsct / 4 + 1;
            cmdb++;
        }

        cmdb->pos.x = 0.0f;
        cmdb->pos.y = 0.0f;
        cmdb->pos.z = 0.0f;
        cmdb->r = 0.0f;
        cmdb->block = -1;
    }

    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlPrintf("NOW LOADING");
    nlWaitVSync();
    nlWaitVSync();
    nlSetFontSize(8, 8);
}

/*
================
gdc_CourseLoadAll

Loads the files for a course, reusing any that are already in memory, then enables scenery and destination reads.
A flag of -1 skips stopping the old reads and freeing the old course textures
================
*/
void gdc_CourseLoadAll(int mode, int flag)
{
    u32 i;
    s32 len;
    void *pData;                                            // our name

    if (flag != -1) {
        gdc_FileLoadStop();
    }

    nlSetCommonTextureOffset(2000);

    // The courses share the same buffers, so the addresses need fixing only once
    if (gColLoaded == 0) {
        ps2_FixupLookupTable();
    }
    if (gSplLoaded == 0) {
        for (i = 0; i < COURSE_ID_MAX; i++) {
            ps2_SplineConstruct((COURSE_TABLE *) COURSETABLE[i][0], COURSETABLE[i][1], (u32) gpSplData);
        }
    }

    // Each buffer records 0 for empty, 1 for the arcade course, 2 for Dreamcast or 3 for Crazy Box
    switch (mode) {
    case COURSE_ID_COURSE4:
        // Crazy Attack uses the arcade course. The driver's motions take the place of the menu pictures
        if (Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_ATTACK) {
            if (gSprMenuLoaded) {
                Res_PureUnloadAll(gpMenu);
                Res_PureUnloadAll(gpMLang);
                Ps2_UnloadTitles();
                gSprMenuLoaded = 0;

                Res_PureLoad(gpMotData, "motDC.bin", NULL);
                ps2_MotDC0Construct(gpMotData);
            }
        }

        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad((char *) 0xCB40000, "sndDC6.bin", 0);
        nlsndPackLoad((void *) 0xCB40000, 4);

        if (Game_No == GAME_CRAZY_BOX && CarType < 4) {
            gdc_FileLoad((char *) 0xCB40000, "sndDC3.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        } else {
            gdc_FileLoad((char *) 0xCB40000, "sndDC2.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        }

        if (gTexLoaded != 1) {
            if (gTexLoaded) {
                Res_PureUnloadAll(gpTexData);
            }
            Res_PureLoadAll(gpTexData, "texDC1.all", &len);
            gTexLoaded = 1;
        }

        if (gPolLoaded != 1) {
            if (gPolLoaded) {
                Res_PureUnloadAll(gpPolData);
            }
            Ps2_LoadDc1();
            gPolLoaded = 1;
        }

        if (flag != -1) {
            gdc_CourseTexFree();
        }
        gdc_CourseSet(mode);
        gdc_CourseTexLoad();
        gdc_CourseObjTexSet((int *) objtbl_COURSE_ORG);

        if (gColLoaded != 1) {
            if (gColLoaded) {
                Res_PureUnload(gColFilename[abs(gColLoaded)]);
            }
            pData = Res_PureLoad(gpColData, gColFilename[1], &len);
            ps2_CollisionConstructOriginal(pData);
            gColLoaded = 1;
        }

        if (gObjLoaded != 1) {
            if (gObjLoaded) {
                Res_PureUnload(gObjFilename[gObjLoaded]);
            }
            pData = Res_PureLoad(gpObjData, gObjFilename[1], &len);
            Ps2_ConstructSetObj(pData);
            gObjLoaded = 1;
        }

        if (gSplLoaded != 1) {
            if (gSplLoaded) {
                Res_PureUnload(gSplFilename[gSplLoaded]);
            }
            Res_PureLoad(gpSplData, gSplFilename[1], &len);
            gSplLoaded = 1;
        }
        break;

    case COURSE_ID_DC3:
        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad((char *) 0xCB40000, "sndDC7.bin", 0);
        nlsndPackLoad((void *) 0xCB40000, 4);

        if (Game_No == GAME_CRAZY_BOX && CarType < 4) {
            gdc_FileLoad((char *) 0xCB40000, "sndDC3.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        } else {
            gdc_FileLoad((char *) 0xCB40000, "sndDC2.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        }

        if (gTexLoaded != 2) {
            if (gTexLoaded) {
                Res_PureUnloadAll(gpTexData);
            }
            Res_PureLoadAll(gpTexData, "texDC2.all", &len);
            gTexLoaded = 2;
        }

        if (gPolLoaded != 2) {
            if (gPolLoaded) {
                Res_PureUnloadAll(gpPolData);
            }
            Ps2_LoadDc2();
            gPolLoaded = 2;
        }

        if (flag != -1) {
            gdc_CourseTexFree();
        }
        gdc_CourseSet(mode);
        gdc_CourseTexLoad();
        gdc_CourseObjTexSet((int *) objtbl_COURSE_DC);

        if (gColLoaded != 2) {
            if (gColLoaded) {
                Res_PureUnload(gColFilename[abs(gColLoaded)]);
            }
            pData = Res_PureLoad(gpColData, gColFilename[2], &len);
            ps2_CollisionConstructDC(pData);
            gColLoaded = 2;
        }

        if (gObjLoaded != 2) {
            if (gObjLoaded) {
                Res_PureUnload(gObjFilename[gObjLoaded]);
            }
            pData = Res_PureLoad(gpObjData, gObjFilename[2], &len);
            Ps2_ConstructSetObj(pData);
            gObjLoaded = 2;
        }

        if (gSplLoaded != 2) {
            if (gSplLoaded) {
                Res_PureUnload(gSplFilename[gSplLoaded]);
            }
            Res_PureLoad(gpSplData, gSplFilename[2], &len);
            gSplLoaded = 2;
        }
        break;

    case COURSE_ID_DCM:
        if (gSprMenuLoaded) {
            Res_PureUnloadAll(gpMenu);
            Res_PureUnloadAll(gpMLang);
            Ps2_UnloadTitles();
            gSprMenuLoaded = 0;

            Res_PureLoad(gpMotData, "motDC.bin", NULL);
            ps2_MotDC0Construct(gpMotData);
        }

        nlsndPackFree(5);
        nlsndPackFree(4);
        gdc_FileLoad((char *) 0xCB40000, "sndDC5.bin", 0);
        nlsndPackLoad((void *) 0xCB40000, 4);

        if (CarType < 4) {
            gdc_FileLoad((char *) 0xCB40000, "sndDC3.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        } else {
            gdc_FileLoad((char *) 0xCB40000, "sndDC2.bin", 0);
            nlsndPackLoad((void *) 0xCB40000, 5);
        }

        if (gTexLoaded != 3) {
            if (gTexLoaded) {
                Res_PureUnloadAll(gpTexData);
            }
            Res_PureLoadAll(gpTexData, "texDC3.all", &len);
            gTexLoaded = 3;
        }

        if (gPolLoaded != 3) {
            if (gPolLoaded) {
                Res_PureUnloadAll(gpPolData);
            }
            Ps2_LoadDc3();
            gPolLoaded = 3;
        }

        if (flag != -1) {
            gdc_CourseTexFree();
        }
        gdc_CourseSet(mode);
        gdc_CourseTexLoad();
        gdc_CourseObjTexSet((int *) objtbl_COURSE_BOX);

        if (gColLoaded != 3) {
            if (gColLoaded) {
                Res_PureUnload(gColFilename[abs(gColLoaded)]);
            }
            pData = Res_PureLoad(gpColData, gColFilename[3], &len);
            ps2_CollisionConstructDCM(pData);
            gColLoaded = 3;
        }

        if (gObjLoaded != 3) {
            if (gObjLoaded) {
                Res_PureUnload(gObjFilename[gObjLoaded]);
            }
            pData = Res_PureLoad(gpObjData, gObjFilename[3], &len);
            Ps2_ConstructSetObj(pData);
            gObjLoaded = 3;
        }

        if (gSplLoaded != 3) {
            if (gSplLoaded) {
                Res_PureUnload(gSplFilename[gSplLoaded]);
            }
            Res_PureLoad(gpSplData, gSplFilename[3], &len);
            gSplLoaded = 3;
        }
        break;
    }

    nlSetCommonTextureOffset(1500);
    gdc_CourseObjMV(mode);
    gdc_FileLoadInitAll(mode);
}

/*
================
gdc_CarSoundLoad

Selects the car sounds and loads the Crazy Box collision and object data if needed.
The sound pack calls have no effect on PS2
================
*/
void gdc_CarSoundLoad(void)
{
    s32 len;
    void *pData;                                            // our name

    if (CarType < 4) {
        nlsndPackFree(5);
        gdc_FileLoad((char *) 0xCB40000, "sndDC3.bin", 0);
        nlsndPackLoad((void *) 0xCB40000, 5);
    } else {
        nlsndPackFree(5);
        gdc_FileLoad((char *) 0xCB40000, "sndDC2.bin", 0);
        nlsndPackLoad((void *) 0xCB40000, 5);
    }

    if (gColLoaded != 3) {
        pData = Res_PureLoad(gpColData, "colDC3.bin", &len);
        ps2_CollisionConstructDCM(pData);
        gColLoaded = 3;
    }

    if (gObjLoaded != 3) {
        pData = Res_PureLoad(gpObjData, "objDC3.bin", &len);
        Ps2_ConstructSetObj(pData);
        gObjLoaded = 3;
    }
}

/*
================
gdc_FileLoadExec

Services queued files, scenery and destination pictures once per frame while loading is enabled
================
*/
void gdc_FileLoadExec(void)
{
    if (GDF_Mode == 1) {
        gdc_CourseExec();
        gdc_LandmarkExec();
    }
}

/*
================
gdc_FileLoadStart

Resumes loading on the next call to gdc_FileLoadExec without clearing pending requests
================
*/
void gdc_FileLoadStart(void)
{
    GDF_Mode = 1;
}

/*
================
gdc_FileLoadStop

Suspends updates and puts the current piece of scenery back in the queue.
The destination request stays pending. The archive calls do not cancel the PS2 stream reads
================
*/
void gdc_FileLoadStop(void)
{
    GDF_Mode = 0;

    if (cl_mode == 1) {
        if (cload_block[cl_num].flag == 3) {
            ADXF_Stop(adxfC);
            ADXF_Close(adxfC);
        }
        cl_mode = 0;
        cload_block[cl_num].flag = 1;
    }

    if (gdc_LandmarkFlag == 1) {
        ADXF_Close(adxfL);
    }
}

/*
================
gdc_FileLoadInit

Restarts loading on the same course with an empty scenery buffer and no destination picture
================
*/
void gdc_FileLoadInit(void)
{
    cl_num = -1;
    cl_mode = 0;
    init_BlockHeap();

    gdc_LandmarkReset();

    GDF_Mode = 1;
}

/*
================
gdc_FileLoadInitAll

Sets up the scenery and destination pictures for a new course and enables reads during play
================
*/
void gdc_FileLoadInitAll(int course)
{
    gdc_CourseInit(course);
    gdc_LandmarkInit(course);
    GDF_Mode = 1;
}

/*
================
gdc_FileLoadInitSys

Has no effect on PS2
================
*/
void gdc_FileLoadInitSys(void)
{
}

/*
================
gdc_SpriteFreeMenu

Removes the menus for the current language from the sprite list, keeping the files in memory.
The caller must ignore the return value
================
*/
int gdc_SpriteFreeMenu(void)
{
    nlSetCommonTextureOffset(txn_sprite_top_menu + 1);
    nlSpriteFreeTexture(NL_thd_spr_menu, (NLpal *) palID_menu);

    if (NowLanguage == _LANG_JAPANESE) {
        nlSetCommonTextureOffset(txn_sprite_top_mjap + 1);
        nlSpriteFreeTexture(NL_thd_spr_mjap, (NLpal *) palID_menu);
    } else {
        switch (NowLanguage) {
        case _LANG_GERMAN:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteFreeTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mger + 1);
            nlSpriteFreeTexture(NL_thd_spr_mger, (NLpal *) palID_lang);
            break;
        case _LANG_FRENCH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteFreeTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mfre + 1);
            nlSpriteFreeTexture(NL_thd_spr_mfre, (NLpal *) palID_lang);
            break;
        case _LANG_SPANISH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteFreeTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mspa + 1);
            nlSpriteFreeTexture(NL_thd_spr_mspa, (NLpal *) palID_lang);
            break;
        case _LANG_ENGLISH:
        default:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteFreeTexture(NL_thd_spr_meng, (NLpal *) palID_menu2);
            break;
        }
    }
}

/*
================
gdc_SpriteSetInit

Loads the shared pictures on the first call, and reloads the language-specific ones when the language changes.
Each call replaces the driver motions with menus and title pictures in the player's language
================
*/
void gdc_SpriteSetInit(void)
{
    if (gSprComLoaded > 1) {
        Rdr_AANoClearEnable(1);
    }

    nlSetPaletteData(0, (NLvoid *) pal_sp_menu, 256);
    nlSetPaletteData(256, (NLvoid *) pal_sp_game1, 256);
    nlSetPaletteData(512, (NLvoid *) pal_sp_game2, 256);
    nlSetPaletteData(768, (NLvoid *) pal_sp_menu2, 16);
    nlSetPaletteData(784, (NLvoid *) pal_sp_lang, 16);

    if (gSprComLoaded == 0 || gLastLanguage != NowLanguage) {
        if (gSprComLoaded == 0) {
            nlSetCommonTextureOffset(txn_sprite_top_comm + 1);
            Res_PureLoadAll(gpComm, "sprites\\sprCOMM.all", NULL);
            nlSpriteLoadTexture(NL_thd_spr_comm, (NLpal *) palID_comm);
        }

        if (gLastLanguage != NowLanguage) {
            Res_PureUnloadAll(gpCLang);
        }

        if (NowLanguage == _LANG_JAPANESE) {
            nlSetCommonTextureOffset(txn_sprite_top_cjap + 1);
            Res_PureLoadAll(gpCLang, "sprites\\sprCJAP.all", NULL);
            nlSpriteLoadTexture(NL_thd_spr_cjap, (NLpal *) palID_menu);
        } else {
            switch (NowLanguage) {
            case _LANG_ENGLISH:
                nlSetCommonTextureOffset(txn_sprite_top_ceng + 1);
                Res_PureLoadAll(gpCLang, "sprites\\sprCENG.all", NULL);
                nlSpriteLoadTexture(NL_thd_spr_ceng, (NLpal *) palID_lang);
                break;
            case _LANG_GERMAN:
                nlSetCommonTextureOffset(txn_sprite_top_cger + 1);
                Res_PureLoadAll(gpCLang, "sprites\\sprCGER.all", NULL);
                nlSpriteLoadTexture(NL_thd_spr_cger, (NLpal *) palID_lang);
                break;
            case _LANG_FRENCH:
                nlSetCommonTextureOffset(txn_sprite_top_cfre + 1);
                Res_PureLoadAll(gpCLang, "sprites\\sprCFRE.all", NULL);
                nlSpriteLoadTexture(NL_thd_spr_cfre, (NLpal *) palID_lang);
                break;
            case _LANG_SPANISH:
                nlSetCommonTextureOffset(txn_sprite_top_cspa + 1);
                Res_PureLoadAll(gpCLang, "sprites\\sprCSPA.all", NULL);
                nlSpriteLoadTexture(NL_thd_spr_cspa, (NLpal *) palID_lang);
                break;
            }
        }
    }
    gSprComLoaded++;

    Res_PureUnload("motDC.bin");
    nlSetCommonTextureOffset(txn_sprite_top_menu + 1);
    Res_PureLoadAll(gpMenu, "sprites\\sprMENU.all", NULL);
    nlSpriteLoadTexture(NL_thd_spr_menu, (NLpal *) palID_menu);

    if (NowLanguage == _LANG_JAPANESE) {
        nlSetCommonTextureOffset(txn_sprite_top_mjap + 1);
        Res_PureLoadAll(gpMLang, "sprites\\sprMJAP.all", NULL);
        Ps2_LoadTitles();
        nlSpriteLoadTexture(NL_thd_spr_mjap, (NLpal *) palID_menu);
    } else {
        switch (NowLanguage) {
        case _LANG_GERMAN:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mger + 1);
            Res_PureLoadAll(gpMLang, "sprites\\sprMGER.all", NULL);
            Ps2_LoadTitles();
            nlSpriteLoadTexture(NL_thd_spr_mger, (NLpal *) palID_lang);
            nlSetCommonTextureOffset(txn_sprite_top_tger + 1);
            nlSpriteLoadTexture(NL_thd_spr_tger, (NLpal *) palID_lang);
            break;
        case _LANG_FRENCH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mfre + 1);
            Res_PureLoadAll(gpMLang, "sprites\\sprMFRE.all", NULL);
            Ps2_LoadTitles();
            nlSpriteLoadTexture(NL_thd_spr_mfre, (NLpal *) palID_lang);
            nlSetCommonTextureOffset(txn_sprite_top_tfre + 1);
            nlSpriteLoadTexture(NL_thd_spr_tfre, (NLpal *) palID_lang);
            break;
        case _LANG_SPANISH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mspa + 1);
            Res_PureLoadAll(gpMLang, "sprites\\sprMSPA.all", NULL);
            Ps2_LoadTitles();
            nlSpriteLoadTexture(NL_thd_spr_mspa, (NLpal *) palID_lang);
            nlSetCommonTextureOffset(txn_sprite_top_tspa + 1);
            nlSpriteLoadTexture(NL_thd_spr_tspa, (NLpal *) palID_lang);
            break;
        case _LANG_ENGLISH:
        default:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            Res_PureLoadAll(gpMLang, "sprites\\sprMENG.all", NULL);
            Ps2_LoadTitles();
            nlSpriteLoadTexture(NL_thd_spr_meng, (NLpal *) palID_menu2);
            break;
        }
    }
    gSprMenuLoaded++;

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 2;

    if (gSprComLoaded > 1) {
        Rdr_AANoClearEnable(0);
    }

    gLastLanguage = NowLanguage;
}

/*
================
gdc_SpriteSetMenu

Restores the menu pictures after driving or the demonstration. The Crazy Box menu already has them
================
*/
void gdc_SpriteSetMenu(void)
{
    if (SpriteLoadMode == 2 || SpriteLoadMode == 5) {
        return;
    }

    gdc_CourseTexFree();

    if (SpriteLoadMode == 3) {
        nlSetCommonTextureOffset(txn_sprite_top_game + 1);
        nlSpriteFreeTexture(NL_thd_spr_game, (NLpal *) palID_game1_2);

        if (NowLanguage == _LANG_JAPANESE) {
            nlSetCommonTextureOffset(txn_sprite_top_gjap + 1);
            nlSpriteFreeTexture(NL_thd_spr_gjap, (NLpal *) palID_game);
        } else {
            nlSetCommonTextureOffset(txn_sprite_top_geng + 1);
            nlSpriteFreeTexture(NL_thd_spr_geng, (NLpal *) palID_game);
        }
    }

    if (SpriteLoadMode == 1) {
        nlSetCommonTextureOffset(txn_sprite_top_adv + 1);
        nlSpriteFreeTexture(NL_thd_spr_adv, NULL);
    }

    nlSetCommonTextureOffset(txn_sprite_top_menu + 1);
    nlSpriteLoadTexture(NL_thd_spr_menu, (NLpal *) palID_menu);

    if (NowLanguage == _LANG_JAPANESE) {
        nlSetCommonTextureOffset(txn_sprite_top_mjap + 1);
        nlSpriteLoadTexture(NL_thd_spr_mjap, (NLpal *) palID_menu);
    } else {
        switch (NowLanguage) {
        case _LANG_GERMAN:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mger + 1);
            nlSpriteLoadTexture(NL_thd_spr_mger, (NLpal *) palID_lang);
            break;
        case _LANG_FRENCH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mfre + 1);
            nlSpriteLoadTexture(NL_thd_spr_mfre, (NLpal *) palID_lang);
            break;
        case _LANG_SPANISH:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_mcom, (NLpal *) palID_menu2);
            nlSetCommonTextureOffset(txn_sprite_top_mspa + 1);
            nlSpriteLoadTexture(NL_thd_spr_mspa, (NLpal *) palID_lang);
            break;
        case _LANG_ENGLISH:
        default:
            nlSetCommonTextureOffset(txn_sprite_top_meng + 1);
            nlSpriteLoadTexture(NL_thd_spr_meng, (NLpal *) palID_menu2);
            break;
        }
    }

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 2;
    cs_mode = 3;
}

/*
================
gdc_SpriteSetGame

Replaces the menu pictures with the driving displays. The warnings appear in English unless the player chooses Japanese
================
*/
void gdc_SpriteSetGame(void)
{
    if (SpriteLoadMode == 3) {
        return;
    }

    if (SpriteLoadMode == 5) {
        gdc_CourseTexFree();

        nlSetCommonTextureOffset(txn_sprite_top_box + 1);
        nlSpriteFreeTexture(NL_thd_spr_box, NULL);
    }

    gdc_SpriteFreeMenu();

    nlSetCommonTextureOffset(txn_sprite_top_game + 1);
    Res_PureLoadAll(gpSprGameRam, "sprites\\sprGAME.all", NULL);
    nlSpriteLoadTexture(NL_thd_spr_game, (NLpal *) palID_game1_2);
    Res_PureUnloadAll(gpSprGameRam);

    if (NowLanguage == _LANG_JAPANESE) {
        // The Japanese file stays in memory
        nlSetCommonTextureOffset(txn_sprite_top_gjap + 1);
        Res_PureLoadAll(gpSprLangRam, "sprites\\sprGJAP.all", NULL);
        nlSpriteLoadTexture(NL_thd_spr_gjap, (NLpal *) palID_game);
    } else {
        nlSetCommonTextureOffset(txn_sprite_top_geng + 1);
        Res_PureLoadAll(gpSprLangRam, "sprites\\sprGENG.all", NULL);
        nlSpriteLoadTexture(NL_thd_spr_geng, (NLpal *) palID_game);
        Res_PureUnloadAll(gpSprLangRam);
    }

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 3;
    cs_mode = 3;
}

/*
================
gdc_SpriteSetBox

Replaces the menu pictures with the counters and messages for Crazy Box
================
*/
void gdc_SpriteSetBox(void)
{
    if (SpriteLoadMode == 4) {
        return;
    }

    gdc_SpriteFreeMenu();

    nlSetCommonTextureOffset(txn_sprite_top_box + 1);
    Res_PureLoadAll(gpSprGameRam, "sprites\\sprBOX.all", NULL);
    nlSpriteLoadTexture(NL_thd_spr_box, NULL);
    Res_PureUnloadAll(gpSprGameRam);

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 4;
    cs_mode = 3;
}

/*
================
gdc_SpriteSetMBox

Adds the Crazy Box counters and messages while keeping the menu pictures available
================
*/
void gdc_SpriteSetMBox(void)
{
    if (SpriteLoadMode == 5) {
        return;
    }

    nlSetCommonTextureOffset(txn_sprite_top_box + 1);
    Res_PureLoadAll(gpSprGameRam, "sprites\\sprBOX.all", NULL);
    nlSpriteLoadTexture(NL_thd_spr_box, NULL);
    Res_PureUnloadAll(gpSprGameRam);

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 5;
    cs_mode = 3;
}

/*
================
gdc_SpriteSetAdv

Switches to the title and ranking pictures. Only the first switch loads the sprite archive
================
*/
void gdc_SpriteSetAdv(void)
{
    if (SpriteLoadMode == 1) {
        return;
    }

    if (SpriteLoadMode == 2) {
        gdc_SpriteFreeMenu();
    }

    if (SpriteLoadMode == 3) {
        gdc_CourseTexFree();

        nlSetCommonTextureOffset(txn_sprite_top_game + 1);
        nlSpriteFreeTexture(NL_thd_spr_game, (NLpal *) palID_game1_2);

        if (NowLanguage == _LANG_JAPANESE) {
            nlSetCommonTextureOffset(txn_sprite_top_gjap + 1);
            nlSpriteFreeTexture(NL_thd_spr_gjap, (NLpal *) palID_game);
        } else {
            nlSetCommonTextureOffset(txn_sprite_top_geng + 1);
            nlSpriteFreeTexture(NL_thd_spr_geng, (NLpal *) palID_game);
        }
    }

    if (SpriteLoadMode == 5) {
        gdc_CourseTexFree();

        nlSetCommonTextureOffset(txn_sprite_top_box + 1);
        nlSpriteFreeTexture(NL_thd_spr_box, NULL);
        gdc_SpriteFreeMenu();
    }

    {
        static s32 loadedAdv = 0;

        nlSetCommonTextureOffset(txn_sprite_top_adv + 1);
        if (loadedAdv == 0) {
            Res_LoadAll("sprites\\sprADV.all", NULL);
            loadedAdv = 1;
        }
    }
    nlSpriteLoadTexture(NL_thd_spr_adv, NULL);

    nlSetCommonTextureOffset(0);
    SpriteLoadMode = 1;
    cs_mode = 3;
}

/*
================
init_ADXLogo

Prepares the ADX logo sprite and sets a light gray background. On PS2 only the background appears
================
*/
void init_ADXLogo(void)
{
    adx_spr.z = 1.0f;
    adx_spr.u0 = 0.0f;
    adx_spr.v0 = 0.0f;
    adx_spr.u1 = 1.0f;
    adx_spr.v1 = 1.0f;
    adx_spr.ang = 0;
    adx_spr.attr = 0x80A;
    adx_spr.trnsl = 1.0f;
    adx_spr.listType = 2;
    adx_spr.zm_x = adx_spr.zm_y = 1.0f;
    nlSetBackColor(0xFFBFBFBF, 0xFFBFBFBF, 0xFFBFBFBF);
}

/*
================
ADXLogo

Draws nothing on PS2
================
*/
void ADXLogo(void)
{
}
