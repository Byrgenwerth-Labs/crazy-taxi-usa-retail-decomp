// Snd_EE_source.c -- the sounds that play at the moment. A source is one of them: what it plays, how loud and from where. The functions here
// only change gSource; Snd_UpdateSources tells the driver on the I/O processor about it once a frame

#include "common.h"

#define SND_MAX_SOURCES 256

#define SND_PROC_LOOPS 1                                    // in sSndInfo::proc, our name: the driver has said that this sample doesn't end by itself

u32 gNumSources = 0;
sSndSource gSource[SND_MAX_SOURCES];

/*
================
Snd_AddSource

Lets a sample play from the next Snd_UpdateSources on, with the usual volume, pan and pitch. The caller changes these in the source that it gets, and
flags them in `update`. Returns NULL if there is no such sample or no free source
================
*/
sSndSource *Snd_AddSource(s32 sample_ID)
{
    s32 source_ID;
    sSndSource *source;

    if (sample_ID < 0 || sample_ID > gCurrentSample) {
        return NULL;
    }

    source_ID = Snd_GetFreeSource();
    if (source_ID < 0) {
        return NULL;
    }

    source = &gSource[source_ID];

    memcpy(source, &gSndGlobal.default_src, sizeof(sSndSource));
    source->info.sample = sample_ID;
    source->active = source_ID;

    gNumSources++;

    return source;
}

/*
================
Snd_RemoveSource

Lets the next Snd_UpdateSources stop a source. Returns -1 if it doesn't play
================
*/
u32 Snd_RemoveSource(sSndSource *source)
{
    if (!source) {
        return -1;
    }

    if (source->active == -1) {
        return -1;
    }

    source->update |= SND_FLAG_STOP;

    return 1;
}

/*
================
Snd_UpdateSources

Starts the new sources, removes those that have ended or have to stop, and tells the driver what has changed in the others
================
*/
void Snd_UpdateSources(void)
{
    u32 active_count;
    sSndSource *source;
    u32 num_sources;
    u32 ended;

    source = gSource;
    num_sources = gNumSources;

    for (active_count = 0; active_count < gNumSources;) {
        if (source->active >= 0) {
            active_count++;

            if (source->playing == -1) {
                source->playing = Snd_SendRPCMessage(SND_CMD_SOURCE_PLAY, (s32) &source->info);

                if (source->playing != -1) {
                    if (source->playing < 0) {
                        source->info.proc |= SND_PROC_LOOPS;
                        source->playing &= 0x7FFFFFFF;
                    }

                    source->update &= ~(SND_FLAG_VOLUME | SND_FLAG_PAN | SND_FLAG_PITCH);
                }
            } else {
                ended = Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_HAS_ENDED, 0);

                if (source->update & SND_FLAG_STOP || (ended && !(source->info.proc & SND_PROC_LOOPS))) {
                    Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_STOP, 0);
                    gSource[source->active].active = -1;
                    num_sources--;
                } else {
                    if (source->update & SND_FLAG_VOLUME) {
                        Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_SET_VOLUME, source->info.volume);
                    }
                    if (source->update & SND_FLAG_PAN) {
                        Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_SET_PAN, source->info.pan);
                    }
                    if (source->update & SND_FLAG_PITCH) {
                        Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_SET_PITCH, source->info.pitch);
                    }

                    source->update &= ~(SND_FLAG_VOLUME | SND_FLAG_PAN | SND_FLAG_PITCH);
                }
            }
        }
        source++;
    }

    gNumSources = num_sources;
}

/*
================
Snd_RemoveAllSources

Stops all sounds at once
================
*/
void Snd_RemoveAllSources(void)
{
    u32 active_count;
    sSndSource *source;
    u32 num_sources;

    source = gSource;
    num_sources = gNumSources;

    for (active_count = 0; active_count < gNumSources; active_count++) {
        if (source->active >= 0) {
            if (source->playing >= 0) {
                Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_STOP, 0);
                gSource[source->active].active = -1;
                num_sources--;
            }
        }
        source++;
    }

    gNumSources = num_sources;
}

/*
================
Snd_RemoveGroupSources

Stops the sounds of one group at once
================
*/
void Snd_RemoveGroupSources(u32 group)
{
    u32 active_count;
    sSndSource *source;
    u32 num_sources;

    source = gSource;
    num_sources = gNumSources;

    for (active_count = 0; active_count < gNumSources;) {
        if (source->active >= 0) {
            active_count++;

            if (source->info.group == group && source->playing >= 0) {
                Snd_SendRPCMessage(source->playing | SND_CMD_SOURCE_STOP, 0);
                gSource[source->active].active = -1;
                num_sources--;
            }
        }
        source++;
    }

    gNumSources = num_sources;
}

/*
================
Snd_SetSourceMode
================
*/
void Snd_SetSourceMode(sSndSource *source, u32 mode)
{
    source->info.mode = mode;
}

/*
================
Snd_GetFreeSource

Returns the number of a source that isn't in use, or -1
================
*/
s32 Snd_GetFreeSource(void)
{
    u32 i;

    for (i = 0; i < SND_MAX_SOURCES; i++) {
        if (gSource[i].active == -1) {
            return i;
        }
    }

    return -1;
}

/*
================
Snd_FlagAllSources

Lets the next Snd_UpdateSources do something (SND_FLAG_...) with all sources that play
================
*/
void Snd_FlagAllSources(u32 flag)
{
    u32 active_count;
    sSndSource *source;

    source = gSource;

    for (active_count = 0; active_count < gNumSources;) {
        if (source->active >= 0) {
            active_count++;

            if (source->playing >= 0) {
                source->update |= flag;
            }
        }
        source++;
    }
}

/*
================
Snd_FlagGroupSources

The same for one group
================
*/
void Snd_FlagGroupSources(u32 group, u32 flag)
{
    u32 active_count;
    sSndSource *source;

    source = gSource;

    for (active_count = 0; active_count < gNumSources;) {
        if (source->active >= 0) {
            active_count++;

            if (source->info.group == group && source->playing >= 0) {
                source->update |= flag;
            }
        }
        source++;
    }
}
