// nd_DCminiVoice.c -- the DJ's instructions and announcements in Crazy Box

#include "common.h"

static VOICEENTRY Expl_SKI[] = {
    { 606, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_FLAG[] = {
    { 639, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_BALLOON[] = {
    { 608, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_BOWLING[] = {
    { 609, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_DRIFT[] = {
    { 652, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_TURN[] = {
    { 653, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_BOUND[] = {
    { 654, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_PROPO[] = {
    { 655, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_JAM[] = {
    { 656, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_POLE[] = {
    { 657, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_ZIGZAG2[] = {
    { 615, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_THRU[] = {
    { 661, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_PARK[] = {
    { 662, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_PARTY[] = {
    { 663, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY Expl_SPECIAL[] = {
    { 665, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_ReadyGetSet[] = {
    { 607, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Go[] = {
    { 600, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Ready[] = {
    { 610, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Success1[] = {
    { 602, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Success2[] = {
    { 618, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Success1_1[] = {
    { 612, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_NewRecord1[] = {
    { 603, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_NewRecord2[] = {
    { 616, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Record1[] = {
    { 614, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fault[] = {
    { 620, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fault_Timeup[] = {
    { 622, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fault_Sea[] = {
    { 624, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fault_Valley[] = {
    { 626, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Strike1[] = {
    { 611, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Strike2[] = {
    { 641, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Strike3[] = {
    { 643, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemainPin1[] = {
    { 645, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemainPin2[] = {
    { 648, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemainPin3[] = {
    { 650, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Gutter1[] = {
    { 651, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Gutter2[] = {
    { 613, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass10[] = {
    { 658, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass9[] = {
    { 617, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass8[] = {
    { 619, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass7[] = {
    { 621, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass6[] = {
    { 659, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass5[] = {
    { 623, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass4[] = {
    { 625, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass3[] = {
    { 627, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass2[] = {
    { 660, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass1[] = {
    { 628, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass0[] = {
    { 664, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass4_2[] = {
    { 690, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_RemPass3_2[] = {
    { 691, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_CheckP[] = {
    { 666, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fast1[] = {
    { 630, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Fast2[] = {
    { 692, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Std1[] = {
    { 667, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Std2[] = {
    { 668, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Slow1[] = {
    { 669, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Slow2[] = {
    { 670, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Goal1[] = {
    { 671, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY DJ_Goal2[] = {
    { 632, 0, 2147483647 },
    { 0, 0, 0 }
};
static VOICEENTRY *DJ_DC[] = {
    DJ_ReadyGetSet, DJ_Ready, DJ_Go, DJ_Success1, DJ_Success1_1, DJ_NewRecord1, DJ_Record1, DJ_NewRecord2,
    DJ_Success2, DJ_Fault, DJ_Fault_Timeup, DJ_Fault_Sea, DJ_Fault_Valley, NULL, NULL, NULL, NULL, NULL, NULL,
    Expl_SKI, Expl_FLAG, Expl_BALLOON, Expl_BOWLING, DJ_Strike1, DJ_Strike2, DJ_Strike3, DJ_RemainPin1,
    DJ_RemainPin2, DJ_RemainPin3, DJ_Gutter1, DJ_Gutter2, Expl_DRIFT, Expl_TURN, Expl_BOUND, Expl_PROPO, Expl_JAM,
    Expl_POLE, Expl_ZIGZAG2, DJ_RemPass10, DJ_RemPass9, DJ_RemPass8, DJ_RemPass7, DJ_RemPass6, DJ_RemPass5,
    DJ_RemPass4, DJ_RemPass3, DJ_RemPass2, DJ_RemPass1, Expl_THRU, Expl_PARK, Expl_PARTY, DJ_RemPass0,
    Expl_SPECIAL, DJ_CheckP, DJ_Fast1, DJ_Fast2, DJ_Std1, DJ_Std2, DJ_Slow1, DJ_Slow2, DJ_Goal1, DJ_Goal2,
    DJ_RemPass4_2, DJ_RemPass3_2
};

/*
================
Start_CrazyBox_Voice

Interrupts the DJ with the selected Crazy Box announcement. An empty entry just silences the DJ
================
*/
void Start_CrazyBox_Voice(int no)
{
    Voice_ShutUp(0);
    Voice_Request(DJ_DC[no], 0, 127, 0);
}
