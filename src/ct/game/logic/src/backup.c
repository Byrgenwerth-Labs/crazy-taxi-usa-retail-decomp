// backup.c -- what the game keeps on the memory card: the settings, the records of the four players and the rankings

#include "common.h"

#define SAVE_BLOCKS 23                                      // our name. The size of the saved game, in blocks of 512 bytes

static void BupInitCallback(void);
static Sint32 BupComplete(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param);
static Sint32 BupProgress(Sint32 drive, Sint32 op, Sint32 count, Sint32 max);

Uint8 VMS_NAME[16] = "Crazy Taxi Data";
Uint8 BTR_NAME[11] = "CRAZY TAXI";
Uint8 GAME_NAME[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
Uint8 icon_palette[] = {
    255, 255, 178, 255, 161, 254, 221, 253, 97, 251, 151, 250, 170, 249, 114, 249, 16, 249, 136, 248, 16, 247, 64,
    246, 32, 244, 51, 243, 0, 242, 0, 240
};
Uint8 icon_data[] = {
    136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    136, 132, 174, 196, 34, 72, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 132, 44, 255, 255, 193, 17, 72,
    136, 136, 136, 136, 136, 136, 136, 136, 136, 33, 191, 255, 255, 244, 17, 20, 136, 136, 136, 136, 136, 136, 136,
    136, 65, 20, 255, 255, 255, 252, 17, 17, 40, 136, 136, 136, 136, 136, 136, 130, 17, 23, 255, 255, 255, 254, 17,
    17, 36, 136, 136, 136, 136, 136, 136, 65, 27, 206, 206, 255, 255, 254, 17, 17, 18, 136, 136, 136, 136, 136,
    142, 33, 207, 236, 207, 255, 204, 236, 33, 17, 17, 136, 136, 136, 136, 136, 236, 39, 153, 110, 187, 66, 17, 20,
    252, 180, 17, 72, 136, 136, 136, 138, 255, 83, 0, 159, 199, 33, 17, 23, 255, 255, 177, 72, 136, 136, 136, 143,
    249, 54, 105, 252, 65, 17, 17, 27, 255, 255, 251, 72, 136, 136, 136, 239, 221, 217, 61, 226, 17, 17, 17, 30,
    255, 255, 254, 72, 136, 136, 138, 255, 253, 48, 60, 33, 17, 17, 17, 79, 255, 255, 255, 168, 136, 136, 142, 255,
    208, 105, 212, 17, 17, 17, 17, 191, 255, 255, 255, 168, 136, 136, 175, 255, 221, 217, 177, 17, 17, 17, 18, 255,
    255, 255, 255, 168, 136, 136, 239, 255, 221, 51, 65, 17, 17, 17, 27, 255, 255, 255, 254, 136, 136, 136, 255,
    246, 147, 109, 33, 17, 17, 17, 127, 255, 255, 255, 254, 136, 136, 138, 252, 115, 233, 255, 33, 17, 17, 18, 239,
    255, 255, 255, 248, 136, 136, 142, 177, 102, 239, 223, 17, 17, 17, 28, 255, 255, 255, 255, 168, 136, 136, 139,
    17, 121, 233, 159, 33, 17, 17, 191, 255, 255, 255, 254, 136, 136, 136, 132, 17, 67, 147, 111, 194, 17, 44, 255,
    255, 255, 255, 232, 136, 136, 136, 130, 17, 115, 221, 223, 252, 188, 255, 255, 255, 255, 255, 168, 136, 136,
    136, 130, 17, 46, 255, 255, 247, 75, 255, 255, 255, 255, 232, 136, 136, 136, 136, 130, 18, 239, 255, 255, 244,
    17, 78, 255, 254, 234, 136, 136, 136, 136, 136, 130, 27, 255, 255, 255, 244, 17, 20, 170, 168, 136, 136, 136,
    136, 136, 136, 130, 47, 255, 255, 255, 225, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 132, 127, 255, 255,
    255, 65, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 132, 79, 255, 255, 251, 17, 17, 18, 136, 136, 136,
    136, 136, 136, 136, 136, 136, 79, 255, 255, 177, 17, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 136, 76,
    255, 196, 17, 17, 17, 40, 136, 136, 136, 136, 136, 136, 136, 136, 136, 139, 66, 17, 17, 17, 17, 72, 136, 136,
    136, 136, 136, 136, 136, 136, 136, 136, 65, 17, 17, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    136, 136, 136, 136, 136, 136, 136, 74, 236, 66, 36, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 66,
    207, 255, 252, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 130, 27, 255, 255, 255, 65, 17, 72, 136,
    136, 136, 136, 136, 136, 136, 132, 17, 79, 255, 255, 255, 193, 17, 18, 136, 136, 136, 136, 136, 136, 136, 33,
    17, 127, 255, 255, 255, 225, 17, 18, 72, 136, 136, 136, 136, 136, 132, 17, 188, 236, 239, 255, 255, 225, 17,
    17, 40, 136, 136, 136, 136, 136, 226, 28, 254, 204, 255, 252, 206, 194, 17, 17, 24, 136, 136, 136, 136, 142,
    194, 121, 150, 235, 180, 33, 17, 79, 203, 65, 20, 136, 136, 136, 136, 175, 245, 48, 9, 252, 114, 17, 17, 127,
    255, 251, 20, 136, 136, 136, 136, 255, 147, 102, 159, 196, 17, 17, 17, 191, 255, 255, 180, 136, 136, 136, 142,
    253, 221, 147, 222, 33, 17, 17, 17, 239, 255, 255, 228, 136, 136, 136, 175, 255, 211, 3, 194, 17, 17, 17, 20,
    255, 255, 255, 250, 136, 136, 136, 239, 253, 6, 157, 65, 17, 17, 17, 27, 255, 255, 255, 250, 136, 136, 138,
    255, 253, 221, 155, 17, 17, 17, 17, 47, 255, 255, 255, 250, 136, 136, 142, 255, 253, 211, 52, 17, 17, 17, 17,
    191, 255, 255, 255, 232, 136, 136, 143, 255, 105, 54, 210, 17, 17, 17, 23, 255, 255, 255, 255, 232, 136, 136,
    175, 199, 62, 159, 242, 17, 17, 17, 46, 255, 255, 255, 255, 136, 136, 136, 235, 22, 110, 253, 241, 17, 17, 17,
    207, 255, 255, 255, 250, 136, 136, 136, 177, 23, 158, 153, 242, 17, 17, 27, 255, 255, 255, 255, 232, 136, 136,
    136, 65, 20, 57, 54, 252, 33, 18, 207, 255, 255, 255, 254, 136, 136, 136, 136, 33, 23, 61, 221, 255, 203, 207,
    255, 255, 255, 255, 250, 136, 136, 136, 136, 33, 18, 239, 255, 255, 116, 191, 255, 255, 255, 254, 136, 136,
    136, 136, 136, 33, 46, 255, 255, 255, 65, 20, 239, 255, 238, 168, 136, 136, 136, 136, 136, 33, 191, 255, 255,
    255, 65, 17, 74, 170, 136, 136, 136, 136, 136, 136, 136, 34, 255, 255, 255, 254, 17, 17, 40, 136, 136, 136,
    136, 136, 136, 136, 136, 71, 255, 255, 255, 244, 17, 17, 40, 136, 136, 136, 136, 136, 136, 136, 136, 68, 255,
    255, 255, 177, 17, 17, 40, 136, 136, 136, 136, 136, 136, 136, 136, 132, 255, 255, 251, 17, 17, 17, 40, 136,
    136, 136, 136, 136, 136, 136, 136, 132, 207, 252, 65, 17, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    136, 180, 33, 17, 17, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 132, 17, 17, 17, 17, 72, 136,
    136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 132, 34, 34, 36, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    136, 136, 136, 136, 136, 136, 136, 132, 44, 255, 255, 193, 17, 72, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    33, 191, 255, 255, 244, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 65, 20, 255, 255, 255, 252, 17, 17, 40,
    136, 136, 136, 136, 136, 136, 130, 17, 23, 255, 255, 255, 254, 17, 17, 36, 136, 136, 136, 136, 136, 136, 65,
    27, 206, 206, 255, 255, 254, 17, 17, 18, 136, 136, 136, 136, 136, 142, 33, 207, 236, 207, 255, 204, 236, 33,
    17, 17, 136, 136, 136, 136, 136, 236, 39, 153, 110, 187, 66, 17, 20, 252, 180, 17, 72, 136, 136, 136, 138, 255,
    83, 0, 159, 199, 33, 17, 23, 255, 255, 177, 72, 136, 136, 136, 143, 249, 54, 105, 252, 65, 17, 17, 27, 255,
    255, 251, 72, 136, 136, 136, 239, 221, 217, 61, 226, 17, 17, 17, 30, 255, 255, 254, 72, 136, 136, 138, 255,
    253, 48, 60, 33, 17, 17, 17, 79, 255, 255, 255, 168, 136, 136, 142, 255, 208, 105, 212, 17, 17, 17, 17, 191,
    255, 255, 255, 168, 136, 136, 175, 255, 221, 217, 177, 17, 17, 17, 18, 255, 255, 255, 255, 168, 136, 136, 239,
    255, 221, 51, 65, 17, 17, 17, 27, 255, 255, 255, 254, 136, 136, 136, 255, 246, 147, 109, 33, 17, 17, 17, 127,
    255, 255, 255, 254, 136, 136, 138, 252, 115, 233, 255, 33, 17, 17, 18, 239, 255, 255, 255, 248, 136, 136, 142,
    177, 102, 239, 223, 17, 17, 17, 28, 255, 255, 255, 255, 168, 136, 136, 139, 17, 121, 233, 159, 33, 17, 17, 191,
    255, 255, 255, 254, 136, 136, 136, 132, 17, 67, 147, 111, 194, 17, 44, 255, 255, 255, 255, 232, 136, 136, 136,
    130, 17, 115, 221, 223, 252, 188, 255, 255, 255, 255, 255, 168, 136, 136, 136, 130, 17, 46, 255, 255, 247, 75,
    255, 255, 255, 255, 232, 136, 136, 136, 136, 130, 18, 239, 255, 255, 244, 17, 78, 255, 254, 234, 136, 136, 136,
    136, 136, 130, 27, 255, 255, 255, 244, 17, 20, 170, 168, 136, 136, 136, 136, 136, 136, 130, 47, 255, 255, 255,
    225, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 132, 127, 255, 255, 255, 65, 17, 18, 136, 136, 136, 136,
    136, 136, 136, 136, 132, 79, 255, 255, 251, 17, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 136, 79, 255,
    255, 177, 17, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 136, 76, 255, 196, 17, 17, 17, 40, 136, 136, 136,
    136, 136, 136, 136, 136, 136, 139, 66, 17, 17, 17, 17, 72, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    65, 17, 17, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 66, 34, 34, 72, 136, 136, 136,
    136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136
};
static const SETUP_DATA Taxi_SETUP_Default = { 0, 4, 3, 3, 0, 8, 8, 0, 1, 0, 255, 0, 255, 0, 255, 0 };
static const ARCADE_RANKING Taxi_acRankingAC_Default = {
    {
        { 800000, 4, 0, "OGU", 100 },
        { 780000, 4, 1, "KAK", 99 },
        { 770000, 4, 2, "IZU", 98 },
        { 760000, 4, 3, "16M", 97 },
        { 750000, 4, 0, "GOI", 96 },
        { 740000, 3, 1, "GAT", 95 },
        { 730000, 3, 2, "ITO", 94 },
        { 720000, 3, 3, "KAN", 93 },
        { 710000, 3, 0, "JIN", 92 },
        { 700000, 3, 1, "445", 91 },
        { 680000, 2, 2, "YOU", 90 },
        { 660000, 2, 3, "MIZ", 89 },
        { 640000, 2, 0, "RIN", 88 },
        { 620000, 2, 1, "MYA", 87 },
        { 600000, 2, 2, "FJK", 86 },
        { 580000, 1, 3, "TNI", 85 },
        { 560000, 1, 0, "TKU", 84 },
        { 540000, 1, 1, "RIE", 83 },
        { 520000, 1, 2, "*CT", 82 },
        { 500000, 1, 3, "CAB", 81 }
    },
    {
        { 200000, 80 },
        { 195000, 79 },
        { 190000, 78 },
        { 185000, 77 },
        { 180000, 76 },
        { 175000, 75 },
        { 170000, 74 },
        { 165000, 73 },
        { 160000, 72 },
        { 155000, 71 },
        { 150000, 70 },
        { 145000, 69 },
        { 140000, 68 },
        { 135000, 67 },
        { 130000, 66 },
        { 125000, 65 },
        { 120000, 64 },
        { 115000, 63 },
        { 110000, 62 },
        { 105000, 61 },
        { 100000, 60 },
        { 95000, 59 },
        { 90000, 58 },
        { 85000, 57 },
        { 80000, 56 },
        { 75000, 55 },
        { 70000, 54 },
        { 65000, 53 },
        { 60000, 52 },
        { 55000, 51 },
        { 50000, 50 },
        { 49000, 49 },
        { 48000, 48 },
        { 47000, 47 },
        { 46000, 46 },
        { 45000, 45 },
        { 44000, 44 },
        { 43000, 43 },
        { 42000, 42 },
        { 41000, 41 },
        { 40000, 40 },
        { 39000, 39 },
        { 38000, 38 },
        { 37000, 37 },
        { 36000, 36 },
        { 35000, 35 },
        { 34000, 34 },
        { 33000, 33 },
        { 32000, 32 },
        { 31000, 31 },
        { 30000, 30 },
        { 29000, 29 },
        { 28000, 28 },
        { 27000, 27 },
        { 26000, 26 },
        { 25000, 25 },
        { 24000, 24 },
        { 23000, 23 },
        { 22000, 22 },
        { 21000, 21 },
        { 20000, 20 },
        { 19000, 19 },
        { 18000, 18 },
        { 17000, 17 },
        { 16000, 16 },
        { 15000, 15 },
        { 14000, 14 },
        { 13000, 13 },
        { 12000, 12 },
        { 11000, 11 },
        { 10000, 10 },
        { 9000, 9 },
        { 8000, 8 },
        { 7000, 7 },
        { 6000, 6 },
        { 5000, 5 },
        { 4000, 4 },
        { 3000, 3 },
        { 2000, 2 },
        { 1000, 1 }
    }
};
static const ARCADE_RANKING Taxi_acRankingDC_Default = {
    {
        { 800000, 4, 0, "OGU", 100 },
        { 780000, 4, 1, "KAK", 99 },
        { 770000, 4, 2, "TKO", 98 },
        { 760000, 4, 3, "GOI", 97 },
        { 750000, 4, 0, "ZZR", 96 },
        { 740000, 3, 1, "ITO", 95 },
        { 730000, 3, 2, "PON", 94 },
        { 720000, 3, 3, "ISK", 93 },
        { 710000, 3, 0, "TKU", 92 },
        { 700000, 3, 1, "JIN", 91 },
        { 680000, 2, 2, "NAK", 90 },
        { 660000, 2, 3, "MEG", 89 },
        { 640000, 2, 0, "TKH", 88 },
        { 620000, 2, 1, "OGA", 87 },
        { 600000, 2, 2, "AYA", 86 },
        { 580000, 1, 3, "TKE", 85 },
        { 560000, 1, 0, "RIN", 84 },
        { 540000, 1, 1, "KEI", 83 },
        { 520000, 1, 2, "CHI", 82 },
        { 500000, 1, 3, "*CT", 81 }
    },
    {
        { 200000, 80 },
        { 195000, 79 },
        { 190000, 78 },
        { 185000, 77 },
        { 180000, 76 },
        { 175000, 75 },
        { 170000, 74 },
        { 165000, 73 },
        { 160000, 72 },
        { 155000, 71 },
        { 150000, 70 },
        { 145000, 69 },
        { 140000, 68 },
        { 135000, 67 },
        { 130000, 66 },
        { 125000, 65 },
        { 120000, 64 },
        { 115000, 63 },
        { 110000, 62 },
        { 105000, 61 },
        { 100000, 60 },
        { 95000, 59 },
        { 90000, 58 },
        { 85000, 57 },
        { 80000, 56 },
        { 75000, 55 },
        { 70000, 54 },
        { 65000, 53 },
        { 60000, 52 },
        { 55000, 51 },
        { 50000, 50 },
        { 49000, 49 },
        { 48000, 48 },
        { 47000, 47 },
        { 46000, 46 },
        { 45000, 45 },
        { 44000, 44 },
        { 43000, 43 },
        { 42000, 42 },
        { 41000, 41 },
        { 40000, 40 },
        { 39000, 39 },
        { 38000, 38 },
        { 37000, 37 },
        { 36000, 36 },
        { 35000, 35 },
        { 34000, 34 },
        { 33000, 33 },
        { 32000, 32 },
        { 31000, 31 },
        { 30000, 30 },
        { 29000, 29 },
        { 28000, 28 },
        { 27000, 27 },
        { 26000, 26 },
        { 25000, 25 },
        { 24000, 24 },
        { 23000, 23 },
        { 22000, 22 },
        { 21000, 21 },
        { 20000, 20 },
        { 19000, 19 },
        { 18000, 18 },
        { 17000, 17 },
        { 16000, 16 },
        { 15000, 15 },
        { 14000, 14 },
        { 13000, 13 },
        { 12000, 12 },
        { 11000, 11 },
        { 10000, 10 },
        { 9000, 9 },
        { 8000, 8 },
        { 7000, 7 },
        { 6000, 6 },
        { 5000, 5 },
        { 4000, 4 },
        { 3000, 3 },
        { 2000, 2 },
        { 1000, 1 }
    }
};
BACKUP_DATA Taxi_BACKUP;
BUS_TIME LastBackupTime;
static Uint8 SaveBuffer[SAVE_BLOCKS * 512];
static BACKUP_DATA Taxi_BACKUP_VMS;
BACKUPINFO gBupInfo[8];
Uint32 gBupWork[15424];

/*
================
BupInit

Starts the library of the memory card and sets everything to what the game came with
================
*/
void BupInit(void)
{
    int i;                                                  // our name

    memset(gBupInfo, 0, sizeof(gBupInfo));
    buInit(15, 255, gBupWork, BupInitCallback);

    Taxi_BACKUP.setup = Taxi_SETUP_Default;
    for (i = 0; i < 4; i++) {
        InitOne_TaxiBackup(&Taxi_BACKUP.personal[i]);
    }
    Taxi_BACKUP.acRanking[0] = Taxi_acRankingAC_Default;
    Taxi_BACKUP.acRanking[1] = Taxi_acRankingDC_Default;
    Taxi_BACKUP_VMS = Taxi_BACKUP;
    memset(&LastBackupTime, 0, sizeof(LastBackupTime));
}

/*
================
BupExit
================
*/
void BupExit(void)
{
    while (buExit() != 0) {
    }
}

/*
================
BupGetInfo

What is known about the card in a drive, and about the operation that runs there
================
*/
BACKUPINFO *BupGetInfo(Sint32 drive)
{
    return &gBupInfo[drive];
}

/*
================
BupLoad

This and the next two only begin an operation: BupGetInfo says when it is done
================
*/
Sint32 BupLoad(Sint32 drive, char *fname, void *buf)
{
    return buLoadFile(drive, fname, buf, 0);
}

/*
================
BupSave

Saves nblock blocks with today's date
================
*/
Sint32 BupSave(Sint32 drive, char *fname, void *buf, Sint32 nblock)
{
    BUS_TIME time;
    SYS_RTC_DATE rtc;

    syRtcGetDate(&rtc);
    time = *(BUS_TIME *) &rtc;                              // the two have the same form
    return buSaveFile(drive, fname, buf, nblock, &time, 0x80000000);
}

/*
================
BupDelete
================
*/
Sint32 BupDelete(Sint32 drive, char *fname)
{
    return buDeleteFile(drive, fname);
}

/*
================
BupGetErrorString

One of BUD_ in words. The original writes a 0 at the end of each text itself, so that there are two
================
*/
char *BupGetErrorString(Sint32 err)
{
    switch (err) {
    case 0:
        return "OK\0";
    case BUD_BUSY:
        return "BUSY\0";
    case -256:
        return "INVALID PARAMETER\0";
    case BUD_CARD_BAD:
        return "ILLEGAL DISK\0";
    case -125:
        return "UNKNOWN DISK\0";
    case BUD_NO_CARD:
        return "NO DISK\0";
    case BUD_UNFORMATTED:
        return "UNFORMAT\0";
    case BUD_CARD_FULL:
        return "DISK FULL\0";
    case BUD_NO_FILE:
        return "FILE NOT FOUND\0";
    case -250:
        return "FILE EXIST\0";
    case -249:
        return "CANNOT OPEN\0";
    case -248:
        return "CANNOT CREATE\0";
    case -247:
        return "EXECUTABLE FILE EXIST\0";
    case -246:
        return "CANNOT DELETE\0";
    case -245:
        return "ACCESS DENIED\0";
    case -240:
        return "VERIFY ERROR\0";
    case -192:
        return "WRITE ERROR\0";
    case -191:
        return "FILE BROKEN\0";
    case -224:
        return "BUPFILE CRC\0";
    case -223:
        return "BUPFILE ILLEGAL\0";
    case BUD_GENERIC_ERROR:
        return "GENERIC ERROR\0";
    default:
        return "UNKNOWN ERROR\0";
    }
}

/*
================
BupGetOperationString

The number that the library has for what it does, in words
================
*/
char *BupGetOperationString(Sint32 op)
{
    switch (op) {
    case 0:
        return "NOP\0";
    case 1:
        return "MOUNTED\0";
    case 2:
        return "UNMOUNTED\0";
    case 3:
        return "FORMATDISK\0";
    case 4:
        return "CLOSEFILE\0";
    case 5:
        return "READFILE\0";
    case 6:
        return "WRITEFILE\0";
    case 7:
        return "DELETEFILE\0";
    case 8:
        return "RENAMEFILE\0";
    case 9:
        return "DEFRAGDISK\0";
    case 10:
        return "SETFILEATTR\0";
    case 11:
        return "LOADFILE\0";
    case 12:
        return "SAVEFILE\0";
    case 13:
        return "SAVEEXECFILE\0";
    case 14:
        return "LOADFILEEX\0";
    case 15:
        return "READIMAGE\0";
    case 16:
        return "WRITEIMAGE\0";
    case 17:
        return "DELETEFILEEX\0";
    case 18:
        return "CONNECT\0";
    case 19:
        return "REMOVE\0";
    case 20:
        return "REWRITEEXECFILE\0";
    default:
        return "UNKNOWN OPERATION\0";
    }
}

/*
================
BupInitCallback
================
*/
static void BupInitCallback(void)
{
    buSetCompleteCallback(BupComplete);
    buSetProgressCallback(BupProgress);
}

/*
================
BupComplete

The library calls it when an operation has ended. 1 is a card that was put in, 2 one that was taken out: the menu learns of the second here,
and of the first in BupProgress
================
*/
static Sint32 BupComplete(Sint32 drive, Sint32 op, Sint32 stat, Uint32 param)
{
    BACKUPINFO *info;
    Sint32 ret;                                             // our name

    info = &gBupInfo[drive];
    switch (op) {
    case 1:
        if (stat == 0) {
            info->Ready = 1;
            ret = buGetDiskInfo(drive, &info->DiskInfo);
            if (ret == 0) {
                info->IsFormat = 1;
            }
            info->LastError = 0;
        }
        break;
    case 2:
        info->Ready = 0;
        info->IsFormat = 0;
        info->ProgressCount = 0;
        info->ProgressMax = 0;
        info->Operation = 0;
        memset(&info->DiskInfo, 0, sizeof(BUS_DISKINFO));
        break;
    default:
        info->LastError = stat;
        buGetDiskInfo(drive, &info->DiskInfo);
        break;
    }

    info->Operation = 0;

    if (op == 2) {
        CheckSetDrive(drive, 2);
    }

    return 0;
}

/*
================
BupProgress

The library calls it while an operation goes on: count of max parts are done
================
*/
static Sint32 BupProgress(Sint32 drive, Sint32 op, Sint32 count, Sint32 max)
{
    BACKUPINFO *info;

    info = &gBupInfo[drive];
    info->ProgressCount = count;
    info->ProgressMax = max;
    info->Operation = op;

    if (op == 1) {
        CheckSetDrive(drive, 1);
    }

    return 0;
}

/*
================
DispBackupHeadInfo

A test: writes on the screen what the head of a saved file says
================
*/
void DispBackupHeadInfo(Sint32 x, Sint32 y, void *buf)
{
    BUS_BACKUPFILEHEADER hdr;
    Sint32 ret;

    ret = buAnalyzeBackupFileImage(&hdr, buf);
    nlLocate(x, y);
    nlPrintf("MEMORY CARD HEAD ...%d", ret);
    if (ret == 0) {
        nlLocate(x, y + 1);
        nlPrintf(" VMS_COMMENT :%s\n", hdr.vms_comment);
        nlPrintf(" BTR_COMMENT :%s\n", hdr.btr_comment);
        nlPrintf(" GAME_NAME   :%s\n", hdr.game_name);
        nlPrintf("*ICON_PALETTE:%x\n", hdr.icon_palette);
        nlPrintf("*ICON_DATA   :%x\n", hdr.icon_data);
        nlPrintf(" ICON_NUM    :%d\n", hdr.icon_num);
        nlPrintf(" ICON_SPEED  :%d\n", hdr.icon_speed);
        nlPrintf("*VISUAL_DATA :%x\n", hdr.visual_data);
        nlPrintf(" VISUAL_TYPE :%d\n", hdr.visual_type);
        nlPrintf(" RESERVED    :%d\n", hdr.reserved);
        nlPrintf("*SAVE_DATA   :%x\n", hdr.save_data);
        nlPrintf(" SAVE_SIZE   :%d\n", hdr.save_size);
    }
}

/*
================
InitOne_TaxiBackup

An empty player: no name, no game of the Crazy Box won, no records
================
*/
void InitOne_TaxiBackup(PERSONAL_DATA *pd)
{
    strcpy(pd->name, "---");
    pd->box_flag = 0;
    memset(pd->rcdArcade, -1, sizeof(pd->rcdArcade) + sizeof(pd->rcdDC) + sizeof(pd->rcdBox));
}

/*
================
GetDayTime_TaxiBackup

The time of day and the date as one number
================
*/
Uint32 GetDayTime_TaxiBackup(void)
{
    SYS_RTC_DATE rtc;
    Uint32 count;

    syRtcGetDate(&rtc);
    syRtcDateToCount(&rtc, &count);

    return count;
}

/*
================
CopyBackupBuffer

Notes the data as they are now, for CompBackupBuffer
================
*/
void CopyBackupBuffer(void)
{
    memcpy(&Taxi_BACKUP_VMS, &Taxi_BACKUP, sizeof(BACKUP_DATA));
}

/*
================
CompBackupBuffer

1 when the data have changed since they were noted, saved or loaded
================
*/
Sint32 CompBackupBuffer(void)
{
    return memcmp(&Taxi_BACKUP, &Taxi_BACKUP_VMS, sizeof(BACKUP_DATA)) != 0;
}

/*
================
LoadBackupData

Loads the saved game and waits until it is there. 0, or one of BUD_
================
*/
Sint32 LoadBackupData(Sint32 drive)
{
    BUS_BACKUPFILEHEADER hdr;
    BUS_FILEINFO bfi;
    Sint32 ret;

    ret = buGetFileSize(drive, "CRAZYTAXI_DC");
    if (ret != SAVE_BLOCKS) {
        return BUD_GENERIC_ERROR;
    }

    ret = buLoadFile(drive, "CRAZYTAXI_DC", SaveBuffer, SAVE_BLOCKS);
    if (ret != 0) {
        return ret;
    }

    while (buStat(drive) == (Uint32) BUD_BUSY) {
    }

    ret = buGetLastError(drive);
    if (ret != 0) {
        return ret;
    }

    ret = buAnalyzeBackupFileImage(&hdr, SaveBuffer);
    if (ret != 0) {
        return ret;
    }

    memcpy(&Taxi_BACKUP_VMS, hdr.save_data, sizeof(BACKUP_DATA));
    memcpy(&Taxi_BACKUP, &Taxi_BACKUP_VMS, sizeof(BACKUP_DATA));

    ret = buGetFileInfo(drive, "CRAZYTAXI_DC", &bfi);
    if (ret == 0) {
        LastBackupTime = bfi.time;
    }

    return ret;
}

/*
================
SaveBackupData

Saves the game and waits until that is done. 0, or one of BUD_
================
*/
Sint32 SaveBackupData(Sint32 drive)
{
    BUS_BACKUPFILEHEADER hdr;
    Sint32 nblock;
    void *buf;
    Sint32 ret;
    BUS_TIME time;
    SYS_RTC_DATE rtc;

    memset(&hdr, 0, sizeof(BUS_BACKUPFILEHEADER));
    strcpy(hdr.vms_comment, (char *) VMS_NAME);
    strcpy(hdr.btr_comment, (char *) BTR_NAME);
    memcpy(hdr.game_name, GAME_NAME, sizeof(hdr.game_name));
    hdr.icon_palette = icon_palette;
    hdr.icon_data = icon_data;
    hdr.icon_num = 3;
    hdr.icon_speed = 2;
    hdr.visual_data = NULL;
    hdr.visual_type = 0;

    memcpy(&Taxi_BACKUP_VMS, &Taxi_BACKUP, sizeof(BACKUP_DATA));
    hdr.save_data = &Taxi_BACKUP_VMS;
    hdr.save_size = sizeof(BACKUP_DATA);

    nblock = buCalcBackupFileSize(hdr.icon_num, hdr.visual_type, hdr.save_size);
    if (nblock != SAVE_BLOCKS) {
        return BUD_GENERIC_ERROR;
    }

    buf = nlMalloc(SAVE_BLOCKS * 512);
    if (!buf) {
        return BUD_GENERIC_ERROR;
    }

    nblock = buMakeBackupFileImage(buf, &hdr);
    if (nblock <= 0) {
        nlFree(buf);
        return BUD_GENERIC_ERROR;
    }

    syRtcGetDate(&rtc);
    time = *(BUS_TIME *) &rtc;
    ret = buSaveFile(drive, "CRAZYTAXI_DC", buf, nblock, &time, 0x80000000);
    if (ret != 0) {
        nlFree(buf);
        return ret;
    }

    while (buStat(drive) == (Uint32) BUD_BUSY) {
    }
    LastBackupTime = time;
    nlFree(buf);

    return buGetLastError(drive);
}

/*
================
MakeBackupHeadInfo

Saves sdata_size bytes as a file of any name, with the game's icon, and waits until that is done. 0, or -1 for an error
================
*/
Sint32 MakeBackupHeadInfo(Sint32 drive, char *fname, Uint8 *sdata_addr, int sdata_size)
{
    BUS_BACKUPFILEHEADER hdr;
    Sint32 nblock;
    void *buf;

    memset(&hdr, 0, sizeof(BUS_BACKUPFILEHEADER));
    strcpy(hdr.vms_comment, "CRAZY_VM_COMME");
    strcpy(hdr.btr_comment, "CRAZY BOOT CO");
    memcpy(hdr.game_name, GAME_NAME, sizeof(hdr.game_name));
    hdr.icon_palette = icon_palette;
    hdr.icon_data = icon_data;
    hdr.icon_num = 3;
    hdr.icon_speed = 2;
    hdr.visual_data = NULL;
    hdr.visual_type = 0;
    hdr.save_data = sdata_addr;
    hdr.save_size = sdata_size;

    nblock = buCalcBackupFileSize(hdr.icon_num, hdr.visual_type, hdr.save_size);
    buf = nlMalloc(nblock * 512);
    if (!buf) {
        return -1;
    }

    nblock = buMakeBackupFileImage(buf, &hdr);
    if (nblock <= 0) {
        nlFree(buf);
        return -1;
    }

    if (BupSave(drive, fname, buf, nblock) != 0) {
        nlFree(buf);
        return -1;
    }

    while (buStat(drive) == (Uint32) BUD_BUSY) {
    }
    nlFree(buf);

    return 0;
}

// the picture of the whole card, in two colors and in sixteen
Uint8 icon_data_mono[] = {
    0, 0, 0, 0, 0, 0, 255, 0, 0, 3, 248, 128, 0, 4, 252, 64, 0, 8, 252, 32, 0, 19, 252, 32, 0, 39, 252, 16, 0, 105,
    131, 144, 0, 243, 3, 240, 0, 238, 3, 240, 1, 244, 7, 240, 1, 236, 7, 240, 3, 248, 15, 240, 3, 168, 15, 224, 7,
    120, 31, 224, 7, 248, 63, 192, 6, 188, 127, 192, 4, 175, 255, 128, 4, 253, 255, 0, 5, 252, 252, 0, 5, 248, 64,
    0, 5, 248, 64, 0, 3, 240, 64, 0, 3, 224, 128, 0, 1, 0, 128, 0, 0, 129, 1, 223, 0, 126, 0, 149, 0, 0, 0, 0, 108,
    77, 92, 149, 138, 165, 201, 73, 140, 232, 137, 201, 234, 172, 137, 85
};

Uint8 icon_palette_color[] = {
    255, 255, 178, 255, 161, 254, 221, 253, 97, 251, 151, 250, 170, 249, 114, 249, 16, 249, 136, 248, 16, 247, 64,
    246, 32, 244, 51, 243, 0, 242, 0, 240
};

Uint8 icon_data_color[] = {
    136, 136, 136, 136, 136, 136, 136, 136, 74, 236, 66, 36, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    66, 207, 255, 252, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 130, 27, 255, 255, 255, 65, 17, 72,
    136, 136, 136, 136, 136, 136, 136, 132, 17, 79, 255, 255, 255, 193, 17, 18, 136, 136, 136, 136, 136, 136, 136,
    33, 17, 127, 255, 255, 255, 225, 17, 18, 72, 136, 136, 136, 136, 136, 132, 17, 188, 236, 239, 255, 255, 225,
    17, 17, 40, 136, 136, 136, 136, 136, 226, 28, 254, 204, 255, 252, 206, 194, 17, 17, 24, 136, 136, 136, 136,
    142, 194, 121, 150, 235, 180, 33, 17, 79, 203, 65, 20, 136, 136, 136, 136, 175, 245, 48, 9, 252, 114, 17, 17,
    127, 255, 251, 20, 136, 136, 136, 136, 255, 147, 102, 159, 196, 17, 17, 17, 191, 255, 255, 180, 136, 136, 136,
    142, 253, 221, 147, 222, 33, 17, 17, 17, 239, 255, 255, 228, 136, 136, 136, 175, 255, 211, 3, 194, 17, 17, 17,
    20, 255, 255, 255, 250, 136, 136, 136, 239, 253, 6, 157, 65, 17, 17, 17, 27, 255, 255, 255, 250, 136, 136, 138,
    255, 253, 221, 155, 17, 17, 17, 17, 47, 255, 255, 255, 250, 136, 136, 142, 255, 253, 211, 52, 17, 17, 17, 17,
    191, 255, 255, 255, 232, 136, 136, 143, 255, 105, 54, 210, 17, 17, 17, 23, 255, 255, 255, 255, 232, 136, 136,
    175, 199, 62, 159, 242, 17, 17, 17, 46, 255, 255, 255, 255, 136, 136, 136, 235, 22, 110, 253, 241, 17, 17, 17,
    207, 255, 255, 255, 250, 136, 136, 136, 177, 23, 158, 153, 242, 17, 17, 27, 255, 255, 255, 255, 232, 136, 136,
    136, 65, 20, 57, 54, 252, 33, 18, 207, 255, 255, 255, 254, 136, 136, 136, 136, 33, 23, 61, 221, 255, 203, 207,
    255, 255, 255, 255, 250, 136, 136, 136, 136, 33, 18, 239, 255, 255, 116, 191, 255, 255, 255, 254, 136, 136,
    136, 136, 136, 33, 46, 255, 255, 255, 65, 20, 239, 255, 238, 168, 136, 136, 136, 136, 136, 33, 191, 255, 255,
    255, 65, 17, 74, 170, 136, 136, 136, 136, 136, 136, 136, 34, 255, 255, 255, 254, 17, 17, 40, 136, 136, 136,
    136, 136, 136, 136, 136, 71, 255, 255, 255, 244, 17, 17, 40, 136, 136, 136, 136, 136, 136, 136, 136, 68, 255,
    255, 255, 177, 17, 17, 40, 136, 136, 136, 136, 136, 136, 136, 136, 132, 255, 255, 251, 17, 17, 17, 40, 136,
    136, 136, 136, 136, 136, 136, 136, 132, 207, 252, 65, 17, 17, 18, 136, 136, 136, 136, 136, 136, 136, 136, 136,
    136, 180, 33, 17, 17, 17, 20, 136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 132, 17, 17, 17, 17, 72, 136,
    136, 136, 136, 136, 136, 136, 136, 136, 136, 136, 132, 34, 34, 36, 136, 136, 136, 136, 136, 136, 136, 136, 136
};

/*
================
SaveVMSicon

Saves the picture that the Dreamcast shows for the whole card. 0, or -1 for an error
================
*/
Sint32 SaveVMSicon(Sint32 drive)
{
    BUS_VMSVOLUMEICON_HEADER *vmsh;
    void *buf;

    buf = nlMalloc(1024);
    if (!buf) {
        return -1;
    }

    vmsh = buf;
    memset(buf, 0, 1024);
    memcpy(vmsh->vms_comment, "CRAZY TAXI LOGO", sizeof(vmsh->vms_comment));
    vmsh->offset_mono = 32;
    vmsh->offset_color = 160;
    memset(vmsh->reserved, 0, sizeof(vmsh->reserved));
    memcpy(vmsh->icondata_mono, icon_data_mono, sizeof(vmsh->icondata_mono));
    memcpy(vmsh->iconpalette_color, icon_palette_color, sizeof(vmsh->iconpalette_color));
    memcpy(vmsh->icondata_color, icon_data_color, sizeof(vmsh->icondata_color));

    if (BupSave(drive, "ICONDATA_VMS", buf, 2) != 0) {
        nlFree(buf);
        return -1;
    }

    while (buStat(drive) == (Uint32) BUD_BUSY) {
    }
    nlFree(buf);
    return 0;
}
