// config.c -- the arcade machine's settings. This version has none: syCfgInit and syCfgExit do nothing

#include "common.h"

Uint32 cfgWork[4096];

/*
================
CfgInit
================
*/
Sint32 CfgInit(void)
{
    return syCfgInit(cfgWork);
}

/*
================
CfgExit
================
*/
Sint32 CfgExit(void)
{
    return syCfgExit();
}
