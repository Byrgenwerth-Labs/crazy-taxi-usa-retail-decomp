// nlsnd.c -- the sound functions of the arcade board's library, on top of the PlayStation 2's sound
//
// A sound is asked for by a number: its place in gSampleID. The noise of a car's engine and brakes is made of up to three samples, which change pitch
// and volume with the speed (gICSControl).

#include "common.h"

#define VOLUME_MAX 0x3FFF                                   // our name
#define NEVER 0xFFFF                                        // our name: no speed is as high

s32 gSampleID[128];
sSndSource *gSourcePtr[128];

/*
================
nlsndPackLoad

Not needed here: nlsndInit loads the samples.
================
*/
Sint32 nlsndPackLoad(void *PackAddress, Sint32 Port)
{
    return 0;
}

/*
================
nlsndPackFree

Not needed here.
================
*/
Sint32 nlsndPackFree(Sint32 Port)
{
    return 0;
}

/*
================
nlsndStreamInit

Not needed here.
================
*/
long nlsndStreamInit(short Single, short Double, short Quad)
{
    return 0;
}

// the volume of each sample
u32 gSourceVol[128] = {
    0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x2FFF, 0x3FFF,
    0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0, 0x3FFF, 0x3FFF, 0, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF, 0xFFF,
    0xFFF, 0xFFF, 0x3FFF, 0x2FFF, 0x2FFF, 0x2FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0,
    0x3FFF, 0, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x1FFF, 0x1FFF, 0x3FFF,
    0x2FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x1FFF, 0x3FFF, 0x3FFF,
    0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
    0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF,
    0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF, 0x3FFF
};

// The engine, the brakes and a sliding that isn't used (nlsndIcsControl knows only two), each with three samples: number, source, pitch, what the
// speed adds to it, volume, factor of the volume (0x3FFF is 1), and the speeds between which it fades in and out. 0xFFFFFFFF is no sample
sICSControl gICSControl[3][3] = {
    {
        { 87, NULL, 184, 2.0f, 0x3FFF, 0x3FFF, 0, 0, 40, 128 },
        { 86, NULL, 128, 4.0f, 0x3FFF, 0x3FFF, 16, 40, NEVER, NEVER },
        { 88, NULL, 64, 2.0f, 0x1BFF, 0x3FFF, 16, 40, NEVER, NEVER }
    },
    {
        { 81, NULL, 184, 0.8f, 0x1FFF, 0x1FFF, 32, 64, NEVER, NEVER },
        { 82, NULL, 184, 0.8f, 0x1FFF, 0x1FFF, 32, 64, NEVER, NEVER },
        { 0xFFFFFFFF, NULL, 184, 0.8f, 0x1FFF, 0x1FFF, 32, 64, NEVER, NEVER }
    },
    {
        { 83, NULL, 184, 1.0f, 0x3FFF, 0x3FFF, 0, 16, NEVER, NEVER },
        { 0xFFFFFFFF, NULL, 184, 1.0f, 0x3FFF, 0x3FFF, 0, 16, NEVER, NEVER },
        { 0xFFFFFFFF, NULL, 184, 1.0f, 0x3FFF, 0x3FFF, 0, 16, NEVER, NEVER }
    }
};

/*
================
nlsndInit

Loads all samples. Their order is that of the numbers for nlsndSeqRequest.
================
*/
Sint32 nlsndInit(void *Address, Sint32 BoardType)
{
    s32 *pSampleID = gSampleID;

    Snd_SetEffectType(1, 4);
    Snd_SetEffectVolume(1, 1023);

    *pSampleID++ = Snd_AddSample("CRA01.smp");
    *pSampleID++ = Snd_AddSample("CRA07.smp");
    *pSampleID++ = Snd_AddSample("CRA08.smp");
    *pSampleID++ = Snd_AddSample("CRA10.smp");
    *pSampleID++ = Snd_AddSample("CRA18.smp");
    *pSampleID++ = Snd_AddSample("CRA19.smp");
    *pSampleID++ = Snd_AddSample("WOOD01.smp");
    *pSampleID++ = Snd_AddSample("HORN06.smp");
    *pSampleID++ = Snd_AddSample("HORN05.smp");
    *pSampleID++ = Snd_AddSample("HORN01.smp");
    *pSampleID++ = Snd_AddSample("HORN02.smp");
    *pSampleID++ = Snd_AddSample("HORN_2.smp");
    *pSampleID++ = Snd_AddSample("HORN_2_0.2.smp");
    *pSampleID++ = Snd_AddSample("HANDBRAK.E01.smp");
    *pSampleID++ = Snd_AddSample("SKID02.smp");
    *pSampleID++ = Snd_AddSample("DOORKICK.01.smp");
    *pSampleID++ = Snd_AddSample("KEI11.smp");
    *pSampleID++ = Snd_AddSample("PAGE02.smp");
    *pSampleID++ = Snd_AddSample("SIGN04.smp");
    *pSampleID++ = Snd_AddSample("SIGN_N02.smp");
    *pSampleID++ = Snd_AddSample("SIGN_N05.smp");
    *pSampleID++ = Snd_AddSample("PAGE03.smp");
    *pSampleID++ = Snd_AddSample("SIGN_N09.smp");
    *pSampleID++ = -1;
    *pSampleID++ = Snd_AddSample("SIGN_N12.smp");
    *pSampleID++ = Snd_AddSample("SIGN_N13.smp");
    *pSampleID++ = -1;
    *pSampleID++ = Snd_AddSample("SCREAM06.smp");
    *pSampleID++ = Snd_AddSample("SCREAM09.smp");
    *pSampleID++ = Snd_AddSample("K_STR06.smp");
    *pSampleID++ = Snd_AddSample("K_STR08.smp");
    *pSampleID++ = Snd_AddSample("SCREAM05.smp");
    *pSampleID++ = Snd_AddSample("T_SCR02.smp");
    *pSampleID++ = Snd_AddSample("T_SCR04.smp");
    *pSampleID++ = Snd_AddSample("T_SCR08.smp");
    *pSampleID++ = Snd_AddSample("T_SCR10.smp");
    *pSampleID++ = Snd_AddSample("HAND01.smp");
    *pSampleID++ = Snd_AddSample("GEAR01.smp");
    *pSampleID++ = Snd_AddSample("PASS03.smp");
    *pSampleID++ = Snd_AddSample("PASS02.smp");

    *pSampleID++ = Snd_AddSample("COIN01.smp");
    *pSampleID++ = Snd_AddSample("COIN03.smp");
    *pSampleID++ = Snd_AddSample("COIN05.smp");
    *pSampleID++ = -1;
    *pSampleID++ = Snd_AddSample("SIGN06.smp");
    *pSampleID++ = Snd_AddSample("SIGN09.smp");
    *pSampleID++ = Snd_AddSample("EG_START.02.smp");
    *pSampleID++ = Snd_AddSample("SIGN10.smp");
    *pSampleID++ = Snd_AddSample("COINS02.smp");
    *pSampleID++ = Snd_AddSample("SIGN12.smp");
    *pSampleID++ = -1;
    *pSampleID++ = Snd_AddSample("REV06.smp");
    *pSampleID++ = -1;
    *pSampleID++ = Snd_AddSample("BBELL02.smp");
    *pSampleID++ = Snd_AddSample("MIZU01.smp");
    *pSampleID++ = Snd_AddSample("MIZU02.smp");
    *pSampleID++ = Snd_AddSample("MIZU_LOO.P01.smp");

    *pSampleID++ = Snd_AddSample("BOWL01.smp");
    *pSampleID++ = Snd_AddSample("MIZU_L01.smp");
    *pSampleID++ = Snd_AddSample("CRA19.smp");
    *pSampleID++ = Snd_AddSample("BOWL07.smp");

    *pSampleID++ = Snd_AddSample("BELL01.smp");
    *pSampleID++ = Snd_AddSample("BELL04.smp");
    *pSampleID++ = Snd_AddSample("BELL06.smp");
    *pSampleID++ = Snd_AddSample("TRAM03.smp");
    *pSampleID++ = Snd_AddSample("TRAMDAI0.2.smp");
    *pSampleID++ = Snd_AddSample("FUNSUI01.smp");
    *pSampleID++ = Snd_AddSample("HELI04.smp");

    *pSampleID++ = Snd_AddSample("SUBWAY01.smp");
    *pSampleID++ = Snd_AddSample("TRAIN01.smp");
    *pSampleID++ = Snd_AddSample("AIR02.smp");
    *pSampleID++ = Snd_AddSample("TRAIN_B0.2.smp");
    *pSampleID++ = Snd_AddSample("TRAIN_B0.3.smp");
    *pSampleID++ = Snd_AddSample("TRAINHOR.N01.smp");
    *pSampleID++ = Snd_AddSample("TRAINHOR.N02.smp");
    *pSampleID++ = Snd_AddSample("TRAINHOR.N04.smp");

    *pSampleID++ = Snd_AddSample("PMBY01.smp");
    *pSampleID++ = Snd_AddSample("PMWY01.smp");
    *pSampleID++ = Snd_AddSample("PWBY01.smp");
    *pSampleID++ = Snd_AddSample("PWWY01.smp");
    *pSampleID++ = Snd_AddSample("PBWO01.smp");

    *pSampleID++ = Snd_AddSample("bra_loop.20.smp");
    *pSampleID++ = Snd_AddSample("bra_loop.21.smp");
    *pSampleID++ = Snd_AddSample("slideloo.p01.smp");

    *pSampleID++ = Snd_AddSample("bicycle0.1.smp");
    *pSampleID++ = Snd_AddSample("bicycle0.2.smp");

    *pSampleID++ = Snd_AddSample("STREAR18.smp");
    *pSampleID++ = Snd_AddSample("BOAT05_0.1.smp");

    *pSampleID++ = Snd_AddSample("STREAR18r1.smp");
    *pSampleID++ = Snd_AddSample("STREAR18r2.smp");
    *pSampleID++ = Snd_AddSample("STREAR18r2a.smp");
    *pSampleID++ = Snd_AddSample("STREAR18r2b.smp");
    *pSampleID++ = Snd_AddSample("BOAT05_0r1.smp");
    *pSampleID++ = Snd_AddSample("BOAT05_0r2.smp");

    Snd_ShowInfo();

    return 0;
}

/*
================
nlsndSeqRequest

Starts a sound, or stops it if bit 25 is set. The lowest half of the request is its number; bit 26 puts it to the left, bit 27 to the right.
Returns 0 for the request 0, 1 if it worked, and -1 if not.
================
*/
Sint32 nlsndSeqRequest(Uint32 Request)
{
    u32 sample_ID = Request & 0xFFFF;
    sSndSource *source_ptr;

    if (Request == 0) {
        return 0;
    }
    if (Request == 0xFFFFFFFF) {
        return -1;
    }
    if (Request & 0x70000000) {
        return -1;
    }

    if (Request & 0x2000000) {
        Snd_RemoveSource(gSourcePtr[gSampleID[sample_ID]]);
    } else {
        source_ptr = Snd_AddSource(gSampleID[sample_ID]);
        if (source_ptr) {
            if (Request & 0x4000000) {
                source_ptr->info.pan = 0x200;
                source_ptr->update |= SND_FLAG_PAN;
            } else if (Request & 0x8000000) {
                source_ptr->info.pan = 0x3DFF;
                source_ptr->update |= SND_FLAG_PAN;
            } else {
                source_ptr->info.pan = 0x1FFF;
                source_ptr->update |= SND_FLAG_PAN;
            }
            source_ptr->info.volume = gSourceVol[sample_ID] * 90 / 100;
            source_ptr->update |= SND_FLAG_VOLUME;
            source_ptr->info.group = 1;

            gSourcePtr[gSampleID[sample_ID]] = source_ptr;
        } else {
            return -1;
        }
    }
    return 1;
}

/*
================
nlsndSystemControl

Pack has no meaning here. Returns -1 for a command that isn't known.
================
*/
Sint32 nlsndSystemControl(Uint16 Pack, Uint32 Command, Sint32 Parameter)
{
    switch (Command) {
    case 0x100A0:
        Snd_Init(0, 4);
        break;
    case 0x1100A0:
        Snd_RemoveGroupSources(1);
        break;
    case 0x300A0:
        Snd_RemoveAllSources();
        break;
    case 0x800A0:
        Snd_SetGlobalMode(1);
        break;
    case 0x900A0:
        Snd_SetGlobalMode(0);
        break;
    case 0x1A0:
        Snd_SetGlobalVolume(Parameter * 128);
        break;
    case 0x10A0:
        Snd_SetGlobalGroupVolume(1, Parameter * 128);
        Snd_SetGlobalGroupVolume(2, Parameter * 128);
        break;
    default:
        return -1;
    }
    return 0;
}

/*
================
nlsndIcsControl

The engine (Ch 0) and the brakes (Ch 1): 0xA5 chooses the samples of the engine, 0x10A5 sets the volume, 0xA6 the speed. Returns 0 for another
channel.
================
*/
Sint32 nlsndIcsControl(Sint32 Ch, Sint32 Command, Sint32 Parameter)
{
    u32 i;

    if (Ch >= 2) {
        return 0;
    }

    switch (Command) {
    case 0xA5:
        // a car
        if (Parameter == 0x10000004 && gICSControl[0][0].sample != 87) {
            for (i = 0; i < 3; i++) {
                if (gICSControl[0][i].source_ptr) {
                    Snd_RemoveSource(gICSControl[0][i].source_ptr);
                }
            }

            gICSControl[0][0].sample = 87;
            gICSControl[0][0].source_ptr = NULL;
            gICSControl[0][0].pitch_base = 184;
            gICSControl[0][0].pitch_factor = 2.0f;
            gICSControl[0][0].vol_base = VOLUME_MAX;
            gICSControl[0][0].vol_factor = VOLUME_MAX;
            gICSControl[0][0].fadein_start = 0;
            gICSControl[0][0].fadein_end = 0;
            gICSControl[0][0].fadeout_start = 40;
            gICSControl[0][0].fadeout_end = 128;

            gICSControl[0][1].sample = 86;
            gICSControl[0][1].source_ptr = NULL;
            gICSControl[0][1].pitch_base = 128;
            gICSControl[0][1].pitch_factor = 4.0f;
            gICSControl[0][1].vol_base = VOLUME_MAX;
            gICSControl[0][1].vol_factor = VOLUME_MAX;
            gICSControl[0][1].fadein_start = 16;
            gICSControl[0][1].fadein_end = 40;
            gICSControl[0][1].fadeout_start = NEVER;
            gICSControl[0][1].fadeout_end = NEVER;

            gICSControl[0][2].sample = 88;
            gICSControl[0][2].source_ptr = NULL;
            gICSControl[0][2].pitch_base = 64;
            gICSControl[0][2].pitch_factor = 2.0f;
            gICSControl[0][2].vol_base = 0x1BFF;
            gICSControl[0][2].vol_factor = VOLUME_MAX;
            gICSControl[0][2].fadein_start = 16;
            gICSControl[0][2].fadein_end = 40;
            gICSControl[0][2].fadeout_start = NEVER;
            gICSControl[0][2].fadeout_end = NEVER;
        // the bicycle
        } else if (Parameter == 0x10000002 && gICSControl[0][0].sample != 84) {
            for (i = 0; i < 3; i++) {
                if (gICSControl[0][i].source_ptr) {
                    Snd_RemoveSource(gICSControl[0][i].source_ptr);
                }
            }

            gICSControl[0][0].sample = 84;
            gICSControl[0][0].source_ptr = NULL;
            gICSControl[0][0].pitch_base = 184;
            gICSControl[0][0].pitch_factor = 2.0f;
            gICSControl[0][0].vol_base = VOLUME_MAX;
            gICSControl[0][0].vol_factor = VOLUME_MAX;
            gICSControl[0][0].fadein_start = 3;
            gICSControl[0][0].fadein_end = 10;
            gICSControl[0][0].fadeout_start = NEVER;
            gICSControl[0][0].fadeout_end = NEVER;

            gICSControl[0][1].sample = 85;
            gICSControl[0][1].source_ptr = NULL;
            gICSControl[0][1].pitch_base = 128;
            gICSControl[0][1].pitch_factor = 2.0f;
            gICSControl[0][1].vol_base = VOLUME_MAX;
            gICSControl[0][1].vol_factor = VOLUME_MAX;
            gICSControl[0][1].fadein_start = 3;
            gICSControl[0][1].fadein_end = 10;
            gICSControl[0][1].fadeout_start = NEVER;
            gICSControl[0][1].fadeout_end = NEVER;

            gICSControl[0][2].sample = 85;
            gICSControl[0][2].source_ptr = NULL;
            gICSControl[0][2].pitch_base = 128;
            gICSControl[0][2].pitch_factor = 2.0f;
            gICSControl[0][2].vol_base = VOLUME_MAX;
            gICSControl[0][2].vol_factor = VOLUME_MAX;
            gICSControl[0][2].fadein_start = 3;
            gICSControl[0][2].fadein_end = 10;
            gICSControl[0][2].fadeout_start = NEVER;
            gICSControl[0][2].fadeout_end = NEVER;
        }
        break;
    case 0x10A5:
        for (i = 0; i < 3; i++) {
            if (gICSControl[Ch][i].source_ptr) {
                gICSControl[Ch][i].source_ptr->info.volume = Parameter * 256;
                gICSControl[Ch][i].source_ptr->update |= SND_FLAG_VOLUME;
                gICSControl[Ch][i].vol_base = Parameter * 128;
            }
        }
        break;
    case 0xA6:
        ICSEnvControl(Ch, Parameter);
        break;
    case 0xA7:
        break;
    case 0x10A7:
        break;
    // Four or five more commands that do nothing stood here: the comparisons show it. guess: their numbers are made up, except that all lie above 0x10A7
    case 0x100A5:
    case 0x200A5:
    case 0x300A5:
    case 0x400A5:
        break;
    }
    return 1;
}

/*
================
ICSEnvControl

Gives the samples of a channel the pitch and the volume that belong to the speed in Parameter. Starts them if necessary.
================
*/
void ICSEnvControl(Sint32 Ch, Sint32 Parameter)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        sICSControl *control = &gICSControl[Ch][i];

        if (control->sample != 0xFFFFFFFF) {
            if (!control->source_ptr) {
                control->source_ptr = Snd_AddSource(gSampleID[control->sample]);
            }
            if (control->source_ptr) {
                u32 volume = control->vol_factor * control->vol_base / VOLUME_MAX;

                if (Parameter <= control->fadein_start || Parameter >= control->fadeout_end) {
                    control->source_ptr->info.volume = 0;
                    control->source_ptr->update |= SND_FLAG_VOLUME;
                } else if (Parameter > control->fadein_end && Parameter < control->fadeout_start) {
                    control->source_ptr->info.volume = volume;
                    control->source_ptr->update |= SND_FLAG_VOLUME;
                } else if (Parameter >= control->fadeout_start) {
                    control->source_ptr->info.volume = volume * (control->fadeout_end - Parameter) / (control->fadeout_end - control->fadeout_start);
                    control->source_ptr->update |= SND_FLAG_VOLUME;
                } else {
                    control->source_ptr->info.volume = volume * (Parameter - control->fadein_start) / (control->fadein_end - control->fadein_start);
                    control->source_ptr->update |= SND_FLAG_VOLUME;
                }
                control->source_ptr->info.pitch = control->pitch_base + (u32) (Parameter * control->pitch_factor);
                control->source_ptr->update |= SND_FLAG_PITCH;
                control->source_ptr->info.group = 2;
            }
        }
    }
}
