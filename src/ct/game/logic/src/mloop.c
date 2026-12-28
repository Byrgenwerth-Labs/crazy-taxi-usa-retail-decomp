// mloop.c -- starting the game, reading the controls and running a frame

#include "common.h"

void Res_PureUnloadAll(void *pAddr);

NLmatrix *mat = (NLmatrix *) 0x70000000;
Uint32 _DC_Fog_Color = 16777215;
Uint32 _DC_Fog_ColorBK = 0;
float _DC_Fog_Density = 850000.0f;
float _DC_Fog_DensityBK = 0.0f;
float CPUPower;
float CPUPowerWay;
Uint8 gMapleRecvBuf[49184];
Uint8 gMapleSendBuf[49184];
Sint32 texwork[36173];
Sint32 sprwork[8782];
static NL_PALETTE_PARAM palwork[64];
unsigned char ioSystem;
unsigned char io[4][16];
unsigned short ad[256];
int players;
static PDS_PERIPHERAL *peri[3];
int Pause;

/*
================
InitNaolib2

Sets up the matrix stacks, camera and sprites before PAL_SettingLoop.
InitNaolib3 finishes the setup afterwards
================
*/
void InitNaolib2(void)
{
    nlSysMetricsInit();
    nlInitMatrix(mat, 16);
    nlSysUseLatency2V();
    nlSysSetDirectListTypeLatency2V(0);
    nlSysSetTextureSize(0x14A800);
    nlSysSetVertexBufferBaseAddress((void *) 0x0CEA0000);
    nlCreateVertexBuffer(0, 0x6000, 0x4C000, 0x6000);

    nlInitPrint();
    nlPrnIndentOn();

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    nlInitCommonTexture(texwork, 2000, 3000);
    nlInitSprite(sprwork, 1000, 1500);
    nlInitPalette(palwork, 64);
    nlSetPaletteMode(2);
    nlPaletteDirectMode(1);

    nlObjPutInit();
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    nlSetBorderColor(0);
}

/*
================
InitNaolib3

Completes PAL startup by enabling sound during the demonstration
================
*/
void InitNaolib3(void)
{
    SystemFlag.SoundFlag = NLA_ADVSND_ON;

    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlSetFontSize(8, 8);

    InitRenderTexture1st();
}

/*
================
InitNaolib

Sets up drawing and demonstration sound in one pass for NTSC and VGA displays
================
*/
void InitNaolib(void)
{
    nlSysMetricsInit();
    nlInitMatrix(mat, 16);
    nlSysUseLatency2V();
    nlSysSetDirectListTypeLatency2V(0);
    nlSysSetTextureSize(0x14A800);
    nlSysSetVertexBufferBaseAddress((void *) 0x0CEA0000);
    nlCreateVertexBuffer(0, 0x6000, 0x4C000, 0x6000);

    nlInitPrint();
    nlPrnIndentOn();
    nlSetBorderColor(0);

    SystemFlag.SoundFlag = NLA_ADVSND_ON;
    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlSetFontSize(8, 8);

    nlMatrixMode(MATRIX_PROJECTION);
    nlUnitMatrix();
    nlPerspective(7464, 4.0f / 3.0f, 0.3f, 300.0f);
    nlMatrixMode(MATRIX_MODEL);

    nlInitCommonTexture(texwork, 2000, 3000);
    nlInitSprite(sprwork, 1000, 1500);
    nlInitPalette(palwork, 64);
    nlSetPaletteMode(2);
    nlPaletteDirectMode(1);

    nlObjPutInit();
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    InitRenderTexture1st();
}

/*
================
car_texload

Sets the first sprite texture to 1500 and requests textures for roadside objects.
The PlayStation 2 ignores the request for object textures
================
*/
void car_texload(void)
{
    nlSetCommonTextureOffset(1500);
    LoadTextureGroup(6);
}

/*
================
Init_EEPROM_AD

Sets the pedal and steering ranges for Car_ADSet. The steering has a separate calibration on each side of center
================
*/
static void Init_EEPROM_AD(void)
{
    ACC_MIN = 0.0f;
    ACC_MAX = 255.0f;
    ACC_BND = ACC_MAX - ACC_MIN;

    BRK_MIN = 0.0f;
    BRK_MAX = 255.0f;
    BRK_BND = BRK_MAX - BRK_MIN;

    STR_MIN = 0.0f;
    STR_MID = 128.0f;
    STR_MAX = 255.0f;
    STR_BND = STR_MAX - STR_MIN;

    // A steering limit at the center would give Car_ADSet a zero divisor
    STR_RBND = UserEEPROM.ad_cal.STR_R - UserEEPROM.ad_cal.STR_MID;
    if (STR_RBND == 0.0f) {
        STR_RBND = 0.05f;
    }

    STR_LBND = UserEEPROM.ad_cal.STR_MID - UserEEPROM.ad_cal.STR_L;
    if (STR_LBND == 0.0f) {
        STR_LBND = 0.05f;
    }
}

/*
================
Car_ADSet

Scales the first controller's steering and pedals for the taxi. Keeps the full readings as well as
the values the car uses, with steering limited to -1 through 1 and each pedal to 0 through 1
================
*/
static void Car_ADSet(void)
{
    if (TaxiSW[0].AD_H >= STR_MID) {
        STR_ADc = STR_AD = (TaxiSW[0].AD_H - STR_MID) / STR_RBND;
    } else {
        STR_ADc = STR_AD = -((STR_MID - TaxiSW[0].AD_H) / STR_LBND);
    }
    if (STR_ADc < -1.0f) {
        STR_ADc = -1.0f;
    }
    if (STR_ADc > 1.0f) {
        STR_ADc = 1.0f;
    }

    ACC_ADc = ACC_AD = (TaxiSW[0].AD_A - ACC_MIN) / ACC_BND;
    if (ACC_ADc < 0.0f) {
        ACC_ADc = 0.0f;
    }
    if (ACC_ADc > 1.0f) {
        ACC_ADc = 1.0f;
    }

    BRK_ADc = BRK_AD = (TaxiSW[0].AD_B - BRK_MIN) / BRK_BND;
    if (BRK_ADc < 0.0f) {
        BRK_ADc = 0.0f;
    }
    if (BRK_ADc > 1.0f) {
        BRK_ADc = 1.0f;
    }
}

/*
================
ReadPeri

Reads the controller for slot i. Both ports share one buffer, so convert each reading before taking the next
================
*/
void ReadPeri(int i)
{
    switch (i) {
    default:
    case 0:
        peri[0] = pdGetPeripheral(0);
        break;
    case 1:
        peri[1] = pdGetPeripheral(18);
        break;
    case 2:
        peri[2] = pdGetPeripheral(12);                      // The second PlayStation 2 controller
        break;
    }
}

/*
================
ConvertSwitch

Maps a pad, steering wheel or fishing controller to the taxi's controls.
Call once per reading so steering and button changes advance one frame at a time
================
*/
void ConvertSwitch(int i)
{
    int peri_type;
    Taxi_Switch *tsw;
    PDS_PERIPHERAL *pr;

    tsw = &TaxiSW[i];
    pr = peri[i];

    if (pr->name[0] == 'R') {
        peri_type = PERI_RACING;
        tsw->Puru2Port = 2;
    } else if (pr->name[10] == 'F') {
        peri_type = PERI_FISHING;
        tsw->Puru2Port = 5;
    } else {
        peri_type = PERI_NORMAL;
        tsw->Puru2Port = 2;
    }
    tsw->PeriType = peri_type;

    tsw->ad[0] = (pr->x1 + 128) << 8;
    tsw->ad[1] = pr->r << 8;
    tsw->ad[2] = pr->l << 8;
    tsw->ad[3] = (pr->y1 + 128) << 8;

    tsw->Old = tsw->New;
    tsw->New = pr->on;
    tsw->On = pr->press;
    tsw->Off = pr->release;

    if (peri_type == PERI_RACING) {
        tsw->AD_H = pr->x1 + 128;
        tsw->AD_A = pr->r;
        tsw->AD_B = pr->l;

        tsw->DGear_Old = tsw->DGear_New;
        tsw->RGear_Old = tsw->RGear_New;
        tsw->Land_Old = tsw->Land_New;
        tsw->View_Old = tsw->View_New;

        // The two wheel layouts swap the gear buttons with the landmark and view buttons
        if (Taxi_BACKUP.setup.device_type == 0) {
            if (pr->on & PDD_DGT_KU) {
                tsw->DGear_New = 1;
            } else {
                tsw->DGear_New = 0;
            }
            if (pr->on & PDD_DGT_KD) {
                tsw->RGear_New = 1;
            } else {
                tsw->RGear_New = 0;
            }
            if (pr->on & PDD_DGT_TB) {
                tsw->Land_New = 1;
            } else {
                tsw->Land_New = 0;
            }
            if (pr->on & PDD_DGT_TA) {
                tsw->View_New = 1;
            } else {
                tsw->View_New = 0;
            }
        } else {
            if (pr->on & PDD_DGT_TA) {
                tsw->DGear_New = 1;
            } else {
                tsw->DGear_New = 0;
            }
            if (pr->on & PDD_DGT_TB) {
                tsw->RGear_New = 1;
            } else {
                tsw->RGear_New = 0;
            }
            if (pr->on & PDD_DGT_KD) {
                tsw->Land_New = 1;
            } else {
                tsw->Land_New = 0;
            }
            if (pr->on & PDD_DGT_KU) {
                tsw->View_New = 1;
            } else {
                tsw->View_New = 0;
            }
        }

        tsw->DGear_On = tsw->DGear_New & ~tsw->DGear_Old;
        tsw->DGear_Off = tsw->DGear_Old & ~tsw->DGear_New;

        tsw->RGear_On = tsw->RGear_New & ~tsw->RGear_Old;
        tsw->RGear_Off = tsw->RGear_Old & ~tsw->RGear_New;

        tsw->Land_On = tsw->Land_New & ~tsw->Land_Old;
        tsw->Land_Off = tsw->Land_Old & ~tsw->Land_New;

        tsw->View_On = tsw->View_New & ~tsw->View_Old;
        tsw->View_Off = tsw->View_Old & ~tsw->View_New;
    } else if (peri_type == PERI_FISHING) {
        {
            Uint8 TAD = pr->x1 + 128;

            // Round away from zero so the steering travels even the last step
            if (TAD - tsw->AD_H > 0.0f) {
                tsw->AD_H += (int) nlCeil((TAD - tsw->AD_H) * 0.35f);
            } else {
                tsw->AD_H += (int) nlFloor((TAD - tsw->AD_H) * 0.35f);
            }
        }

        if (pr->r >= 64) {
            tsw->AD_A = 255;
        } else {
            tsw->AD_A = pr->r * 4;
        }
        if (pr->on & PDD_DGT_TB) {
            tsw->AD_B = 255;
        } else {
            tsw->AD_B = 0;
        }

        tsw->X2_Old = tsw->X2_New;
        tsw->Y2_Old = tsw->Y2_New;
        tsw->X2_New = pr->x2 + 128;
        tsw->Y2_New = pr->y2 + 128;

        // A flick of the rod on the first controller also shifts into drive
        tsw->DGear_Old = tsw->DGear_New;
        if ((pr->on & PDD_DGT_TA) || TaxiSW[0].Y2_New - TaxiSW[0].Y2_Old > 48) {
            tsw->DGear_New = 1;
        } else {
            tsw->DGear_New = 0;
        }
        tsw->DGear_On = tsw->DGear_New & ~tsw->DGear_Old;
        tsw->DGear_Off = tsw->DGear_Old & ~tsw->DGear_New;

        tsw->RGear_Old = tsw->RGear_New;
        if (pr->on & PDD_DGT_TX) {
            tsw->RGear_New = 1;
        } else {
            tsw->RGear_New = 0;
        }
        tsw->RGear_On = tsw->RGear_New & ~tsw->RGear_Old;
        tsw->RGear_Off = tsw->RGear_Old & ~tsw->RGear_New;

        tsw->Land_Old = tsw->Land_New;
        if (pr->on & PDD_DGT_TY) {
            tsw->Land_New = 1;
        } else {
            tsw->Land_New = 0;
        }
        tsw->Land_On = tsw->Land_New & ~tsw->Land_Old;
        tsw->Land_Off = tsw->Land_Old & ~tsw->Land_New;
    } else {
        {
            Uint8 TAD;

            // The direction buttons override the stick
            if (pr->on & PDD_DGT_KL) {
                TAD = 0;
            } else if (pr->on & PDD_DGT_KR) {
                TAD = 255;
            } else {
                TAD = pr->x1 + 128;
            }

            if (TAD - tsw->AD_H > 0.0f) {
                tsw->AD_H += (int) nlCeil((TAD - tsw->AD_H) * 0.35f);
            } else {
                tsw->AD_H += (int) nlFloor((TAD - tsw->AD_H) * 0.35f);
            }
        }

        tsw->DGear_Old = tsw->DGear_New;
        tsw->RGear_Old = tsw->RGear_New;

        if (Taxi_BACKUP.setup.device_type == 0) {
            if (pr->on & PDD_DGT_TB) {
                tsw->DGear_New = 1;
            } else {
                tsw->DGear_New = 0;
            }
            if (pr->on & PDD_DGT_TA) {
                tsw->RGear_New = 1;
            } else {
                tsw->RGear_New = 0;
            }

            tsw->AD_A = pr->r;
            tsw->AD_B = pr->l;
        } else {
            if (pr->on & PDD_DGT_TR) {
                tsw->DGear_New = 1;
            } else {
                tsw->DGear_New = 0;
            }
            if (pr->on & PDD_DGT_TL) {
                tsw->RGear_New = 1;
            } else {
                tsw->RGear_New = 0;
            }

            // With the pedals on buttons, ease them in and out
            {
                Uint8 TAD;                                  // our name

                if (pr->on & PDD_DGT_TA) {
                    TAD = 255;
                } else {
                    TAD = 0;
                }
                if (TAD - tsw->AD_A > 0.0f) {
                    tsw->AD_A += (int) nlCeil((TAD - tsw->AD_A) * 0.9f);
                } else {
                    tsw->AD_A += (int) nlFloor((TAD - tsw->AD_A) * 0.9f);
                }

                if (pr->on & PDD_DGT_TB) {
                    TAD = 255;
                } else {
                    TAD = 0;
                }
                if (TAD - tsw->AD_B > 0.0f) {
                    tsw->AD_B += (int) nlCeil((TAD - tsw->AD_B) * 0.9f);
                } else {
                    tsw->AD_B += (int) nlFloor((TAD - tsw->AD_B) * 0.9f);
                }
            }
        }

        tsw->DGear_On = tsw->DGear_New & ~tsw->DGear_Old;
        tsw->DGear_Off = tsw->DGear_Old & ~tsw->DGear_New;

        tsw->RGear_On = tsw->RGear_New & ~tsw->RGear_Old;
        tsw->RGear_Off = tsw->RGear_Old & ~tsw->RGear_New;

        tsw->Land_Old = tsw->Land_New;
        if (pr->on & PDD_DGT_TX) {
            tsw->Land_New = 1;
        } else {
            tsw->Land_New = 0;
        }
        tsw->Land_On = tsw->Land_New & ~tsw->Land_Old;
        tsw->Land_Off = tsw->Land_Old & ~tsw->Land_New;

        tsw->View_Old = tsw->View_New;
        if (pr->on & PDD_DGT_TY) {
            tsw->View_New = 1;
        } else {
            tsw->View_New = 0;
        }
        tsw->View_On = tsw->View_New & ~tsw->View_Old;
        tsw->View_Off = tsw->View_Old & ~tsw->View_New;
    }
}

/*
================
ConvertSwitch2

Records held, pressed and released buttons for the second pad in slot 2
================
*/
void ConvertSwitch2(void)
{
    Taxi_Switch *tsw;

    tsw = &TaxiSW[2];
    tsw->Puru2Port = 2;
    tsw->PeriType = PERI_NORMAL;

    tsw->Old = tsw->New;
    tsw->New = peri[2]->on;
    tsw->On = peri[2]->press;
    tsw->Off = peri[2]->release;
}

Taxi_Switch TaxiSW_NULL = {
    0, 0, 0, 0, { 0 },
    128, 0, 0,                                             // Steering centered, both pedals released
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    PERI_NORMAL, 2
};

/*
================
getSwitch

Reads both pads for this frame. Only the first controller steers the taxi and works the pedals
================
*/
void getSwitch(void)
{
    ReadPeri(0);
    ConvertSwitch(0);

    ReadPeri(2);
    ConvertSwitch2();

    Car_ADSet();
}

static float IntrCounterF = 0.0f;

/*
================
TaxiBlankInterrupt

Advances queued speech and counts time in sixtieths of a second, even on a 50 Hz display.
On the PlayStation 2, nlWaitVSync calls this directly
================
*/
Sint32 TaxiBlankInterrupt(void)
{
    Sint32 dstat;

    dstat = gdFsGetDrvStat();
    if (dstat == 6 || dstat == 0) {
        gdFsReqDrvStat();
    }

    pdExecPeripheralServer();
    Voice_Execute();
    ADXT_ExecServer();

    if (_DC_Fog_ColorBK != _DC_Fog_Color) {
        nlFogTableColor(_DC_Fog_Color);
        _DC_Fog_ColorBK = _DC_Fog_Color;
    }
    if (_DC_Fog_DensityBK != _DC_Fog_Density) {
        nlFogDensityF(_DC_Fog_Density);
        _DC_Fog_DensityBK = _DC_Fog_Density;
    }

    if (SystemFlag.DisplayMode != NLA_DISPLAY_15K_PAL50) {
        IntrCounter++;
    } else {
        if (IntrCounter == 0) {
            IntrCounterF = 0.0f;
        }
        IntrCounterF += 1.2f;
        IntrCounter = (int) IntrCounterF;
    }
    return 0;
}

/*
================
usr_gd_err_func

Runs the shutdown sequence for disc errors -23 and -33 unless the memory card is busy.
A soft reset also comes here with error -23
================
*/
void usr_gd_err_func(void *obj, Sint32 errcode)
{
    if (buStat(NowDrive) == (Uint32) BUD_BUSY) {
        return;
    }

    if (errcode == -23 || errcode == -33) {
        {
            Uint8 unit[1] = { 1 };
            Uint8 time[1] = { 20 };

            pdVibSetStopTime(2, unit, time, 1);
        }

        ADXT_Finish();
        CfgExit();
        BupExit();
        syRtcFinish();
        pdExitPeripheral();
        nlExitSystem();
        syMallocFinish();
        syHwFinish();
        _builtin_set_imask(15);
        syBtExit();
    }
}

/*
================
usr_adx_err_func

Counts errors from the ADX sound library. After three errors the frame loop calls the disc error handler
================
*/
void usr_adx_err_func(void *obj, char *msg)
{
    GDERR_COUNT++;
}

/*
================
InitSys

Sets up the display, controls, sound and menus for the demonstration and free play, and plays the films of Sega and Acclaim. CT_MainInit
supplies the motion buffer that the menus use at startup
================
*/
void InitSys(void)
{
    _builtin_set_imask(14);
    nlSetIntrStack(_ISTACK_END);
    syHwInit();

    // The PlayStation 2 always reports an NTSC cable
    switch (syCblCheck()) {
    case SYE_CBL_VGA:
        SystemFlag.DisplayMode = NLA_DISPLAY_31K;
        break;
    case SYE_CBL_NTSC:
        SystemFlag.DisplayMode = NLA_DISPLAY_15K;
        break;
    case SYE_CBL_PAL:
        SystemFlag.DisplayMode = NLA_DISPLAY_15K_PAL50;
        break;
    default:
        for (;;) {
            continue;
        }
    }

    if (SystemFlag.DisplayMode == NLA_DISPLAY_31K) {
        nlInitLibraryDC(0, 0x80, 1);
    } else if (SystemFlag.DisplayMode == NLA_DISPLAY_15K_PAL50) {
        nlSetPalExtMode(NL_PALEXT_HEIGHT_RATIO_1_066);
        nlInitLibraryDC(26, 0x80, 1);
    } else {
        nlInitLibraryDC(9, 0x80, 1);
    }

    _builtin_set_imask(14);
    syHwInit2();
    pdInitPeripheral(0, gMapleRecvBuf, gMapleSendBuf);
    nlInitInterruptDC();
    nlSetIntrFunction(1, TaxiBlankInterrupt);
    _builtin_set_imask(0);

    syRtcInit();
    gdc_DriveInit();
    gdFsEntryErrFuncAll(usr_gd_err_func, NULL);
    ADXT_Init();
    ADXF_Init();
    ADXT_EntryErrFunc(usr_adx_err_func, NULL);
    GDERR_COUNT = 0;

    CheckLanguage();
    MainMode = 0;
    SubMode = 0;
    AdvMode = 1;
    GlbCntr = 0;
    NextAdv = 0;

    Init_EEPROM();
    InitBookkeep();
    Init_EEPROM_AD();
    CfgInit();
    BupInit();

    nd_Init_Puru2();
    nd_Exec_Puru2(TaxiSW[0].Puru2Port);

    if (SystemFlag.DisplayMode == NLA_DISPLAY_15K_PAL50) {
        InitNaolib2();
        nlWaitVSync();
        PALMode = 0;
        PAL_SettingLoop();
        nlLoadDummyTexture();
        InitNaolib3();
    } else {
        InitNaolib();
    }

    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();

    {
        int ret;

        gdc_FileLoad((char *) 0x0CB40000, "AICADRV.BIN", 0);
        ret = nlsndInit((void *) 0x0CB40000, 0);
        if (ret != 0) {
            nlSetFontSize(16, 16);
            nlLocate(10, 12);
            nlPrintf("AICADRV ERR %d", ret);
            nlWaitVSync();
            nlWaitVSync();
            nlSetFontSize(8, 8);
            for (;;) {
                continue;
            }
        }
    }

    gdc_FileLoad((char *) 0x0CB40000, "sndDC0.bin", 0);
    nlsndPackLoad((void *) 0x0CB40000, 0);

    gdc_FileLoad((char *) 0x0CB40000, "sndDC1.bin", 0);
    nlsndPackLoad((void *) 0x0CB40000, 1);

    gdc_FileLoad((char *) 0x0CB40000, "sndDC8.bin", 0);
    nlsndPackLoad((void *) 0x0CB40000, 3);

    nlsndSeqRequest(0x20000000);

    nlsndStreamInit(4, 1, 0);
    gdc_StreamInit();
    Sound_Init();
    Voice_Init();

    nlSetFontSize(16, 16);
    nlLocate(10, 12);
    nlSetFontSize(8, 8);

    Game_No = 0;
    CourseMode = COURSE_ID_COURSE4;

    // the course's collision data goes for the films. A negative number says so, and gdc_CourseLoadAll loads the data again
    Res_PureUnloadAll(gpColData);
    Res_PureLoadAll(gpMPEGData, "main\\mpegNTSC.all", NULL);
    gColLoaded = -abs(gColLoaded);
    PlaySega(0);
    PlayAcclaim(0);

    Rdr_AANoClearEnable(0);
    Rdr_SetBkColour(0, 0, 0);
    Rdr_EndFrame();
    Rdr_StartFrame();
    Rdr_AANoClearEnable(1);

    Res_LoadAll("texDc0.all", NULL);
    Ps2_LoadDc0();
    car_texload();
    PatchPolygon();

    CheckLanguage();
    gpComm = Mem_Malloc(SPRCOMM_SIZE, "Common Menus");
    gpCLang = Mem_Malloc(SPRCLANG_SIZE, "Common Lang Spr");

    // The menu pictures share the space for motion data
    gpMenu = gpMotData;
    gpMLang = (u8 *) gpMenu + SPRMENU_SIZE;
    gpIcon = (u8 *) gpMLang + SPRMLANG_SIZE;
    gdc_SpriteSetInit();
    MotLoadFlag = -1;

    CourseTableSet(CourseMode);
    game_init();
    CoinFlag = NLA_FREEPLAY;
    FreePlay = 1;
    CPUPower = 0.0f;

    SetLight(0x2200, 0x2900);
    SetLightAmbience(0.4f);
    Init_Fog();
    InitMV();
    Init_Adv_Sprite();
    InitRenderTexture2nd(0);
    InitProportionalText(0);
    InitMenu();

    nlSetFontSize(8, 8);
    nd_Init_Puru2();
}

/*
================
NextGame

Restarts the demonstration with the Sega logo on the next frame
================
*/
void NextGame(void)
{
    MainMode = 0;
    SubMode = 0;
}

/*
================
Warning

Displays the Japan-only notice until the game's frame counter passes 60, then returns to the demonstration
================
*/
void Warning(void)
{
    nlSetBackColor(0xFF000000, 0xFF000000, 0xFF000000);
    nlSetFontSize(16, 16);
    nlLocate(1, 4);
    nlPrintf("               WARNING                 \n\n\n");
    nlPrintf("THIS GAME IS TO BE USED ONLY IN JAPAN. \n\n");
    nlPrintf("EXPORT,SALES,DISTRIBUTION AND/OR       \n\n");
    nlPrintf("OPERATION OUTSIDE THIS AREA MAY        \n\n");
    nlPrintf("CONSTITUTE A VIOLATION OF INTERNATIONAL\n\n");
    nlPrintf("LAWS ON COPYRIGHTS AND/OR INDUSTRIAL   \n\n");
    nlPrintf("PROPERTY RIGHTS AND SUBJECT THE        \n\n");
    nlPrintf("VIOLATING PARTY TO LEGAL PROCEEDINGS.  \n\n\n");
    nlPrintf("                 SEGA ENTERPRISES,LTD. ");
    nlSetFontSize(8, 8);

    if (GlbCntr > 60) {
        MainMode = 0;
        SubMode = 0;
    }
}

// MainMode indexes this table. Each empty slot takes one frame to skip
static void *const EventTable[] = {
    Advtise, Game, Warning, Menu,
    NULL, NULL, NULL, NextGame
};

char Pause_OnKey = 0;
char Pause_OldKey = 0;

/*
================
CT_MainInit

Reserves space for the course, movies and sprites and starts the game at the Sega logo.
Ps2_GameMemInit must read the file sizes first
================
*/
void CT_MainInit(void)
{
    Pause = 0;
    TaxiSW[0] = TaxiSW_NULL;
    TaxiSW[1] = TaxiSW_NULL;
    TaxiSW[2] = TaxiSW_NULL;
    LOCATION = 0;

    // Movies use the same space as the course, its sprites and the collision data
    gpBlockData = Mem_Malloc(0x2C0000 + SPRGAME_SIZE + SPRLANG_SIZE + COL_DATA_LEN, "Block Data");
    gpColData = (u8 *) gpBlockData + 0x2C0000 + SPRGAME_SIZE + SPRLANG_SIZE;
    gpMPEGData = gpBlockData;
    gpMPEGPlayback = (u8 *) gpMPEGData + MPEG_SIZE;

    gpPolData = Mem_Malloc(POL_DATA_LEN, "POL Data");
    gpTexData = Mem_Malloc(TEX_DATA_LEN, "TEX Data");
    gpObjData = Mem_Malloc(OBJ_DATA_LEN, "Object Collision Data");
    gpSplData = Mem_Malloc(SPL_DATA_LEN, "Spline Data");
    gpLandmark = Mem_Malloc(0x10000, "Landmark Sprite");
    gpMotData = Mem_Malloc(MOT_DATA_LEN, "Motion Data");
    gpShadowData = Mem_Malloc(SHAD_DATA_LEN, "Shadow Data");

    // The sound samples use the collision buffer during startup
    Res_PureLoadAll(gpColData, "main\\samples.all", NULL);
    InitSys();

    if (NowLanguage == _LANG_JAPANESE) {
        LOCATION = 0;
    } else {
        LOCATION = 1;
    }

    LoadBigOne(NL_thd_tex0);

    TaxiSW[0] = TaxiSW_NULL;
    TaxiSW[1] = TaxiSW_NULL;
    TaxiSW[2] = TaxiSW_NULL;
}

/*
================
CT_LoopAFrame

Runs one frame of the current mode. Input, file loading and sound continue even while skipping an empty mode
================
*/
void CT_LoopAFrame(void)
{
    void (*func)();

    getSwitch();
    nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
    CheckDrive();

    func = EventTable[MainMode & 7];
    if (!func) {
        MainMode++;
        SubMode = 0;
    } else {
        (*func)();
    }

    PutVMSMessage();
    nd_Exec_Puru2(TaxiSW[0].Puru2Port);
    gdc_FileLoadExec();
    Sound_Execute();

    GlbCntr++;
    if (GDERR_COUNT >= 3) {
        gdc_Err();
    }

    nlSysMetricsStart();
    nlWaitVSync();
    nlLoadCorePaletteData();
}
