// shinobi_stub.c -- what the game still calls of the arcade board's libraries: Shinobi for the system (sy, pd, gd), and ADX for sound from the disc.
//
// Only the clock and the controllers do anything here. The others are empty, or give the answer that lets the game go on.

#include "common.h"

#define PORT_1 0                                            // our name
#define PORT_2 12                                           // our name

ADX_FS gADX_FS;
static PDS_PERIPHERAL pdP0;
static PDS_PERIPHERALINFO pdP0i;

/*
================
ADXF_Open
================
*/
ADXF ADXF_Open(char *fname, void *atr)
{
    return NULL;
}

/*
================
ADXF_OpenAfs
================
*/
ADXF ADXF_OpenAfs(long ptid, long flid)
{
    return &gADX_FS;
}

/*
================
ADXF_GetStat

3 means that everything has been read.
================
*/
long ADXF_GetStat(ADXF adxf)
{
    return 3;
}

/*
================
ADXF_Init
================
*/
void ADXF_Init(void)
{
}

/*
================
ADXF_LoadPartition
================
*/
long ADXF_LoadPartition(long ptid, char *fname, void *ptinfo, long nfile)
{
    return 0;
}

/*
================
ADXF_Close
================
*/
void ADXF_Close(ADXF adxf)
{
}

/*
================
ADXF_ReadNw32
================
*/
long ADXF_ReadNw32(ADXF adxf, long nsct, void *buf)
{
    return 0;
}

/*
================
ADXF_Stop
================
*/
long ADXF_Stop(ADXF adxf)
{
    return 0;
}

/*
================
ADXF_GetFsizeSct
================
*/
long ADXF_GetFsizeSct(ADXF adxf)
{
    return 0;
}

/*
================
ADXT_Init
================
*/
void ADXT_Init(void)
{
}

/*
================
ADXT_Finish
================
*/
void ADXT_Finish(void)
{
}

/*
================
ADXT_Create
================
*/
ADXT ADXT_Create(long maxnch, void *work, long worksize)
{
    return NULL;
}

/*
================
ADXT_StartAfs
================
*/
void ADXT_StartAfs(ADXT adxt, long patid, long fid)
{
}

/*
================
ADXT_StartFname
================
*/
void ADXT_StartFname(ADXT adxt, char *fname)
{
}

/*
================
ADXT_Stop
================
*/
void ADXT_Stop(ADXT adxt)
{
}

/*
================
ADXT_GetStat
================
*/
long ADXT_GetStat(ADXT adxt)
{
    return 0;
}

/*
================
ADXT_GetTime
================
*/
void ADXT_GetTime(ADXT adxt, long *ncount, long *tscale)
{
}

/*
================
ADXT_GetNumSmpl
================
*/
long ADXT_GetNumSmpl(ADXT adxt)
{
    return 0;
}

/*
================
ADXT_SetOutPan
================
*/
void ADXT_SetOutPan(ADXT adxt, long ch, long pan)
{
}

/*
================
ADXT_SetOutVol
================
*/
void ADXT_SetOutVol(ADXT adxt, long vol)
{
}

/*
================
ADXT_SetReloadSct
================
*/
void ADXT_SetReloadSct(ADXT adxt, long minsct)
{
}

/*
================
ADXT_SetAutoRcvr
================
*/
void ADXT_SetAutoRcvr(ADXT adxt, long rmode)
{
}

/*
================
ADXT_ExecServer
================
*/
void ADXT_ExecServer(void)
{
}

/*
================
ADXT_EntryErrFunc
================
*/
void ADXT_EntryErrFunc(void (*func)(), void *obj)
{
}

/*
================
syRtcInit
================
*/
Sint32 syRtcInit(void)
{
    return 0;
}

/*
================
syRtcFinish
================
*/
void syRtcFinish(void)
{
}

/*
================
syRtcGetDate

The local time. The clock gives two decimal digits in each byte. Returns 0 if it can't be read.
================
*/
Sint32 syRtcGetDate(SYS_RTC_DATE *date)
{
    sceCdCLOCK rtc;

    if (!sceCdReadClock(&rtc)) {
        return 0;
    }
    sceScfGetLocalTimefromRTC(&rtc);

    date->year = (rtc.year >> 4) * 10 + (rtc.year & 0xF) + 2000;
    date->month = (rtc.month >> 4) * 10 + (rtc.month & 0xF);
    date->day = (rtc.day >> 4) * 10 + (rtc.day & 0xF);
    date->hour = (rtc.hour >> 4) * 10 + (rtc.hour & 0xF);
    date->minute = (rtc.minute >> 4) * 10 + (rtc.minute & 0xF);
    date->second = (rtc.second >> 4) * 10 + (rtc.second & 0xF);

    return 1;
}

/*
================
syRtcDateToCount

Seconds since 1950. Each month has 31 days here: a later date has the larger number, but the difference of two isn't always the time between
them.
================
*/
void syRtcDateToCount(SYS_RTC_DATE *date, Uint32 *count)
{
    SYS_RTC_DATE tDate;

    tDate.year = date->year - 1950;
    tDate.month = date->month - 1;
    tDate.day = date->day - 1;
    tDate.hour = date->hour;
    tDate.minute = date->minute;
    tDate.second = date->second;

    *count = tDate.second + tDate.minute * 60 + tDate.hour * (60 * 60) + tDate.day * (24 * 60 * 60) + tDate.month * (31 * 24 * 60 * 60)
            + tDate.year * (12 * 31 * 24 * 60 * 60);
}

/*
================
pdGetPeripheral

The controller in the port as if it were one of the Dreamcast: R1 and R2 are its right trigger, L1 and L2 the left one, both pressed fully from a
fifth of the way. The buttons of the second controller only count while its R1 is held.
================
*/
PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
    int cheatPS2controller = 0;

    pdP0.id = 0;
    pdP0.support = 0xF06FE;

    {
        sInput *pPad = NULL;

        if (port == PORT_1) {
            pPad = Inp_GetDevice(0, 0);
        }
        if (port == PORT_2) {
            pPad = Inp_GetDevice(1, 0);
        }

        pdP0.on = 0;
        pdP0.off = 0xFFFFFFFF;
        pdP0.press = 0;
        pdP0.release = 0;
        pdP0.r = 0;
        pdP0.l = 0;
        pdP0.x1 = 0;
        pdP0.y1 = 0;
        pdP0.x2 = 0;
        pdP0.y2 = 0;

        if (pPad) {
            s32 lr;
            s32 fb;
            u32 tBtn1;
            u32 tBtn2;

            if (port == PORT_2) {
                if (pPad->states > 3 && (pPad->state[3] >> 8)) {
                    cheatPS2controller = 1;
                }
            }

            // start
            if (pPad->states > 11 && (pPad->state[11] >> 8)) {
                pdP0.on |= PDD_DGT_ST;
            }
            if (pPad->states > 11 && (pPad->state[11] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_ST;
            }
            if (pPad->states > 11 && (pPad->state[11] & INP_UP)) {
                pdP0.release |= PDD_DGT_ST;
            }

            // cross
            if (pPad->states > 6 && (pPad->state[6] >> 8)) {
                pdP0.on |= PDD_DGT_TA;
            }
            if (pPad->states > 6 && (pPad->state[6] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TA;
            }
            if (pPad->states > 6 && (pPad->state[6] & INP_UP)) {
                pdP0.release |= PDD_DGT_TA;
            }

            // circle
            if (pPad->states > 5 && (pPad->state[5] >> 8)) {
                pdP0.on |= PDD_DGT_TB;
            }
            if (pPad->states > 5 && (pPad->state[5] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TB;
            }
            if (pPad->states > 5 && (pPad->state[5] & INP_UP)) {
                pdP0.release |= PDD_DGT_TB;
            }

            // square
            if (pPad->states > 7 && (pPad->state[7] >> 8)) {
                pdP0.on |= PDD_DGT_TX;
            }
            if (pPad->states > 7 && (pPad->state[7] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TX;
            }
            if (pPad->states > 7 && (pPad->state[7] & INP_UP)) {
                pdP0.release |= PDD_DGT_TX;
            }

            // triangle
            if (pPad->states > 4 && (pPad->state[4] >> 8)) {
                pdP0.on |= PDD_DGT_TY;
            }
            if (pPad->states > 4 && (pPad->state[4] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TY;
            }
            if (pPad->states > 4 && (pPad->state[4] & INP_UP)) {
                pdP0.release |= PDD_DGT_TY;
            }

            // down
            if (pPad->states > 14 && (pPad->state[14] >> 8)) {
                pdP0.on |= PDD_DGT_KD;
            }
            if (pPad->states > 14 && (pPad->state[14] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_KD;
            }
            if (pPad->states > 14 && (pPad->state[14] & INP_UP)) {
                pdP0.release |= PDD_DGT_KD;
            }

            // right
            if (pPad->states > 13 && (pPad->state[13] >> 8)) {
                pdP0.on |= PDD_DGT_KR;
            }
            if (pPad->states > 13 && (pPad->state[13] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_KR;
            }
            if (pPad->states > 13 && (pPad->state[13] & INP_UP)) {
                pdP0.release |= PDD_DGT_KR;
            }

            // left
            if (pPad->states > 15 && (pPad->state[15] >> 8)) {
                pdP0.on |= PDD_DGT_KL;
            }
            if (pPad->states > 15 && (pPad->state[15] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_KL;
            }
            if (pPad->states > 15 && (pPad->state[15] & INP_UP)) {
                pdP0.release |= PDD_DGT_KL;
            }

            // up
            if (pPad->states > 12 && (pPad->state[12] >> 8)) {
                pdP0.on |= PDD_DGT_KU;
            }
            if (pPad->states > 12 && (pPad->state[12] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_KU;
            }
            if (pPad->states > 12 && (pPad->state[12] & INP_UP)) {
                pdP0.release |= PDD_DGT_KU;
            }

            // R2 or R1
            if (pPad->states > 1 && (pPad->state[1] >> 8)) {
                pdP0.on |= PDD_DGT_TR;
            } else if (pPad->states > 3 && (pPad->state[3] >> 8)) {
                pdP0.on |= PDD_DGT_TR;
            }
            if (pPad->states > 1 && (pPad->state[1] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TR;
            } else if (pPad->states > 3 && (pPad->state[3] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TR;
            }
            if (pPad->states > 1 && (pPad->state[1] & INP_UP)) {
                pdP0.release |= PDD_DGT_TR;
            } else if (pPad->states > 3 && (pPad->state[3] & INP_UP)) {
                pdP0.release |= PDD_DGT_TR;
            }

            // L2 or L1
            if (pPad->states > 0 && (pPad->state[0] >> 8)) {
                pdP0.on |= PDD_DGT_TL;
            } else if (pPad->states > 2 && (pPad->state[2] >> 8)) {
                pdP0.on |= PDD_DGT_TL;
            }
            if (pPad->states > 0 && (pPad->state[0] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TL;
            } else if (pPad->states > 2 && (pPad->state[2] & INP_DOWN)) {
                pdP0.press |= PDD_DGT_TL;
            }
            if (pPad->states > 0 && (pPad->state[0] & INP_UP)) {
                pdP0.release |= PDD_DGT_TL;
            } else if (pPad->states > 2 && (pPad->state[2] & INP_UP)) {
                pdP0.release |= PDD_DGT_TL;
            }
            tBtn2 = pPad->states > 1 ? pPad->state[1] >> 8 : 0;
            tBtn1 = pPad->states > 3 ? pPad->state[3] >> 8 : 0;
            if (tBtn2 >= tBtn1) {
                pdP0.r = tBtn2 >> 8;
            } else {
                pdP0.r = tBtn1 >> 8;
            }
            if (pdP0.r > 48) {
                pdP0.r = 255;
            }
            tBtn2 = pPad->states > 0 ? pPad->state[0] >> 8 : 0;
            tBtn1 = pPad->states > 2 ? pPad->state[2] >> 8 : 0;
            if (tBtn2 >= tBtn1) {
                pdP0.l = tBtn2 >> 8;
            } else {
                pdP0.l = tBtn1 >> 8;
            }
            if (pdP0.l > 48) {
                pdP0.l = 255;
            }
            lr = (pPad->states > 19 ? (pPad->state[19] >> 8) : 0)
                    - (pPad->states > 18 ? (pPad->state[18] >> 8) : 0);
            fb = (pPad->states > 17 ? (pPad->state[17] >> 8) : 0)
                    - (pPad->states > 16 ? (pPad->state[16] >> 8) : 0);

            lr = (lr >> 10) * 2;
            fb = (fb >> 10) * 2;

            if (lr < -124) {
                pdP0.x1 = -128;
            } else {
                pdP0.x1 = lr;
            }
            // BUG: this undoes the line with -128
            if (lr > 125) {
                pdP0.x1 = 127;
            } else {
                pdP0.x1 = lr;
            }

            if (fb < -124) {
                pdP0.y1 = -128;
            } else {
                pdP0.y1 = fb;
            }
            // BUG: this undoes the line with -128
            if (fb > 125) {
                pdP0.y1 = 127;
            } else {
                pdP0.y1 = fb;
            }

            if (port == PORT_2 && !cheatPS2controller) {
                pdP0.on = 0;
                pdP0.off = 0xFFFFFFFF;
                pdP0.press = 0;
                pdP0.release = 0;
            }

            if (pPad->type == -1) {
                pdP0i.type = 0;
            } else if (pPad->type == PAD_TYPE_ANALOG) {
                pdP0i.type = PDD_DEVTYPE_CONTROLLER | PDD_DEVTYPE_VIBRATION;
            } else {
                pdP0i.type = PDD_DEVTYPE_CONTROLLER;
            }
        }
    }

    pdP0.name = "Controller";
    pdP0.extend = NULL;
    pdP0.old = 0;
    pdP0.info = &pdP0i;
    pdP0i.is_root = 1;
    pdP0i.area_code = 1;

    return &pdP0;
}

/*
================
pdGetPeripheralInfo

What is in the port: nothing, a controller, or one with motors.
================
*/
PDS_PERIPHERALINFO *pdGetPeripheralInfo(Uint32 port)
{
    sInput *pPad;

    pPad = NULL;
    if (port == PORT_1) {
        pPad = Inp_GetDevice(0, 0);
    }
    if (port == PORT_2) {
        pPad = Inp_GetDevice(1, 0);
    }
    if (pPad) {
        if (pPad->type == -1) {
            pdP0i.type = 0;
        } else if (pPad->type == PAD_TYPE_ANALOG) {
            pdP0i.type = PDD_DEVTYPE_CONTROLLER | PDD_DEVTYPE_VIBRATION;
        } else {
            pdP0i.type = PDD_DEVTYPE_CONTROLLER;
        }
    }
    return &pdP0i;
}

/*
================
pdInitPeripheral
================
*/
void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf)
{
}

/*
================
pdExitPeripheral
================
*/
void pdExitPeripheral(void)
{
}

/*
================
pdExecPeripheralServer
================
*/
void pdExecPeripheralServer(void)
{
}

/*
================
syCfgInit
================
*/
Sint32 syCfgInit(Void *p)
{
    return 0;
}

/*
================
syCfgExit
================
*/
Sint32 syCfgExit(void)
{
    return 0;
}

/*
================
syCfgSetSoundMode
================
*/
Sint32 syCfgSetSoundMode(Sint32 p)
{
    return 0;
}

/*
================
syCfgGetSoundMode
================
*/
Sint32 syCfgGetSoundMode(Sint32 *p)
{
    return 0;
}

/*
================
syCfgGetLanguage
================
*/
Sint32 syCfgGetLanguage(Sint32 *p)
{
    return 0;
}

/*
================
gdFsInit
================
*/
Sint32 gdFsInit(Sint32 max_open, void *gdfs_work, Sint32 max_dirent, void *dirbuf)
{
    return 0;
}

/*
================
gdFsGetDrvStat
================
*/
Sint32 gdFsGetDrvStat(void)
{
    return 0;
}

/*
================
gdFsReqDrvStat
================
*/
Sint32 gdFsReqDrvStat(void)
{
    return 0;
}

/*
================
gdFsEntryErrFuncAll
================
*/
void gdFsEntryErrFuncAll(GDFS_ERRFUNC erfunc, void *obj)
{
}

/*
================
syMallocFinish
================
*/
Void syMallocFinish(void)
{
}

/*
================
syHwInit
================
*/
void syHwInit(void)
{
}

/*
================
syHwInit2
================
*/
void syHwInit2(void)
{
}

/*
================
syHwFinish
================
*/
void syHwFinish(void)
{
}

/*
================
syBtExit
================
*/
Void syBtExit(void)
{
}

/*
================
syCblCheck
================
*/
SYE_CBL syCblCheck(void)
{
    return SYE_CBL_NTSC;
}

/*
================
pdVmsLcdWrite1
================
*/
Sint32 pdVmsLcdWrite1(Uint32 port, void *data)
{
    return 0;
}

/*
================
_builtin_set_imask
================
*/
void _builtin_set_imask(int mask)
{
}

/*
================
syCacheOCWB
================
*/
Void syCacheOCWB(Void *address, Uint32 size)
{
}
