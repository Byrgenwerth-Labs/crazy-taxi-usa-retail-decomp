// motion_tbl.c -- 

#include "common.h"

static int *mptbl_Man[] = {
    NULL, (int *) 0x462, (int *) 0x463, (int *) 0x464, (int *) 0x465, (int *) 0x466, (int *) 0x467, (int *) 0x468,
    (int *) 0x469, (int *) 0x46A, (int *) 0x46B, (int *) 0x46C, (int *) 0x46D, (int *) 0x46E, (int *) 0x46F,
    (int *) 0x470
};
int *mptbl_plyrA[] = {
    NULL, (int *) 0x471, (int *) 0x475, (int *) 0x479, (int *) 0x47A, (int *) 0x47C, (int *) 0x480, (int *) 0x481,
    (int *) 0x483, (int *) 0x485, (int *) 0x486, (int *) 0x487, (int *) 0x488, (int *) 0x489, (int *) 0x48A,
    (int *) 0x48B
};
int *mptbl_plyrB[] = {
    NULL, (int *) 0x4A7, (int *) 0x4AE, (int *) 0x4AF, (int *) 0x4B0, (int *) 0x4B2, (int *) 0x4B6, (int *) 0x4B7,
    (int *) 0x4B9, (int *) 0x4BA, (int *) 0x4BB, (int *) 0x4BC, (int *) 0x4BD, (int *) 0x4BE, (int *) 0x4BF,
    (int *) 0x4C0
};
int *mptbl_plyrC[] = {
    NULL, (int *) 0x127, (int *) 0x14F, (int *) 0x157, (int *) 0x12C, (int *) 0x153, (int *) 0x158, (int *) 0x12D,
    (int *) 0x132, (int *) 0x12A, (int *) 0x14D, (int *) 0x130, (int *) 0x12B, (int *) 0x14E, (int *) 0x131,
    (int *) 0x12E
};
int *mptbl_plyrD[] = {
    NULL, (int *) 0x4DD, (int *) 0x4E2, (int *) 0x4E3, (int *) 0x4E5, (int *) 0x4E7, (int *) 0x4EB, (int *) 0x4EC,
    (int *) 0x4EE, (int *) 0x4EF, (int *) 0x4F0, (int *) 0x4F1, (int *) 0x4F2, (int *) 0x4F3, (int *) 0x4F4,
    (int *) 0x4F5
};
static int *mptbl_pplMC[] = {
    NULL, (int *) 0x50F, NULL, (int *) 0x510, (int *) 0x511, NULL, (int *) 0x512, (int *) 0x514, (int *) 0x515,
    (int *) 0x516, (int *) 0x517, (int *) 0x518, (int *) 0x519, (int *) 0x51A, (int *) 0x51B, NULL
};
static int *mptbl_pplMD[] = {
    NULL, (int *) 0x51C, NULL, (int *) 0x51D, (int *) 0x51E, NULL, (int *) 0x51F, (int *) 0x520, (int *) 0x521,
    (int *) 0x522, (int *) 0x523, (int *) 0x524, (int *) 0x525, (int *) 0x526, (int *) 0x527, NULL
};
static int *mptbl_pplME[] = {
    NULL, (int *) 0x528, NULL, (int *) 0x529, (int *) 0x52A, NULL, (int *) 0x52B, (int *) 0x52C, (int *) 0x52D,
    (int *) 0x52E, (int *) 0x52F, (int *) 0x530, (int *) 0x531, (int *) 0x532, (int *) 0x533, NULL
};
static int *mptbl_pplMF[] = {
    NULL, (int *) 0x534, NULL, (int *) 0x535, (int *) 0x536, NULL, (int *) 0x537, (int *) 0x538, (int *) 0x539,
    (int *) 0x53A, (int *) 0x53B, (int *) 0x53C, (int *) 0x53D, (int *) 0x53E, (int *) 0x53F, NULL
};
static int *mptbl_pplMG[] = {
    NULL, (int *) 0x540, NULL, (int *) 0x541, (int *) 0x542, NULL, (int *) 0x543, (int *) 0x544, (int *) 0x545,
    (int *) 0x546, (int *) 0x547, (int *) 0x548, (int *) 0x549, (int *) 0x54A, (int *) 0x54B, NULL
};
static int *mptbl_pplMH[] = {
    NULL, (int *) 0x54C, NULL, (int *) 0x54D, (int *) 0x54E, NULL, (int *) 0x54F, (int *) 0x550, (int *) 0x551,
    (int *) 0x552, (int *) 0x553, (int *) 0x554, (int *) 0x555, (int *) 0x556, (int *) 0x557, NULL
};
static int *mptbl_pplMI[] = {
    NULL, (int *) 0x558, NULL, (int *) 0x55A, (int *) 0x55B, NULL, (int *) 0x55C, (int *) 0x55D, (int *) 0x55E,
    (int *) 0x55F, (int *) 0x560, (int *) 0x561, (int *) 0x562, (int *) 0x563, (int *) 0x564, NULL
};
static int *mptbl_pplWA[] = {
    NULL, (int *) 0x565, NULL, (int *) 0x566, (int *) 0x567, NULL, (int *) 0x568, (int *) 0x569, (int *) 0x56A,
    NULL, (int *) 0x56C, (int *) 0x56D, NULL, (int *) 0x56E, (int *) 0x56F, NULL
};
static int *mptbl_pplWB[] = {
    NULL, (int *) 0x570, NULL, (int *) 0x572, (int *) 0x573, NULL, (int *) 0x574, (int *) 0x575, (int *) 0x576,
    NULL, (int *) 0x577, (int *) 0x578, NULL, (int *) 0x579, (int *) 0x57A, NULL
};
static int *mptbl_pplXA[] = {
    NULL, (int *) 0x57B, (int *) 0x57E, (int *) 0x57F, (int *) 0x580, (int *) 0x581, (int *) 0x582, (int *) 0x583,
    (int *) 0x584, (int *) 0x585, (int *) 0x586, (int *) 0x587, (int *) 0x588, (int *) 0x589, (int *) 0x58A,
    (int *) 0x58B
};
static int *mptbl_pplXB[] = {
    NULL, (int *) 0x58D, (int *) 0x590, (int *) 0x591, (int *) 0x592, (int *) 0x593, (int *) 0x594, (int *) 0x595,
    (int *) 0x596, (int *) 0x597, (int *) 0x598, (int *) 0x599, (int *) 0x59A, (int *) 0x59B, (int *) 0x59C,
    (int *) 0x59D
};
static int *mptbl_pplXD[] = {
    NULL, (int *) 0x59F, NULL, (int *) 0x5A1, (int *) 0x5A2, (int *) 0x5A3, (int *) 0x5A4, (int *) 0x5A5,
    (int *) 0x5A6, (int *) 0x5A7, (int *) 0x5A8, (int *) 0x5A9, (int *) 0x5AA, (int *) 0x5AB, (int *) 0x5AC, NULL
};
static int *mptbl_pplYA[] = {
    NULL, (int *) 0x159, NULL, (int *) 0x164, (int *) 0x15B, NULL, (int *) 0x165, (int *) 0x15C, (int *) 0x160,
    NULL, (int *) 0x162, (int *) 0x15E, NULL, (int *) 0x163, (int *) 0x15F, (int *) 0x15D
};
static int *mptbl_pplYB[] = {
    NULL, (int *) 0x166, NULL, (int *) 0x170, (int *) 0x167, NULL, (int *) 0x171, (int *) 0x168, (int *) 0x16C,
    NULL, (int *) 0x16E, (int *) 0x16A, NULL, (int *) 0x16F, (int *) 0x16B, (int *) 0x169
};
static int *mptbl_pplYC[] = {
    NULL, (int *) 0x172, NULL, (int *) 0x17D, (int *) 0x174, NULL, (int *) 0x17E, (int *) 0x175, (int *) 0x179,
    NULL, (int *) 0x17B, (int *) 0x177, NULL, (int *) 0x17C, (int *) 0x178, (int *) 0x176
};
static int *mptbl_pplYD[] = {
    NULL, (int *) 0x17F, NULL, (int *) 0x18A, (int *) 0x181, NULL, (int *) 0x18B, (int *) 0x182, (int *) 0x186,
    NULL, (int *) 0x188, (int *) 0x184, NULL, (int *) 0x189, (int *) 0x185, (int *) 0x183
};
static int *mptbl_pplYE[] = {
    NULL, (int *) 0x18C, NULL, (int *) 0x197, (int *) 0x18E, NULL, (int *) 0x198, (int *) 0x18F, (int *) 0x193,
    NULL, (int *) 0x195, (int *) 0x191, NULL, (int *) 0x196, (int *) 0x192, (int *) 0x190
};
static int *mptbl_pplYF[] = {
    NULL, (int *) 0x199, (int *) 0x1A5, (int *) 0x1A7, (int *) 0x19D, (int *) 0x1A6, (int *) 0x1A8, (int *) 0x19E,
    (int *) 0x1A2, (int *) 0x19B, (int *) 0x1A3, (int *) 0x1A0, (int *) 0x19C, (int *) 0x1A4, (int *) 0x1A1,
    (int *) 0x19F
};
static int *mptbl_psgAA[] = {
    NULL, (int *) 0x1A9, (int *) 0x1B6, (int *) 0x1BE, (int *) 0x1AD, (int *) 0x1BA, (int *) 0x1BF, (int *) 0x1AE,
    (int *) 0x1B2, (int *) 0x1AB, (int *) 0x1B4, (int *) 0x1B0, (int *) 0x1AC, (int *) 0x1B5, (int *) 0x1B1,
    (int *) 0x1AF
};
static int *mptbl_psgAB[] = {
    NULL, (int *) 0x1C0, (int *) 0x1CC, (int *) 0x1D4, (int *) 0x1C3, (int *) 0x1D0, (int *) 0x1D5, (int *) 0x1C4,
    (int *) 0x1C9, (int *) 0x1C1, (int *) 0x1CA, (int *) 0x1C7, (int *) 0x1C2, (int *) 0x1CB, (int *) 0x1C8,
    (int *) 0x1C5
};
static int *mptbl_psgAC[] = {
    NULL, (int *) 0x1D6, (int *) 0x1E5, (int *) 0x1ED, (int *) 0x1D9, (int *) 0x1E9, (int *) 0x1EE, (int *) 0x1DB,
    (int *) 0x1E2, (int *) 0x1D7, (int *) 0x1E3, (int *) 0x1DE, (int *) 0x1D8, (int *) 0x1E4, (int *) 0x1E0,
    (int *) 0x1DD
};
static int *mptbl_psgAD[] = {
    NULL, (int *) 0x1EF, (int *) 0x1FA, (int *) 0x202, (int *) 0x1F2, (int *) 0x1FE, (int *) 0x203, (int *) 0x1F3,
    (int *) 0x1F7, (int *) 0x1F0, (int *) 0x1F8, (int *) 0x1F5, (int *) 0x1F1, (int *) 0x1F9, (int *) 0x1F6,
    (int *) 0x1F4
};
static int *mptbl_psgAE[] = {
    NULL, (int *) 0x204, (int *) 0x212, (int *) 0x21A, (int *) 0x20A, (int *) 0x216, (int *) 0x21B, (int *) 0x20B,
    (int *) 0x20F, (int *) 0x208, (int *) 0x210, (int *) 0x20D, (int *) 0x209, (int *) 0x211, (int *) 0x20E,
    (int *) 0x20C
};
static int *mptbl_psgAH[] = {
    NULL, (int *) 0x21C, (int *) 0x227, (int *) 0x22F, (int *) 0x21F, (int *) 0x22B, (int *) 0x230, (int *) 0x220,
    (int *) 0x224, (int *) 0x21D, (int *) 0x225, (int *) 0x222, (int *) 0x21E, (int *) 0x226, (int *) 0x223,
    (int *) 0x221
};
static int *mptbl_psgAI[] = {
    NULL, (int *) 0x231, (int *) 0x23E, (int *) 0x246, (int *) 0x234, (int *) 0x242, (int *) 0x247, (int *) 0x235,
    (int *) 0x23A, (int *) 0x232, (int *) 0x23C, (int *) 0x238, (int *) 0x233, (int *) 0x23D, (int *) 0x239,
    (int *) 0x236
};
static int *mptbl_psgAJ[] = {
    NULL, (int *) 0x248, (int *) 0x255, (int *) 0x25D, (int *) 0x24D, (int *) 0x259, (int *) 0x25E, (int *) 0x24E,
    (int *) 0x252, (int *) 0x24B, (int *) 0x253, (int *) 0x250, (int *) 0x24C, (int *) 0x254, (int *) 0x251,
    (int *) 0x24F
};
static int *mptbl_psgAK[] = {
    NULL, (int *) 0x25F, (int *) 0x26B, (int *) 0x273, (int *) 0x262, (int *) 0x26F, (int *) 0x274, (int *) 0x263,
    (int *) 0x268, (int *) 0x260, (int *) 0x269, (int *) 0x266, (int *) 0x261, (int *) 0x26A, (int *) 0x267,
    (int *) 0x264
};
static int *mptbl_psgAL[] = {
    NULL, (int *) 0x275, (int *) 0x282, (int *) 0x28A, (int *) 0x278, (int *) 0x286, (int *) 0x28B, (int *) 0x27A,
    (int *) 0x27F, (int *) 0x276, (int *) 0x280, (int *) 0x27D, (int *) 0x277, (int *) 0x281, (int *) 0x27E,
    (int *) 0x27C
};
static int *mptbl_psgAM[] = {
    NULL, (int *) 0x28C, (int *) 0x297, (int *) 0x29D, (int *) 0x28F, (int *) 0x299, (int *) 0x29E, (int *) 0x290,
    (int *) 0x294, (int *) 0x28D, (int *) 0x295, (int *) 0x292, (int *) 0x28E, (int *) 0x296, (int *) 0x293,
    (int *) 0x291
};
static int *mptbl_psgAN[] = {
    NULL, (int *) 0x29F, (int *) 0x2AC, (int *) 0x2B4, (int *) 0x2A3, (int *) 0x2B0, (int *) 0x2B5, (int *) 0x2A4,
    (int *) 0x2A8, (int *) 0x2A1, (int *) 0x2AA, (int *) 0x2A6, (int *) 0x2A2, (int *) 0x2AB, (int *) 0x2A7,
    (int *) 0x2A5
};
static int *mptbl_psgAO[] = {
    NULL, (int *) 0x2B7, (int *) 0x2C6, (int *) 0x2CC, (int *) 0x2BB, (int *) 0x2CA, (int *) 0x2CD, (int *) 0x2BC,
    (int *) 0x2C3, (int *) 0x2B9, (int *) 0x2C4, (int *) 0x2BF, (int *) 0x2BA, (int *) 0x2C5, (int *) 0x2C1,
    (int *) 0x2BD
};
static int *mptbl_psgAP[] = {
    NULL, (int *) 0x2CE, (int *) 0x2D9, (int *) 0x2DF, (int *) 0x2D1, (int *) 0x2DB, (int *) 0x2E0, (int *) 0x2D2,
    (int *) 0x2D6, (int *) 0x2CF, (int *) 0x2D7, (int *) 0x2D4, (int *) 0x2D0, (int *) 0x2D8, (int *) 0x2D5,
    (int *) 0x2D3
};
static int *mptbl_psgAQ[] = {
    NULL, (int *) 0x2E1, (int *) 0x2EE, (int *) 0x2F6, (int *) 0x2E4, (int *) 0x2F2, (int *) 0x2F7, (int *) 0x2E5,
    (int *) 0x2EA, (int *) 0x2E2, (int *) 0x2EC, (int *) 0x2E8, (int *) 0x2E3, (int *) 0x2ED, (int *) 0x2E9,
    (int *) 0x2E6
};
static int *mptbl_psgAS[] = {
    NULL, (int *) 0x2F8, (int *) 0x303, (int *) 0x30B, (int *) 0x2FB, (int *) 0x307, (int *) 0x30C, (int *) 0x2FC,
    (int *) 0x300, (int *) 0x2F9, (int *) 0x301, (int *) 0x2FE, (int *) 0x2FA, (int *) 0x302, (int *) 0x2FF,
    (int *) 0x2FD
};
static int *mptbl_psgAT[] = {
    NULL, (int *) 0x30D, (int *) 0x31A, (int *) 0x322, (int *) 0x311, (int *) 0x31E, (int *) 0x323, (int *) 0x312,
    (int *) 0x317, (int *) 0x30F, (int *) 0x318, (int *) 0x315, (int *) 0x310, (int *) 0x319, (int *) 0x316,
    (int *) 0x313
};
static int *mptbl_psgAU[] = {
    NULL, (int *) 0x324, (int *) 0x331, (int *) 0x339, (int *) 0x329, (int *) 0x335, (int *) 0x33A, (int *) 0x32A,
    (int *) 0x32E, (int *) 0x327, (int *) 0x32F, (int *) 0x32C, (int *) 0x328, (int *) 0x330, (int *) 0x32D,
    (int *) 0x32B
};
static int *mptbl_psgAW[] = {
    NULL, (int *) 0x33B, (int *) 0x347, (int *) 0x34F, (int *) 0x33F, (int *) 0x34B, (int *) 0x350, (int *) 0x340,
    (int *) 0x344, (int *) 0x33D, (int *) 0x345, (int *) 0x342, (int *) 0x33E, (int *) 0x346, (int *) 0x343,
    (int *) 0x341
};
static int *mptbl_psgAZ[] = {
    NULL, (int *) 0x351, (int *) 0x360, (int *) 0x368, (int *) 0x354, (int *) 0x364, (int *) 0x369, (int *) 0x356,
    (int *) 0x35D, (int *) 0x352, (int *) 0x35E, (int *) 0x359, (int *) 0x353, (int *) 0x35F, (int *) 0x35B,
    (int *) 0x358
};
static int *mptbl_psgBA[] = {
    NULL, (int *) 0x36A, (int *) 0x376, (int *) 0x37E, (int *) 0x36E, (int *) 0x37A, (int *) 0x37F, (int *) 0x36F,
    (int *) 0x373, (int *) 0x36C, (int *) 0x374, (int *) 0x371, (int *) 0x36D, (int *) 0x375, (int *) 0x372,
    (int *) 0x370
};
static int *mptbl_psgBB[] = {
    NULL, (int *) 0x380, (int *) 0x38F, (int *) 0x397, (int *) 0x384, (int *) 0x393, (int *) 0x398, (int *) 0x385,
    (int *) 0x38C, (int *) 0x382, (int *) 0x38D, (int *) 0x388, (int *) 0x383, (int *) 0x38E, (int *) 0x38A,
    (int *) 0x386
};
static int *mptbl_psgBC[] = {
    NULL, (int *) 0x399, (int *) 0x3A5, (int *) 0x3AD, (int *) 0x39C, (int *) 0x3A9, (int *) 0x3AE, (int *) 0x39D,
    (int *) 0x3A2, (int *) 0x39A, (int *) 0x3A3, (int *) 0x3A0, (int *) 0x39B, (int *) 0x3A4, (int *) 0x3A1,
    (int *) 0x39E
};
static int *mptbl_psgBD[] = {
    NULL, (int *) 0x3AF, (int *) 0x3BC, (int *) 0x3C4, (int *) 0x3B3, (int *) 0x3C0, (int *) 0x3C5, (int *) 0x3B4,
    (int *) 0x3B9, (int *) 0x3B1, (int *) 0x3BA, (int *) 0x3B7, (int *) 0x3B2, (int *) 0x3BB, (int *) 0x3B8,
    (int *) 0x3B5
};
static int *mptbl_psgBE[] = {
    NULL, (int *) 0x3C6, (int *) 0x3D2, (int *) 0x3DA, (int *) 0x3CA, (int *) 0x3D6, (int *) 0x3DB, (int *) 0x3CB,
    (int *) 0x3CF, (int *) 0x3C8, (int *) 0x3D0, (int *) 0x3CD, (int *) 0x3C9, (int *) 0x3D1, (int *) 0x3CE,
    (int *) 0x3CC
};
static int *mptbl_psgBF[] = {
    NULL, (int *) 0x3DC, (int *) 0x3E8, (int *) 0x3F0, (int *) 0x3E0, (int *) 0x3EC, (int *) 0x3F1, (int *) 0x3E1,
    (int *) 0x3E5, (int *) 0x3DE, (int *) 0x3E6, (int *) 0x3E3, (int *) 0x3DF, (int *) 0x3E7, (int *) 0x3E4,
    (int *) 0x3E2
};
static int *mptbl_psgBG[] = {
    NULL, (int *) 0x3F2, (int *) 0x3FD, (int *) 0x405, (int *) 0x3F5, (int *) 0x401, (int *) 0x406, (int *) 0x3F6,
    (int *) 0x3FA, (int *) 0x3F3, (int *) 0x3FB, (int *) 0x3F8, (int *) 0x3F4, (int *) 0x3FC, (int *) 0x3F9,
    (int *) 0x3F7
};
static int *mptbl_psgBH[] = {
    NULL, (int *) 0x407, (int *) 0x413, (int *) 0x41B, (int *) 0x40B, (int *) 0x417, (int *) 0x41C, (int *) 0x40C,
    (int *) 0x410, (int *) 0x409, (int *) 0x411, (int *) 0x40E, (int *) 0x40A, (int *) 0x412, (int *) 0x40F,
    (int *) 0x40D
};
static int *mptbl_psgBI[] = {
    NULL, (int *) 0x41D, (int *) 0x42A, (int *) 0x432, (int *) 0x421, (int *) 0x42E, (int *) 0x433, (int *) 0x422,
    (int *) 0x427, (int *) 0x41F, (int *) 0x428, (int *) 0x425, (int *) 0x420, (int *) 0x429, (int *) 0x426,
    (int *) 0x423
};
static int *mptbl_psgBJ[] = {
    NULL, (int *) 0x434, (int *) 0x441, (int *) 0x449, (int *) 0x438, (int *) 0x445, (int *) 0x44A, (int *) 0x439,
    (int *) 0x43E, (int *) 0x436, (int *) 0x43F, (int *) 0x43C, (int *) 0x437, (int *) 0x440, (int *) 0x43D,
    (int *) 0x43A
};
static int *mptbl_psgCA[] = {
    NULL, (int *) 0x44B, (int *) 0x457, (int *) 0x45F, (int *) 0x44E, (int *) 0x45B, (int *) 0x460, (int *) 0x44F,
    (int *) 0x453, (int *) 0x44C, (int *) 0x455, (int *) 0x451, (int *) 0x44D, (int *) 0x456, (int *) 0x452,
    (int *) 0x450
};
int *mptbl_plyrA_sl[] = {
    NULL, (int *) 0x48F, (int *) 0x493, (int *) 0x494, (int *) 0x495, (int *) 0x49A, (int *) 0x49B, (int *) 0x49C,
    (int *) 0x49E, (int *) 0x4A0, (int *) 0x4A1, (int *) 0x4A2, (int *) 0x4A3, (int *) 0x4A4, (int *) 0x4A5,
    (int *) 0x4A6
};
int *mptbl_plyrB_sl[] = {
    NULL, (int *) 0x4C2, (int *) 0x4C9, (int *) 0x4CA, (int *) 0x4CB, (int *) 0x4CD, (int *) 0x4D1, (int *) 0x4D2,
    (int *) 0x4D4, (int *) 0x4D5, (int *) 0x4D6, (int *) 0x4D7, (int *) 0x4D8, (int *) 0x4D9, (int *) 0x4DA,
    (int *) 0x4DB
};
int *mptbl_plyrC_sl[] = {
    NULL, (int *) 0x134, (int *) 0x143, (int *) 0x14B, (int *) 0x139, (int *) 0x147, (int *) 0x14C, (int *) 0x13A,
    (int *) 0x13F, (int *) 0x137, (int *) 0x141, (int *) 0x13D, (int *) 0x138, (int *) 0x142, (int *) 0x13E,
    (int *) 0x13B
};
int *mptbl_plyrD_sl[] = {
    NULL, (int *) 0x4F6, (int *) 0x4FB, (int *) 0x4FC, (int *) 0x4FE, (int *) 0x503, (int *) 0x504, (int *) 0x505,
    (int *) 0x507, (int *) 0x508, (int *) 0x509, (int *) 0x50A, (int *) 0x50B, (int *) 0x50C, (int *) 0x50D,
    (int *) 0x50E
};
int **mptbl_All[] = {
    mptbl_Man, mptbl_plyrA, mptbl_plyrB, mptbl_plyrC, mptbl_plyrD, mptbl_pplMC, mptbl_pplMD, mptbl_pplME,
    mptbl_pplMF, mptbl_pplMG, mptbl_pplMH, mptbl_pplMI, mptbl_pplWA, mptbl_pplWB, mptbl_pplXA, mptbl_pplXB,
    mptbl_pplXD, mptbl_pplYA, mptbl_pplYB, mptbl_pplYC, mptbl_pplYD, mptbl_pplYE, mptbl_pplYF, mptbl_psgAA,
    mptbl_psgAB, mptbl_psgAC, mptbl_psgAD, mptbl_psgAE, mptbl_psgAH, mptbl_psgAI, mptbl_psgAJ, mptbl_psgAK,
    mptbl_psgAL, mptbl_psgAM, mptbl_psgAN, mptbl_psgAO, mptbl_psgAP, mptbl_psgAQ, mptbl_psgAS, mptbl_psgAT,
    mptbl_psgAU, mptbl_psgAW, mptbl_psgAZ, mptbl_psgBA, mptbl_psgBB, mptbl_psgBC, mptbl_psgBD, mptbl_psgBE,
    mptbl_psgBF, mptbl_psgBG, mptbl_psgBH, mptbl_psgBI, mptbl_psgBJ, mptbl_psgCA, mptbl_psgAI, mptbl_psgAK,
    mptbl_psgBA, mptbl_psgBG, mptbl_psgBJ, mptbl_plyrA_sl, mptbl_plyrB_sl, mptbl_plyrC_sl, mptbl_plyrD_sl
};
static int *HandTbl_Man[] = {
    (int *) 0x463, (int *) 0x466, (int *) 0x463, (int *) 0x466, (int *) 0x463, (int *) 0x466, (int *) 0x463,
    (int *) 0x466
};
int *HandTbl_plyrA[] = {
    (int *) 0x475, (int *) 0x47C, (int *) 0x476, (int *) 0x47D, (int *) 0x477, (int *) 0x47E, (int *) 0x478,
    (int *) 0x47F
};
int *HandTbl_plyrB[] = {
    (int *) 0x4AE, (int *) 0x4B2, (int *) 0x4AC, (int *) 0x4B4, (int *) 0x4AD, (int *) 0x4B3, (int *) 0x4AB,
    (int *) 0x4B5
};
int *HandTbl_plyrC[] = {
    (int *) 0x14F, (int *) 0x153, (int *) 0x152, (int *) 0x156, (int *) 0x150, (int *) 0x154, (int *) 0x151,
    (int *) 0x155
};
int *HandTbl_plyrD[] = {
    (int *) 0x4E2, (int *) 0x4E7, (int *) 0x4E0, (int *) 0x4E9, (int *) 0x4DF, (int *) 0x4EA, (int *) 0x4E1,
    (int *) 0x4E8
};
static int *HandTbl_psgAA[] = {
    (int *) 0x1B6, (int *) 0x1BA, (int *) 0x1B9, (int *) 0x1BD, (int *) 0x1B7, (int *) 0x1BB, (int *) 0x1B8,
    (int *) 0x1BC
};
static int *HandTbl_psgAB[] = {
    (int *) 0x1CC, (int *) 0x1D0, (int *) 0x1CF, (int *) 0x1D3, (int *) 0x1CD, (int *) 0x1D1, (int *) 0x1CE,
    (int *) 0x1D2
};
static int *HandTbl_psgAC[] = {
    (int *) 0x1E5, (int *) 0x1E9, (int *) 0x1E8, (int *) 0x1EC, (int *) 0x1E6, (int *) 0x1EA, (int *) 0x1E7,
    (int *) 0x1EB
};
static int *HandTbl_psgAD[] = {
    (int *) 0x1FA, (int *) 0x1FE, (int *) 0x1FD, (int *) 0x201, (int *) 0x1FB, (int *) 0x1FF, (int *) 0x1FC,
    (int *) 0x200
};
static int *HandTbl_psgAE[] = {
    (int *) 0x212, (int *) 0x216, (int *) 0x215, (int *) 0x219, (int *) 0x213, (int *) 0x217, (int *) 0x214,
    (int *) 0x218
};
static int *HandTbl_psgAH[] = {
    (int *) 0x227, (int *) 0x22B, (int *) 0x22A, (int *) 0x22E, (int *) 0x228, (int *) 0x22C, (int *) 0x229,
    (int *) 0x22D
};
static int *HandTbl_psgAI[] = {
    (int *) 0x23E, (int *) 0x242, (int *) 0x241, (int *) 0x245, (int *) 0x23F, (int *) 0x243, (int *) 0x240,
    (int *) 0x244
};
static int *HandTbl_psgAJ[] = {
    (int *) 0x255, (int *) 0x259, (int *) 0x258, (int *) 0x25C, (int *) 0x256, (int *) 0x25A, (int *) 0x257,
    (int *) 0x25B
};
static int *HandTbl_psgAK[] = {
    (int *) 0x26B, (int *) 0x26F, (int *) 0x26E, (int *) 0x272, (int *) 0x26C, (int *) 0x270, (int *) 0x26D,
    (int *) 0x271
};
static int *HandTbl_psgAL[] = {
    (int *) 0x282, (int *) 0x286, (int *) 0x285, (int *) 0x289, (int *) 0x283, (int *) 0x287, (int *) 0x284,
    (int *) 0x288
};
static int *HandTbl_psgAM[] = {
    (int *) 0x297, (int *) 0x299, (int *) 0x297, (int *) 0x29C, (int *) 0x297, (int *) 0x29A, (int *) 0x297,
    (int *) 0x29B
};
static int *HandTbl_psgAN[] = {
    (int *) 0x2AC, (int *) 0x2B0, (int *) 0x2AF, (int *) 0x2B3, (int *) 0x2AD, (int *) 0x2B1, (int *) 0x2AE,
    (int *) 0x2B2
};
static int *HandTbl_psgAO[] = {
    (int *) 0x2C6, (int *) 0x2CA, (int *) 0x2C9, (int *) 0x2CA, (int *) 0x2C7, (int *) 0x2CA, (int *) 0x2C8,
    (int *) 0x2CA
};
static int *HandTbl_psgAP[] = {
    (int *) 0x2D9, (int *) 0x2DB, (int *) 0x2D9, (int *) 0x2DE, (int *) 0x2D9, (int *) 0x2DC, (int *) 0x2D9,
    (int *) 0x2DD
};
static int *HandTbl_psgAQ[] = {
    (int *) 0x2EE, (int *) 0x2F2, (int *) 0x2F1, (int *) 0x2F5, (int *) 0x2EF, (int *) 0x2F3, (int *) 0x2F0,
    (int *) 0x2F4
};
static int *HandTbl_psgAS[] = {
    (int *) 0x303, (int *) 0x307, (int *) 0x306, (int *) 0x30A, (int *) 0x304, (int *) 0x308, (int *) 0x305,
    (int *) 0x309
};
static int *HandTbl_psgAT[] = {
    (int *) 0x31A, (int *) 0x31E, (int *) 0x31D, (int *) 0x321, (int *) 0x31B, (int *) 0x31F, (int *) 0x31C,
    (int *) 0x320
};
static int *HandTbl_psgAU[] = {
    (int *) 0x331, (int *) 0x335, (int *) 0x334, (int *) 0x338, (int *) 0x332, (int *) 0x336, (int *) 0x333,
    (int *) 0x337
};
static int *HandTbl_psgAW[] = {
    (int *) 0x347, (int *) 0x34B, (int *) 0x34A, (int *) 0x34E, (int *) 0x348, (int *) 0x34C, (int *) 0x349,
    (int *) 0x34D
};
static int *HandTbl_psgAZ[] = {
    (int *) 0x360, (int *) 0x364, (int *) 0x363, (int *) 0x367, (int *) 0x361, (int *) 0x365, (int *) 0x362,
    (int *) 0x366
};
static int *HandTbl_psgBA[] = {
    (int *) 0x376, (int *) 0x37A, (int *) 0x379, (int *) 0x37D, (int *) 0x377, (int *) 0x37B, (int *) 0x378,
    (int *) 0x37C
};
static int *HandTbl_psgBB[] = {
    (int *) 0x38F, (int *) 0x393, (int *) 0x392, (int *) 0x396, (int *) 0x390, (int *) 0x394, (int *) 0x391,
    (int *) 0x395
};
static int *HandTbl_psgBC[] = {
    (int *) 0x3A5, (int *) 0x3A9, (int *) 0x3A8, (int *) 0x3AC, (int *) 0x3A6, (int *) 0x3AA, (int *) 0x3A7,
    (int *) 0x3AB
};
static int *HandTbl_psgBD[] = {
    (int *) 0x3BC, (int *) 0x3C0, (int *) 0x3BF, (int *) 0x3C3, (int *) 0x3BD, (int *) 0x3C1, (int *) 0x3BE,
    (int *) 0x3C2
};
static int *HandTbl_psgBE[] = {
    (int *) 0x3D2, (int *) 0x3D6, (int *) 0x3D5, (int *) 0x3D9, (int *) 0x3D3, (int *) 0x3D7, (int *) 0x3D4,
    (int *) 0x3D8
};
static int *HandTbl_psgBF[] = {
    (int *) 0x3E8, (int *) 0x3EC, (int *) 0x3EB, (int *) 0x3EF, (int *) 0x3E9, (int *) 0x3ED, (int *) 0x3EA,
    (int *) 0x3EE
};
static int *HandTbl_psgBG[] = {
    (int *) 0x3FD, (int *) 0x401, (int *) 0x400, (int *) 0x404, (int *) 0x3FE, (int *) 0x402, (int *) 0x3FF,
    (int *) 0x403
};
static int *HandTbl_psgBH[] = {
    (int *) 0x413, (int *) 0x417, (int *) 0x416, (int *) 0x41A, (int *) 0x414, (int *) 0x418, (int *) 0x415,
    (int *) 0x419
};
static int *HandTbl_psgBI[] = {
    (int *) 0x42A, (int *) 0x42E, (int *) 0x42D, (int *) 0x431, (int *) 0x42B, (int *) 0x42F, (int *) 0x42C,
    (int *) 0x430
};
static int *HandTbl_psgBJ[] = {
    (int *) 0x441, (int *) 0x445, (int *) 0x444, (int *) 0x448, (int *) 0x442, (int *) 0x446, (int *) 0x443,
    (int *) 0x447
};
static int *HandTbl_psgCA[] = {
    (int *) 0x457, (int *) 0x45B, (int *) 0x45A, (int *) 0x45E, (int *) 0x458, (int *) 0x45C, (int *) 0x459,
    (int *) 0x45D
};
static int *HandTbl_psgDA[] = {
    (int *) 0x255, (int *) 0x259, (int *) 0x258, (int *) 0x25C, (int *) 0x256, (int *) 0x25A, (int *) 0x257,
    (int *) 0x25B
};
int *HandTbl_plyrA_sl[] = {
    (int *) 0x493, (int *) 0x47C, (int *) 0x490, (int *) 0x47D, (int *) 0x491, (int *) 0x47E, (int *) 0x492,
    (int *) 0x47F
};
int *HandTbl_plyrB_sl[] = {
    (int *) 0x4C9, (int *) 0x4B2, (int *) 0x4C7, (int *) 0x4B4, (int *) 0x4C8, (int *) 0x4B3, (int *) 0x4C6,
    (int *) 0x4B5
};
int *HandTbl_plyrC_sl[] = {
    (int *) 0x143, (int *) 0x147, (int *) 0x146, (int *) 0x14A, (int *) 0x144, (int *) 0x148, (int *) 0x145,
    (int *) 0x149
};
int *HandTbl_plyrD_sl[] = {
    (int *) 0x4FB, (int *) 0x503, (int *) 0x4F9, (int *) 0x501, (int *) 0x4F8, (int *) 0x500, (int *) 0x4FA,
    (int *) 0x502
};
int **HandTbl_All[] = {
    HandTbl_Man, HandTbl_plyrA, HandTbl_plyrB, HandTbl_plyrC, HandTbl_plyrD, HandTbl_Man, HandTbl_Man, HandTbl_Man,
    HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man,
    HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_Man, HandTbl_psgAA,
    HandTbl_psgAB, HandTbl_psgAC, HandTbl_psgAD, HandTbl_psgAE, HandTbl_psgAH, HandTbl_psgAI, HandTbl_psgAJ,
    HandTbl_psgAK, HandTbl_psgAL, HandTbl_psgAM, HandTbl_psgAN, HandTbl_psgAO, HandTbl_psgAP, HandTbl_psgAQ,
    HandTbl_psgAS, HandTbl_psgAT, HandTbl_psgAU, HandTbl_psgAW, HandTbl_psgAZ, HandTbl_psgBA, HandTbl_psgBB,
    HandTbl_psgBC, HandTbl_psgBD, HandTbl_psgBE, HandTbl_psgBF, HandTbl_psgBG, HandTbl_psgBH, HandTbl_psgBI,
    HandTbl_psgBJ, HandTbl_psgCA, HandTbl_psgAI, HandTbl_psgAK, HandTbl_psgBA, HandTbl_psgBG, HandTbl_psgBJ,
    HandTbl_plyrA_sl, HandTbl_plyrB_sl, HandTbl_plyrC_sl, HandTbl_plyrD_sl
};
