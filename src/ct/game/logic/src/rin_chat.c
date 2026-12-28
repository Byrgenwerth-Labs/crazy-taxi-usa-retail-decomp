// rin_chat.c -- what driver and passenger say to each other

#include "common.h"

// the names of the destinations in the five voices, one line for each place of the first course
const Uint32 LandmarkVoiceTbl[] = {
    325, 410, 482, 562, 240,
    329, 364, 512, 566, 271,
    354, 434, 486, 567, 244,
    326, 411, 483, 563, 241,
    329, 435, 513, 595, 272,
    327, 412, 484, 564, 242,
    322, 363, 479, 521, 237,
    323, 408, 480, 560, 238,
    306, 396, 462, 591, 270,
    319, 407, 476, 558, 234,
    329, 364, 512, 566, 271,
    328, 413, 485, 565, 243,
    308, 398, 465, 549, 223,
    307, 358, 464, 548, 222,
    305, 436, 515, 546, 220,
    312, 402, 469, 553, 227,
    321, 362, 478, 520, 236,
    318, 406, 475, 557, 233,
    316, 404, 473, 519, 231,
    310, 400, 467, 551, 225,
    354, 366, 514, 566, 273,
    309, 399, 466, 550, 224,
    314, 359, 471, 555, 229,
    280, 364, 512, 567, 271,
    320, 361, 477, 559, 235,
    320, 361, 477, 559, 235,
    313, 403, 470, 554, 228,
    329, 434, 486, 568, 244,
    324, 409, 481, 561, 239,
    315, 360, 472, 592, 230,
    311, 401, 468, 552, 226,
    354, 365, 487, 595, 245,
    317, 405, 474, 556, 232
};

// general sentences for places without a recording
const Uint32 LandmarkVoiceStandardTbl[] = {
    329, 364, 512, 566, 271,
    354, 434, 486, 567, 271,
    280, 365, 487, 568, 271,
    329, 435, 513, 595, 271,
    280, 366, 514, 566, 271
};
static Sint32 ChatRandom = 0;
static Sint32 ChatRandom2 = 0;
static int NdChatRand = 0;

/*
================
Chat_Init
================
*/
void Chat_Init(void)
{
}

/*
================
Chat_Execute

Throws the dice for what is said in this frame.
================
*/
void Chat_Execute(void)
{
    ChatRandom = extRand();
    ChatRandom2 = extRand();
}

static VOICEENTRY GetonTbl[] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};

/*
================
Chat_Geton

What driver and passenger say when the passenger has got in. The driver's words depend on who drives and on the distance (rank),
the passenger's on the voice and the distance.
================
*/
void Chat_Geton(void *ppsg)
{
    VOICEENTRY DrvTbl[32] = {
        { 10, 20, 0x7FFFFFFF }, { 23, 20, 0x7FFFFFFF },
        { 24, 20, 0x7FFFFFFF }, { 0, 20, 0x7FFFFFFF },
        { 11, 20, 0x7FFFFFFF }, { 25, 20, 0x7FFFFFFF },
        { 26, 20, 0x7FFFFFFF }, { 12, 20, 0x7FFFFFFF },
        { 63, 20, 0x7FFFFFFF }, { 42, 20, 0x7FFFFFFF },
        { 64, 20, 0x7FFFFFFF }, { 56, 20, 0x7FFFFFFF },
        { 65, 20, 0x7FFFFFFF }, { 43, 20, 0x7FFFFFFF },
        { 66, 20, 0x7FFFFFFF }, { 44, 20, 0x7FFFFFFF },
        { 147, 20, 0x7FFFFFFF }, { 126, 20, 0x7FFFFFFF },
        { 140, 20, 0x7FFFFFFF }, { 148, 20, 0x7FFFFFFF },
        { 149, 20, 0x7FFFFFFF }, { 141, 20, 0x7FFFFFFF },
        { 127, 20, 0x7FFFFFFF }, { 150, 20, 0x7FFFFFFF },
        { 107, 20, 0x7FFFFFFF }, { 84, 20, 0x7FFFFFFF },
        { 98, 20, 0x7FFFFFFF }, { 108, 20, 0x7FFFFFFF },
        { 109, 20, 0x7FFFFFFF }, { 99, 20, 0x7FFFFFFF },
        { 85, 20, 0x7FFFFFFF }, { 110, 20, 0x7FFFFFFF }
    };
    VOICEENTRY PsgTbl[40] = {
        { 275, 50, 0x7FFFFFFF }, { 276, 50, 0x7FFFFFFF },
        { 277, 70, 0x7FFFFFFF }, { 303, 70, 0x7FFFFFFF },
        { 278, 100, 0x7FFFFFFF }, { 279, 100, 0x7FFFFFFF },
        { 302, 100, 0x7FFFFFFF }, { 302, 100, 0x7FFFFFFF },
        { 392, 50, 0x7FFFFFFF }, { 393, 50, 0x7FFFFFFF },
        { 394, 70, 0x7FFFFFFF }, { 394, 70, 0x7FFFFFFF },
        { 356, 100, 0x7FFFFFFF }, { 357, 100, 0x7FFFFFFF },
        { 391, 100, 0x7FFFFFFF }, { 391, 100, 0x7FFFFFFF },
        { 438, 50, 0x7FFFFFFF }, { 458, 50, 0x7FFFFFFF },
        { 459, 70, 0x7FFFFFFF }, { 460, 70, 0x7FFFFFFF },
        { 439, 100, 0x7FFFFFFF }, { 440, 100, 0x7FFFFFFF },
        { 457, 100, 0x7FFFFFFF }, { 457, 100, 0x7FFFFFFF },
        { 517, 50, 0x7FFFFFFF }, { 541, 50, 0x7FFFFFFF },
        { 542, 70, 0x7FFFFFFF }, { 543, 70, 0x7FFFFFFF },
        { 518, 100, 0x7FFFFFFF }, { 544, 100, 0x7FFFFFFF },
        { 588, 100, 0x7FFFFFFF }, { 588, 100, 0x7FFFFFFF },
        { 197, 50, 0x7FFFFFFF }, { 216, 50, 0x7FFFFFFF },
        { 217, 70, 0x7FFFFFFF }, { 218, 70, 0x7FFFFFFF },
        { 198, 100, 0x7FFFFFFF }, { 199, 100, 0x7FFFFFFF },
        { 215, 100, 0x7FFFFFFF }, { 215, 100, 0x7FFFFFFF }
    };

    GetonTbl[0] = DrvTbl[(TaxiDriver.ManType - 1) * 8 + TaxiDriver.rank * 2 + (ChatRandom & 1)];
    GetonTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 8 + TaxiDriver.rank * 2 + ((ChatRandom2 & 2) >> 1)];

    Voice_ShutUp(1);
    Voice_Request(GetonTbl, 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(&GetonTbl[2], 2, 127, 0);
}

static VOICEENTRY GetoffTbl[] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};

/*
================
Chat_Getoff

What driver and passenger say when the passenger gets out. How pleased they are depends on rankOff, 0 for the best. The driver
says two things then, one after the other. Eight of the motions for getting out (GJ) have words of their own.
================
*/
void Chat_Getoff(void *ppsg)
{
    VOICEENTRY DrvOutGJ[8] = {
        { 17, 110, 0x7FFFFFFF }, { 39, 110, 0x7FFFFFFF },
        { 79, 110, 0x7FFFFFFF }, { 78, 110, 0x7FFFFFFF },
        { 161, 110, 0x7FFFFFFF }, { 136, 110, 0x7FFFFFFF },
        { 93, 110, 0x7FFFFFFF }, { 122, 110, 0x7FFFFFFF }
    };
    VOICEENTRY PsgOutGJ[10] = {
        { 343, 20, 0x7FFFFFFF }, { 344, 20, 0x7FFFFFFF },
        { 425, 20, 0x7FFFFFFF }, { 426, 20, 0x7FFFFFFF },
        { 501, 20, 0x7FFFFFFF }, { 454, 20, 0x7FFFFFFF },
        { 580, 20, 0x7FFFFFFF }, { 581, 20, 0x7FFFFFFF },
        { 260, 20, 0x7FFFFFFF }, { 213, 20, 0x7FFFFFFF }
    };
    VOICEENTRY DrvOutA[12] = {
        { 38, 20, 0x7FFFFFFF }, { 35, 120, 0x7FFFFFFF }, { 6, 120, 0x7FFFFFFF },
        { 53, 20, 0x7FFFFFFF }, { 75, 120, 0x7FFFFFFF }, { 51, 120, 0x7FFFFFFF },
        { 160, 20, 0x7FFFFFFF }, { 157, 120, 0x7FFFFFFF }, { 133, 120, 0x7FFFFFFF },
        { 92, 20, 0x7FFFFFFF }, { 102, 120, 0x7FFFFFFF }, { 119, 120, 0x7FFFFFFF }
    };
    VOICEENTRY PsgOutA[5] = {
        { 345, 110, 0x7FFFFFFF },
        { 427, 110, 0x7FFFFFFF },
        { 502, 110, 0x7FFFFFFF },
        { 582, 110, 0x7FFFFFFF },
        { 261, 110, 0x7FFFFFFF }
    };
    VOICEENTRY DrvOutB[20] = {
        { 8, 20, 0x7FFFFFFF }, { 18, 20, 0x7FFFFFFF }, { 19, 20, 0x7FFFFFFF }, { 36, 120, 0x7FFFFFFF }, { 7, 120, 0x7FFFFFFF },
        { 60, 20, 0x7FFFFFFF }, { 80, 20, 0x7FFFFFFF }, { 54, 20, 0x7FFFFFFF }, { 76, 120, 0x7FFFFFFF }, { 52, 120, 0x7FFFFFFF },
        { 137, 20, 0x7FFFFFFF }, { 162, 20, 0x7FFFFFFF }, { 138, 20, 0x7FFFFFFF }, { 158, 120, 0x7FFFFFFF }, { 134, 120, 0x7FFFFFFF },
        { 123, 20, 0x7FFFFFFF }, { 94, 20, 0x7FFFFFFF }, { 124, 20, 0x7FFFFFFF }, { 103, 120, 0x7FFFFFFF }, { 120, 120, 0x7FFFFFFF }
    };
    VOICEENTRY PsgOutB[15] = {
        { 346, 90, 0x7FFFFFFF }, { 347, 90, 0x7FFFFFFF }, { 296, 90, 0x7FFFFFFF },
        { 428, 90, 0x7FFFFFFF }, { 429, 90, 0x7FFFFFFF }, { 387, 90, 0x7FFFFFFF },
        { 503, 90, 0x7FFFFFFF }, { 504, 90, 0x7FFFFFFF }, { 504, 90, 0x7FFFFFFF },
        { 583, 90, 0x7FFFFFFF }, { 584, 90, 0x7FFFFFFF }, { 538, 90, 0x7FFFFFFF },
        { 262, 90, 0x7FFFFFFF }, { 263, 90, 0x7FFFFFFF }, { 263, 90, 0x7FFFFFFF }
    };
    VOICEENTRY DrvOutC[20] = {
        { 40, 20, 0x7FFFFFFF }, { 20, 20, 0x7FFFFFFF }, { 41, 20, 0x7FFFFFFF }, { 16, 100, 0x7FFFFFFF }, { 37, 100, 0x7FFFFFFF },
        { 81, 20, 0x7FFFFFFF }, { 55, 20, 0x7FFFFFFF }, { 82, 20, 0x7FFFFFFF }, { 77, 100, 0x7FFFFFFF }, { 59, 100, 0x7FFFFFFF },
        { 163, 20, 0x7FFFFFFF }, { 143, 20, 0x7FFFFFFF }, { 164, 20, 0x7FFFFFFF }, { 159, 100, 0x7FFFFFFF }, { 135, 100, 0x7FFFFFFF },
        { 95, 20, 0x7FFFFFFF }, { 125, 20, 0x7FFFFFFF }, { 96, 20, 0x7FFFFFFF }, { 121, 100, 0x7FFFFFFF }, { 104, 100, 0x7FFFFFFF }
    };
    VOICEENTRY PsgOutC[15] = {
        { 297, 90, 0x7FFFFFFF }, { 348, 90, 0x7FFFFFFF }, { 349, 90, 0x7FFFFFFF },
        { 388, 90, 0x7FFFFFFF }, { 389, 90, 0x7FFFFFFF }, { 430, 90, 0x7FFFFFFF },
        { 505, 90, 0x7FFFFFFF }, { 455, 90, 0x7FFFFFFF }, { 506, 90, 0x7FFFFFFF },
        { 539, 90, 0x7FFFFFFF }, { 540, 90, 0x7FFFFFFF }, { 585, 90, 0x7FFFFFFF },
        { 264, 90, 0x7FFFFFFF }, { 214, 90, 0x7FFFFFFF }, { 265, 90, 0x7FFFFFFF }
    };

    switch (((PASSENGER *) ppsg)->IpAddr) {
    // FCV_PI_outGJ2_l to FCV_PI_outGJ_r
    case 179:
    case 180:
    case 181:
    case 182:
    case 183:
    case 184:
    case 185:
    case 186:
        GetoffTbl[0] = DrvOutGJ[(TaxiDriver.ManType - 1) * 2 + (ChatRandom & 1)];
        GetoffTbl[1].Addr = 0;
        GetoffTbl[1].Wait = GetoffTbl[1].Duration = 0;
        GetoffTbl[3] = PsgOutGJ[((PASSENGER *) ppsg)->typeVoice * 2 + ((ChatRandom2 & 2) >> 1)];
        break;
    default:
        switch (((PASSENGER *) ppsg)->rankOff) {
        case 0:
            GetoffTbl[0] = DrvOutA[(TaxiDriver.ManType - 1) * 3];
            GetoffTbl[1] = DrvOutA[(TaxiDriver.ManType - 1) * 3 + 1 + (ChatRandom2 & 1)];
            GetoffTbl[3] = PsgOutA[((PASSENGER *) ppsg)->typeVoice];
            break;
        case 1:
            GetoffTbl[0] = DrvOutB[(TaxiDriver.ManType - 1) * 5 + ChatRandom % 3];
            GetoffTbl[1] = DrvOutB[(TaxiDriver.ManType - 1) * 5 + 3 + ChatRandom2 % 2];
            GetoffTbl[3] = PsgOutB[((PASSENGER *) ppsg)->typeVoice * 3];
            break;
        case 2:
            GetoffTbl[0] = DrvOutC[(TaxiDriver.ManType - 1) * 5 + ChatRandom % 3];
            GetoffTbl[1] = DrvOutC[(TaxiDriver.ManType - 1) * 5 + 3 + ChatRandom2 % 2];
            GetoffTbl[3] = PsgOutC[((PASSENGER *) ppsg)->typeVoice * 3];
            break;
        }
        break;
    }

    Voice_ShutUp(1);
    Voice_Request(GetoffTbl, 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(&GetoffTbl[3], 2, 127, 0);
}

static VOICEENTRY DstTbl[] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};

/*
================
Chat_TellDestination

The passenger says where to go, and the driver answers. Places without a recording of their own, and all of the Crazy Box, get
one of five general sentences, each time the next one.
================
*/
void Chat_TellDestination(void *ppsg)
{
    VOICEENTRY DrvTbl[12] = {
        { 27, 75, 0x7FFFFFFF }, { 2, 75, 0x7FFFFFFF }, { 28, 75, 0x7FFFFFFF },
        { 68, 75, 0x7FFFFFFF }, { 46, 75, 0x7FFFFFFF }, { 69, 75, 0x7FFFFFFF },
        { 128, 75, 0x7FFFFFFF }, { 151, 75, 0x7FFFFFFF }, { 129, 75, 0x7FFFFFFF },
        { 112, 75, 0x7FFFFFFF }, { 87, 75, 0x7FFFFFFF }, { 113, 75, 0x7FFFFFFF }
    };

    if (Game_No == 0) {
        DstTbl[0].Addr = LandmarkVoiceTbl[((PASSENGER *) ppsg)->LandmarkID * 5 + ((PASSENGER *) ppsg)->typeVoice];
    } else if (Game_No == GAME_CRAZY_BOX) {
        DstTbl[0].Addr = LandmarkVoiceStandardTbl[NdChatRand * 5 + ((PASSENGER *) ppsg)->typeVoice];
        NdChatRand = (NdChatRand + 1) % 5;
    } else if (Game_No == 1) {
        // the second course: places that are like one of the first course have its recording
        switch (((PASSENGER *) ppsg)->LandmarkID) {
        case 1:
            DstTbl[0].Addr = LandmarkVoiceTbl[8 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 2:
            DstTbl[0].Addr = LandmarkVoiceTbl[11 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 3:
            DstTbl[0].Addr = LandmarkVoiceTbl[12 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 4:
            DstTbl[0].Addr = LandmarkVoiceTbl[13 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 5:
            DstTbl[0].Addr = LandmarkVoiceTbl[14 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 13:
            DstTbl[0].Addr = LandmarkVoiceTbl[19 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 15:
            DstTbl[0].Addr = LandmarkVoiceTbl[22 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 16:
            DstTbl[0].Addr = LandmarkVoiceTbl[7 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 17:
            DstTbl[0].Addr = LandmarkVoiceTbl[9 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 18:
            DstTbl[0].Addr = LandmarkVoiceTbl[30 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 22:
            DstTbl[0].Addr = LandmarkVoiceTbl[26 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            DstTbl[0].Addr = LandmarkVoiceTbl[17 * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        default:
            DstTbl[0].Addr = LandmarkVoiceStandardTbl[NdChatRand * 5 + ((PASSENGER *) ppsg)->typeVoice];
            break;
        }
    }

    DstTbl[0].Wait = 20;
    DstTbl[0].Duration = 0x7FFFFFFF;
    DstTbl[2] = DrvTbl[(TaxiDriver.ManType - 1) * 3 + ChatRandom % 3];

    Voice_ShutUp(1);
    Voice_Request(&DstTbl[2], 1, 127, 0);
    Voice_ShutUp(2);
    Voice_Request(DstTbl, 2, 127, 0);
}

static VOICEENTRY DirTbl[] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};

/*
================
Chat_Direction

The passenger shouts which way to drive, and the driver answers. The motion that the passenger begins (IpAddr) says which way it
is.
================
*/
void Chat_Direction(void *ppsg)
{
    VOICEENTRY DrvTbl[36] = {
        { 3, 55, 0x7FFFFFFF }, { 1, 55, 0x7FFFFFFF }, { 3, 55, 0x7FFFFFFF },
        { 29, 55, 0x7FFFFFFF }, { 31, 55, 0x7FFFFFFF }, { 13, 55, 0x7FFFFFFF },
        { 4, 55, 0x7FFFFFFF }, { 30, 55, 0x7FFFFFFF }, { 33, 55, 0x7FFFFFFF },
        { 67, 55, 0x7FFFFFFF }, { 45, 55, 0x7FFFFFFF }, { 47, 55, 0x7FFFFFFF },
        { 70, 55, 0x7FFFFFFF }, { 58, 55, 0x7FFFFFFF }, { 48, 55, 0x7FFFFFFF },
        { 57, 55, 0x7FFFFFFF }, { 71, 55, 0x7FFFFFFF }, { 72, 55, 0x7FFFFFFF },
        { 128, 55, 0x7FFFFFFF }, { 129, 55, 0x7FFFFFFF }, { 152, 55, 0x7FFFFFFF },
        { 130, 55, 0x7FFFFFFF }, { 130, 55, 0x7FFFFFFF }, { 154, 55, 0x7FFFFFFF },
        { 153, 55, 0x7FFFFFFF }, { 142, 55, 0x7FFFFFFF }, { 155, 55, 0x7FFFFFFF },
        { 111, 55, 0x7FFFFFFF }, { 88, 55, 0x7FFFFFFF }, { 89, 55, 0x7FFFFFFF },
        { 86, 55, 0x7FFFFFFF }, { 114, 55, 0x7FFFFFFF }, { 90, 55, 0x7FFFFFFF },
        { 100, 55, 0x7FFFFFFF }, { 115, 55, 0x7FFFFFFF }, { 116, 55, 0x7FFFFFFF }
    };
    VOICEENTRY PsgTbl[45] = {
        { 330, 20, 0x7FFFFFFF }, { 289, 20, 0x7FFFFFFF }, { 341, 20, 0x7FFFFFFF },
        { 342, 20, 0x7FFFFFFF }, { 290, 20, 0x7FFFFFFF }, { 291, 20, 0x7FFFFFFF },
        { 281, 20, 0x7FFFFFFF }, { 292, 20, 0x7FFFFFFF }, { 293, 20, 0x7FFFFFFF },
        { 367, 20, 0x7FFFFFFF }, { 423, 20, 0x7FFFFFFF }, { 384, 20, 0x7FFFFFFF },
        { 424, 20, 0x7FFFFFFF }, { 380, 20, 0x7FFFFFFF }, { 381, 20, 0x7FFFFFFF },
        { 368, 20, 0x7FFFFFFF }, { 382, 20, 0x7FFFFFFF }, { 383, 20, 0x7FFFFFFF },
        { 441, 20, 0x7FFFFFFF }, { 447, 20, 0x7FFFFFFF }, { 499, 20, 0x7FFFFFFF },
        { 500, 20, 0x7FFFFFFF }, { 448, 20, 0x7FFFFFFF }, { 449, 20, 0x7FFFFFFF },
        { 488, 20, 0x7FFFFFFF }, { 450, 20, 0x7FFFFFFF }, { 451, 20, 0x7FFFFFFF },
        { 596, 20, 0x7FFFFFFF }, { 531, 20, 0x7FFFFFFF }, { 578, 20, 0x7FFFFFFF },
        { 579, 20, 0x7FFFFFFF }, { 532, 20, 0x7FFFFFFF }, { 533, 20, 0x7FFFFFFF },
        { 522, 20, 0x7FFFFFFF }, { 534, 20, 0x7FFFFFFF }, { 535, 20, 0x7FFFFFFF },
        { 200, 20, 0x7FFFFFFF }, { 206, 20, 0x7FFFFFFF }, { 258, 20, 0x7FFFFFFF },
        { 259, 20, 0x7FFFFFFF }, { 207, 20, 0x7FFFFFFF }, { 208, 20, 0x7FFFFFFF },
        { 246, 20, 0x7FFFFFFF }, { 209, 20, 0x7FFFFFFF }, { 210, 20, 0x7FFFFFFF }
    };

    switch (((PASSENGER *) ppsg)->IpAddr) {
    // straight on: FCV_PI_go_front... and FCV_PI_hey_front...
    case 120:
    case 122:
    case 124:
    case 136:
    case 138:
    case 140:
        if (Game_No == GAME_CRAZY_BOX && (MiniGame_No == BOX_DRIFT || MiniGame_No == BOX_THROUGH || MiniGame_No == BOX_ATTACK)) {
            DirTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 9 + 3];
        } else {
            DirTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 9 + ChatRandom % 4];
        }
        break;
    // to the left: ..._back_l and ..._left
    case 116:
    case 126:
    case 132:
    case 142:
        DirTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 9 + 5];
        break;
    // to the right: ..._back_r and ..._right
    case 118:
    case 128:
    case 134:
    case 144:
        DirTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 9 + 4];
        break;
    // back: ..._back2
    case 114:
    case 130:
        DirTbl[2] = PsgTbl[((PASSENGER *) ppsg)->typeVoice * 9 + 6 + ChatRandom % 3];
        break;
    }

    switch (((PASSENGER *) ppsg)->IpAddr) {
    // FCV_PI_go_...
    case 116:
    case 118:
    case 120:
    case 122:
    case 124:
    case 126:
    case 128:
        DirTbl[0] = DrvTbl[(TaxiDriver.ManType - 1) * 9 + (ChatRandom2 >> 2) % 3];
        break;
    // FCV_PI_hey_...: the taxi goes the wrong way
    case 132:
    case 134:
    case 136:
    case 138:
    case 140:
    case 142:
    case 144:
        DirTbl[0] = DrvTbl[(TaxiDriver.ManType - 1) * 9 + 3 + (ChatRandom2 >> 2) % 3];
        break;
    case 114:
    case 130:
        DirTbl[0] = DrvTbl[(TaxiDriver.ManType - 1) * 9 + 6 + (ChatRandom2 >> 2) % 3];
        break;
    }

    Voice_ShutUp(1);
    Voice_Request(DirTbl, 1, 115, 0);
    Voice_ShutUp(2);
    Voice_Request(&DirTbl[2], 2, 115, 0);
}

static VOICEENTRY CrushTbl[] = {
    { 0, 0, 2147483647 },
    { 0, 15, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_Crush

The passenger's cry when the car hits something. Type is how hard: 0, 1 or 2. The two harder ones cut off what the passenger is
saying, and a second cry follows the first.
================
*/
void Chat_Crush(void *ppsg, int Type)
{
    Uint32 VTblLight[25] = {
        282, 331, 284, 332, 333,
        369, 414, 372, 375, 377,
        442, 489, 444, 456, 456,
        523, 524, 526, 569, 570,
        201, 247, 203, 249, 249
    };
    Uint32 VTblHitA[5] = { 331, 415, 489, 524, 247 };
    Uint32 VTblHitB[15] = {
        283, 285, 286,
        370, 373, 374,
        443, 490, 445,
        525, 527, 528,
        202, 248, 204
    };
    Uint32 VTblHardA[10] = {
        332, 333,
        376, 377,
        456, 456,
        569, 570,
        249, 249
    };
    Uint32 VTblHardB[10] = {
        287, 288,
        378, 379,
        491, 446,
        529, 530,
        250, 205
    };

    switch (Type) {
    case 0:
        CrushTbl[0].Addr = VTblLight[((PASSENGER *) ppsg)->typeVoice * 5 + ChatRandom % 5];
        CrushTbl[1].Addr = 0;
        break;
    case 1:
        CrushTbl[0].Addr = VTblHitA[((PASSENGER *) ppsg)->typeVoice];
        CrushTbl[1].Addr = VTblHitB[((PASSENGER *) ppsg)->typeVoice * 3 + ChatRandom % 3];
        Voice_ShutUp(2);
        break;
    case 2:
        CrushTbl[0].Addr = VTblHardA[(((PASSENGER *) ppsg)->typeVoice << 1) + ((ChatRandom & 2) >> 1 & 1)];
        CrushTbl[1].Addr = VTblHardB[(((PASSENGER *) ppsg)->typeVoice << 1) + (ChatRandom & 1)];
        Voice_ShutUp(2);
        break;
    }

    Voice_Request(CrushTbl, 2, 115, 0);
}

static VOICEENTRY ChoinTbl[] = {
    { 0, 20, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_Choin

The passenger's cheer for a crazy stunt. Grade 3 has cheers of its own.
================
*/
void Chat_Choin(void *ppsg, int Grade)
{
    static Uint32 VTbl_PMBY[6] = { 339, 340, 350, 351, 352, 298 };
    static Uint32 VTbl_PMWY[4] = { 421, 422, 431, 432 };
    static Uint32 VTbl_PWBY[5] = { 497, 498, 507, 510, 511 };
    static Uint32 VTbl_PWWY[6] = { 576, 577, 586, 587, 593, 594 };
    static Uint32 VTbl_PBWO[5] = { 256, 257, 266, 267, 274 };
    static Uint32 *VTbl[5] = { VTbl_PMBY, VTbl_PMWY, VTbl_PWBY, VTbl_PWWY, VTbl_PBWO };
    Uint32 numVtbl[5] = { 6, 4, 5, 6, 5 };
    Uint32 VTblS[25] = {
        334, 335, 336, 337, 338,
        416, 417, 418, 419, 420,
        492, 493, 494, 495, 496,
        571, 572, 573, 574, 575,
        251, 252, 253, 254, 255
    };
    Uint32 addr;

    if (Grade == 3) {
        ChoinTbl[0].Addr = VTblS[((PASSENGER *) ppsg)->typeVoice * 5 + ChatRandom % 5];
    } else {
        addr = VTbl[((PASSENGER *) ppsg)->typeVoice][ChatRandom % numVtbl[((PASSENGER *) ppsg)->typeVoice]];
        if (ChoinTbl[0].Addr == addr) {
            // BUG: the next recording is only looked up, and addr is never read, so the same one is played twice in a row. guess: the look into the table. Only
            // the second division is sure
            addr = VTbl[((PASSENGER *) ppsg)->typeVoice][(ChatRandom + 1) % numVtbl[((PASSENGER *) ppsg)->typeVoice]];
        } else {
            ChoinTbl[0].Addr = addr;
        }
    }

    Voice_ShutUp(2);
    Voice_Request(ChoinTbl, 2, 115, 0);
}

static VOICEENTRY IrritateTbl[] = {
    { 0, 0, 2147483647 },
    { 0, 0, 0 }
};

static VOICEENTRY IrritateTbl2[] = {
    { 0, 150, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_Iraira

What is said when it takes too long. Type 2: the passenger gives up and jumps out, and both speak. Otherwise Who is the one that
speaks, 0 the driver and 1 the passenger, who gets angrier with Type 1.
================
*/
void Chat_Iraira(void *ppsg, int Who, int Type)
{
    Uint32 AxelIraTbl[8] = {
        4, 30, 5, 32, 33, 14, 34, 15
    };
    Uint32 JoeIraTbl[6] = {
        57, 48, 73, 49, 74, 50
    };
    Uint32 GenaIraTbl[6] = {
        145, 153, 131, 155, 156, 132
    };
    Uint32 GusIraTbl[7] = {
        86, 115, 116, 117, 91, 101, 118
    };
    Uint32 DrvOutTbl[4] = {
        21, 61, 144, 105
    };
    Uint32 PsgIraTbl[25] = {
        304, 341, 294, 295, 348,
        395, 384, 385, 386, 389,
        461, 499, 452, 453, 455,
        545, 578, 536, 537, 540,
        219, 258, 211, 212, 214
    };
    Uint32 PsgOutTbl[5] = {
        297, 430, 505, 539, 264
    };

    if (Type == 2) {
        IrritateTbl[0].Addr = PsgOutTbl[((PASSENGER *) ppsg)->typeVoice];
        IrritateTbl2[0].Addr = DrvOutTbl[TaxiDriver.ManType - 1];
        Voice_ShutUp(1);
        Voice_Request(IrritateTbl2, 1, 115, 0);
        Voice_ShutUp(2);
        Voice_Request(IrritateTbl, 2, 115, 0);
    } else if (Who == 0) {
        switch (TaxiDriver.ManType) {
        case 1:
            IrritateTbl[0].Addr = AxelIraTbl[ChatRandom % (sizeof(AxelIraTbl) / sizeof(AxelIraTbl[0]))];
            break;
        case 2:
            IrritateTbl[0].Addr = JoeIraTbl[ChatRandom % (sizeof(JoeIraTbl) / sizeof(JoeIraTbl[0]))];
            break;
        case 3:
            IrritateTbl[0].Addr = GenaIraTbl[ChatRandom % (sizeof(GenaIraTbl) / sizeof(GenaIraTbl[0]))];
            break;
        case 4:
            IrritateTbl[0].Addr = GusIraTbl[ChatRandom % (sizeof(GusIraTbl) / sizeof(GusIraTbl[0]))];
            break;
        default:
            IrritateTbl[0].Addr = 0;
            break;
        }

        Voice_ShutUp(1);
        Voice_Request(IrritateTbl, 1, 115, 0);
    } else if (Who == 1) {
        switch (Type) {
        case 0:
            IrritateTbl[0].Addr = PsgIraTbl[((PASSENGER *) ppsg)->typeVoice * 5];
            break;
        case 1:
            IrritateTbl[0].Addr = PsgIraTbl[((PASSENGER *) ppsg)->typeVoice * 5 + ChatRandom % 4 + 1];
            break;
        }

        Voice_ShutUp(2);
        Voice_Request(IrritateTbl, 2, 115, 0);
    }
}

static const VOICEENTRY PickSomeoneUpTbl[] = {
    { 22, 30, 2147483647 },
    { 0, 0, 0 },
    { 62, 30, 2147483647 },
    { 0, 0, 0 },
    { 146, 30, 2147483647 },
    { 0, 0, 0 },
    { 106, 30, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_PickSomeoneUp

The driver, still without a passenger, says that it is time to find one.
================
*/
void Chat_PickSomeoneUp(void *ppsg)
{
    if (!TaxiDriver.isPsgOn) {
        Voice_ShutUp(1);
        Voice_Request(&PickSomeoneUpTbl[(TaxiDriver.ManType - 1) * 2], 1, 110, 0);
    }
}

static const VOICEENTRY HeyTaxiTbl[] = {
    { 694, 20, 2147483647 },
    { 0, 0, 0 },
    { 695, 20, 2147483647 },
    { 0, 0, 0 },
    { 696, 20, 2147483647 },
    { 0, 0, 0 },
    { 697, 20, 2147483647 },
    { 0, 0, 0 },
    { 693, 20, 2147483647 },
    { 0, 0, 0 }
};

Uint32 HeyTaxi_TblSE[] = { 0x100004C, 0x100004D, 0x100004E, 0x100004F, 0x1000050 };

/*
================
Chat_HeyTaxi

Somebody at the roadside calls for the taxi, from the left or from the right of the picture. Only while the taxi is empty.
================
*/
void Chat_HeyTaxi(void *ppsg)
{
    if (!TaxiDriver.isPsgOn) {
        NLpoint3 vt;

        nlProjectScreen3D(&((PASSENGER *) ppsg)->pos, &vt);
        if (vt.x < 0.0f) {
            Sound_Request(HeyTaxi_TblSE[((PASSENGER *) ppsg)->typeVoice] | 0x4000000, 1);
        } else {
            Sound_Request(HeyTaxi_TblSE[((PASSENGER *) ppsg)->typeVoice] | 0x8000000, 1);
        }
    }
}

static const VOICEENTRY DamnTbl[] = {
    { 301, 20, 2147483647 },
    { 0, 0, 0 },
    { 304, 20, 2147483647 },
    { 0, 0, 0 },
    { 355, 20, 2147483647 },
    { 0, 0, 0 },
    { 395, 20, 2147483647 },
    { 0, 0, 0 },
    { 437, 20, 2147483647 },
    { 0, 0, 0 },
    { 461, 20, 2147483647 },
    { 0, 0, 0 },
    { 516, 20, 2147483647 },
    { 0, 0, 0 },
    { 545, 20, 2147483647 },
    { 0, 0, 0 },
    { 196, 20, 2147483647 },
    { 0, 0, 0 },
    { 219, 20, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_DamnIt

Somebody at the roadside swears after the taxi.
================
*/
void Chat_DamnIt(void *ppsg)
{
    VOICEENTRY *pVe;

    // BUG: the entries come in pairs, so an odd number chooses the one that only ends a list, and nobody swears
    pVe = &DamnTbl[((PASSENGER *) ppsg)->typeVoice * 4] + (ChatRandom & 1);

    Voice_ShutUp(3);
    Voice_Request(pVe, 3, 100, ((PASSENGER *) ppsg)->isLeftOfCam ? -15 : 15);
}

static const VOICEENTRY DontPassTbl[] = {
    { 300, 20, 2147483647 },
    { 0, 0, 0 },
    { 390, 20, 2147483647 },
    { 0, 0, 0 },
    { 509, 20, 2147483647 },
    { 0, 0, 0 },
    { 589, 20, 2147483647 },
    { 0, 0, 0 },
    { 269, 20, 2147483647 },
    { 0, 0, 0 }
};

/*
================
Chat_DontPass

Somebody at the roadside asks the taxi not to drive by. Only while it is empty.
================
*/
void Chat_DontPass(void *ppsg)
{
    if (!TaxiDriver.isPsgOn) {
        Voice_ShutUp(3);

        if (((PASSENGER *) ppsg)->typeVoice < 2) {
            Voice_Request(&DontPassTbl[((PASSENGER *) ppsg)->typeVoice << 1], 3, 100,
                    ((PASSENGER *) ppsg)->isLeftOfCam ? -15 : 15);
        } else {
            Voice_Request(&DontPassTbl[((PASSENGER *) ppsg)->typeVoice << 1], 3, 80,
                    ((PASSENGER *) ppsg)->isLeftOfCam ? -15 : 15);
        }
    }
}
