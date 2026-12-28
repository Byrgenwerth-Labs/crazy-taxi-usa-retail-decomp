// main.c -- where the program starts: it sets everything up, then runs the game frame by frame. Also the films before the title, messages on the
// screen, measuring aids of the programmers, and a timer that calls functions at intervals

#include "common.h"
#include "timer.h"
#include "vecmat.h"

void Rdr_PrimLine(sVec3 *p1, sVec3 *p2, u8 r1, u8 g1, u8 b1, u8 a1, u8 r2, u8 g2, u8 b2, u8 a2);    // functions.h says why it isn't there

static void CT_Update_Fog(void);
static void DebugInfo(u32 time, u32 msec, s32 count, s32 frameTime);
static int Main_LoadIrxMod(void);
static void LegalScreen(void);
static void DrawBar(f32 sx, f32 sy, s32 count, u32 rgb);
static void ProcessInput(void);
static int SysTimerHandler(int cause, void *pStore, void *pEPC);
static void ProfileHandler(void);

u32 gUpdateCamera = 1;
static u32 gAssertReady = 0;    // Err_AssertFail can show its message on the screen. Nothing sets it
s32 gStream[5] = { -1, -1, -1, -1, -1 };
s32 gMusicOn = 1;
s32 gVoicesOn = 1;
s32 gSndInitFlag = 0;
u32 gReverbOn = 1;

sRdrCamera gCamera;
sAngle3 gCamRot;
sFnt *gpFnt;
sFntCtrl gFntCtrl;
static u32 gMemAvail;
u32 gMemSize32;    // what is left of 32 MB behind the program: the development machines have more
sGfxTexture *gpWhiteTexture;
char g_enterNum[10];
struct sysTimerClass sysTimerVarG;
struct profileClass profileVarG;
int interruptPC;

/*
================
main

Sets everything up, then runs the game: each turn is one frame. When the streams can't be set up the screen stays red
================
*/
int main(void)
{
    u32 lastTime;
    s32 startCount;
    u32 time = 0;
    u32 msec;
    s32 frameTime;
    sVec3 pos;    // unused in the original as well
    sVec3 screenPos;    // unused in the original as well

    Mem_Init(gMemSize);
    gMemSize32 = (0x1FF0000 - gMemStart) & ~1023;

    Timer_Init(SCE_GS_NTSC);

    Rdr_Init(640, 256, SCE_GS_NTSC, 1);
    Rdr_SkinInit();
    sceGsSyncV(0);
    Rdr_GifClearVram();

    LegalScreen();

    Math_Init();
    TSH_Init();

    Main_LoadIrxMod();
    Res_Init(gpLegalScreen);
    Inp_Init();
    Snd_Init(0, 4);

    Strm_Init(8, 4, STRM_CD);

    if (Strm_CreateStream(0, 0, 0x40000, STRM_AUDIO_BANK) == -1
            || Strm_CreateStream(1, 1, 0x10000, STRM_AUDIO_BANK) == -1
            || Strm_CreateStream(2, 1, 0x10000, STRM_AUDIO_BANK) == -1
            || Strm_CreateStream(3, 1, 0x10000, STRM_AUDIO_BANK) == -1
            || Strm_CreateStream(4, 1, 0x10000, STRM_AUDIO_BANK) == -1
            || Strm_CreateStream(5, 0, 0x10000, STRM_FILE) == -1
            || Strm_CreateStream(6, 2, 0x50000, STRM_DATA) == -1
            || Strm_CreateStream(7, 3, 0x10000, STRM_DATA) == -1) {
        goto error;
    }

    Strm_OpenSource(1, "\\res\\ads\\voice.str");
    Strm_OpenSource(0, "\\res\\ads\\music.str");
    Strm_OpenSource(7, "\\res\\strm\\landac.str");

    // wait until all three are open
    Strm_GetState(1, 1, NULL);
    Strm_GetState(0, 1, NULL);
    Strm_GetState(7, 1, NULL);

    Ps2_GameMemInit();

    Res_LoadAll("main\\misc.all", NULL);
    Rdr_ShadowInit();

    gpWhiteTexture = Res_Load("white.tex", NULL, "sGfxTexture");
    Gfx_TexConstruct(gpWhiteTexture);

    gStream[0] = Snd_StreamInit(0, 2, gSndInitFlag);
    gStream[1] = Snd_StreamInit(1, 1, gSndInitFlag);
    gStream[2] = Snd_StreamInit(2, 1, gSndInitFlag);
    gStream[3] = Snd_StreamInit(3, 1, gSndInitFlag);
    gStream[4] = Snd_StreamInit(4, 1, gSndInitFlag);

    Ps2mc_Init();

    Res_LoadAll("main\\colours.all", NULL);
    Rdr_TexInitClutSwap();

    Mem_Log();

    Rdr_SetupCamera(&gCamera, 0x2AAA, &gNullVec3);
    Rdr_UseCamera(&gCamera);

    while (sceGsSyncV(0) == 0) {
    }

    Rdr_EndFrame();
    Rdr_StartFrame();

    CT_MainInit();

    Rdr_EndFrame();
    Rdr_GifClearVram();
    Rdr_AANoClearEnable(0);

    while (1) {
        lastTime = time;

        Timer_Update();
        startCount = gTimer.counter;
        time = Timer_GetTime();
        msec = time - lastTime;

        // BUG: the argument is missing, so the function gets what is in the register
        Inp_FrameUpdate();
        Snd_Update();
        if (MainMode == 3) {
            Ps2mc_Update();
        }

        Rdr_StartFrame();

        frameTime = Timer_GetTime();

        gNoHighShadows = 0;

        // the credits run every other frame, keeping the last picture
        if ((gRdr.frameNumber & 1) && MainMode == 1 && SubMode == 13) {
            gRdr_FsNoClear = 1;
        } else {
            gRdr_FsNoClear = 0;
            CT_Update_Fog();
            CT_LoopAFrame();
        }

        // shadows, the order of the transparent objects and the echo depend on what is being played
        gRdr.shadowsOn = 0;
        gRdrShadWorldOn = 0;
        gAlphaObjectSort = 0;

        if ((MainMode == 1 && (SubMode == 1 || SubMode == 7 || SubMode == 13)) || (MainMode == 0 && SubMode == 3)) {
            gRdr.shadowsOn = 1;
            if (CourseMode != 2) {
                gRdrShadWorldOn = 1;
            } else if (MiniGame_No == BOX_BALLOONS) {
                gAlphaObjectSort = 1;
            }

            if (gReverbOn) {
                Snd_SetEffectVolume(1, 0);
                gReverbOn = 0;
            }
        } else if (!gReverbOn) {
            Snd_SetEffectVolume(1, 767);
            gReverbOn = 1;
        }

        Timer_Update();
        frameTime = Timer_GetTime() - frameTime;
        startCount = gTimer.counter - startCount;

        DebugInfo(time, msec, startCount, frameTime);

        Rdr_EndFrame();
    }

error:
    Rdr_Init(640, 256, SCE_GS_PAL, 1);
    Rdr_SetBkColour(255, 0, 0);

    while (1) {
        Rdr_StartFrame();
        Rdr_EndFrame();
    }
}

/*
================
CT_Update_Fog

Gives the renderer the game's fog, half as bright. Only while a game is played
================
*/
static void CT_Update_Fog(void)
{
    if (MainMode == 1) {
        if (Fog_Manager) {
            gRdr.fogOn = 1;

            gRdr.fogR = now_fog._r * 0.5f;
            gRdr.fogG = now_fog._g * 0.5f;
            gRdr.fogB = now_fog._b * 0.5f;

            if (Fog_Manager == 3) {
                gRdr.fogStart = 300.0f;
                gRdr.fogEnd = 1600.0f;
            } else {
                gRdr.fogStart = 0.0f;
                gRdr.fogEnd = (3500.0f - now_fog.density) * 0.3f;
            }
        } else {
            gRdr.fogOn = 0;
        }
    } else {
        gRdr.fogOn = 0;
    }
}

/*
================
DrawBox

Joins the corners of a cube around a place with green lines, each with each
================
*/
static void DrawBox(sVec3 *pos)
{
    sVec3 vec;
    sVec3 pos1;
    sVec3 pos2;
    u32 lp;
    u32 lp2;    // our name
    static sVec3 corner[8] = {
        { -0.5f, 0.5f, -0.5f },
        { -0.5f, 0.5f, 0.5f },
        { 0.5f, 0.5f, -0.5f },
        { 0.5f, 0.5f, 0.5f },
        { -0.5f, -0.5f, -0.5f },
        { -0.5f, -0.5f, 0.5f },
        { 0.5f, -0.5f, -0.5f },
        { 0.5f, -0.5f, 0.5f }
    };

    for (lp = 0; lp < 8; lp++) {
        for (lp2 = lp + 1; lp2 < 8; lp2++) {
            // BUG: &pos is the address of the pointer. pos was meant
            Vec3_Add(&pos1, &pos, &corner[lp]);
            Vec3_Add(&pos2, &pos, &corner[lp2]);
            Vec3_Sub(&vec, &pos1, &pos2);
            Rdr_PrimLine(&pos1, &pos2, 0, 128, 0, 128, 0, 128, 0, 128);
        }
    }
}

/*
================
DebugInfo

Only looks how much memory is free: this version shows nothing
================
*/
static void DebugInfo(u32 time, u32 msec, s32 count, s32 frameTime)
{
    sVec3 pos;    // unused in the original as well
    char str[256];

    Mem_GetFree(&gMemAvail, NULL);
}

// for the I/O processor: "+" loads a module from the disc, "-" from the programmer's computer
static char *irx_list[] = { "+SIO2MAN", "+PADMAN", "+LIBSD", "+SDRDRV", "+MCMAN", "+MCSERV", "+MAIN" };

/*
================
Main_LoadIrxMod

Starts the I/O processor anew with Sony's modules from the disc and loads those of irx_list. Returns 0 if one can't be loaded
================
*/
static int Main_LoadIrxMod(void)
{
    char irx_name[256];
    int cn;

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdCD);

    while (!sceSifRebootIop("cdrom0:\\IOPRP214.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }

    sceSifInitRpc(0);
    sceCdInit(SCECdINIT);
    sceCdMmode(SCECdCD);
    sceFsReset();

    for (cn = 0; cn < sizeof(irx_list) / sizeof(irx_list[0]); cn++) {
        char *irx = irx_list[cn];

        irx_name[0] = 0;

        if (*irx == '+') {
            strcpy(irx_name, "cdrom0:\\");
            irx++;
        } else if (*irx == '-') {
            strcpy(irx_name, "host0:/dev/ct/game/main/");
            irx++;
        }

        strcat(irx_name, irx);
        strcat(irx_name, ".IRX");
        strcat(irx_name, ";1");

        if (sceSifLoadModule(irx_name, 0, NULL) < 0) {
            printf("loading %s.irx failed\n", irx);
            return 0;
        }
    }

    sceCdDiskReady(0);

    return 1;
}

/*
================
ps2_MoveScreen

Copies the middle half of the picture that is being drawn to its left half, in five strips. The credits do this, to have the right half for their text
================
*/
void ps2_MoveScreen(void)
{
    sRdrSprite spr;    // our name
    s32 lp;    // our name

    memset(&spr, 0, sizeof(spr));
    spr.width = 1024;
    spr.height = 512;
    spr.pTexture = TEXTURE_THIS_FRAME;
    spr.listType = 5;
    spr.attr = 0x20705;
    spr.baseColour = 0x808080;
    spr.screenZ = 11.0f;
    spr.zoomX = 64.0f / 1024.0f;
    spr.zoomY = 1.0f;

    for (lp = 0; lp < 5; lp++) {
        spr.screenX = lp * 64;
        spr.screenY = 0.0f;
        spr.u0 = lp * (64.0f / 1024.0f) + 160.0f / 1024.0f;
        spr.v0 = 1.0f;
        spr.u1 = lp * (64.0f / 1024.0f) + 224.0f / 1024.0f;
        spr.v1 = 0.0f;
        spr.trnsl = 1.0f;
        Rdr_SpritePut(&spr);
    }
}

/*
================
ps2_BlurInPreviousFrame

Lays the left half of the frame before over that of this one, brownish and see-through. colour isn't used: the one that the only caller passes stands in
here as well
================
*/
void ps2_BlurInPreviousFrame(u32 colour)
{
    sRdrSprite spr;    // our name

    memset(&spr, 0, sizeof(spr));
    spr.width = 1024;
    spr.height = 256;
    spr.pTexture = TEXTURE_LAST_FRAME;
    spr.listType = 2;
    spr.attr = 0x20705;
    spr.baseColour = 0x736640;
    spr.screenZ = 11.0f;
    spr.zoomX = 320.0f / 1024.0f;
    spr.zoomY = 2.0f;
    spr.screenX = 0.0f;
    spr.screenY = 0.0f;
    spr.u0 = 0.0f;
    spr.v0 = 1.0f;
    spr.u1 = 320.0f / 1024.0f;
    spr.v1 = 0.0f;
    spr.trnsl = 0.7f;
    Rdr_SpritePut(&spr);
}

/*
================
ps2_DrawRect

Draws a flat rectangle of the given colour from (x0, y0) to (x1, y1)
================
*/
void ps2_DrawRect(int x0, int y0, int x1, int y1, u32 colour)
{
    sRdrSprite spr;    // our name

    memset(&spr, 0, sizeof(spr));
    spr.listType = 5;
    spr.attr = 0x20705;
    spr.baseColour = colour;
    spr.screenX = x0;
    spr.screenY = y0;
    spr.screenZ = 10.0f;
    spr.zoomX = x1 - x0;
    spr.zoomY = y1 - y0;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.trnsl = 1.0f;
    spr.width = 1;
    spr.height = 1;
    spr.pTexture = gpWhiteTexture;

    Rdr_SpritePut(&spr);
}

/*
================
LegalScreen

Shows the picture with the notes on rights, which consists of six textures, while the game loads
================
*/
static void LegalScreen(void)
{
    sRdrSprite spr;
    sGfxTexture *pTex[6];

    pTex[0] = gpLegalScreen = (sGfxTexture *) ct_lscr_1_tex;
    pTex[1] = (sGfxTexture *) ct_lscr_2_tex;
    pTex[2] = (sGfxTexture *) ct_lscr_3_tex;
    pTex[3] = (sGfxTexture *) ct_lscr_4_tex;
    pTex[4] = (sGfxTexture *) ct_lscr_5_tex;
    pTex[5] = (sGfxTexture *) ct_lscr_6_tex;

    Gfx_TexConstruct(pTex[0]);
    Gfx_TexConstruct(pTex[1]);
    Gfx_TexConstruct(pTex[2]);
    Gfx_TexConstruct(pTex[3]);
    Gfx_TexConstruct(pTex[4]);
    Gfx_TexConstruct(pTex[5]);

    memset(&spr, 0, sizeof(spr));
    spr.listType = 5;
    spr.attr = 0x20705;
    spr.baseColour = -1;
    spr.screenZ = 0.01f;
    spr.width = pTex[0]->wd;
    spr.height = pTex[0]->ht;
    spr.zoomX = 1.0f;
    spr.zoomY = 1.0f;

    while (sceGsSyncV(0) == 0) {
    }

    Rdr_StartFrame();

    spr.screenX = 0.0f;
    spr.screenY = -20.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[0];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    spr.screenX = 256.0f;
    spr.screenY = -20.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[1];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    spr.screenX = 512.0f;
    spr.screenY = -20.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[2];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    spr.screenX = 0.0f;
    spr.screenY = 236.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[3];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    spr.screenX = 256.0f;
    spr.screenY = 236.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[4];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    spr.screenX = 512.0f;
    spr.screenY = 236.0f;
    spr.u0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.pTexture = pTex[5];
    spr.v0 = 0.0f;
    Rdr_SpritePut(&spr);

    Rdr_AANoClearEnable(1);
    Rdr_EndFrame();
    Rdr_StartFrame();
}

s32 gMPEGSampleID = -1;    // the sound of the film with Acclaim's sign

/*
================
PlaySega

Plays the film with Sega's sign. With skip, Start ends it: the result is 0 then, otherwise 1
================
*/
int PlaySega(int skip)
{
    u8 *pMpeg;    // our name
    u32 lenMpeg;
    s32 term;
    s32 movieID;
    int ret = 1;    // our name

    Mpeg_Init();
    pMpeg = Res_Load("sega_ntsc.ipu", &lenMpeg, "MPEG Data");
    movieID = Mpeg_AddMovie(pMpeg, lenMpeg, 0, 0, gpMPEGPlayback);

    Rdr_AANoClearEnable(0);

    // the film has half as many lines as the game's picture
    gRdr.drawHt = 256;
    gRdr.fsAA = 0;
    Rdr_EndFrame();
    Rdr_StartFrame();

    term = 0;
    while (!term) {
        if (Mpeg_GetMovieStatus(movieID) == 2) {
            term = 1;
        }

        Mpeg_PlayFirstMovie();
        Rdr_EndFrame();
        Rdr_StartFrame();
        // BUG: the argument is missing, so the function gets what is in the register
        Inp_FrameUpdate();
        if (skip) {
            sInput *pPad = Inp_GetDevice(0, 0);    // our name

            if (pPad->states > 11 && pPad->state[11] >> 8) {
                ret = 0;
                break;
            }
        }
    }

    Mpeg_Term();

    gRdr.fsAA = 1;
    gRdr.drawHt = 512;
    sceGsSyncV(0);
    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    Rdr_GifClearVram();
    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    Rdr_AANoClearEnable(1);
    Rdr_EndFrame();
    Rdr_StartFrame();
    return ret;
}

u32 gClearFlag = 0;    // PlayAcclaim has been called before

/*
================
PlayAcclaim

Plays the film with Acclaim's sign and its sound. With skip, Start ends it: the result is 0 then, otherwise 1
================
*/
int PlayAcclaim(int skip)
{
    int ret = 1;    // our name
    u8 *pMpeg;    // our name
    u32 lenMpeg;
    s32 term;
    s32 movieID;
    sSndSource *pSnd;

    Mpeg_Init();
    pMpeg = Res_Load("ct_Acclaim_NTSC.ipu", &lenMpeg, "MPEG Data");
    movieID = Mpeg_AddMovie(pMpeg, lenMpeg, 0, 0, gpMPEGPlayback);

    if (gMPEGSampleID == -1) {
        gMPEGSampleID = Snd_AddSample("ctlogo.smp");
    }
    pSnd = Snd_AddSource(gMPEGSampleID);

    Rdr_AANoClearEnable(0);

    gRdr.drawHt = 256;
    gRdr.fsAA = 0;
    Rdr_EndFrame();
    Rdr_StartFrame();

    term = 0;
    while (!term) {
        if (Mpeg_GetMovieStatus(movieID) == 2) {
            term = 1;
            Snd_RemoveSource(pSnd);
        }

        Mpeg_PlayFirstMovie();
        Snd_Update();
        Rdr_EndFrame();
        Rdr_StartFrame();
        // BUG: the argument is missing, so the function gets what is in the register
        Inp_FrameUpdate();
        if (skip) {
            sInput *pPad = Inp_GetDevice(0, 0);    // our name

            if (pPad->states > 11 && pPad->state[11] >> 8) {
                Snd_RemoveSource(pSnd);
                ret = 0;
                break;
            }
        }
    }

    Mpeg_Term();

    gRdr.fsAA = 1;
    gRdr.drawHt = 512;
    sceGsSyncV(0);
    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    Rdr_GifClearVram();
    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    Rdr_AANoClearEnable(0);
    Rdr_SetBkColour(0, 0, 0);
    Rdr_EndFrame();
    Rdr_StartFrame();
    Rdr_EndFrame();
    Rdr_StartFrame();
    Rdr_AANoClearEnable(1);
    Rdr_EndFrame();
    Rdr_StartFrame();
    return ret;
}

/*
================
Err_message

Shows a message until X is pressed on the first controller
================
*/
void Err_message(char *message)
{
    char str[256];    // unused in the original as well
    sInput *pPad = Inp_GetDevice(0, 0);

    while (1) {
        // BUG: the argument is missing, so the function gets what is in the register
        Inp_FrameUpdate();
        Rdr_StartFrame();

        Rdr_FntPrintf(&gFntCtrl, 40, 100, message);
        Rdr_FntPrintf(&gFntCtrl, 40, 156, "Press X to continue");

        Rdr_EndFrame();

        if (pPad->states > 6 && pPad->state[6] >> 8) {
            return;
        }
    }
}

/*
================
Err_AssertFail

Does nothing in this version
================
*/
BOOL Err_AssertFail(char *FileName, int Line)
{
}

/*
================
GetMusicSoundState

Lets the player switch the music, the voices and parts of the streaming off and on again, until X is pressed. For tests: nothing calls it
================
*/
void GetMusicSoundState(void)
{
    char str[256];    // unused in the original as well
    sInput *pPad = Inp_GetDevice(0, 0);

    while (1) {
        // BUG: the argument is missing, so the function gets what is in the register
        Inp_FrameUpdate();
        Rdr_StartFrame();

        if (gMusicOn) {
            Rdr_FntPrintf(&gFntCtrl, 40, 100, "Music On - turn off with L1");
        } else {
            Rdr_FntPrintf(&gFntCtrl, 40, 100, "Music Off - turn on with L1");
        }

        if (gVoicesOn) {
            Rdr_FntPrintf(&gFntCtrl, 40, 126, "Voices On - turn off with R1");
        } else {
            Rdr_FntPrintf(&gFntCtrl, 40, 126, "Voices Off - turn on with R1");
        }

        switch (gSndInitFlag) {
        case 0:
            Rdr_FntPrintf(&gFntCtrl, 40, 152, "Sound Init = Normal - toggle with R2");
            break;

        case 1:
            Rdr_FntPrintf(&gFntCtrl, 40, 152, "Sound Init = No Read - toggle with R2");
            break;

        case 2:
            Rdr_FntPrintf(&gFntCtrl, 40, 152, "Sound Init = No Trans - toggle with R2");
            break;

        case 4:
            Rdr_FntPrintf(&gFntCtrl, 40, 152, "Sound Init = No Play - toggle with R2");
            break;
        }

        Rdr_FntPrintf(&gFntCtrl, 40, 200, "Press X to continue");

        Rdr_EndFrame();

        if (pPad->states > 2 && (pPad->state[2] & 1)) {
            gMusicOn = !gMusicOn;
        }
        if (pPad->states > 3 && (pPad->state[3] & 1)) {
            gVoicesOn = !gVoicesOn;
        }
        if (pPad->states > 1 && (pPad->state[1] & 1)) {
            if (gSndInitFlag == 0) {
                gSndInitFlag = 1;
            } else {
                gSndInitFlag <<= 1;
                if (gSndInitFlag == 8) {
                    gSndInitFlag = 0;
                }
            }
        }

        if (pPad->states > 6 && (pPad->state[6] & 1)) {
            return;
        }
    }
}

u32 worstFps = 2000;    // the lowest number of frames in a second so far
s32 worstFrameTime = 0;    // the longest time of a frame so far, in ticks of the clock

/*
================
PRBInfo

Shows how fast the game runs: frames in a second, the time that a frame takes, the worst values, and a bar. count is what the clock has counted
in this frame, msec the time since the last one
================
*/
void PRBInfo(u32 time, u32 msec, s32 count, s32 frameTime)
{
    char str[256];
    u32 fps;

    fps = msec ? 1000 / msec : 2000;

    if (fps < worstFps) {
        worstFps = fps;
    }
    if (frameTime > worstFrameTime) {
        worstFrameTime = frameTime;
    }

    sprintf(str, "FPS : %2d (Worst %2d)", fps, worstFps);
    Rdr_FntPrintf(&gFntCtrl, 18, 20, str);

    sprintf(str, "Frame Time : %d (Worst %2d)", frameTime, worstFrameTime);
    Rdr_FntPrintf(&gFntCtrl, 18, 40, str);

    DrawBar(25.0f, 0.0f, count, 0xFF0000);
}

/*
================
DrawBar

Shows a time as a bar from the top of the screen: the full height is one picture of the television, 262.5 lines
================
*/
static void DrawBar(f32 sx, f32 sy, s32 count, u32 rgb)
{
    f32 percent;
    f32 wd;
    f32 ht;
    sRdrSprite spr;

    percent = (count * 100.0f) / 262.5f;
    wd = 6.0f;
    ht = (gRdr.drawHt * percent) / 100.0f;

    memset(&spr, 0, sizeof(spr));
    spr.listType = 5;
    spr.attr = 0x20705;
    spr.baseColour = rgb;
    spr.screenX = sx;
    spr.screenY = sy;
    spr.screenZ = 0.01f;
    spr.zoomX = wd;
    spr.zoomY = ht;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.trnsl = 1.0f;
    spr.width = 1;
    spr.height = 1;
    spr.pTexture = gpWhiteTexture;

    Rdr_SpritePut(&spr);
}

/*
================
DrawMemBar

Shows how full the memory is: used above, free below, and a line where a console's 32 MB end. The background flashes when more is in use
================
*/
static void DrawMemBar(void)
{
    float used;
    u32 count;
    sRdrSprite spr;

    used = (float) gMemAvail / (float) gMemSize;
    if (used < 0.0f) {
        used = 0.0f;
    }
    if (used > 1.0f) {
        used = 1.0f;
    }
    used = 1.0f - used;
    count = used * 200.0f;

    memset(&spr, 0, sizeof(spr));
    spr.listType = 2;
    spr.attr = 0x20705;
    spr.baseColour = 0;
    spr.screenX = 600.0f;
    spr.screenY = 20.0f;
    spr.screenZ = 0.01f;
    spr.zoomX = 20.0f;
    spr.zoomY = 204.0f;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.trnsl = 0.333f;
    spr.width = 1;
    spr.height = 1;
    spr.pTexture = gpWhiteTexture;

    Rdr_SpritePut(&spr);

    if (gMemSize - gMemAvail > gMemSize32) {
        if (gRdr.frameNumber % 50 < 25) {
            spr.trnsl = 0.8f;
        }
    }

    spr.screenX += 2.0f;
    spr.screenY += 2.0f;
    spr.zoomX -= 4.0f;
    spr.zoomY = count;
    spr.baseColour = 0x800000;
    Rdr_SpritePut(&spr);

    spr.trnsl = 0.333f;
    spr.baseColour = 0x8000;
    spr.screenY += count;
    spr.zoomY = 200 - count;
    Rdr_SpritePut(&spr);

    used = (float) gMemSize32 / (float) gMemSize;
    if (used < 0.0f) {
        used = 0.0f;
    }
    if (used > 1.0f) {
        used = 1.0f;
    }
    count = used * 200.0f;
    spr.screenY = count + 22;
    spr.zoomY = 2.0f;
    spr.trnsl = 0.666f;
    spr.listType = 2;
    spr.baseColour = 0x808080;
    Rdr_SpritePut(&spr);
}

/*
================
DrawStreamBar

Shows how full the buffer of a stream is. The colour says what the stream does: idle, an error, or loading data or sound
================
*/
static void DrawStreamBar(int stream, eStrm_Type type, int state, int percent)
{
    u32 color;
    sRdrSprite spr;

    if (state <= STRM_IDLE) {
        if (state == STRM_IDLE) {
            color = 0x8000;
        } else {
            color = 0x800000;
        }
    } else {
        switch (type) {
        case STRM_DATA:
        case STRM_FILE:
            color = 0x80;
            break;
        case STRM_AUDIO:
        case STRM_AUDIO_BANK:
            color = 0x4080;
            break;
        }
    }

    percent /= 2;

    memset(&spr, 0, sizeof(spr));
    spr.listType = 2;
    spr.attr = 0x20705;
    spr.baseColour = 0;
    spr.screenX = 408 + stream * 32;
    spr.screenY = 408.0f;
    spr.screenZ = 0.01f;
    spr.zoomX = 20.0f;
    spr.zoomY = 52.0f;
    spr.u0 = 0.0f;
    spr.v0 = 0.0f;
    spr.u1 = 1.0f;
    spr.v1 = 1.0f;
    spr.trnsl = 0.25f;
    spr.width = 1;
    spr.height = 1;
    spr.pTexture = gpWhiteTexture;

    Rdr_SpritePut(&spr);

    spr.baseColour = color;
    spr.screenX += 2.0f;
    spr.screenY += 2.0f;
    spr.zoomX -= 4.0f;
    spr.zoomY = percent;
    spr.trnsl = 0.75f;
    Rdr_SpritePut(&spr);
}

// guess: for a viewer of animations. Nothing uses them
s32 g_animOffset = 278;
s32 g_charOffset = 59;
u32 g_animOverride = 0;
u32 g_enterAnim = 0;
u32 g_enterChar = 0;
u32 g_enterChars = 0;
u32 g_useSkins = 0;
u32 g_useGusAnim = 0;
u32 g_dumpMatricies = 0;

/*
================
ProcessInput

Does nothing with the controllers any longer
================
*/
static void ProcessInput(void)
{
    char str[50];    // unused in the original as well
    sVec3 look;    // unused in the original as well
    sVec3 look_x;    // unused in the original as well
    sVec3 look_y;    // unused in the original as well
    sVec3 look_z;    // unused in the original as well

    Inp_GetDevice(1, 0);
    Inp_GetDevice(2, 0);
    Inp_GetDevice(3, 0);
}

/*
================
SysTimerInit

Starts the timer. Its interrupt comes once a second as long as no function waits for it
================
*/
void SysTimerInit(void)
{
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    pSysTimerVars->lastTicks = 15750;
    pSysTimerVars->tickTime = 0;
    pSysTimerVars->tickTimeCarry = 0;
    pSysTimerVars->pSysTimerList = NULL;

    pSysTimerVars->eventHandle = AddIntcHandler2(INTC_TIM0, SysTimerHandler, 0, &pSysTimerVars->programCounter);

    *T0_COMP = 15750;
    *T0_COUNT = 0;
    *T0_MODE = 0x183;    // count lines of the picture, start, interrupt at T0_COMP

    EnableIntc(INTC_TIM0);
}

/*
================
SysTimerTerm

Ends the timer
================
*/
void SysTimerTerm(void)
{
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    RemoveIntcHandler(INTC_TIM0, pSysTimerVars->eventHandle);
    DisableIntc(INTC_TIM0);
}

/*
================
SysTimerHandler

The timer's interrupt: keeps the place in the program that it came from in *pStore, for the profiler, brings the time up to date, calls each
function that is due, and sets the timer to the next one
================
*/
static int SysTimerHandler(int cause, void *pStore, void *pEPC)
{
    s32 nextInterruptTick;
    sSysTimer *pSysTimer;
    sSysTimer *pNextSysTimer;
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    *(int *) pStore = (int) pEPC;

    pSysTimerVars->tickTime += pSysTimerVars->lastTicks;
    if (pSysTimerVars->tickTime > 0x200000) {
        pSysTimerVars->tickTime -= 0x200000;
        pSysTimerVars->tickTimeCarry++;
    }

    nextInterruptTick = 15750;
    pSysTimer = pSysTimerVars->pSysTimerList;
    while (pSysTimer) {
        pNextSysTimer = pSysTimer->pNext;

        pSysTimer->dueTick -= pSysTimerVars->lastTicks;
        if (pSysTimer->dueTick <= 0) {
            pSysTimer->dueTick += pSysTimer->frequency;
            pSysTimer->pFnCallback();
        }

        if (pSysTimer->dueTick < nextInterruptTick) {
            nextInterruptTick = pSysTimer->dueTick;
        }

        pSysTimer = pNextSysTimer;
    }

    pSysTimerVars->lastTicks = nextInterruptTick;

    *T0_COMP = nextInterruptTick;
    *T0_MODE = 0;
    *T0_COUNT = 0;
    *T0_MODE = 0x583;    // the same as in SysTimerInit, and forget the interrupt that was

    ExitHandler();
    return 0;
}

/*
================
SysTimerAdd

Lets the interrupt call a function so many times a second. pNewTimer belongs to the timer until SysTimerRemove
================
*/
void SysTimerAdd(sSysTimer *pNewTimer, void (*pFnCallback)(), u32 frequency)
{
    s32 nextInterruptTick;
    tTime tickTime;
    sSysTimer *pSysTimer;
    sSysTimer *pNextSysTimer;
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    pNewTimer->pNext = pSysTimerVars->pSysTimerList;
    pNewTimer->frequency = 15750 / frequency;
    pNewTimer->dueTick = pSysTimerVars->lastTicks;
    pNewTimer->pFnCallback = pFnCallback;

    DisableIntc(INTC_TIM0);

    pSysTimerVars->pSysTimerList = pNewTimer;

    tickTime = *T0_COUNT;
    pSysTimerVars->tickTime += tickTime;

    pSysTimer = pNewTimer;
    nextInterruptTick = 0xFFFF;

    pSysTimerVars->lastTicks = tickTime;

    while (pSysTimer) {
        pNextSysTimer = pSysTimer->pNext;

        pSysTimer->dueTick -= pSysTimerVars->lastTicks;
        if (pSysTimer->dueTick <= 0) {
            pSysTimer->dueTick += pSysTimer->frequency;
            pSysTimer->pFnCallback();
        }

        if (pSysTimer->dueTick < nextInterruptTick) {
            nextInterruptTick = pSysTimer->dueTick;
        }

        pSysTimer = pNextSysTimer;
    }

    pSysTimerVars->lastTicks = nextInterruptTick;

    *T0_COMP = nextInterruptTick;
    *T0_COUNT = 0;

    EnableIntc(INTC_TIM0);
}

/*
================
SysTimerRemove

The interrupt doesn't call this one's function any longer
================
*/
void SysTimerRemove(sSysTimer *pSysTimer)
{
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;
    sSysTimer **ppSysTimer;

    ppSysTimer = &pSysTimerVars->pSysTimerList;
    while (*ppSysTimer == NULL) {    // BUG: the wrong way round, it stops at the first timer of the list: those in front of this one go, too
        if (*ppSysTimer == pSysTimer) {
            break;
        }
        ppSysTimer = &(*ppSysTimer)->pNext;
    }

    DisableIntc(INTC_TIM0);
    *ppSysTimer = pSysTimer->pNext;
    EnableIntc(INTC_TIM0);
}

/*
================
SysTimerGet

The time since the start in milliseconds
================
*/
tTime SysTimerGet(void)
{
    s64 time64;
    s32 time32;
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    time32 = *T0_COUNT;

    time64 = time32;
    time64 += pSysTimerVars->tickTime;
    time64 += pSysTimerVars->tickTimeCarry << 21;

    time64 *= 1000;
    time64 /= 15750;

    return time64;
}

/*
================
SysTimerGetTicks

The time since the start in ticks of the timer
================
*/
s64 SysTimerGetTicks(void)
{
    s64 time64;
    s32 time32;
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    time32 = *T0_COUNT;

    time64 = time32;
    time64 += pSysTimerVars->tickTime;
    time64 += pSysTimerVars->tickTimeCarry << 21;

    return time64;
}

/*
================
ProfileInit

Begins to sample where the program is, so many times a second, into a new file. Returns 0 if there is no file
================
*/
s32 ProfileInit(char *pFilename, u32 frequency)
{
    struct profileClass *pProfileVars = &profileVarG;

    pProfileVars->flags = 0;
    pProfileVars->handle = sceOpen(pFilename, SCE_WRONLY | SCE_CREAT | SCE_TRUNC);
    pProfileVars->bInitialised = 1;

    if (pProfileVars->handle == -1) {
        return 0;
    }

    SysTimerAdd(&pProfileVars->timer, ProfileHandler, frequency);
    pProfileVars->bEnabled = 1;

    return 1;
}

/*
================
ProfileTerm

Ends the samples and closes the file
================
*/
void ProfileTerm(void)
{
    struct profileClass *pProfileVars = &profileVarG;

    pProfileVars->bEnabled = 0;
    sceClose(pProfileVars->handle);
    SysTimerRemove(&pProfileVars->timer);
}

/*
================
ProfileDump

Writes the samples that wait in the queue to the file
================
*/
void ProfileDump(void)
{
    struct profileClass *pProfileVars = &profileVarG;

    if (pProfileVars->entriesInQueue == 0) {
        return;
    }

    pProfileVars->bEnabled = 0;

    if (pProfileVars->readIndex + pProfileVars->entriesInQueue > 2048) {
        sceWrite(pProfileVars->handle, &pProfileVars->queue[pProfileVars->readIndex], (2048 - pProfileVars->readIndex) * sizeof(u32));

        pProfileVars->entriesInQueue -= 2048 - pProfileVars->readIndex;
        sceWrite(pProfileVars->handle, &pProfileVars->queue[0], pProfileVars->entriesInQueue * sizeof(u32));

        pProfileVars->readIndex = pProfileVars->entriesInQueue;
        pProfileVars->entriesInQueue = 0;
    } else {
        sceWrite(pProfileVars->handle, &pProfileVars->queue[pProfileVars->readIndex], pProfileVars->entriesInQueue * sizeof(u32));

        pProfileVars->readIndex += pProfileVars->entriesInQueue;
        pProfileVars->entriesInQueue = 0;
    }

    pProfileVars->readIndex &= 2047;
    pProfileVars->bEnabled = 1;
}

/*
================
ProfileHandler

The interrupt's part: puts the place that it came from and the flags into the queue. When the queue is full the sample is lost
================
*/
static void ProfileHandler(void)
{
    u32 pc;
    struct profileClass *pProfileVars = &profileVarG;
    struct sysTimerClass *pSysTimerVars = &sysTimerVarG;

    if (!pProfileVars->bEnabled) {
        return;
    }

    pc = pSysTimerVars->programCounter;
    pProfileVars->lastAddr = pc;

    if (pProfileVars->entriesInQueue < 2048) {
        pProfileVars->queue[pProfileVars->writeIndex] = pc;
        pProfileVars->writeIndex = (pProfileVars->writeIndex + 1) & 2047;
        pProfileVars->entriesInQueue++;

        pProfileVars->queue[pProfileVars->writeIndex] = pProfileVars->flags;
        pProfileVars->writeIndex = (pProfileVars->writeIndex + 1) & 2047;
        pProfileVars->entriesInQueue++;
    }
}

/*
================
DisplaySoundMessages

Shows a message of the sound driver at the bottom of the screen
================
*/
static void DisplaySoundMessages(void)
{
    Rdr_FntPrintf(&gFntCtrl, 20, 470, Snd_GetMessages(2));
}
