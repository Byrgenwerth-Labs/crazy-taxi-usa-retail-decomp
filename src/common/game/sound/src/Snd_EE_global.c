// Snd_EE_global.c -- the sound's settings that hold for all sources: speakers, volumes, effects. The driver on the I/O processor gets each change

#include "common.h"

/*
================
Snd_SetGlobalParams

Only stores the settings: nothing sends them to the driver
================
*/
u32 Snd_SetGlobalParams(sSndGlobal *global)
{
    gSndGlobal = *global;

    return 1;
}

/*
================
Snd_SetGlobalMode
================
*/
u32 Snd_SetGlobalMode(u32 mode)
{
    gSndGlobal.mode = mode;
    Snd_SendRPCMessage(SND_CMD_SET_MODE, mode);

    return 1;
}

/*
================
Snd_SetGlobalVolume
================
*/
u32 Snd_SetGlobalVolume(u32 volume)
{
    gSndGlobal.master_volume = volume;
    Snd_SendRPCMessage(SND_CMD_SET_MASTER_VOLUME, volume);

    // the sources that are playing get their volume anew with the next update
    Snd_FlagAllSources(SND_FLAG_VOLUME);

    return 1;
}

/*
================
Snd_SetGlobalGroupVolume
================
*/
u32 Snd_SetGlobalGroupVolume(u32 group, u32 volume)
{
    gSndGlobal.group_volume[group] = volume;
    Snd_SendRPCMessage(SND_CMD_SET_GROUP_VOLUME | group, volume);

    Snd_FlagGroupSources(group, SND_FLAG_VOLUME);

    return 1;
}

/*
================
Snd_SetEffectType
================
*/
u32 Snd_SetEffectType(s32 core, s32 type)
{
    gSndGlobal.effects.type = type;
    Snd_SendRPCMessage(SND_CMD_SET_EFFECT_TYPE | core, type);

    return 1;
}

/*
================
Snd_SetEffectVolume
================
*/
u32 Snd_SetEffectVolume(s32 core, u32 volume)
{
    gSndGlobal.effects.volume = volume;
    Snd_SendRPCMessage(SND_CMD_SET_EFFECT_VOLUME | core, volume);

    return 1;
}

/*
================
Snd_SetEffectPan

Only stores the value: nothing sends it to the driver
================
*/
u32 Snd_SetEffectPan(s32 core, u32 pan)
{
    gSndGlobal.effects.pan = pan;

    return 1;
}
