// CourseTable.c -- the lanes that the other cars drive on: their points, and which lane follows which

#include "common.h"

const NLpoint3 cs_crazy_DC_guide_01_tbl[] = {
    { 1007.45f, 2400.0f, 5065.92f },
    { 1057.86f, 2334.31f, 5570.88f },
    { 1070.44f, 2239.75f, 6065.62f },
    { 1047.55f, 2142.81f, 6559.12f },
    { 1109.53f, 2044.94f, 7047.0f },
    { 1275.44f, 1947.09f, 7512.38f },
    { 1367.0f, 1850.19f, 7995.88f },
    { 1330.88f, 1756.12f, 8489.75f },
    { 1334.06f, 1700.0f, 8980.5f },
    { 1774.56f, 1668.25f, 9212.25f },
    { 2228.25f, 1594.34f, 9418.25f },
    { 2709.31f, 1519.03f, 9542.0f },
    { 3190.56f, 1444.91f, 9443.75f },
    { 3634.38f, 1408.0f, 9210.25f },
    { 3986.81f, 1353.59f, 8861.5f },
    { 4424.0f, 1266.34f, 8633.62f },
    { 4892.25f, 1182.5f, 8469.62f },
    { 5355.12f, 1162.22f, 8271.62f },
    { 5826.62f, 1083.97f, 8116.5f },
    { 6320.12f, 1002.44f, 8061.75f },
    { 6723.12f, 920.844f, 7794.5f },
    { 7018.5f, 844.406f, 7395.0f },
    { 7190.88f, 840.109f, 6924.62f },
    { 7288.25f, 759.438f, 6437.25f },
    { 7433.75f, 672.969f, 5963.25f },
    { 7608.25f, 589.172f, 5498.25f },
    { 7799.62f, 569.562f, 5033.25f },
    { 8005.12f, 483.766f, 4581.25f },
    { 8294.12f, 392.93f, 4185.94f },
    { 8746.75f, 337.0f, 3983.25f },
    { 8966.75f, 309.203f, 3536.19f },
    { 9085.75f, 218.441f, 3055.19f },
    { 9182.5f, 127.971f, 2569.69f },
    { 9409.5f, 102.0f, 2128.88f },
    { 9714.0f, 20.4541f, 1738.44f },
    { 9751.0f, 0.0f, 1351.22f },
    { 9395.5f, 0.0f, 995.484f },
    { 9040.5f, 0.0f, 640.094f },
    { 8685.25f, 0.0f, 284.641f },
    { 8325.0f, 0.0f, -67.749f },
    { 7829.25f, 0.0f, -100.0f },
    { 7434.38f, 0.0f, 165.66f }
};
const NLpoint3 cs_crazy_DC_guide_02_tbl[] = {
    { 1057.85f, 2400.0f, 4984.22f },
    { 1544.41f, 2228.88f, 4851.5f },
    { 2011.12f, 2022.0f, 4724.25f },
    { 2477.81f, 1814.41f, 4597.0f },
    { 2947.88f, 1615.44f, 4468.62f },
    { 3270.06f, 1571.69f, 4143.5f },
    { 3398.06f, 1372.19f, 3673.69f },
    { 3525.31f, 1164.41f, 3206.94f },
    { 3652.75f, 958.031f, 2739.81f },
    { 3782.38f, 820.0f, 2264.25f }
};
const NLpoint3 cs_crazy_DC_guide_03_tbl[] = {
    { 3856.49f, 820.0f, 2184.6f },
    { 4360.25f, 672.312f, 2047.25f },
    { 4838.38f, 460.398f, 1916.84f },
    { 5316.12f, 247.039f, 1786.44f },
    { 5797.25f, 40.0879f, 1655.47f },
    { 6228.5f, 0.0f, 1371.59f },
    { 6609.88f, 0.0f, 990.125f },
    { 6991.25f, 0.0f, 608.828f },
    { 7366.25f, 0.0f, 233.695f }
};
const NLpoint3 cs_crazy_DC_guide_04_tbl[] = {
    { 7350.5f, 0.0f, 150.502f },
    { 6994.12f, 0.0f, -205.91f },
    { 6643.62f, 0.0f, -556.297f },
    { 6293.12f, 0.0f, -906.812f },
    { 5960.38f, 0.0f, -1265.28f },
    { 6312.88f, 0.0f, -1612.84f },
    { 6663.38f, 0.0f, -1963.12f },
    { 7013.0f, 0.0f, -2312.94f },
    { 7200.0f, 0.0f, -2739.31f },
    { 7199.38f, 0.0f, -3234.94f },
    { 6742.75f, 0.0f, -3300.0f },
    { 6247.88f, 0.0f, -3300.0f },
    { 5752.38f, 0.0f, -3301.94f },
    { 5380.75f, 0.0f, -3619.38f },
    { 5031.12f, 0.0f, -3968.88f },
    { 4622.62f, 0.0f, -4200.0f },
    { 4127.5f, 0.0f, -4200.0f },
    { 3632.0f, 0.0f, -4200.0f },
    { 3136.5f, 0.0f, -4200.0f },
    { 2648.44f, 0.0f, -4200.0f }
};
const NLpoint3 cs_crazy_DC_guide_05_tbl[] = {
    { 2600.0f, 0.0f, -4149.67f },
    { 2600.0f, 42.0049f, -3614.81f },
    { 2600.0f, 116.369f, -3093.56f },
    { 2600.0f, 120.02f, -2566.5f },
    { 2688.31f, 125.0f, -2099.88f },
    { 3000.0f, 130.84f, -1858.22f },
    { 2937.56f, 234.711f, -1350.62f },
    { 2800.0f, 348.672f, -858.562f },
    { 2799.62f, 400.0f, -339.984f }
};
const NLpoint3 cs_crazy_DC_guide_06_tbl[] = {
    { 2600.0f, 0.0f, -4259.77f },
    { 2325.31f, -0.16412f, -4500.0f },
    { 1827.53f, -7.94312f, -4500.0f },
    { 1329.0f, -16.2451f, -4500.0f },
    { 847.875f, -20.0f, -4447.88f },
    { 495.883f, 1.3604f, -4095.94f },
    { 143.965f, 28.7451f, -3744.06f },
    { -299.094f, 24.8018f, -3600.0f },
    { -797.406f, 24.894f, -3600.0f },
    { -1295.75f, 27.6792f, -3600.0f },
    { -1793.94f, 30.0f, -3600.0f },
    { -2292.31f, 20.0f, -3600.0f },
    { -2789.31f, 45.1035f, -3600.0f },
    { -3286.44f, 80.0918f, -3600.0f },
    { -3783.12f, 100.0f, -3600.0f },
    { -4281.25f, 90.0f, -3600.0f },
    { -4779.62f, 94.9609f, -3600.0f },
    { -5000.0f, 95.2832f, -3313.69f },
    { -5000.0f, 106.119f, -2815.62f },
    { -5061.12f, 110.0f, -2338.94f },
    { -5413.75f, 119.365f, -1986.44f },
    { -5760.88f, 120.0f, -1639.19f }
};
const NLpoint3 cs_crazy_DC_guide_07_tbl[] = {
    { -5843.68f, 120.0f, -1554.76f },
    { -6168.25f, 126.197f, -1160.41f },
    { -6571.88f, 152.07f, -866.031f },
    { -7013.25f, 197.07f, -630.312f },
    { -7402.38f, 259.445f, -320.828f },
    { -7691.5f, 336.773f, 80.6895f },
    { -7862.5f, 426.375f, 543.102f },
    { -7902.12f, 525.18f, 1032.39f },
    { -7816.25f, 629.766f, 1515.88f },
    { -7820.62f, 736.984f, 2004.53f },
    { -7900.25f, 843.234f, 2488.69f },
    { -7891.0f, 945.359f, 2979.0f },
    { -7717.5f, 1039.86f, 3438.31f },
    { -7398.25f, 1123.66f, 3813.88f },
    { -6964.75f, 1193.88f, 4051.69f },
    { -6478.0f, 1247.81f, 4160.5f },
    { -5979.12f, 1283.41f, 4210.56f },
    { -5480.88f, 1299.22f, 4274.5f },
    { -5004.38f, 1300.0f, 4432.38f },
    { -4534.75f, 1340.59f, 4603.0f },
    { -4056.25f, 1425.03f, 4730.12f },
    { -3569.5f, 1516.06f, 4807.75f },
    { -3077.56f, 1610.09f, 4824.88f },
    { -2587.62f, 1705.53f, 4781.12f },
    { -2105.06f, 1801.62f, 4690.0f },
    { -1632.41f, 1897.97f, 4555.25f },
    { -1178.97f, 1994.03f, 4367.5f },
    { -731.375f, 2089.44f, 4166.06f },
    { -246.957f, 2182.94f, 4173.62f },
    { 216.707f, 2273.75f, 4333.56f },
    { 639.422f, 2358.25f, 4589.25f },
    { 974.906f, 2400.0f, 4944.12f }
};
const NLpoint3 cs_crazy_DC_guide_08_tbl[] = {
    { -5757.55f, 120.0f, -1557.55f },
    { -5387.62f, 136.91f, -1187.72f },
    { -5023.88f, 154.039f, -823.984f },
    { -4667.19f, 160.0f, -467.187f },
    { -4303.5f, 160.0f, -103.499f },
    { -3939.81f, 160.0f, 260.189f },
    { -3576.12f, 160.0f, 623.877f },
    { -3212.44f, 160.0f, 987.565f },
    { -2848.75f, 160.0f, 1351.25f },
    { -2485.06f, 160.0f, 1714.94f },
    { -2121.37f, 160.0f, 2078.63f },
    { -1751.12f, 169.07f, 2448.81f },
    { -1384.0f, 210.414f, 2806.75f },
    { -1002.88f, 254.188f, 3149.75f },
    { -555.406f, 298.602f, 3379.0f },
    { -44.4883f, 343.219f, 3367.94f },
    { 359.992f, 387.852f, 3100.88f },
    { 484.977f, 431.938f, 2607.0f },
    { 501.375f, 474.688f, 2095.56f },
    { 541.914f, 493.688f, 1365.94f },
    { 687.129f, 460.699f, 1116.7f },
    { 1042.92f, 415.625f, 753.51f },
    { 1413.22f, 411.344f, 389.734f },
    { 1787.09f, 400.0f, 50.8809f },
    { 2260.94f, 400.0f, -147.988f },
    { 2749.5f, 400.0f, -299.594f }
};
const NLpoint3 cs_crazy_DC_guide_09_tbl[] = {
    { 2848.57f, 400.0f, -287.93f },
    { 3387.06f, 410.703f, -197.594f },
    { 3919.0f, 453.719f, -152.621f },
    { 4428.5f, 522.062f, -10.1675f },
    { 4779.25f, 603.562f, 371.695f },
    { 4814.62f, 684.469f, 892.344f },
    { 4543.38f, 751.078f, 1337.41f },
    { 4065.75f, 791.516f, 1570.16f },
    { 3576.38f, 800.0f, 1784.69f },
    { 3758.88f, 820.0f, 2158.94f }
};
const int cs_crazy_DC_guide_tbl_Num[9] = { 42, 10, 9, 20, 9, 22, 32, 26, 10 };
const int StageBaseCourseTable[] = { 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 0 };
const STAGE_COURSE_INFO StageCourseInfoTable[] = {
    { 1, 1, 282 },
    { 1, 1, 314 },
    { 0, 95, 1 },
    { 0, 96, 1 },
    { 0, 97, 1 },
    { 0, 98, 1 },
    { 0, 99, 1 },
    { 0, 100, 1 },
    { 0, 101, 1 },
    { 0, 102, 1 },
    { 0, 103, 1 },
    { 1, 16, 60 },
    { 0, 104, 1 },
    { 0, 102, 1 },
    { 1, 76, 4 },
    { 1, 80, 15 },
    { 0, 105, 1 },
    { 1, 1, 282 }
};
const int CourseCarGroupRateTable[][8] = {
    { 0, 0, 0, 0, 0, 0, 1, 2 },
    { 0 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 0, 0, 0, 0, 1 },
    { 0, 0, 0, 0, 0, 1, 1, 1 },
    { 0, 0, 0, 1, 1, 2, 2, 2 },
    { 2, 2, 2, 2, 1, 1, 1 }
};
const float CourseSpeedTable[] = { 0.8333333f, 1.1574074f, 1.8518518f, 4.1666665f, 4.6296296f, 6.481481f, 7.4074073f };
const int CourseJamTable[8] = { 50, 40, 30, 20, 15, 10, 7, 5 };
static const COURSE_CONTROL csCtrl_crazy_4_base_tbl = { 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_base_tbl = { 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_01_tbl = { 0, { 322 }, 325, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_02_tbl = { 0, { 321 }, 325, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_03_tbl = { 0, { 322 }, 320, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_04_tbl = { 0, { 324, 323 }, 319, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_05_tbl = { 0, { 327 }, 322, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_06_tbl = { 0, { 325, 326 }, 322, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_07_tbl = { 0, { 319, 320 }, 324, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_08_tbl = { 0, { 327 }, 324, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_guide_09_tbl = { 0, { 321 }, 326, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM1_base_tbl = { 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM2_base_tbl = { 0, { 1 }, 1, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM3_base_tbl = { 0, { 2 }, 2, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM4_base_tbl = { 0, { 3 }, 3, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM5_base_tbl = { 0, { 4 }, 4, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM6_base_tbl = { 0, { 5 }, 5, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM7_base_tbl = { 0, { 6 }, 6, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_base_tbl = { 0, { 7 }, 7, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM9_base_tbl = { 0, { 8 }, 8, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM10_base_tbl = { 0, { 9 }, 9, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM11_base_tbl = { 0, { 10 }, 10, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM12_base_tbl = { 0, { 11 }, 11, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM13_base_tbl = { 0, { 12 }, 12, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM14_base_tbl = { 0, { 13 }, 13, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM15_base_tbl = { 0, { 14 }, 14, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCMS_base_tbl = { 0, { 15 }, 15, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_01_tbl = { 524562, { 5, 52 }, 45, 2 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_02_tbl = { 16659, { 6 }, 46, 1 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_03_tbl = { 20755, { 47 }, 7, 4 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_04_tbl = { 4370, { 48 }, 8, 3 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_05_tbl = { 524338, { 9, 81 }, 1, 6 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_06_tbl = { 16435, { 10 }, 2, 5 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_07_tbl = { 20531, { 3 }, 11, 8 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_08_tbl = { 528434, { 4, 53 }, 12, 7 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_09_tbl = { 532530, { 13, 89 }, 5, 10 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_10_tbl = { 16435, { 14 }, 6, 9 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_11_tbl = { 20531, { 7 }, 15, 12 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_12_tbl = { 536626, { 8, 80 }, 16, 11 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_13_tbl = { 139314, { 69 }, 9, 14 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_14_tbl = { 81971, { 67 }, 10, 13 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_15_tbl = { 20531, { 11 }, 71, 16 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_16_tbl = { 536626, { 12, 88 }, 65, 15 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_17_tbl = { 8754, { 255 }, 68, 18 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_18_tbl = { 16947, { 256 }, 67, 17 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_19_tbl = { 21043, { 66 }, 257, 20 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_20_tbl = { 12850, { 65 }, 258, 19 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_21_tbl = { 131634, { 196 }, 122, 22 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_22_tbl = { 82483, { 174 }, 113, 21 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_23_tbl = { 21043, { 118 }, 194, 24 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_24_tbl = { 12850, { 116 }, 176, 23 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_25_tbl = { 8754, { 29 }, 188, 26 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_26_tbl = { 279091, { 30, 213 }, 182, 25 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_27_tbl = { 86579, { 186 }, 31, 28 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_28_tbl = { 143922, { 184 }, 32, 27 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_29_tbl = { 9266, { 245 }, 25, 30 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_30_tbl = { 17459, { 246 }, 26, 29 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_31_tbl = { 21555, { 27 }, 247, 32 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_32_tbl = { 13362, { 28 }, 248, 31 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_33_tbl = { 533042, { 37, 232 }, 249, 34 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_34_tbl = { 16947, { 38 }, 250, 33 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_35_tbl = { 21043, { 251 }, 39, 36 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_36_tbl = { 12850, { 252 }, 40, 35 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_37_tbl = { 532786, { 41, 237 }, 33, 38 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_38_tbl = { 16691, { 42 }, 34, 37 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_39_tbl = { 20787, { 35 }, 43, 40 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_40_tbl = { 536882, { 36, 217 }, 44, 39 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_41_tbl = { 532786, { 45, 225 }, 37, 42 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_42_tbl = { 16691, { 46 }, 38, 41 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_43_tbl = { 20787, { 39 }, 47, 44 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_44_tbl = { 536882, { 40, 236 }, 48, 43 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_45_tbl = { 8242, { 1 }, 41, 46 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_46_tbl = { 16435, { 2 }, 42, 45 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_47_tbl = { 20531, { 43 }, 3, 48 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_A_48_tbl = { 536626, { 44, 224 }, 4, 47 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_01_tbl = { 528946, { 53, 5 }, 73, 50 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_02_tbl = { 21043, { 54 }, 74, 49 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_03_tbl = { 16947, { 75 }, 55, 52 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_04_tbl = { 562, { 76 }, 56, 51 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_05_tbl = { 524850, { 57, 77 }, 49, 54 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_06_tbl = { 16947, { 58 }, 50, 53 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_07_tbl = { 21043, { 51 }, 59, 56 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_08_tbl = { 528946, { 52, 4 }, 60, 55 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_09_tbl = { 532530, { 61, 85 }, 53, 58 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_10_tbl = { 16435, { 62 }, 54, 57 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_11_tbl = { 20531, { 55 }, 63, 60 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_12_tbl = { 12338, { 56 }, 64, 59 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_13_tbl = { 139314, { 65 }, 57, 62 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_14_tbl = { 81971, { 18 }, 58, 61 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_15_tbl = { 20531, { 59 }, 67, 64 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_16_tbl = { 12338, { 60 }, 20, 63 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_17_tbl = { 537138, { 69, 16 }, 20, 66 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_18_tbl = { 21043, { 70 }, 19, 65 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_19_tbl = { 16947, { 18 }, 71, 68 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_20_tbl = { 8754, { 17 }, 72, 67 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_21_tbl = { 537138, { 73, 92 }, 65, 70 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_22_tbl = { 21043, { 74 }, 66, 69 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_23_tbl = { 16947, { 67 }, 75, 72 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_24_tbl = { 8754, { 68 }, 76, 71 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_25_tbl = { 536626, { 49, 84 }, 69, 74 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_26_tbl = { 20531, { 50 }, 70, 73 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_27_tbl = { 16435, { 71 }, 51, 76 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_28_tbl = { 8242, { 72 }, 52, 75 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_29_tbl = { 529202, { 81, 8 }, 53, 78 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_30_tbl = { 21299, { 82 }, 59, 77 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_31_tbl = { 82739, { 55 }, 83, 80 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_32_tbl = { 131890, { 57 }, 84, 79 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_33_tbl = { 131890, { 49 }, 77, 82 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_34_tbl = { 82739, { 75 }, 78, 81 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_35_tbl = { 21299, { 79 }, 51, 84 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_36_tbl = { 529202, { 80, 9 }, 73, 83 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_37_tbl = { 530226, { 89, 12 }, 57, 86 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_38_tbl = { 22323, { 90 }, 63, 85 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_39_tbl = { 82739, { 59 }, 91, 88 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_40_tbl = { 140082, { 61 }, 92, 87 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_41_tbl = { 140082, { 73 }, 85, 90 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_42_tbl = { 82739, { 71 }, 86, 89 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_43_tbl = { 22323, { 87 }, 75, 92 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_B_44_tbl = { 530226, { 88, 13 }, 69, 91 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_01_tbl = { 533297, { 99, 141 }, 135, 94 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_02_tbl = { 818, { 100 }, 136, 95 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_03_tbl = { 17203, { 101 }, 137, 94 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_04_tbl = { 21299, { 138 }, 102, 97 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_05_tbl = { 4914, { 139 }, 103, 96 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_06_tbl = { 537393, { 140, 244 }, 104, 97 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_07_tbl = { 598833, { 105, 161 }, 93, 100 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_08_tbl = { 66354, { 106 }, 94, 101 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_09_tbl = { 66355, { 107 }, 95, 100 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_10_tbl = { 21299, { 96 }, 108, 103 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_11_tbl = { 21298, { 97 }, 109, 102 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_12_tbl = { 13105, { 98 }, 110, 103 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_13_tbl = { 533297, { 111, 145 }, 99, 106 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_14_tbl = { 818, { 112 }, 100, 107 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_15_tbl = { 17203, { 113 }, 101, 106 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_16_tbl = { 152371, { 102 }, 114, 109 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_17_tbl = { 135986, { 103 }, 115, 108 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_18_tbl = { 144177, { 104 }, 116, 109 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_19_tbl = { 9009, { 117 }, 105, 112 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_20_tbl = { 818, { 118 }, 106, 113 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_21_tbl = { 17203, { 119 }, 107, 112 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_22_tbl = { 21299, { 108 }, 120, 115 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_23_tbl = { 4914, { 109 }, 121, 114 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_24_tbl = { 13105, { 110 }, 122, 115 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_25_tbl = { 537393, { 123, 149 }, 111, 118 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_26_tbl = { 4914, { 124 }, 112, 119 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_27_tbl = { 21299, { 125 }, 113, 118 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_28_tbl = { 17203, { 114 }, 126, 121 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_29_tbl = { 818, { 115 }, 127, 120 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_30_tbl = { 533297, { 116, 21 }, 128, 121 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_31_tbl = { 602929, { 129, 169 }, 117, 124 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_32_tbl = { 70450, { 130 }, 118, 125 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_33_tbl = { 86835, { 131 }, 119, 124 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_34_tbl = { 17203, { 120 }, 132, 127 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_35_tbl = { 818, { 121 }, 133, 126 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_36_tbl = { 9009, { 122 }, 134, 127 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_37_tbl = { 537393, { 135, 153 }, 123, 130 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_38_tbl = { 4914, { 136 }, 124, 131 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_39_tbl = { 21299, { 137 }, 125, 130 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_40_tbl = { 148275, { 126 }, 138, 133 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_41_tbl = { 131890, { 127 }, 139, 132 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_42_tbl = { 140081, { 128 }, 140, 133 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_43_tbl = { 13105, { 93 }, 129, 136 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_44_tbl = { 4914, { 94 }, 130, 137 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_45_tbl = { 21299, { 95 }, 131, 136 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_46_tbl = { 17203, { 132 }, 96, 139 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_47_tbl = { 818, { 133 }, 97, 138 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_48_tbl = { 9009, { 134 }, 98, 139 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_49_tbl = { 139570, { 156 }, 93, 142 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_50_tbl = { 82227, { 158 }, 102, 141 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_51_tbl = { 86323, { 97 }, 154, 144 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_52_tbl = { 143666, { 99 }, 160, 143 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_53_tbl = { 143666, { 165 }, 105, 146 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_54_tbl = { 151859, { 166 }, 114, 145 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_55_tbl = { 82227, { 109 }, 167, 148 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_56_tbl = { 139570, { 111 }, 168, 147 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_57_tbl = { 143666, { 148 }, 117, 150 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_58_tbl = { 86323, { 166 }, 126, 149 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_59_tbl = { 82227, { 121 }, 146, 152 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_60_tbl = { 139570, { 123 }, 168, 151 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_61_tbl = { 139570, { 157 }, 129, 154 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_62_tbl = { 147763, { 158 }, 138, 153 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_63_tbl = { 86323, { 133 }, 159, 156 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_64_tbl = { 143666, { 135 }, 160, 155 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_65_tbl = { 532786, { 168, 172 }, 153, 158 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_66_tbl = { 16691, { 167 }, 154, 157 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_67_tbl = { 86323, { 155 }, 166, 160 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_68_tbl = { 602418, { 156, 144 }, 165, 159 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_69_tbl = { 532786, { 172, 160 }, 99, 162 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_70_tbl = { 16691, { 171 }, 108, 161 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_71_tbl = { 86323, { 103 }, 170, 164 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_72_tbl = { 143666, { 105 }, 169, 163 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_73_tbl = { 536882, { 160, 164 }, 145, 166 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_74_tbl = { 20787, { 159 }, 146, 165 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_75_tbl = { 82227, { 147 }, 158, 168 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_76_tbl = { 598322, { 148, 152 }, 157, 167 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_77_tbl = { 532786, { 164, 168 }, 123, 170 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_78_tbl = { 16691, { 163 }, 132, 169 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_79_tbl = { 86323, { 127 }, 162, 172 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_C_80_tbl = { 143666, { 129 }, 161, 171 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_01_tbl = { 533042, { 177, 197 }, 193, 174 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_02_tbl = { 16947, { 178 }, 194, 173 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_03_tbl = { 21043, { 195 }, 179, 176 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_04_tbl = { 537138, { 196, 24 }, 180, 175 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_05_tbl = { 533042, { 181, 201 }, 173, 178 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_06_tbl = { 16947, { 182 }, 174, 177 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_07_tbl = { 21043, { 175 }, 183, 180 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_08_tbl = { 12850, { 176 }, 184, 179 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_09_tbl = { 139826, { 185 }, 177, 182 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_10_tbl = { 148019, { 186 }, 178, 181 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_11_tbl = { 21043, { 179 }, 187, 184 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_12_tbl = { 12850, { 180 }, 188, 183 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_13_tbl = { 537138, { 189, 205 }, 181, 186 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_14_tbl = { 21043, { 190 }, 182, 185 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_15_tbl = { 82483, { 183 }, 191, 188 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_16_tbl = { 598578, { 184, 25 }, 192, 187 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_17_tbl = { 537138, { 193, 209 }, 185, 190 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_18_tbl = { 21043, { 194 }, 186, 189 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_19_tbl = { 16947, { 187 }, 195, 192 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_20_tbl = { 8754, { 188 }, 196, 191 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_21_tbl = { 12850, { 173 }, 189, 194 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_22_tbl = { 21043, { 174 }, 190, 193 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_23_tbl = { 16947, { 191 }, 175, 196 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_24_tbl = { 8754, { 192 }, 176, 195 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_25_tbl = { 533298, { 208, 212 }, 173, 198 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_26_tbl = { 17203, { 207 }, 179, 197 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_27_tbl = { 86835, { 175 }, 206, 200 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_28_tbl = { 144178, { 177 }, 205, 199 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_29_tbl = { 537394, { 212, 200 }, 177, 202 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_30_tbl = { 21299, { 211 }, 183, 201 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_31_tbl = { 82739, { 179 }, 210, 204 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_32_tbl = { 140082, { 181 }, 209, 203 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_33_tbl = { 537394, { 200, 204 }, 185, 206 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_34_tbl = { 21299, { 199 }, 191, 205 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_35_tbl = { 82739, { 187 }, 198, 208 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_36_tbl = { 140082, { 189 }, 197, 207 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_37_tbl = { 533298, { 204, 208 }, 189, 210 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_38_tbl = { 17203, { 203 }, 195, 209 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_39_tbl = { 86835, { 191 }, 202, 212 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_D_40_tbl = { 144178, { 193 }, 201, 211 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_E_01_tbl = { 131090, { 246 }, 26, 214 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_E_02_tbl = { 147475, { 246 }, 26, 213 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_E_03_tbl = { 151571, { 27 }, 247, 216 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_E_04_tbl = { 135186, { 27 }, 247, 215 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_01_tbl = { 532786, { 221, 233 }, 229, 218 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_02_tbl = { 16691, { 222 }, 230, 217 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_03_tbl = { 20787, { 231 }, 223, 220 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_04_tbl = { 536882, { 232, 36 }, 224, 219 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_05_tbl = { 532786, { 225, 44 }, 217, 222 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_06_tbl = { 16691, { 226 }, 218, 221 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_07_tbl = { 20787, { 219 }, 227, 224 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_08_tbl = { 12594, { 220 }, 228, 223 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_09_tbl = { 536882, { 229, 240 }, 221, 226 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_10_tbl = { 20787, { 230 }, 222, 225 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_11_tbl = { 16691, { 223 }, 231, 228 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_12_tbl = { 532786, { 224, 45 }, 232, 227 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_13_tbl = { 536882, { 217, 37 }, 225, 230 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_14_tbl = { 20787, { 218 }, 226, 229 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_15_tbl = { 16691, { 227 }, 219, 232 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_16_tbl = { 8498, { 228 }, 220, 231 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_17_tbl = { 538162, { 237, 40 }, 217, 234 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_18_tbl = { 22067, { 238 }, 223, 233 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_19_tbl = { 82483, { 219 }, 239, 236 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_20_tbl = { 139826, { 221 }, 240, 235 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_21_tbl = { 139826, { 229 }, 233, 238 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_22_tbl = { 82483, { 227 }, 234, 237 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_23_tbl = { 22067, { 235 }, 231, 240 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_F_24_tbl = { 538162, { 236, 41 }, 225, 239 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_G_01_tbl = { 131684, { 140 }, 279, 242 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_G_02_tbl = { 82533, { 94 }, 280, 241 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_G_03_tbl = { 21077, { 281 }, 137, 244 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_G_04_tbl = { 4692, { 282 }, 98, 243 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_01_tbl = { 532786, { 249, 253 }, 29, 246 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_02_tbl = { 16691, { 250 }, 30, 245 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_03_tbl = { 282931, { 31, 215 }, 251, 248 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_04_tbl = { 12594, { 32 }, 252, 247 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_05_tbl = { 532786, { 33, 254 }, 245, 250 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_06_tbl = { 16691, { 34 }, 246, 249 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_07_tbl = { 20787, { 247 }, 35, 252 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_08_tbl = { 12594, { 248 }, 36, 251 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_09_tbl = { 394017, { 33, 251 }, 245, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_H_10_tbl = { 590625, { 247, 249 }, 249, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_I_01_tbl = { 9010, { 259 }, 17, 256 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_I_02_tbl = { 17203, { 260 }, 18, 255 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_I_03_tbl = { 21299, { 19 }, 261, 258 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_I_04_tbl = { 13106, { 20 }, 262, 257 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_J_01_tbl = { 8754, { 263 }, 255, 260 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_J_02_tbl = { 16947, { 264 }, 256, 259 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_J_03_tbl = { 21043, { 257 }, 265, 262 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_J_04_tbl = { 12850, { 258 }, 266, 261 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_K_01_tbl = { 50, { 267 }, 259, 264 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_K_02_tbl = { 16435, { 268 }, 260, 263 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_K_03_tbl = { 20531, { 261 }, 269, 266 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_K_04_tbl = { 4146, { 262 }, 270, 265 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_L_01_tbl = { 50, { 271 }, 263, 268 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_L_02_tbl = { 16435, { 272 }, 264, 267 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_L_03_tbl = { 20531, { 265 }, 273, 270 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_L_04_tbl = { 4146, { 266 }, 274, 269 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_M_01_tbl = { 818, { 275 }, 267, 272 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_M_02_tbl = { 17203, { 276 }, 268, 271 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_M_03_tbl = { 21299, { 269 }, 277, 274 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_M_04_tbl = { 4914, { 270 }, 278, 273 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_N_01_tbl = { 50, { 279 }, 271, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_N_02_tbl = { 16435, { 280 }, 272, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_N_03_tbl = { 20531, { 273 }, 281, 278 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_N_04_tbl = { 4146, { 274 }, 282, 277 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_O_01_tbl = { 9010, { 241 }, 275, 280 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_O_02_tbl = { 17203, { 242 }, 276, 279 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_O_03_tbl = { 21299, { 277 }, 243, 282 };
static const COURSE_CONTROL csCtrl_crazy_4_pop_O_04_tbl = { 13106, { 278 }, 244, 281 };
static const COURSE_CONTROL csCtrl_crazy_4_park_01_tbl = { 135953, { 266 }, 0, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_park_02_tbl = { 70417, { 268 }, 0, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_park_03_tbl = { 135953, { 271 }, 0, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_park_04_tbl = { 135953, { 45 }, 0, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_park_05_tbl = { 135953, { 228 }, 0, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_cable_01_tbl = { 0, { 289 }, 289, 0 };
static const COURSE_CONTROL csCtrl_crazy_4_cable_02_tbl = { 0, { 288 }, 288, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_01_tbl = { 8466, { 2 }, 17, 29 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_02_tbl = { 131378, { 8 }, 1, 30 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_03_tbl = { 532786, { 103, 99 }, 92, 31 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_04_tbl = { 8498, { 5 }, 15, 32 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_05_tbl = { 8498, { 6 }, 4, 33 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_06_tbl = { 8498, { 7 }, 5, 34 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_07_tbl = { 532498, { 222, 25 }, 6, 35 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_08_tbl = { 8498, { 9 }, 87, 36 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_09_tbl = { 532786, { 10, 16 }, 8, 37 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_10_tbl = { 8498, { 11 }, 9, 38 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_11_tbl = { 532786, { 12, 106 }, 10, 39 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_12_tbl = { 8498, { 13 }, 11, 40 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_13_tbl = { 532786, { 14, 24 }, 12, 41 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_14_tbl = { 139570, { 7 }, 13, 42 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_15_tbl = { 532754, { 4, 103 }, 93, 43 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_16_tbl = { 8466, { 17 }, 9, 44 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_17_tbl = { 532754, { 111, 1 }, 16, 45 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_18_tbl = { 532754, { 19, 20 }, 95, 46 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_19_tbl = { 532754, { 87, 4 }, 18, 47 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_20_tbl = { 139538, { 5 }, 18, 48 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_21_tbl = { 8466, { 22 }, 25, 49 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_22_tbl = { 139538, { 12 }, 21, 50 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_23_tbl = { 139538, { 105 }, 101, 51 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_24_tbl = { 532754, { 26, 21 }, 13, 52 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_25_tbl = { 532498, { 21, 108 }, 7, 53 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_26_tbl = { 8466, { 27 }, 24, 54 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_27_tbl = { 8466, { 101 }, 26, 55 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_28_tbl = { 139538, { 96 }, 5, 56 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_29_tbl = { 16659, { 30 }, 55, 1 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_30_tbl = { 82227, { 31 }, 29, 2 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_31_tbl = { 16691, { 75 }, 64, 3 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_32_tbl = { 16691, { 33 }, 43, 4 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_33_tbl = { 16691, { 34 }, 32, 5 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_34_tbl = { 16691, { 35 }, 33, 6 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_35_tbl = { 16403, { 201 }, 34, 7 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_36_tbl = { 16691, { 37 }, 59, 8 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_37_tbl = { 16691, { 38 }, 36, 9 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_38_tbl = { 16691, { 39 }, 37, 10 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_39_tbl = { 16691, { 40 }, 38, 11 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_40_tbl = { 16691, { 41 }, 39, 12 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_41_tbl = { 16691, { 42 }, 40, 13 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_42_tbl = { 82227, { 62 }, 41, 14 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_43_tbl = { 16659, { 32 }, 36, 15 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_44_tbl = { 16659, { 45 }, 66, 16 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_45_tbl = { 16659, { 83 }, 44, 17 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_46_tbl = { 16659, { 47 }, 38, 18 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_47_tbl = { 16659, { 59 }, 46, 19 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_48_tbl = { 82195, { 60 }, 75, 20 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_49_tbl = { 16659, { 50 }, 53, 21 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_50_tbl = { 82195, { 67 }, 49, 22 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_51_tbl = { 82195, { 50 }, 44, 23 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_52_tbl = { 16659, { 54 }, 70, 24 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_53_tbl = { 16403, { 49 }, 154, 25 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_54_tbl = { 16659, { 55 }, 52, 26 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_55_tbl = { 16659, { 73 }, 54, 27 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_56_tbl = { 82195, { 41 }, 62, 28 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_57_tbl = { 16659, { 73 }, 58, 85 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_58_tbl = { 16691, { 57 }, 64, 86 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_59_tbl = { 16691, { 36 }, 47, 87 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_60_tbl = { 16691, { 71 }, 61, 88 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_61_tbl = { 16691, { 60 }, 62, 89 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_62_tbl = { 16691, { 61 }, 63, 90 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_63_tbl = { 16403, { 62 }, 154, 91 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_64_tbl = { 16691, { 31 }, 65, 92 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_65_tbl = { 16691, { 64 }, 66, 93 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_66_tbl = { 16691, { 65 }, 67, 94 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_67_tbl = { 16691, { 66 }, 68, 95 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_68_tbl = { 16691, { 67 }, 69, 96 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_69_tbl = { 16691, { 68 }, 70, 97 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_70_tbl = { 16691, { 69 }, 63, 98 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_71_tbl = { 82195, { 37 }, 60, 99 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_72_tbl = { 82195, { 65 }, 73, 100 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_73_tbl = { 16659, { 72 }, 55, 101 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_74_tbl = { 82195, { 39 }, 75, 102 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_75_tbl = { 16659, { 74 }, 31, 103 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_76_tbl = { 82195, { 74 }, 61, 104 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_77_tbl = { 16659, { 81 }, 78, 105 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_78_tbl = { 16659, { 77 }, 68, 106 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_79_tbl = { 82195, { 45 }, 49, 107 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_80_tbl = { 82195, { 69 }, 82, 108 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_81_tbl = { 81939, { 63 }, 77, 109 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_82_tbl = { 16659, { 80 }, 83, 110 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_83_tbl = { 16659, { 82 }, 45, 111 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_84_tbl = { 82195, { 61 }, 40, 112 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_85_tbl = { 139538, { 111 }, 86, 57 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_86_tbl = { 532786, { 85 }, 87, 58 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_87_tbl = { 532786, { 8, 86 }, 19, 59 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_88_tbl = { 532786, { 99, 87 }, 89, 60 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_89_tbl = { 8498, { 88 }, 90, 61 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_90_tbl = { 8498, { 89 }, 91, 62 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_91_tbl = { 8210, { 90 }, 133, 63 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_92_tbl = { 8498, { 3 }, 93, 64 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_93_tbl = { 532786, { 92, 15 }, 94, 65 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_94_tbl = { 8498, { 93 }, 95, 66 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_95_tbl = { 532786, { 94, 18 }, 96, 67 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_96_tbl = { 8498, { 95 }, 97, 68 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_97_tbl = { 532786, { 96, 112 }, 98, 69 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_98_tbl = { 8498, { 97 }, 6, 70 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_99_tbl = { 139538, { 92 }, 88, 71 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_100_tbl = { 139538, { 10 }, 101, 72 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_101_tbl = { 532754, { 100, 23 }, 27, 73 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_102_tbl = { 139538, { 94 }, 103, 74 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_103_tbl = { 8466, { 102 }, 3, 75 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_104_tbl = { 139538, { 19 }, 4, 76 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_105_tbl = { 532754, { 109, 26 }, 106, 77 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_106_tbl = { 532754, { 105, 107 }, 11, 78 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_107_tbl = { 139538, { 100 }, 106, 79 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_108_tbl = { 139538, { 14 }, 110, 80 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_109_tbl = { 139282, { 222 }, 105, 81 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_110_tbl = { 532754, { 108, 109 }, 111, 82 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_111_tbl = { 8466, { 110 }, 17, 83 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_A_112_tbl = { 139538, { 6 }, 97, 84 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_01_tbl = { 8513, { 114 }, 232, 134 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_02_tbl = { 8513, { 115 }, 113, 135 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_03_tbl = { 139570, { 130, 116 }, 114, 136 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_04_tbl = { 139569, { 128 }, 115, 137 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_05_tbl = { 139585, { 120 }, 227, 138 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_06_tbl = { 139538, { 214 }, 138, 139 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_07_tbl = { 131090, { 110 }, 125, 140 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_08_tbl = { 8513, { 121 }, 117, 141 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_09_tbl = { 139585, { 211 }, 120, 142 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_10_tbl = { 8513, { 123 }, 204, 143 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_11_tbl = { 139585, { 127 }, 122, 144 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_12_tbl = { 8210, { 125 }, 226, 145 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_13_tbl = { 8210, { 119 }, 124, 146 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_14_tbl = { 139585, { 212 }, 210, 147 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_15_tbl = { 139570, { 205, 128 }, 147, 148 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_16_tbl = { 139569, { 219 }, 127, 149 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_17_tbl = { 139538, { 226 }, 151, 150 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_18_tbl = { 139569, { 131 }, 115, 151 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_19_tbl = { 532754, { 132, 314 }, 149, 152 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_20_tbl = { 8754, { 133 }, 131, 153 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_21_tbl = { 8754, { 91 }, 132, 154 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_22_tbl = { 322, { 135 }, 231, 155 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_23_tbl = { 322, { 115 }, 134, 156 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_24_tbl = { 16691, { 137, 157 }, 156, 115 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_25_tbl = { 131378, { 149 }, 136, 157 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_26_tbl = { 131394, { 141, 118 }, 228, 158 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_27_tbl = { 82195, { 140 }, 158, 118 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_28_tbl = { 81939, { 55 }, 146, 119 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_29_tbl = { 322, { 142 }, 138, 159 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_30_tbl = { 393538, { 190, 144 }, 141, 160 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_31_tbl = { 322, { 144 }, 135, 161 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_32_tbl = { 393538, { 148, 194 }, 143, 162 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_33_tbl = { 16403, { 146 }, 168, 124 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_34_tbl = { 16403, { 140 }, 145, 125 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_35_tbl = { 131394, { 191, 127 }, 189, 163 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_36_tbl = { 16691, { 149, 164 }, 163, 127 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_37_tbl = { 524594, { 131, 198 }, 148, 164 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_38_tbl = { 82195, { 168 }, 165, 129 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_39_tbl = { 524594, { 129, 152 }, 184, 165 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_40_tbl = { 16659, { 153 }, 164, 131 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_41_tbl = { 16947, { 154 }, 152, 132 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_42_tbl = { 16947, { 63 }, 153, 133 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_43_tbl = { 16707, { 156 }, 230, 134 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_44_tbl = { 16707, { 136 }, 155, 135 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_45_tbl = { 82227, { 216 }, 136, 137 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_46_tbl = { 16707, { 139 }, 229, 138 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_47_tbl = { 16707, { 160 }, 186, 141 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_48_tbl = { 82243, { 162 }, 159, 142 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_49_tbl = { 16707, { 162 }, 156, 143 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_50_tbl = { 82243, { 178 }, 161, 144 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_51_tbl = { 16707, { 148 }, 159, 147 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_52_tbl = { 16691, { 152 }, 148, 149 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_53_tbl = { 16691, { 150 }, 172, 151 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_54_tbl = { 274, { 167 }, 167, 168 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_55_tbl = { 274, { 166 }, 166, 169 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_56_tbl = { 16659, { 169 }, 169, 166 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_57_tbl = { 16659, { 168 }, 168, 167 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_58_tbl = { 16707, { 229 }, 171, 181 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_59_tbl = { 16707, { 170 }, 183, 182 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_60_tbl = { 16691, { 183 }, 179, 184 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_61_tbl = { 16707, { 230 }, 186, 185 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_62_tbl = { 82243, { 173 }, 175, 188 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_63_tbl = { 16707, { 174 }, 161, 189 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_64_tbl = { 82243, { 115 }, 177, 190 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_65_tbl = { 16707, { 176 }, 127, 191 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_66_tbl = { 82243, { 160 }, 195, 194 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_67_tbl = { 16691, { 195 }, 199, 196 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_68_tbl = { 82227, { 183 }, 197, 198 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_69_tbl = { 322, { 228 }, 182, 170 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_70_tbl = { 322, { 181 }, 183, 171 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_71_tbl = { 16691, { 182, 171 }, 172, 204 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_72_tbl = { 306, { 204 }, 196, 172 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_73_tbl = { 322, { 231 }, 186, 173 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_74_tbl = { 16659, { 173, 185 }, 146, 207 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_75_tbl = { 16403, { 193 }, 54, 208 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_76_tbl = { 590146, { 185, 139 }, 189, 174 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_77_tbl = { 322, { 188 }, 191, 175 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_78_tbl = { 131394, { 182 }, 191, 176 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_79_tbl = { 322, { 190 }, 147, 177 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_80_tbl = { 81939, { 169 }, 193, 213 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_81_tbl = { 16403, { 192 }, 187, 214 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_82_tbl = { 393538, { 188, 142 }, 195, 178 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_83_tbl = { 16691, { 178, 194 }, 196, 216 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_84_tbl = { 306, { 216 }, 220, 179 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_85_tbl = { 16659, { 198 }, 169, 218 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_86_tbl = { 590130, { 204, 137 }, 197, 180 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_87_tbl = { 16659, { 196 }, 200, 220 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_88_tbl = { 16947, { 199 }, 201, 221 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_89_tbl = { 16947, { 200 }, 35, 222 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_90_tbl = { 8513, { 227 }, 203, 181 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_91_tbl = { 8513, { 202 }, 204, 182 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_92_tbl = { 139570, { 122, 203 }, 205, 183 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_93_tbl = { 8497, { 204 }, 127, 184 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_94_tbl = { 532801, { 232, 233 }, 207, 185 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_95_tbl = { 8466, { 206 }, 208, 186 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_96_tbl = { 532498, { 214, 207 }, 111, 187 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_97_tbl = { 139585, { 118 }, 210, 188 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_98_tbl = { 532801, { 209, 126 }, 212, 189 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_99_tbl = { 139585, { 203 }, 212, 190 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_100_tbl = { 532801, { 211, 210 }, 126, 191 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_101_tbl = { 139282, { 225 }, 214, 192 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_102_tbl = { 18, { 213 }, 208, 193 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_103_tbl = { 139585, { 209 }, 216, 194 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_104_tbl = { 8498, { 215 }, 217, 195 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_105_tbl = { 8497, { 216 }, 220, 196 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_106_tbl = { 532754, { 219, 217 }, 225, 197 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_107_tbl = { 139569, { 116 }, 218, 198 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_108_tbl = { 532754, { 217, 129 }, 221, 199 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_109_tbl = { 8754, { 220 }, 222, 200 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_110_tbl = { 8754, { 221 }, 119, 201 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_111_tbl = { 16659, { 224 }, 224, 225 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_112_tbl = { 16659, { 223 }, 223, 226 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_113_tbl = { 524562, { 226, 218 }, 226, 223 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_114_tbl = { 524562, { 225, 124 }, 225, 224 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_115_tbl = { 8513, { 117 }, 202, 228 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_116_tbl = { 322, { 138 }, 181, 229 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_117_tbl = { 16707, { 158 }, 170, 228 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_118_tbl = { 16707, { 155 }, 173, 231 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_119_tbl = { 322, { 134 }, 185, 230 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_B_120_tbl = { 532801, { 113, 311 }, 206, 231 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_01_tbl = { 524562, { 234, 308 }, 206, 252 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_02_tbl = { 524562, { 235, 303 }, 233, 253 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_03_tbl = { 590098, { 236, 248 }, 234, 254 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_04_tbl = { 590098, { 249, 237 }, 235, 255 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_05_tbl = { 524562, { 238, 243 }, 236, 256 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_06_tbl = { 524562, { 239, 304 }, 237, 257 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_07_tbl = { 274, { 240 }, 238, 258 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_08_tbl = { 274, { 241 }, 239, 259 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_09_tbl = { 524562, { 242, 247 }, 240, 260 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_10_tbl = { 131346, { 300 }, 241, 261 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_11_tbl = { 274, { 244 }, 237, 262 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_12_tbl = { 524562, { 245, 305 }, 243, 263 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_13_tbl = { 131346, { 246 }, 244, 264 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_14_tbl = { 524562, { 306, 235 }, 250, 265 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_15_tbl = { 131346, { 239 }, 241, 266 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_16_tbl = { 131346, { 245 }, 235, 267 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_17_tbl = { 524562, { 303, 291 }, 236, 268 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_20_tbl = { 131346, { 302 }, 298, 269 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_21_tbl = { 131346, { 234 }, 245, 270 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_22_tbl = { 16659, { 253 }, 228, 233 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_23_tbl = { 16659, { 254 }, 252, 234 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_24_tbl = { 147731, { 255 }, 253, 235 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_25_tbl = { 147731, { 268 }, 254, 236 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_26_tbl = { 16659, { 257 }, 287, 237 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_27_tbl = { 16659, { 258 }, 256, 238 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_28_tbl = { 16659, { 259 }, 257, 239 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_29_tbl = { 16659, { 260 }, 258, 240 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_30_tbl = { 16659, { 261 }, 259, 241 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_31_tbl = { 82195, { 263 }, 260, 242 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_32_tbl = { 16659, { 263 }, 276, 243 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_33_tbl = { 16659, { 264 }, 262, 244 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_34_tbl = { 147731, { 270 }, 263, 245 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_35_tbl = { 16659, { 287 }, 269, 246 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_36_tbl = { 82195, { 276 }, 280, 247 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_37_tbl = { 82195, { 282 }, 274, 248 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_38_tbl = { 16659, { 284 }, 255, 249 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_41_tbl = { 147731, { 265 }, 259, 250 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_42_tbl = { 82195, { 271 }, 264, 251 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_43_tbl = { 82195, { 138 }, 272, 290 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_44_tbl = { 16659, { 271 }, 273, 291 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_45_tbl = { 16659, { 272 }, 274, 292 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_46_tbl = { 147731, { 273 }, 287, 293 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_47_tbl = { 82195, { 274 }, 276, 294 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_48_tbl = { 16659, { 275 }, 277, 295 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_49_tbl = { 16659, { 276 }, 278, 296 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_50_tbl = { 16659, { 277 }, 279, 297 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_51_tbl = { 16659, { 278 }, 280, 298 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_52_tbl = { 16659, { 279 }, 262, 299 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_53_tbl = { 82195, { 275 }, 282, 300 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_54_tbl = { 16659, { 281 }, 283, 301 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_55_tbl = { 16659, { 282 }, 289, 302 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_56_tbl = { 147731, { 310 }, 268, 303 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_57_tbl = { 82195, { 279 }, 277, 304 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_58_tbl = { 82195, { 273 }, 283, 305 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_59_tbl = { 147731, { 274 }, 265, 306 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_62_tbl = { 82195, { 260 }, 284, 307 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_63_tbl = { 147731, { 310 }, 272, 308 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_64_tbl = { 131346, { 232 }, 291, 271 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_65_tbl = { 274, { 290 }, 292, 272 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_66_tbl = { 524562, { 291, 306 }, 293, 273 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_67_tbl = { 131346, { 292 }, 306, 274 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_68_tbl = { 131346, { 249 }, 295, 275 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_69_tbl = { 274, { 294 }, 296, 276 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_70_tbl = { 274, { 295 }, 297, 277 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_71_tbl = { 524562, { 296 }, 298, 278 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_72_tbl = { 524562, { 297, 250 }, 299, 279 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_73_tbl = { 274, { 298 }, 301, 280 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_74_tbl = { 131346, { 238 }, 301, 281 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_75_tbl = { 524562, { 300, 299 }, 302, 282 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_76_tbl = { 274, { 301 }, 308, 283 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_77_tbl = { 131346, { 251 }, 249, 284 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_78_tbl = { 131346, { 242 }, 238, 285 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_79_tbl = { 131346, { 236 }, 244, 286 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_80_tbl = { 131346, { 293 }, 246, 287 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_83_tbl = { 131346, { 297 }, 303, 288 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_84_tbl = { 131346, { 309 }, 233, 289 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_85_tbl = { 131346, { 307 }, 308, 310 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_C_86_tbl = { 147731, { 288 }, 289, 309 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_D_01_tbl = { 52, { 220 }, 232, 312 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_D_02_tbl = { 16437, { 220 }, 232, 311 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_D_03_tbl = { 16437, { 227 }, 131, 314 };
static const COURSE_CONTROL csCtrl_crazy_DC_pop_D_04_tbl = { 52, { 227 }, 131, 313 };
static const COURSE_CONTROL csCtrl_crazy_DC_train_01_tbl = { 3, { 315 }, 315, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_train_02_tbl = { 3, { 316 }, 316, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_train_03_tbl = { 4, { 317 }, 317, 0 };
static const COURSE_CONTROL csCtrl_crazy_DC_train_04_tbl = { 4, { 318 }, 318, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_guide_tbl = { 0, { 13 }, 13, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_01_tbl = { 3, { 17 }, 19, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_02_tbl = { 771, { 18 }, 16, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_03_tbl = { 3, { 19 }, 17, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_04_tbl = { 771, { 16 }, 18, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_05_tbl = { 3, { 21 }, 23, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_06_tbl = { 515, { 22 }, 20, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_07_tbl = { 3, { 23 }, 21, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_08_tbl = { 515, { 20 }, 22, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_09_tbl = { 772, { 25 }, 27, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_10_tbl = { 4, { 26 }, 24, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_11_tbl = { 771, { 27 }, 25, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_12_tbl = { 4, { 24 }, 26, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_13_tbl = { 771, { 29 }, 31, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_14_tbl = { 4, { 30 }, 28, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_15_tbl = { 772, { 31 }, 29, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_16_tbl = { 3, { 28 }, 30, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_17_tbl = { 8964, { 33 }, 35, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_18_tbl = { 4, { 34 }, 32, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_19_tbl = { 8965, { 35 }, 33, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_20_tbl = { 4, { 32 }, 34, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_21_tbl = { 770, { 37 }, 39, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_22_tbl = { 3, { 38 }, 36, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_23_tbl = { 771, { 39 }, 37, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_24_tbl = { 3, { 36 }, 38, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_25_tbl = { 771, { 41 }, 43, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_26_tbl = { 3, { 42 }, 40, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_27_tbl = { 772, { 43 }, 41, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_28_tbl = { 3, { 40 }, 42, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_29_tbl = { 5, { 45 }, 47, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_30_tbl = { 772, { 46 }, 44, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_31_tbl = { 5, { 47 }, 45, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_32_tbl = { 773, { 44 }, 46, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_33_tbl = { 772, { 49 }, 51, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_34_tbl = { 5, { 50 }, 48, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_35_tbl = { 773, { 51 }, 49, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_36_tbl = { 5, { 48 }, 50, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_37_tbl = { 5, { 53 }, 55, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_38_tbl = { 770, { 54 }, 52, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_39_tbl = { 5, { 55 }, 53, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_40_tbl = { 773, { 52 }, 54, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_41_tbl = { 5, { 57 }, 59, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_42_tbl = { 773, { 58 }, 56, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_43_tbl = { 5, { 59 }, 57, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_44_tbl = { 771, { 56 }, 58, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_45_tbl = { 4, { 61 }, 63, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_46_tbl = { 1028, { 62 }, 60, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_47_tbl = { 4, { 63 }, 61, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_48_tbl = { 1028, { 60 }, 62, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_49_tbl = { 5, { 65 }, 67, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_50_tbl = { 1029, { 66 }, 64, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_51_tbl = { 5, { 67 }, 65, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_52_tbl = { 1029, { 64 }, 66, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_53_tbl = { 6, { 69 }, 71, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_54_tbl = { 774, { 70 }, 68, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_55_tbl = { 6, { 71 }, 69, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_56_tbl = { 774, { 68 }, 70, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_57_tbl = { 6, { 73 }, 75, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_58_tbl = { 1286, { 74 }, 72, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_59_tbl = { 6, { 75 }, 73, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM8_pop_60_tbl = { 1286, { 72 }, 74, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM21_pop_01_tbl = { 516, { 76 }, 76, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM21_pop_02_tbl = { 515, { 77 }, 77, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM21_pop_03_tbl = { 515, { 78 }, 78, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM21_pop_04_tbl = { 516, { 79 }, 79, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_01_tbl = { 1042, { 81 }, 82, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_02_tbl = { 263186, { 82, 83 }, 80, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_03_tbl = { 82962, { 80 }, 81, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_04_tbl = { 82962, { 81 }, 81, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_05_tbl = { 1042, { 85 }, 87, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_06_tbl = { 66578, { 86 }, 84, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_07_tbl = { 279570, { 87, 88 }, 85, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_08_tbl = { 66578, { 84, 93 }, 86, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_09_tbl = { 66578, { 85 }, 86, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_10_tbl = { 1042, { 90 }, 91, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_11_tbl = { 279570, { 91, 92 }, 89, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_12_tbl = { 66578, { 89, 94 }, 90, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_13_tbl = { 66578, { 90 }, 90, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_14_tbl = { 1042, { 80 }, 87, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM22_pop_15_tbl = { 1042, { 86 }, 91, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM14_pop_01_tbl = { 0, { 95 }, 95, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM24_pop_01_tbl = { 0, { 96 }, 96, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM17_pop_01_tbl = { 0, { 97 }, 97, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM16_pop_01_tbl = { 0, { 98 }, 98, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM23_pop_01_tbl = { 0, { 99 }, 99, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM15_pop_01_tbl = { 0, { 100 }, 100, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM12_pop_01_tbl = { 0, { 101 }, 101, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM6_pop_01_tbl = { 0, { 102 }, 102, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM18_pop_01_tbl = { 0, { 103 }, 103, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM13_pop_01_tbl = { 0, { 104 }, 104, 0 };
static const COURSE_CONTROL csCtrl_crazy_DCM20_pop_01_tbl = { 0, { 105 }, 105, 0 };
const COURSE_TABLE CourseTable_ARCADE[] = {
    { (NLpoint3 *) 0xC328000, (int *) 0xC329218, &csCtrl_crazy_4_base_tbl },
    { (NLpoint3 *) 0xC32921C, (int *) 0xC329F30, &csCtrl_crazy_4_pop_A_01_tbl },
    { (NLpoint3 *) 0xC329F34, (int *) 0xC32AC60, &csCtrl_crazy_4_pop_A_02_tbl },
    { (NLpoint3 *) 0xC32AC64, (int *) 0xC32B984, &csCtrl_crazy_4_pop_A_03_tbl },
    { (NLpoint3 *) 0xC32B988, (int *) 0xC32C6C0, &csCtrl_crazy_4_pop_A_04_tbl },
    { (NLpoint3 *) 0xC32C6C4, (int *) 0xC32CA48, &csCtrl_crazy_4_pop_A_05_tbl },
    { (NLpoint3 *) 0xC32CA4C, (int *) 0xC32CDD0, &csCtrl_crazy_4_pop_A_06_tbl },
    { (NLpoint3 *) 0xC32CDD4, (int *) 0xC32D158, &csCtrl_crazy_4_pop_A_07_tbl },
    { (NLpoint3 *) 0xC32D15C, (int *) 0xC32D4E0, &csCtrl_crazy_4_pop_A_08_tbl },
    { (NLpoint3 *) 0xC32D4E4, (int *) 0xC32D868, &csCtrl_crazy_4_pop_A_09_tbl },
    { (NLpoint3 *) 0xC32D86C, (int *) 0xC32DBF0, &csCtrl_crazy_4_pop_A_10_tbl },
    { (NLpoint3 *) 0xC32DBF4, (int *) 0xC32DF78, &csCtrl_crazy_4_pop_A_11_tbl },
    { (NLpoint3 *) 0xC32DF7C, (int *) 0xC32E300, &csCtrl_crazy_4_pop_A_12_tbl },
    { (NLpoint3 *) 0xC32E304, (int *) 0xC32E688, &csCtrl_crazy_4_pop_A_13_tbl },
    { (NLpoint3 *) 0xC32E68C, (int *) 0xC32EA10, &csCtrl_crazy_4_pop_A_14_tbl },
    { (NLpoint3 *) 0xC32EA14, (int *) 0xC32ED98, &csCtrl_crazy_4_pop_A_15_tbl },
    { (NLpoint3 *) 0xC32ED9C, (int *) 0xC32F120, &csCtrl_crazy_4_pop_A_16_tbl },
    { (NLpoint3 *) 0xC32F124, (int *) 0xC32FD24, &csCtrl_crazy_4_pop_A_17_tbl },
    { (NLpoint3 *) 0xC32FD28, (int *) 0xC33091C, &csCtrl_crazy_4_pop_A_18_tbl },
    { (NLpoint3 *) 0xC330920, (int *) 0xC331508, &csCtrl_crazy_4_pop_A_19_tbl },
    { (NLpoint3 *) 0xC33150C, (int *) 0xC3320E8, &csCtrl_crazy_4_pop_A_20_tbl },
    { (NLpoint3 *) 0xC3320EC, (int *) 0xC332668, &csCtrl_crazy_4_pop_A_21_tbl },
    { (NLpoint3 *) 0xC33266C, (int *) 0xC332BC4, &csCtrl_crazy_4_pop_A_22_tbl },
    { (NLpoint3 *) 0xC332BC8, (int *) 0xC3330FC, &csCtrl_crazy_4_pop_A_23_tbl },
    { (NLpoint3 *) 0xC333100, (int *) 0xC333610, &csCtrl_crazy_4_pop_A_24_tbl },
    { (NLpoint3 *) 0xC333614, (int *) 0xC3336BC, &csCtrl_crazy_4_pop_A_25_tbl },
    { (NLpoint3 *) 0xC3336C0, (int *) 0xC333768, &csCtrl_crazy_4_pop_A_26_tbl },
    { (NLpoint3 *) 0xC33376C, (int *) 0xC3337FC, &csCtrl_crazy_4_pop_A_27_tbl },
    { (NLpoint3 *) 0xC333800, (int *) 0xC333890, &csCtrl_crazy_4_pop_A_28_tbl },
    { (NLpoint3 *) 0xC333894, (int *) 0xC333CF0, &csCtrl_crazy_4_pop_A_29_tbl },
    { (NLpoint3 *) 0xC333CF4, (int *) 0xC334150, &csCtrl_crazy_4_pop_A_30_tbl },
    { (NLpoint3 *) 0xC334154, (int *) 0xC3345B0, &csCtrl_crazy_4_pop_A_31_tbl },
    { (NLpoint3 *) 0xC3345B4, (int *) 0xC334A10, &csCtrl_crazy_4_pop_A_32_tbl },
    { (NLpoint3 *) 0xC334A14, (int *) 0xC3354AC, &csCtrl_crazy_4_pop_A_33_tbl },
    { (NLpoint3 *) 0xC3354B0, (int *) 0xC335F24, &csCtrl_crazy_4_pop_A_34_tbl },
    { (NLpoint3 *) 0xC335F28, (int *) 0xC336978, &csCtrl_crazy_4_pop_A_35_tbl },
    { (NLpoint3 *) 0xC33697C, (int *) 0xC3373A8, &csCtrl_crazy_4_pop_A_36_tbl },
    { (NLpoint3 *) 0xC3373AC, (int *) 0xC337730, &csCtrl_crazy_4_pop_A_37_tbl },
    { (NLpoint3 *) 0xC337734, (int *) 0xC337AB8, &csCtrl_crazy_4_pop_A_38_tbl },
    { (NLpoint3 *) 0xC337ABC, (int *) 0xC337E40, &csCtrl_crazy_4_pop_A_39_tbl },
    { (NLpoint3 *) 0xC337E44, (int *) 0xC3381C8, &csCtrl_crazy_4_pop_A_40_tbl },
    { (NLpoint3 *) 0xC3381CC, (int *) 0xC338550, &csCtrl_crazy_4_pop_A_41_tbl },
    { (NLpoint3 *) 0xC338554, (int *) 0xC3388D8, &csCtrl_crazy_4_pop_A_42_tbl },
    { (NLpoint3 *) 0xC3388DC, (int *) 0xC338C60, &csCtrl_crazy_4_pop_A_43_tbl },
    { (NLpoint3 *) 0xC338C64, (int *) 0xC338FE8, &csCtrl_crazy_4_pop_A_44_tbl },
    { (NLpoint3 *) 0xC338FEC, (int *) 0xC339FC4, &csCtrl_crazy_4_pop_A_45_tbl },
    { (NLpoint3 *) 0xC339FC8, (int *) 0xC33AFA0, &csCtrl_crazy_4_pop_A_46_tbl },
    { (NLpoint3 *) 0xC33AFA4, (int *) 0xC33BF40, &csCtrl_crazy_4_pop_A_47_tbl },
    { (NLpoint3 *) 0xC33BF44, (int *) 0xC33CEE0, &csCtrl_crazy_4_pop_A_48_tbl },
    { (NLpoint3 *) 0xC33CEE4, (int *) 0xC33D478, &csCtrl_crazy_4_pop_B_01_tbl },
    { (NLpoint3 *) 0xC33D47C, (int *) 0xC33DA28, &csCtrl_crazy_4_pop_B_02_tbl },
    { (NLpoint3 *) 0xC33DA2C, (int *) 0xC33DFFC, &csCtrl_crazy_4_pop_B_03_tbl },
    { (NLpoint3 *) 0xC33E000, (int *) 0xC33E5E8, &csCtrl_crazy_4_pop_B_04_tbl },
    { (NLpoint3 *) 0xC33E5EC, (int *) 0xC33EB80, &csCtrl_crazy_4_pop_B_05_tbl },
    { (NLpoint3 *) 0xC33EB84, (int *) 0xC33F130, &csCtrl_crazy_4_pop_B_06_tbl },
    { (NLpoint3 *) 0xC33F134, (int *) 0xC33F6F8, &csCtrl_crazy_4_pop_B_07_tbl },
    { (NLpoint3 *) 0xC33F6FC, (int *) 0xC33FCD8, &csCtrl_crazy_4_pop_B_08_tbl },
    { (NLpoint3 *) 0xC33FCDC, (int *) 0xC340060, &csCtrl_crazy_4_pop_B_09_tbl },
    { (NLpoint3 *) 0xC340064, (int *) 0xC3403E8, &csCtrl_crazy_4_pop_B_10_tbl },
    { (NLpoint3 *) 0xC3403EC, (int *) 0xC340770, &csCtrl_crazy_4_pop_B_11_tbl },
    { (NLpoint3 *) 0xC340774, (int *) 0xC340AF8, &csCtrl_crazy_4_pop_B_12_tbl },
    { (NLpoint3 *) 0xC340AFC, (int *) 0xC340FF4, &csCtrl_crazy_4_pop_B_13_tbl },
    { (NLpoint3 *) 0xC340FF8, (int *) 0xC3414F0, &csCtrl_crazy_4_pop_B_14_tbl },
    { (NLpoint3 *) 0xC3414F4, (int *) 0xC3419EC, &csCtrl_crazy_4_pop_B_15_tbl },
    { (NLpoint3 *) 0xC3419F0, (int *) 0xC341EE8, &csCtrl_crazy_4_pop_B_16_tbl },
    { (NLpoint3 *) 0xC341EEC, (int *) 0xC342108, &csCtrl_crazy_4_pop_B_17_tbl },
    { (NLpoint3 *) 0xC34210C, (int *) 0xC342328, &csCtrl_crazy_4_pop_B_18_tbl },
    { (NLpoint3 *) 0xC34232C, (int *) 0xC342548, &csCtrl_crazy_4_pop_B_19_tbl },
    { (NLpoint3 *) 0xC34254C, (int *) 0xC342768, &csCtrl_crazy_4_pop_B_20_tbl },
    { (NLpoint3 *) 0xC34276C, (int *) 0xC342BF8, &csCtrl_crazy_4_pop_B_21_tbl },
    { (NLpoint3 *) 0xC342BFC, (int *) 0xC3430A0, &csCtrl_crazy_4_pop_B_22_tbl },
    { (NLpoint3 *) 0xC3430A4, (int *) 0xC343554, &csCtrl_crazy_4_pop_B_23_tbl },
    { (NLpoint3 *) 0xC343558, (int *) 0xC343A14, &csCtrl_crazy_4_pop_B_24_tbl },
    { (NLpoint3 *) 0xC343A18, (int *) 0xC343D9C, &csCtrl_crazy_4_pop_B_25_tbl },
    { (NLpoint3 *) 0xC343DA0, (int *) 0xC344124, &csCtrl_crazy_4_pop_B_26_tbl },
    { (NLpoint3 *) 0xC344128, (int *) 0xC3444AC, &csCtrl_crazy_4_pop_B_27_tbl },
    { (NLpoint3 *) 0xC3444B0, (int *) 0xC344834, &csCtrl_crazy_4_pop_B_28_tbl },
    { (NLpoint3 *) 0xC344838, (int *) 0xC344A24, &csCtrl_crazy_4_pop_B_29_tbl },
    { (NLpoint3 *) 0xC344A28, (int *) 0xC344C14, &csCtrl_crazy_4_pop_B_30_tbl },
    { (NLpoint3 *) 0xC344C18, (int *) 0xC344E04, &csCtrl_crazy_4_pop_B_31_tbl },
    { (NLpoint3 *) 0xC344E08, (int *) 0xC344FF4, &csCtrl_crazy_4_pop_B_32_tbl },
    { (NLpoint3 *) 0xC344FF8, (int *) 0xC3451E4, &csCtrl_crazy_4_pop_B_33_tbl },
    { (NLpoint3 *) 0xC3451E8, (int *) 0xC3453D4, &csCtrl_crazy_4_pop_B_34_tbl },
    { (NLpoint3 *) 0xC3453D8, (int *) 0xC3455C4, &csCtrl_crazy_4_pop_B_35_tbl },
    { (NLpoint3 *) 0xC3455C8, (int *) 0xC3457B4, &csCtrl_crazy_4_pop_B_36_tbl },
    { (NLpoint3 *) 0xC3457B8, (int *) 0xC3459A4, &csCtrl_crazy_4_pop_B_37_tbl },
    { (NLpoint3 *) 0xC3459A8, (int *) 0xC345B94, &csCtrl_crazy_4_pop_B_38_tbl },
    { (NLpoint3 *) 0xC345B98, (int *) 0xC345D84, &csCtrl_crazy_4_pop_B_39_tbl },
    { (NLpoint3 *) 0xC345D88, (int *) 0xC345F74, &csCtrl_crazy_4_pop_B_40_tbl },
    { (NLpoint3 *) 0xC345F78, (int *) 0xC346164, &csCtrl_crazy_4_pop_B_41_tbl },
    { (NLpoint3 *) 0xC346168, (int *) 0xC346354, &csCtrl_crazy_4_pop_B_42_tbl },
    { (NLpoint3 *) 0xC346358, (int *) 0xC346544, &csCtrl_crazy_4_pop_B_43_tbl },
    { (NLpoint3 *) 0xC346548, (int *) 0xC346734, &csCtrl_crazy_4_pop_B_44_tbl },
    { (NLpoint3 *) 0xC346738, (int *) 0xC346870, &csCtrl_crazy_4_pop_C_01_tbl },
    { (NLpoint3 *) 0xC346874, (int *) 0xC3469B8, &csCtrl_crazy_4_pop_C_02_tbl },
    { (NLpoint3 *) 0xC3469BC, (int *) 0xC346B00, &csCtrl_crazy_4_pop_C_03_tbl },
    { (NLpoint3 *) 0xC346B04, (int *) 0xC346C54, &csCtrl_crazy_4_pop_C_04_tbl },
    { (NLpoint3 *) 0xC346C58, (int *) 0xC346DA8, &csCtrl_crazy_4_pop_C_05_tbl },
    { (NLpoint3 *) 0xC346DAC, (int *) 0xC346F08, &csCtrl_crazy_4_pop_C_06_tbl },
    { (NLpoint3 *) 0xC346F0C, (int *) 0xC3472A8, &csCtrl_crazy_4_pop_C_07_tbl },
    { (NLpoint3 *) 0xC3472AC, (int *) 0xC347660, &csCtrl_crazy_4_pop_C_08_tbl },
    { (NLpoint3 *) 0xC347664, (int *) 0xC347A30, &csCtrl_crazy_4_pop_C_09_tbl },
    { (NLpoint3 *) 0xC347A34, (int *) 0xC347E24, &csCtrl_crazy_4_pop_C_10_tbl },
    { (NLpoint3 *) 0xC347E28, (int *) 0xC348230, &csCtrl_crazy_4_pop_C_11_tbl },
    { (NLpoint3 *) 0xC348234, (int *) 0xC348654, &csCtrl_crazy_4_pop_C_12_tbl },
    { (NLpoint3 *) 0xC348658, (int *) 0xC3489F4, &csCtrl_crazy_4_pop_C_13_tbl },
    { (NLpoint3 *) 0xC3489F8, (int *) 0xC348DAC, &csCtrl_crazy_4_pop_C_14_tbl },
    { (NLpoint3 *) 0xC348DB0, (int *) 0xC34917C, &csCtrl_crazy_4_pop_C_15_tbl },
    { (NLpoint3 *) 0xC349180, (int *) 0xC349570, &csCtrl_crazy_4_pop_C_16_tbl },
    { (NLpoint3 *) 0xC349574, (int *) 0xC34997C, &csCtrl_crazy_4_pop_C_17_tbl },
    { (NLpoint3 *) 0xC349980, (int *) 0xC349DA0, &csCtrl_crazy_4_pop_C_18_tbl },
    { (NLpoint3 *) 0xC349DA4, (int *) 0xC349EC4, &csCtrl_crazy_4_pop_C_19_tbl },
    { (NLpoint3 *) 0xC349EC8, (int *) 0xC349FE8, &csCtrl_crazy_4_pop_C_20_tbl },
    { (NLpoint3 *) 0xC349FEC, (int *) 0xC34A118, &csCtrl_crazy_4_pop_C_21_tbl },
    { (NLpoint3 *) 0xC34A11C, (int *) 0xC34A248, &csCtrl_crazy_4_pop_C_22_tbl },
    { (NLpoint3 *) 0xC34A24C, (int *) 0xC34A384, &csCtrl_crazy_4_pop_C_23_tbl },
    { (NLpoint3 *) 0xC34A388, (int *) 0xC34A4C0, &csCtrl_crazy_4_pop_C_24_tbl },
    { (NLpoint3 *) 0xC34A4C4, (int *) 0xC34A5FC, &csCtrl_crazy_4_pop_C_25_tbl },
    { (NLpoint3 *) 0xC34A600, (int *) 0xC34A744, &csCtrl_crazy_4_pop_C_26_tbl },
    { (NLpoint3 *) 0xC34A748, (int *) 0xC34A88C, &csCtrl_crazy_4_pop_C_27_tbl },
    { (NLpoint3 *) 0xC34A890, (int *) 0xC34A9E0, &csCtrl_crazy_4_pop_C_28_tbl },
    { (NLpoint3 *) 0xC34A9E4, (int *) 0xC34AB34, &csCtrl_crazy_4_pop_C_29_tbl },
    { (NLpoint3 *) 0xC34AB38, (int *) 0xC34AC94, &csCtrl_crazy_4_pop_C_30_tbl },
    { (NLpoint3 *) 0xC34AC98, (int *) 0xC34B028, &csCtrl_crazy_4_pop_C_31_tbl },
    { (NLpoint3 *) 0xC34B02C, (int *) 0xC34B3D4, &csCtrl_crazy_4_pop_C_32_tbl },
    { (NLpoint3 *) 0xC34B3D8, (int *) 0xC34B7A4, &csCtrl_crazy_4_pop_C_33_tbl },
    { (NLpoint3 *) 0xC34B7A8, (int *) 0xC34BB8C, &csCtrl_crazy_4_pop_C_34_tbl },
    { (NLpoint3 *) 0xC34BB90, (int *) 0xC34BF8C, &csCtrl_crazy_4_pop_C_35_tbl },
    { (NLpoint3 *) 0xC34BF90, (int *) 0xC34C3B0, &csCtrl_crazy_4_pop_C_36_tbl },
    { (NLpoint3 *) 0xC34C3B4, (int *) 0xC34C750, &csCtrl_crazy_4_pop_C_37_tbl },
    { (NLpoint3 *) 0xC34C754, (int *) 0xC34CB08, &csCtrl_crazy_4_pop_C_38_tbl },
    { (NLpoint3 *) 0xC34CB0C, (int *) 0xC34CED8, &csCtrl_crazy_4_pop_C_39_tbl },
    { (NLpoint3 *) 0xC34CEDC, (int *) 0xC34D2C0, &csCtrl_crazy_4_pop_C_40_tbl },
    { (NLpoint3 *) 0xC34D2C4, (int *) 0xC34D6C0, &csCtrl_crazy_4_pop_C_41_tbl },
    { (NLpoint3 *) 0xC34D6C4, (int *) 0xC34DAE4, &csCtrl_crazy_4_pop_C_42_tbl },
    { (NLpoint3 *) 0xC34DAE8, (int *) 0xC34DC38, &csCtrl_crazy_4_pop_C_43_tbl },
    { (NLpoint3 *) 0xC34DC3C, (int *) 0xC34DD8C, &csCtrl_crazy_4_pop_C_44_tbl },
    { (NLpoint3 *) 0xC34DD90, (int *) 0xC34DEEC, &csCtrl_crazy_4_pop_C_45_tbl },
    { (NLpoint3 *) 0xC34DEF0, (int *) 0xC34E04C, &csCtrl_crazy_4_pop_C_46_tbl },
    { (NLpoint3 *) 0xC34E050, (int *) 0xC34E1B8, &csCtrl_crazy_4_pop_C_47_tbl },
    { (NLpoint3 *) 0xC34E1BC, (int *) 0xC34E324, &csCtrl_crazy_4_pop_C_48_tbl },
    { (NLpoint3 *) 0xC34E328, (int *) 0xC34E4B4, &csCtrl_crazy_4_pop_C_49_tbl },
    { (NLpoint3 *) 0xC34E4B8, (int *) 0xC34E644, &csCtrl_crazy_4_pop_C_50_tbl },
    { (NLpoint3 *) 0xC34E648, (int *) 0xC34E7D4, &csCtrl_crazy_4_pop_C_51_tbl },
    { (NLpoint3 *) 0xC34E7D8, (int *) 0xC34E964, &csCtrl_crazy_4_pop_C_52_tbl },
    { (NLpoint3 *) 0xC34E968, (int *) 0xC34EAF4, &csCtrl_crazy_4_pop_C_53_tbl },
    { (NLpoint3 *) 0xC34EAF8, (int *) 0xC34EC84, &csCtrl_crazy_4_pop_C_54_tbl },
    { (NLpoint3 *) 0xC34EC88, (int *) 0xC34EE14, &csCtrl_crazy_4_pop_C_55_tbl },
    { (NLpoint3 *) 0xC34EE18, (int *) 0xC34EFA4, &csCtrl_crazy_4_pop_C_56_tbl },
    { (NLpoint3 *) 0xC34EFA8, (int *) 0xC34F134, &csCtrl_crazy_4_pop_C_57_tbl },
    { (NLpoint3 *) 0xC34F138, (int *) 0xC34F2C4, &csCtrl_crazy_4_pop_C_58_tbl },
    { (NLpoint3 *) 0xC34F2C8, (int *) 0xC34F454, &csCtrl_crazy_4_pop_C_59_tbl },
    { (NLpoint3 *) 0xC34F458, (int *) 0xC34F5E4, &csCtrl_crazy_4_pop_C_60_tbl },
    { (NLpoint3 *) 0xC34F5E8, (int *) 0xC34F774, &csCtrl_crazy_4_pop_C_61_tbl },
    { (NLpoint3 *) 0xC34F778, (int *) 0xC34F904, &csCtrl_crazy_4_pop_C_62_tbl },
    { (NLpoint3 *) 0xC34F908, (int *) 0xC34FA94, &csCtrl_crazy_4_pop_C_63_tbl },
    { (NLpoint3 *) 0xC34FA98, (int *) 0xC34FC24, &csCtrl_crazy_4_pop_C_64_tbl },
    { (NLpoint3 *) 0xC34FC28, (int *) 0xC34FD54, &csCtrl_crazy_4_pop_C_65_tbl },
    { (NLpoint3 *) 0xC34FD58, (int *) 0xC34FE84, &csCtrl_crazy_4_pop_C_66_tbl },
    { (NLpoint3 *) 0xC34FE88, (int *) 0xC34FFB4, &csCtrl_crazy_4_pop_C_67_tbl },
    { (NLpoint3 *) 0xC34FFB8, (int *) 0xC3500E4, &csCtrl_crazy_4_pop_C_68_tbl },
    { (NLpoint3 *) 0xC3500E8, (int *) 0xC350214, &csCtrl_crazy_4_pop_C_69_tbl },
    { (NLpoint3 *) 0xC350218, (int *) 0xC350344, &csCtrl_crazy_4_pop_C_70_tbl },
    { (NLpoint3 *) 0xC350348, (int *) 0xC350474, &csCtrl_crazy_4_pop_C_71_tbl },
    { (NLpoint3 *) 0xC350478, (int *) 0xC3505A4, &csCtrl_crazy_4_pop_C_72_tbl },
    { (NLpoint3 *) 0xC3505A8, (int *) 0xC3506D4, &csCtrl_crazy_4_pop_C_73_tbl },
    { (NLpoint3 *) 0xC3506D8, (int *) 0xC350804, &csCtrl_crazy_4_pop_C_74_tbl },
    { (NLpoint3 *) 0xC350808, (int *) 0xC350934, &csCtrl_crazy_4_pop_C_75_tbl },
    { (NLpoint3 *) 0xC350938, (int *) 0xC350A64, &csCtrl_crazy_4_pop_C_76_tbl },
    { (NLpoint3 *) 0xC350A68, (int *) 0xC350B94, &csCtrl_crazy_4_pop_C_77_tbl },
    { (NLpoint3 *) 0xC350B98, (int *) 0xC350CC4, &csCtrl_crazy_4_pop_C_78_tbl },
    { (NLpoint3 *) 0xC350CC8, (int *) 0xC350DF4, &csCtrl_crazy_4_pop_C_79_tbl },
    { (NLpoint3 *) 0xC350DF8, (int *) 0xC350F24, &csCtrl_crazy_4_pop_C_80_tbl },
    { (NLpoint3 *) 0xC350F28, (int *) 0xC351060, &csCtrl_crazy_4_pop_D_01_tbl },
    { (NLpoint3 *) 0xC351064, (int *) 0xC3511A8, &csCtrl_crazy_4_pop_D_02_tbl },
    { (NLpoint3 *) 0xC3511AC, (int *) 0xC3512FC, &csCtrl_crazy_4_pop_D_03_tbl },
    { (NLpoint3 *) 0xC351300, (int *) 0xC351450, &csCtrl_crazy_4_pop_D_04_tbl },
    { (NLpoint3 *) 0xC351454, (int *) 0xC351790, &csCtrl_crazy_4_pop_D_05_tbl },
    { (NLpoint3 *) 0xC351794, (int *) 0xC351AF4, &csCtrl_crazy_4_pop_D_06_tbl },
    { (NLpoint3 *) 0xC351AF8, (int *) 0xC351E70, &csCtrl_crazy_4_pop_D_07_tbl },
    { (NLpoint3 *) 0xC351E74, (int *) 0xC352204, &csCtrl_crazy_4_pop_D_08_tbl },
    { (NLpoint3 *) 0xC352208, (int *) 0xC352364, &csCtrl_crazy_4_pop_D_09_tbl },
    { (NLpoint3 *) 0xC352368, (int *) 0xC3524C4, &csCtrl_crazy_4_pop_D_10_tbl },
    { (NLpoint3 *) 0xC3524C8, (int *) 0xC352624, &csCtrl_crazy_4_pop_D_11_tbl },
    { (NLpoint3 *) 0xC352628, (int *) 0xC352784, &csCtrl_crazy_4_pop_D_12_tbl },
    { (NLpoint3 *) 0xC352788, (int *) 0xC3528E4, &csCtrl_crazy_4_pop_D_13_tbl },
    { (NLpoint3 *) 0xC3528E8, (int *) 0xC352A44, &csCtrl_crazy_4_pop_D_14_tbl },
    { (NLpoint3 *) 0xC352A48, (int *) 0xC352BA4, &csCtrl_crazy_4_pop_D_15_tbl },
    { (NLpoint3 *) 0xC352BA8, (int *) 0xC352D04, &csCtrl_crazy_4_pop_D_16_tbl },
    { (NLpoint3 *) 0xC352D08, (int *) 0xC353050, &csCtrl_crazy_4_pop_D_17_tbl },
    { (NLpoint3 *) 0xC353054, (int *) 0xC3533B4, &csCtrl_crazy_4_pop_D_18_tbl },
    { (NLpoint3 *) 0xC3533B8, (int *) 0xC353730, &csCtrl_crazy_4_pop_D_19_tbl },
    { (NLpoint3 *) 0xC353734, (int *) 0xC353AC4, &csCtrl_crazy_4_pop_D_20_tbl },
    { (NLpoint3 *) 0xC353AC8, (int *) 0xC353BF4, &csCtrl_crazy_4_pop_D_21_tbl },
    { (NLpoint3 *) 0xC353BF8, (int *) 0xC353D30, &csCtrl_crazy_4_pop_D_22_tbl },
    { (NLpoint3 *) 0xC353D34, (int *) 0xC353E78, &csCtrl_crazy_4_pop_D_23_tbl },
    { (NLpoint3 *) 0xC353E7C, (int *) 0xC353FC0, &csCtrl_crazy_4_pop_D_24_tbl },
    { (NLpoint3 *) 0xC353FC4, (int *) 0xC354120, &csCtrl_crazy_4_pop_D_25_tbl },
    { (NLpoint3 *) 0xC354124, (int *) 0xC354280, &csCtrl_crazy_4_pop_D_26_tbl },
    { (NLpoint3 *) 0xC354284, (int *) 0xC3543E0, &csCtrl_crazy_4_pop_D_27_tbl },
    { (NLpoint3 *) 0xC3543E4, (int *) 0xC354540, &csCtrl_crazy_4_pop_D_28_tbl },
    { (NLpoint3 *) 0xC354544, (int *) 0xC3546A0, &csCtrl_crazy_4_pop_D_29_tbl },
    { (NLpoint3 *) 0xC3546A4, (int *) 0xC354800, &csCtrl_crazy_4_pop_D_30_tbl },
    { (NLpoint3 *) 0xC354804, (int *) 0xC354960, &csCtrl_crazy_4_pop_D_31_tbl },
    { (NLpoint3 *) 0xC354964, (int *) 0xC354AC0, &csCtrl_crazy_4_pop_D_32_tbl },
    { (NLpoint3 *) 0xC354AC4, (int *) 0xC354C20, &csCtrl_crazy_4_pop_D_33_tbl },
    { (NLpoint3 *) 0xC354C24, (int *) 0xC354D80, &csCtrl_crazy_4_pop_D_34_tbl },
    { (NLpoint3 *) 0xC354D84, (int *) 0xC354EE0, &csCtrl_crazy_4_pop_D_35_tbl },
    { (NLpoint3 *) 0xC354EE4, (int *) 0xC355040, &csCtrl_crazy_4_pop_D_36_tbl },
    { (NLpoint3 *) 0xC355044, (int *) 0xC3551A0, &csCtrl_crazy_4_pop_D_37_tbl },
    { (NLpoint3 *) 0xC3551A4, (int *) 0xC355300, &csCtrl_crazy_4_pop_D_38_tbl },
    { (NLpoint3 *) 0xC355304, (int *) 0xC355460, &csCtrl_crazy_4_pop_D_39_tbl },
    { (NLpoint3 *) 0xC355464, (int *) 0xC3555C0, &csCtrl_crazy_4_pop_D_40_tbl },
    { (NLpoint3 *) 0xC3555C4, (int *) 0xC355ABC, &csCtrl_crazy_4_pop_E_01_tbl },
    { (NLpoint3 *) 0xC355AC0, (int *) 0xC355FB8, &csCtrl_crazy_4_pop_E_02_tbl },
    { (NLpoint3 *) 0xC355FBC, (int *) 0xC3564B4, &csCtrl_crazy_4_pop_E_03_tbl },
    { (NLpoint3 *) 0xC3564B8, (int *) 0xC3569B0, &csCtrl_crazy_4_pop_E_04_tbl },
    { (NLpoint3 *) 0xC3569B4, (int *) 0xC356F48, &csCtrl_crazy_4_pop_F_01_tbl },
    { (NLpoint3 *) 0xC356F4C, (int *) 0xC3574F8, &csCtrl_crazy_4_pop_F_02_tbl },
    { (NLpoint3 *) 0xC3574FC, (int *) 0xC357ACC, &csCtrl_crazy_4_pop_F_03_tbl },
    { (NLpoint3 *) 0xC357AD0, (int *) 0xC3580B8, &csCtrl_crazy_4_pop_F_04_tbl },
    { (NLpoint3 *) 0xC3580BC, (int *) 0xC358650, &csCtrl_crazy_4_pop_F_05_tbl },
    { (NLpoint3 *) 0xC358654, (int *) 0xC358C00, &csCtrl_crazy_4_pop_F_06_tbl },
    { (NLpoint3 *) 0xC358C04, (int *) 0xC3591D4, &csCtrl_crazy_4_pop_F_07_tbl },
    { (NLpoint3 *) 0xC3591D8, (int *) 0xC3597C0, &csCtrl_crazy_4_pop_F_08_tbl },
    { (NLpoint3 *) 0xC3597C4, (int *) 0xC359D58, &csCtrl_crazy_4_pop_F_09_tbl },
    { (NLpoint3 *) 0xC359D5C, (int *) 0xC35A308, &csCtrl_crazy_4_pop_F_10_tbl },
    { (NLpoint3 *) 0xC35A30C, (int *) 0xC35A8D0, &csCtrl_crazy_4_pop_F_11_tbl },
    { (NLpoint3 *) 0xC35A8D4, (int *) 0xC35AEB0, &csCtrl_crazy_4_pop_F_12_tbl },
    { (NLpoint3 *) 0xC35AEB4, (int *) 0xC35B448, &csCtrl_crazy_4_pop_F_13_tbl },
    { (NLpoint3 *) 0xC35B44C, (int *) 0xC35B9F8, &csCtrl_crazy_4_pop_F_14_tbl },
    { (NLpoint3 *) 0xC35B9FC, (int *) 0xC35BFC0, &csCtrl_crazy_4_pop_F_15_tbl },
    { (NLpoint3 *) 0xC35BFC4, (int *) 0xC35C5A0, &csCtrl_crazy_4_pop_F_16_tbl },
    { (NLpoint3 *) 0xC35C5A4, (int *) 0xC35C784, &csCtrl_crazy_4_pop_F_17_tbl },
    { (NLpoint3 *) 0xC35C788, (int *) 0xC35C968, &csCtrl_crazy_4_pop_F_18_tbl },
    { (NLpoint3 *) 0xC35C96C, (int *) 0xC35CB4C, &csCtrl_crazy_4_pop_F_19_tbl },
    { (NLpoint3 *) 0xC35CB50, (int *) 0xC35CD30, &csCtrl_crazy_4_pop_F_20_tbl },
    { (NLpoint3 *) 0xC35CD34, (int *) 0xC35CF14, &csCtrl_crazy_4_pop_F_21_tbl },
    { (NLpoint3 *) 0xC35CF18, (int *) 0xC35D0F8, &csCtrl_crazy_4_pop_F_22_tbl },
    { (NLpoint3 *) 0xC35D0FC, (int *) 0xC35D2DC, &csCtrl_crazy_4_pop_F_23_tbl },
    { (NLpoint3 *) 0xC35D2E0, (int *) 0xC35D4C0, &csCtrl_crazy_4_pop_F_24_tbl },
    { (NLpoint3 *) 0xC35D4C4, (int *) 0xC35EDE4, &csCtrl_crazy_4_pop_G_01_tbl },
    { (NLpoint3 *) 0xC35EDE8, (int *) 0xC360690, &csCtrl_crazy_4_pop_G_02_tbl },
    { (NLpoint3 *) 0xC360694, (int *) 0xC361E58, &csCtrl_crazy_4_pop_G_03_tbl },
    { (NLpoint3 *) 0xC361E5C, (int *) 0xC3635B4, &csCtrl_crazy_4_pop_G_04_tbl },
    { (NLpoint3 *) 0xC3635B8, (int *) 0xC3638D0, &csCtrl_crazy_4_pop_H_01_tbl },
    { (NLpoint3 *) 0xC3638D4, (int *) 0xC363BEC, &csCtrl_crazy_4_pop_H_02_tbl },
    { (NLpoint3 *) 0xC363BF0, (int *) 0xC363F14, &csCtrl_crazy_4_pop_H_03_tbl },
    { (NLpoint3 *) 0xC363F18, (int *) 0xC36423C, &csCtrl_crazy_4_pop_H_04_tbl },
    { (NLpoint3 *) 0xC364240, (int *) 0xC364450, &csCtrl_crazy_4_pop_H_05_tbl },
    { (NLpoint3 *) 0xC364454, (int *) 0xC364688, &csCtrl_crazy_4_pop_H_06_tbl },
    { (NLpoint3 *) 0xC36468C, (int *) 0xC3648F0, &csCtrl_crazy_4_pop_H_07_tbl },
    { (NLpoint3 *) 0xC3648F4, (int *) 0xC364B70, &csCtrl_crazy_4_pop_H_08_tbl },
    { (NLpoint3 *) 0xC364B74, (int *) 0xC364DF0, &csCtrl_crazy_4_pop_H_09_tbl },
    { (NLpoint3 *) 0xC364DF4, (int *) 0xC365010, &csCtrl_crazy_4_pop_H_10_tbl },
    { (NLpoint3 *) 0xC365014, (int *) 0xC365710, &csCtrl_crazy_4_pop_I_01_tbl },
    { (NLpoint3 *) 0xC365714, (int *) 0xC365DF8, &csCtrl_crazy_4_pop_I_02_tbl },
    { (NLpoint3 *) 0xC365DFC, (int *) 0xC3664D4, &csCtrl_crazy_4_pop_I_03_tbl },
    { (NLpoint3 *) 0xC3664D8, (int *) 0xC366BB0, &csCtrl_crazy_4_pop_I_04_tbl },
    { (NLpoint3 *) 0xC366BB4, (int *) 0xC3673A0, &csCtrl_crazy_4_pop_J_01_tbl },
    { (NLpoint3 *) 0xC3673A4, (int *) 0xC367B90, &csCtrl_crazy_4_pop_J_02_tbl },
    { (NLpoint3 *) 0xC367B94, (int *) 0xC368380, &csCtrl_crazy_4_pop_J_03_tbl },
    { (NLpoint3 *) 0xC368384, (int *) 0xC368B70, &csCtrl_crazy_4_pop_J_04_tbl },
    { (NLpoint3 *) 0xC368B74, (int *) 0xC369690, &csCtrl_crazy_4_pop_K_01_tbl },
    { (NLpoint3 *) 0xC369694, (int *) 0xC36A1B0, &csCtrl_crazy_4_pop_K_02_tbl },
    { (NLpoint3 *) 0xC36A1B4, (int *) 0xC36ACD0, &csCtrl_crazy_4_pop_K_03_tbl },
    { (NLpoint3 *) 0xC36ACD4, (int *) 0xC36B7F0, &csCtrl_crazy_4_pop_K_04_tbl },
    { (NLpoint3 *) 0xC36B7F4, (int *) 0xC36BD40, &csCtrl_crazy_4_pop_L_01_tbl },
    { (NLpoint3 *) 0xC36BD44, (int *) 0xC36C290, &csCtrl_crazy_4_pop_L_02_tbl },
    { (NLpoint3 *) 0xC36C294, (int *) 0xC36C834, &csCtrl_crazy_4_pop_L_03_tbl },
    { (NLpoint3 *) 0xC36C838, (int *) 0xC36CDD8, &csCtrl_crazy_4_pop_L_04_tbl },
    { (NLpoint3 *) 0xC36CDDC, (int *) 0xC36E078, &csCtrl_crazy_4_pop_M_01_tbl },
    { (NLpoint3 *) 0xC36E07C, (int *) 0xC36F330, &csCtrl_crazy_4_pop_M_02_tbl },
    { (NLpoint3 *) 0xC36F334, (int *) 0xC370600, &csCtrl_crazy_4_pop_M_03_tbl },
    { (NLpoint3 *) 0xC370604, (int *) 0xC3718E8, &csCtrl_crazy_4_pop_M_04_tbl },
    { (NLpoint3 *) 0xC3718EC, (int *) 0xC371DD8, &csCtrl_crazy_4_pop_N_01_tbl },
    { (NLpoint3 *) 0xC371DDC, (int *) 0xC372220, &csCtrl_crazy_4_pop_N_02_tbl },
    { (NLpoint3 *) 0xC372224, (int *) 0xC372608, &csCtrl_crazy_4_pop_N_03_tbl },
    { (NLpoint3 *) 0xC37260C, (int *) 0xC3729C0, &csCtrl_crazy_4_pop_N_04_tbl },
    { (NLpoint3 *) 0xC3729C4, (int *) 0xC373264, &csCtrl_crazy_4_pop_O_01_tbl },
    { (NLpoint3 *) 0xC373268, (int *) 0xC373AF0, &csCtrl_crazy_4_pop_O_02_tbl },
    { (NLpoint3 *) 0xC373AF4, (int *) 0xC374364, &csCtrl_crazy_4_pop_O_03_tbl },
    { (NLpoint3 *) 0xC374368, (int *) 0xC374BC0, &csCtrl_crazy_4_pop_O_04_tbl },
    { (NLpoint3 *) 0xC374BC4, (int *) 0xC374F0C, &csCtrl_crazy_4_park_01_tbl },
    { (NLpoint3 *) 0xC374F10, (int *) 0xC374FC4, &csCtrl_crazy_4_park_02_tbl },
    { (NLpoint3 *) 0xC374FC8, (int *) 0xC375148, &csCtrl_crazy_4_park_03_tbl },
    { (NLpoint3 *) 0xC37514C, (int *) 0xC3752F0, &csCtrl_crazy_4_park_04_tbl },
    { (NLpoint3 *) 0xC3752F4, (int *) 0xC375414, &csCtrl_crazy_4_park_05_tbl },
    { (NLpoint3 *) 0xC375418, (int *) 0xC376258, &csCtrl_crazy_4_cable_01_tbl },
    { (NLpoint3 *) 0xC37625C, (int *) 0xC3770A8, &csCtrl_crazy_4_cable_02_tbl }
};
const COURSE_TABLE CourseTable_DC[] = {
    { (NLpoint3 *) 0xC328000, (int *) 0xC328A2C, &csCtrl_crazy_DC_base_tbl },
    { (NLpoint3 *) 0xC328A30, (int *) 0xC328C94, &csCtrl_crazy_DC_pop_A_01_tbl },
    { (NLpoint3 *) 0xC328C98, (int *) 0xC32913C, &csCtrl_crazy_DC_pop_A_02_tbl },
    { (NLpoint3 *) 0xC329140, (int *) 0xC329A40, &csCtrl_crazy_DC_pop_A_03_tbl },
    { (NLpoint3 *) 0xC329A44, (int *) 0xC32A080, &csCtrl_crazy_DC_pop_A_04_tbl },
    { (NLpoint3 *) 0xC32A084, (int *) 0xC32A474, &csCtrl_crazy_DC_pop_A_05_tbl },
    { (NLpoint3 *) 0xC32A478, (int *) 0xC32AE74, &csCtrl_crazy_DC_pop_A_06_tbl },
    { (NLpoint3 *) 0xC32AE78, (int *) 0xC32B490, &csCtrl_crazy_DC_pop_A_07_tbl },
    { (NLpoint3 *) 0xC32B494, (int *) 0xC32B5C0, &csCtrl_crazy_DC_pop_A_08_tbl },
    { (NLpoint3 *) 0xC32B5C4, (int *) 0xC32B828, &csCtrl_crazy_DC_pop_A_09_tbl },
    { (NLpoint3 *) 0xC32B82C, (int *) 0xC32BAA8, &csCtrl_crazy_DC_pop_A_10_tbl },
    { (NLpoint3 *) 0xC32BAAC, (int *) 0xC32BD88, &csCtrl_crazy_DC_pop_A_11_tbl },
    { (NLpoint3 *) 0xC32BD8C, (int *) 0xC32C0F8, &csCtrl_crazy_DC_pop_A_12_tbl },
    { (NLpoint3 *) 0xC32C0FC, (int *) 0xC32C378, &csCtrl_crazy_DC_pop_A_13_tbl },
    { (NLpoint3 *) 0xC32C37C, (int *) 0xC32C6D0, &csCtrl_crazy_DC_pop_A_14_tbl },
    { (NLpoint3 *) 0xC32C6D4, (int *) 0xC32CC98, &csCtrl_crazy_DC_pop_A_15_tbl },
    { (NLpoint3 *) 0xC32CC9C, (int *) 0xC32D068, &csCtrl_crazy_DC_pop_A_16_tbl },
    { (NLpoint3 *) 0xC32D06C, (int *) 0xC32D240, &csCtrl_crazy_DC_pop_A_17_tbl },
    { (NLpoint3 *) 0xC32D244, (int *) 0xC32D370, &csCtrl_crazy_DC_pop_A_18_tbl },
    { (NLpoint3 *) 0xC32D374, (int *) 0xC32D6C8, &csCtrl_crazy_DC_pop_A_19_tbl },
    { (NLpoint3 *) 0xC32D6CC, (int *) 0xC32DD68, &csCtrl_crazy_DC_pop_A_20_tbl },
    { (NLpoint3 *) 0xC32DD6C, (int *) 0xC32E174, &csCtrl_crazy_DC_pop_A_21_tbl },
    { (NLpoint3 *) 0xC32E178, (int *) 0xC32E58C, &csCtrl_crazy_DC_pop_A_22_tbl },
    { (NLpoint3 *) 0xC32E590, (int *) 0xC32ECD4, &csCtrl_crazy_DC_pop_A_23_tbl },
    { (NLpoint3 *) 0xC32ECD8, (int *) 0xC32F44C, &csCtrl_crazy_DC_pop_A_24_tbl },
    { (NLpoint3 *) 0xC32F450, (int *) 0xC32F7D4, &csCtrl_crazy_DC_pop_A_25_tbl },
    { (NLpoint3 *) 0xC32F7D8, (int *) 0xC32FB44, &csCtrl_crazy_DC_pop_A_26_tbl },
    { (NLpoint3 *) 0xC32FB48, (int *) 0xC32FEE4, &csCtrl_crazy_DC_pop_A_27_tbl },
    { (NLpoint3 *) 0xC32FEE8, (int *) 0xC33041C, &csCtrl_crazy_DC_pop_A_28_tbl },
    { (NLpoint3 *) 0xC330420, (int *) 0xC330684, &csCtrl_crazy_DC_pop_A_29_tbl },
    { (NLpoint3 *) 0xC330688, (int *) 0xC330B50, &csCtrl_crazy_DC_pop_A_30_tbl },
    { (NLpoint3 *) 0xC330B54, (int *) 0xC331484, &csCtrl_crazy_DC_pop_A_31_tbl },
    { (NLpoint3 *) 0xC331488, (int *) 0xC331AD0, &csCtrl_crazy_DC_pop_A_32_tbl },
    { (NLpoint3 *) 0xC331AD4, (int *) 0xC331ED0, &csCtrl_crazy_DC_pop_A_33_tbl },
    { (NLpoint3 *) 0xC331ED4, (int *) 0xC3328E8, &csCtrl_crazy_DC_pop_A_34_tbl },
    { (NLpoint3 *) 0xC3328EC, (int *) 0xC332F04, &csCtrl_crazy_DC_pop_A_35_tbl },
    { (NLpoint3 *) 0xC332F08, (int *) 0xC333034, &csCtrl_crazy_DC_pop_A_36_tbl },
    { (NLpoint3 *) 0xC333038, (int *) 0xC333290, &csCtrl_crazy_DC_pop_A_37_tbl },
    { (NLpoint3 *) 0xC333294, (int *) 0xC333510, &csCtrl_crazy_DC_pop_A_38_tbl },
    { (NLpoint3 *) 0xC333514, (int *) 0xC3337F0, &csCtrl_crazy_DC_pop_A_39_tbl },
    { (NLpoint3 *) 0xC3337F4, (int *) 0xC333B78, &csCtrl_crazy_DC_pop_A_40_tbl },
    { (NLpoint3 *) 0xC333B7C, (int *) 0xC333DF8, &csCtrl_crazy_DC_pop_A_41_tbl },
    { (NLpoint3 *) 0xC333DFC, (int *) 0xC334168, &csCtrl_crazy_DC_pop_A_42_tbl },
    { (NLpoint3 *) 0xC33416C, (int *) 0xC334754, &csCtrl_crazy_DC_pop_A_43_tbl },
    { (NLpoint3 *) 0xC334758, (int *) 0xC334B30, &csCtrl_crazy_DC_pop_A_44_tbl },
    { (NLpoint3 *) 0xC334B34, (int *) 0xC334CF0, &csCtrl_crazy_DC_pop_A_45_tbl },
    { (NLpoint3 *) 0xC334CF4, (int *) 0xC334E20, &csCtrl_crazy_DC_pop_A_46_tbl },
    { (NLpoint3 *) 0xC334E24, (int *) 0xC335178, &csCtrl_crazy_DC_pop_A_47_tbl },
    { (NLpoint3 *) 0xC33517C, (int *) 0xC33580C, &csCtrl_crazy_DC_pop_A_48_tbl },
    { (NLpoint3 *) 0xC335810, (int *) 0xC335C30, &csCtrl_crazy_DC_pop_A_49_tbl },
    { (NLpoint3 *) 0xC335C34, (int *) 0xC336030, &csCtrl_crazy_DC_pop_A_50_tbl },
    { (NLpoint3 *) 0xC336034, (int *) 0xC336790, &csCtrl_crazy_DC_pop_A_51_tbl },
    { (NLpoint3 *) 0xC336794, (int *) 0xC336F14, &csCtrl_crazy_DC_pop_A_52_tbl },
    { (NLpoint3 *) 0xC336F18, (int *) 0xC33729C, &csCtrl_crazy_DC_pop_A_53_tbl },
    { (NLpoint3 *) 0xC3372A0, (int *) 0xC33760C, &csCtrl_crazy_DC_pop_A_54_tbl },
    { (NLpoint3 *) 0xC337610, (int *) 0xC3379AC, &csCtrl_crazy_DC_pop_A_55_tbl },
    { (NLpoint3 *) 0xC3379B0, (int *) 0xC337ED8, &csCtrl_crazy_DC_pop_A_56_tbl },
    { (NLpoint3 *) 0xC337EDC, (int *) 0xC338140, &csCtrl_crazy_DC_pop_A_57_tbl },
    { (NLpoint3 *) 0xC338144, (int *) 0xC338630, &csCtrl_crazy_DC_pop_A_58_tbl },
    { (NLpoint3 *) 0xC338634, (int *) 0xC338FD0, &csCtrl_crazy_DC_pop_A_59_tbl },
    { (NLpoint3 *) 0xC338FD4, (int *) 0xC339634, &csCtrl_crazy_DC_pop_A_60_tbl },
    { (NLpoint3 *) 0xC339638, (int *) 0xC339A40, &csCtrl_crazy_DC_pop_A_61_tbl },
    { (NLpoint3 *) 0xC339A44, (int *) 0xC33A488, &csCtrl_crazy_DC_pop_A_62_tbl },
    { (NLpoint3 *) 0xC33A48C, (int *) 0xC33AAA4, &csCtrl_crazy_DC_pop_A_63_tbl },
    { (NLpoint3 *) 0xC33AAA8, (int *) 0xC33ABD4, &csCtrl_crazy_DC_pop_A_64_tbl },
    { (NLpoint3 *) 0xC33ABD8, (int *) 0xC33AE30, &csCtrl_crazy_DC_pop_A_65_tbl },
    { (NLpoint3 *) 0xC33AE34, (int *) 0xC33B08C, &csCtrl_crazy_DC_pop_A_66_tbl },
    { (NLpoint3 *) 0xC33B090, (int *) 0xC33B36C, &csCtrl_crazy_DC_pop_A_67_tbl },
    { (NLpoint3 *) 0xC33B370, (int *) 0xC33B6F4, &csCtrl_crazy_DC_pop_A_68_tbl },
    { (NLpoint3 *) 0xC33B6F8, (int *) 0xC33B974, &csCtrl_crazy_DC_pop_A_69_tbl },
    { (NLpoint3 *) 0xC33B978, (int *) 0xC33BCF0, &csCtrl_crazy_DC_pop_A_70_tbl },
    { (NLpoint3 *) 0xC33BCF4, (int *) 0xC33C2F4, &csCtrl_crazy_DC_pop_A_71_tbl },
    { (NLpoint3 *) 0xC33C2F8, (int *) 0xC33C6C4, &csCtrl_crazy_DC_pop_A_72_tbl },
    { (NLpoint3 *) 0xC33C6C8, (int *) 0xC33C860, &csCtrl_crazy_DC_pop_A_73_tbl },
    { (NLpoint3 *) 0xC33C864, (int *) 0xC33C99C, &csCtrl_crazy_DC_pop_A_74_tbl },
    { (NLpoint3 *) 0xC33C9A0, (int *) 0xC33CCF4, &csCtrl_crazy_DC_pop_A_75_tbl },
    { (NLpoint3 *) 0xC33CCF8, (int *) 0xC33D364, &csCtrl_crazy_DC_pop_A_76_tbl },
    { (NLpoint3 *) 0xC33D368, (int *) 0xC33D7AC, &csCtrl_crazy_DC_pop_A_77_tbl },
    { (NLpoint3 *) 0xC33D7B0, (int *) 0xC33DBA0, &csCtrl_crazy_DC_pop_A_78_tbl },
    { (NLpoint3 *) 0xC33DBA4, (int *) 0xC33E300, &csCtrl_crazy_DC_pop_A_79_tbl },
    { (NLpoint3 *) 0xC33E304, (int *) 0xC33EA9C, &csCtrl_crazy_DC_pop_A_80_tbl },
    { (NLpoint3 *) 0xC33EAA0, (int *) 0xC33EE24, &csCtrl_crazy_DC_pop_A_81_tbl },
    { (NLpoint3 *) 0xC33EE28, (int *) 0xC33F1A0, &csCtrl_crazy_DC_pop_A_82_tbl },
    { (NLpoint3 *) 0xC33F1A4, (int *) 0xC33F54C, &csCtrl_crazy_DC_pop_A_83_tbl },
    { (NLpoint3 *) 0xC33F550, (int *) 0xC33FA78, &csCtrl_crazy_DC_pop_A_84_tbl },
    { (NLpoint3 *) 0xC33FA7C, (int *) 0xC33FCE0, &csCtrl_crazy_DC_pop_A_85_tbl },
    { (NLpoint3 *) 0xC33FCE4, (int *) 0xC3401E8, &csCtrl_crazy_DC_pop_A_86_tbl },
    { (NLpoint3 *) 0xC3401EC, (int *) 0xC340BAC, &csCtrl_crazy_DC_pop_A_87_tbl },
    { (NLpoint3 *) 0xC340BB0, (int *) 0xC34121C, &csCtrl_crazy_DC_pop_A_88_tbl },
    { (NLpoint3 *) 0xC341220, (int *) 0xC341634, &csCtrl_crazy_DC_pop_A_89_tbl },
    { (NLpoint3 *) 0xC341638, (int *) 0xC342094, &csCtrl_crazy_DC_pop_A_90_tbl },
    { (NLpoint3 *) 0xC342098, (int *) 0xC3426B0, &csCtrl_crazy_DC_pop_A_91_tbl },
    { (NLpoint3 *) 0xC3426B4, (int *) 0xC3427E0, &csCtrl_crazy_DC_pop_A_92_tbl },
    { (NLpoint3 *) 0xC3427E4, (int *) 0xC342A3C, &csCtrl_crazy_DC_pop_A_93_tbl },
    { (NLpoint3 *) 0xC342A40, (int *) 0xC342C8C, &csCtrl_crazy_DC_pop_A_94_tbl },
    { (NLpoint3 *) 0xC342C90, (int *) 0xC342F60, &csCtrl_crazy_DC_pop_A_95_tbl },
    { (NLpoint3 *) 0xC342F64, (int *) 0xC343300, &csCtrl_crazy_DC_pop_A_96_tbl },
    { (NLpoint3 *) 0xC343304, (int *) 0xC343574, &csCtrl_crazy_DC_pop_A_97_tbl },
    { (NLpoint3 *) 0xC343578, (int *) 0xC3438F0, &csCtrl_crazy_DC_pop_A_98_tbl },
    { (NLpoint3 *) 0xC3438F4, (int *) 0xC343EF4, &csCtrl_crazy_DC_pop_A_99_tbl },
    { (NLpoint3 *) 0xC343EF8, (int *) 0xC3442D0, &csCtrl_crazy_DC_pop_A_100_tbl },
    { (NLpoint3 *) 0xC3442D4, (int *) 0xC344460, &csCtrl_crazy_DC_pop_A_101_tbl },
    { (NLpoint3 *) 0xC344464, (int *) 0xC34459C, &csCtrl_crazy_DC_pop_A_102_tbl },
    { (NLpoint3 *) 0xC3445A0, (int *) 0xC3448F4, &csCtrl_crazy_DC_pop_A_103_tbl },
    { (NLpoint3 *) 0xC3448F8, (int *) 0xC344F4C, &csCtrl_crazy_DC_pop_A_104_tbl },
    { (NLpoint3 *) 0xC344F50, (int *) 0xC3453A0, &csCtrl_crazy_DC_pop_A_105_tbl },
    { (NLpoint3 *) 0xC3453A4, (int *) 0xC34577C, &csCtrl_crazy_DC_pop_A_106_tbl },
    { (NLpoint3 *) 0xC345780, (int *) 0xC345EDC, &csCtrl_crazy_DC_pop_A_107_tbl },
    { (NLpoint3 *) 0xC345EE0, (int *) 0xC346684, &csCtrl_crazy_DC_pop_A_108_tbl },
    { (NLpoint3 *) 0xC346688, (int *) 0xC346A0C, &csCtrl_crazy_DC_pop_A_109_tbl },
    { (NLpoint3 *) 0xC346A10, (int *) 0xC346D88, &csCtrl_crazy_DC_pop_A_110_tbl },
    { (NLpoint3 *) 0xC346D8C, (int *) 0xC347134, &csCtrl_crazy_DC_pop_A_111_tbl },
    { (NLpoint3 *) 0xC347138, (int *) 0xC347654, &csCtrl_crazy_DC_pop_A_112_tbl },
    { (NLpoint3 *) 0xC347658, (int *) 0xC347B98, &csCtrl_crazy_DC_pop_B_01_tbl },
    { (NLpoint3 *) 0xC347B9C, (int *) 0xC347C2C, &csCtrl_crazy_DC_pop_B_02_tbl },
    { (NLpoint3 *) 0xC347C30, (int *) 0xC348524, &csCtrl_crazy_DC_pop_B_03_tbl },
    { (NLpoint3 *) 0xC348528, (int *) 0xC3485DC, &csCtrl_crazy_DC_pop_B_04_tbl },
    { (NLpoint3 *) 0xC3485E0, (int *) 0xC3487A8, &csCtrl_crazy_DC_pop_B_05_tbl },
    { (NLpoint3 *) 0xC3487AC, (int *) 0xC348BC0, &csCtrl_crazy_DC_pop_B_06_tbl },
    { (NLpoint3 *) 0xC348BC4, (int *) 0xC34932C, &csCtrl_crazy_DC_pop_B_07_tbl },
    { (NLpoint3 *) 0xC349330, (int *) 0xC34939C, &csCtrl_crazy_DC_pop_B_08_tbl },
    { (NLpoint3 *) 0xC3493A0, (int *) 0xC3498BC, &csCtrl_crazy_DC_pop_B_09_tbl },
    { (NLpoint3 *) 0xC3498C0, (int *) 0xC349980, &csCtrl_crazy_DC_pop_B_10_tbl },
    { (NLpoint3 *) 0xC349984, (int *) 0xC349B34, &csCtrl_crazy_DC_pop_B_11_tbl },
    { (NLpoint3 *) 0xC349B38, (int *) 0xC34A210, &csCtrl_crazy_DC_pop_B_12_tbl },
    { (NLpoint3 *) 0xC34A214, (int *) 0xC34A7E4, &csCtrl_crazy_DC_pop_B_13_tbl },
    { (NLpoint3 *) 0xC34A7E8, (int *) 0xC34AEC0, &csCtrl_crazy_DC_pop_B_14_tbl },
    { (NLpoint3 *) 0xC34AEC4, (int *) 0xC34B578, &csCtrl_crazy_DC_pop_B_15_tbl },
    { (NLpoint3 *) 0xC34B57C, (int *) 0xC34B948, &csCtrl_crazy_DC_pop_B_16_tbl },
    { (NLpoint3 *) 0xC34B94C, (int *) 0xC34BB44, &csCtrl_crazy_DC_pop_B_17_tbl },
    { (NLpoint3 *) 0xC34BB48, (int *) 0xC34C388, &csCtrl_crazy_DC_pop_B_18_tbl },
    { (NLpoint3 *) 0xC34C38C, (int *) 0xC34C614, &csCtrl_crazy_DC_pop_B_19_tbl },
    { (NLpoint3 *) 0xC34C618, (int *) 0xC34D11C, &csCtrl_crazy_DC_pop_B_20_tbl },
    { (NLpoint3 *) 0xC34D120, (int *) 0xC34DAF8, &csCtrl_crazy_DC_pop_B_21_tbl },
    { (NLpoint3 *) 0xC34DAFC, (int *) 0xC34E030, &csCtrl_crazy_DC_pop_B_22_tbl },
    { (NLpoint3 *) 0xC34E034, (int *) 0xC34E0C4, &csCtrl_crazy_DC_pop_B_23_tbl },
    { (NLpoint3 *) 0xC34E0C8, (int *) 0xC34E974, &csCtrl_crazy_DC_pop_B_24_tbl },
    { (NLpoint3 *) 0xC34E978, (int *) 0xC34EA2C, &csCtrl_crazy_DC_pop_B_25_tbl },
    { (NLpoint3 *) 0xC34EA30, (int *) 0xC34EBF8, &csCtrl_crazy_DC_pop_B_26_tbl },
    { (NLpoint3 *) 0xC34EBFC, (int *) 0xC34F010, &csCtrl_crazy_DC_pop_B_27_tbl },
    { (NLpoint3 *) 0xC34F014, (int *) 0xC34F77C, &csCtrl_crazy_DC_pop_B_28_tbl },
    { (NLpoint3 *) 0xC34F780, (int *) 0xC34F7EC, &csCtrl_crazy_DC_pop_B_29_tbl },
    { (NLpoint3 *) 0xC34F7F0, (int *) 0xC34FD0C, &csCtrl_crazy_DC_pop_B_30_tbl },
    { (NLpoint3 *) 0xC34FD10, (int *) 0xC34FDDC, &csCtrl_crazy_DC_pop_B_31_tbl },
    { (NLpoint3 *) 0xC34FDE0, (int *) 0xC34FF90, &csCtrl_crazy_DC_pop_B_32_tbl },
    { (NLpoint3 *) 0xC34FF94, (int *) 0xC35063C, &csCtrl_crazy_DC_pop_B_33_tbl },
    { (NLpoint3 *) 0xC350640, (int *) 0xC350C40, &csCtrl_crazy_DC_pop_B_34_tbl },
    { (NLpoint3 *) 0xC350C44, (int *) 0xC351340, &csCtrl_crazy_DC_pop_B_35_tbl },
    { (NLpoint3 *) 0xC351344, (int *) 0xC3519EC, &csCtrl_crazy_DC_pop_B_36_tbl },
    { (NLpoint3 *) 0xC3519F0, (int *) 0xC351DB0, &csCtrl_crazy_DC_pop_B_37_tbl },
    { (NLpoint3 *) 0xC351DB4, (int *) 0xC351FB8, &csCtrl_crazy_DC_pop_B_38_tbl },
    { (NLpoint3 *) 0xC351FBC, (int *) 0xC3527CC, &csCtrl_crazy_DC_pop_B_39_tbl },
    { (NLpoint3 *) 0xC3527D0, (int *) 0xC352A58, &csCtrl_crazy_DC_pop_B_40_tbl },
    { (NLpoint3 *) 0xC352A5C, (int *) 0xC35353C, &csCtrl_crazy_DC_pop_B_41_tbl },
    { (NLpoint3 *) 0xC353540, (int *) 0xC353F24, &csCtrl_crazy_DC_pop_B_42_tbl },
    { (NLpoint3 *) 0xC353F28, (int *) 0xC35445C, &csCtrl_crazy_DC_pop_B_43_tbl },
    { (NLpoint3 *) 0xC354460, (int *) 0xC3544F0, &csCtrl_crazy_DC_pop_B_44_tbl },
    { (NLpoint3 *) 0xC3544F4, (int *) 0xC3545A8, &csCtrl_crazy_DC_pop_B_45_tbl },
    { (NLpoint3 *) 0xC3545AC, (int *) 0xC354774, &csCtrl_crazy_DC_pop_B_46_tbl },
    { (NLpoint3 *) 0xC354778, (int *) 0xC3547E4, &csCtrl_crazy_DC_pop_B_47_tbl },
    { (NLpoint3 *) 0xC3547E8, (int *) 0xC354D04, &csCtrl_crazy_DC_pop_B_48_tbl },
    { (NLpoint3 *) 0xC354D08, (int *) 0xC354DE0, &csCtrl_crazy_DC_pop_B_49_tbl },
    { (NLpoint3 *) 0xC354DE4, (int *) 0xC354F94, &csCtrl_crazy_DC_pop_B_50_tbl },
    { (NLpoint3 *) 0xC354F98, (int *) 0xC3556B8, &csCtrl_crazy_DC_pop_B_51_tbl },
    { (NLpoint3 *) 0xC3556BC, (int *) 0xC355A64, &csCtrl_crazy_DC_pop_B_52_tbl },
    { (NLpoint3 *) 0xC355A68, (int *) 0xC356254, &csCtrl_crazy_DC_pop_B_53_tbl },
    { (NLpoint3 *) 0xC356258, (int *) 0xC356C18, &csCtrl_crazy_DC_pop_B_54_tbl },
    { (NLpoint3 *) 0xC356C1C, (int *) 0xC3575DC, &csCtrl_crazy_DC_pop_B_55_tbl },
    { (NLpoint3 *) 0xC3575E0, (int *) 0xC357FC4, &csCtrl_crazy_DC_pop_B_56_tbl },
    { (NLpoint3 *) 0xC357FC8, (int *) 0xC3589B8, &csCtrl_crazy_DC_pop_B_57_tbl },
    { (NLpoint3 *) 0xC3589BC, (int *) 0xC358EF0, &csCtrl_crazy_DC_pop_B_58_tbl },
    { (NLpoint3 *) 0xC358EF4, (int *) 0xC358F9C, &csCtrl_crazy_DC_pop_B_59_tbl },
    { (NLpoint3 *) 0xC358FA0, (int *) 0xC359054, &csCtrl_crazy_DC_pop_B_60_tbl },
    { (NLpoint3 *) 0xC359058, (int *) 0xC359220, &csCtrl_crazy_DC_pop_B_61_tbl },
    { (NLpoint3 *) 0xC359224, (int *) 0xC359290, &csCtrl_crazy_DC_pop_B_62_tbl },
    { (NLpoint3 *) 0xC359294, (int *) 0xC3597B0, &csCtrl_crazy_DC_pop_B_63_tbl },
    { (NLpoint3 *) 0xC3597B4, (int *) 0xC359874, &csCtrl_crazy_DC_pop_B_64_tbl },
    { (NLpoint3 *) 0xC359878, (int *) 0xC359A28, &csCtrl_crazy_DC_pop_B_65_tbl },
    { (NLpoint3 *) 0xC359A2C, (int *) 0xC35A170, &csCtrl_crazy_DC_pop_B_66_tbl },
    { (NLpoint3 *) 0xC35A174, (int *) 0xC35A540, &csCtrl_crazy_DC_pop_B_67_tbl },
    { (NLpoint3 *) 0xC35A544, (int *) 0xC35AD48, &csCtrl_crazy_DC_pop_B_68_tbl },
    { (NLpoint3 *) 0xC35AD4C, (int *) 0xC35B280, &csCtrl_crazy_DC_pop_B_69_tbl },
    { (NLpoint3 *) 0xC35B284, (int *) 0xC35B320, &csCtrl_crazy_DC_pop_B_70_tbl },
    { (NLpoint3 *) 0xC35B324, (int *) 0xC35BBAC, &csCtrl_crazy_DC_pop_B_71_tbl },
    { (NLpoint3 *) 0xC35BBB0, (int *) 0xC35BC64, &csCtrl_crazy_DC_pop_B_72_tbl },
    { (NLpoint3 *) 0xC35BC68, (int *) 0xC35BE30, &csCtrl_crazy_DC_pop_B_73_tbl },
    { (NLpoint3 *) 0xC35BE34, (int *) 0xC35C248, &csCtrl_crazy_DC_pop_B_74_tbl },
    { (NLpoint3 *) 0xC35C24C, (int *) 0xC35C9A8, &csCtrl_crazy_DC_pop_B_75_tbl },
    { (NLpoint3 *) 0xC35C9AC, (int *) 0xC35CA18, &csCtrl_crazy_DC_pop_B_76_tbl },
    { (NLpoint3 *) 0xC35CA1C, (int *) 0xC35CF38, &csCtrl_crazy_DC_pop_B_77_tbl },
    { (NLpoint3 *) 0xC35CF3C, (int *) 0xC35CFFC, &csCtrl_crazy_DC_pop_B_78_tbl },
    { (NLpoint3 *) 0xC35D000, (int *) 0xC35D1B0, &csCtrl_crazy_DC_pop_B_79_tbl },
    { (NLpoint3 *) 0xC35D1B4, (int *) 0xC35D820, &csCtrl_crazy_DC_pop_B_80_tbl },
    { (NLpoint3 *) 0xC35D824, (int *) 0xC35DE48, &csCtrl_crazy_DC_pop_B_81_tbl },
    { (NLpoint3 *) 0xC35DE4C, (int *) 0xC35E5C0, &csCtrl_crazy_DC_pop_B_82_tbl },
    { (NLpoint3 *) 0xC35E5C4, (int *) 0xC35EC48, &csCtrl_crazy_DC_pop_B_83_tbl },
    { (NLpoint3 *) 0xC35EC4C, (int *) 0xC35EFDC, &csCtrl_crazy_DC_pop_B_84_tbl },
    { (NLpoint3 *) 0xC35EFE0, (int *) 0xC35F1D8, &csCtrl_crazy_DC_pop_B_85_tbl },
    { (NLpoint3 *) 0xC35F1DC, (int *) 0xC35F998, &csCtrl_crazy_DC_pop_B_86_tbl },
    { (NLpoint3 *) 0xC35F99C, (int *) 0xC35FC00, &csCtrl_crazy_DC_pop_B_87_tbl },
    { (NLpoint3 *) 0xC35FC04, (int *) 0xC3606B4, &csCtrl_crazy_DC_pop_B_88_tbl },
    { (NLpoint3 *) 0xC3606B8, (int *) 0xC3610A8, &csCtrl_crazy_DC_pop_B_89_tbl },
    { (NLpoint3 *) 0xC3610AC, (int *) 0xC3615E0, &csCtrl_crazy_DC_pop_B_90_tbl },
    { (NLpoint3 *) 0xC3615E4, (int *) 0xC361674, &csCtrl_crazy_DC_pop_B_91_tbl },
    { (NLpoint3 *) 0xC361678, (int *) 0xC361EE8, &csCtrl_crazy_DC_pop_B_92_tbl },
    { (NLpoint3 *) 0xC361EEC, (int *) 0xC361FA0, &csCtrl_crazy_DC_pop_B_93_tbl },
    { (NLpoint3 *) 0xC361FA4, (int *) 0xC36216C, &csCtrl_crazy_DC_pop_B_94_tbl },
    { (NLpoint3 *) 0xC362170, (int *) 0xC362584, &csCtrl_crazy_DC_pop_B_95_tbl },
    { (NLpoint3 *) 0xC362588, (int *) 0xC362CF0, &csCtrl_crazy_DC_pop_B_96_tbl },
    { (NLpoint3 *) 0xC362CF4, (int *) 0xC362D60, &csCtrl_crazy_DC_pop_B_97_tbl },
    { (NLpoint3 *) 0xC362D64, (int *) 0xC363280, &csCtrl_crazy_DC_pop_B_98_tbl },
    { (NLpoint3 *) 0xC363284, (int *) 0xC363344, &csCtrl_crazy_DC_pop_B_99_tbl },
    { (NLpoint3 *) 0xC363348, (int *) 0xC3634F8, &csCtrl_crazy_DC_pop_B_100_tbl },
    { (NLpoint3 *) 0xC3634FC, (int *) 0xC363B2C, &csCtrl_crazy_DC_pop_B_101_tbl },
    { (NLpoint3 *) 0xC363B30, (int *) 0xC364184, &csCtrl_crazy_DC_pop_B_102_tbl },
    { (NLpoint3 *) 0xC364188, (int *) 0xC364920, &csCtrl_crazy_DC_pop_B_103_tbl },
    { (NLpoint3 *) 0xC364924, (int *) 0xC364FA8, &csCtrl_crazy_DC_pop_B_104_tbl },
    { (NLpoint3 *) 0xC364FAC, (int *) 0xC365318, &csCtrl_crazy_DC_pop_B_105_tbl },
    { (NLpoint3 *) 0xC36531C, (int *) 0xC365514, &csCtrl_crazy_DC_pop_B_106_tbl },
    { (NLpoint3 *) 0xC365518, (int *) 0xC365C98, &csCtrl_crazy_DC_pop_B_107_tbl },
    { (NLpoint3 *) 0xC365C9C, (int *) 0xC365F00, &csCtrl_crazy_DC_pop_B_108_tbl },
    { (NLpoint3 *) 0xC365F04, (int *) 0xC366990, &csCtrl_crazy_DC_pop_B_109_tbl },
    { (NLpoint3 *) 0xC366994, (int *) 0xC367390, &csCtrl_crazy_DC_pop_B_110_tbl },
    { (NLpoint3 *) 0xC367394, (int *) 0xC367E68, &csCtrl_crazy_DC_pop_B_111_tbl },
    { (NLpoint3 *) 0xC367E6C, (int *) 0xC368934, &csCtrl_crazy_DC_pop_B_112_tbl },
    { (NLpoint3 *) 0xC368938, (int *) 0xC369448, &csCtrl_crazy_DC_pop_B_113_tbl },
    { (NLpoint3 *) 0xC36944C, (int *) 0xC369F5C, &csCtrl_crazy_DC_pop_B_114_tbl },
    { (NLpoint3 *) 0xC369F60, (int *) 0xC369FA8, &csCtrl_crazy_DC_pop_B_115_tbl },
    { (NLpoint3 *) 0xC369FAC, (int *) 0xC36A018, &csCtrl_crazy_DC_pop_B_116_tbl },
    { (NLpoint3 *) 0xC36A01C, (int *) 0xC36A0AC, &csCtrl_crazy_DC_pop_B_117_tbl },
    { (NLpoint3 *) 0xC36A0B0, (int *) 0xC36A164, &csCtrl_crazy_DC_pop_B_118_tbl },
    { (NLpoint3 *) 0xC36A168, (int *) 0xC36A240, &csCtrl_crazy_DC_pop_B_119_tbl },
    { (NLpoint3 *) 0xC36A244, (int *) 0xC36A340, &csCtrl_crazy_DC_pop_B_120_tbl },
    { (NLpoint3 *) 0xC36A344, (int *) 0xC36A560, &csCtrl_crazy_DC_pop_C_01_tbl },
    { (NLpoint3 *) 0xC36A564, (int *) 0xC36A684, &csCtrl_crazy_DC_pop_C_02_tbl },
    { (NLpoint3 *) 0xC36A688, (int *) 0xC36A79C, &csCtrl_crazy_DC_pop_C_03_tbl },
    { (NLpoint3 *) 0xC36A7A0, (int *) 0xC36A9B0, &csCtrl_crazy_DC_pop_C_04_tbl },
    { (NLpoint3 *) 0xC36A9B4, (int *) 0xC36A9E4, &csCtrl_crazy_DC_pop_C_05_tbl },
    { (NLpoint3 *) 0xC36A9E8, (int *) 0xC36AB98, &csCtrl_crazy_DC_pop_C_06_tbl },
    { (NLpoint3 *) 0xC36AB9C, (int *) 0xC36ACBC, &csCtrl_crazy_DC_pop_C_07_tbl },
    { (NLpoint3 *) 0xC36ACC0, (int *) 0xC36B0C8, &csCtrl_crazy_DC_pop_C_08_tbl },
    { (NLpoint3 *) 0xC36B0CC, (int *) 0xC36B1EC, &csCtrl_crazy_DC_pop_C_09_tbl },
    { (NLpoint3 *) 0xC36B1F0, (int *) 0xC36B244, &csCtrl_crazy_DC_pop_C_10_tbl },
    { (NLpoint3 *) 0xC36B248, (int *) 0xC36B380, &csCtrl_crazy_DC_pop_C_11_tbl },
    { (NLpoint3 *) 0xC36B384, (int *) 0xC36B3F0, &csCtrl_crazy_DC_pop_C_12_tbl },
    { (NLpoint3 *) 0xC36B3F4, (int *) 0xC36B574, &csCtrl_crazy_DC_pop_C_13_tbl },
    { (NLpoint3 *) 0xC36B578, (int *) 0xC36B698, &csCtrl_crazy_DC_pop_C_14_tbl },
    { (NLpoint3 *) 0xC36B69C, (int *) 0xC36B7D4, &csCtrl_crazy_DC_pop_C_15_tbl },
    { (NLpoint3 *) 0xC36B7D8, (int *) 0xC36B808, &csCtrl_crazy_DC_pop_C_16_tbl },
    { (NLpoint3 *) 0xC36B80C, (int *) 0xC36C07C, &csCtrl_crazy_DC_pop_C_17_tbl },
    { (NLpoint3 *) 0xC36C25C, (int *) 0xC36C3C4, &csCtrl_crazy_DC_pop_C_20_tbl },
    { (NLpoint3 *) 0xC36C3C8, (int *) 0xC36C4C4, &csCtrl_crazy_DC_pop_C_21_tbl },
    { (NLpoint3 *) 0xC36C4C8, (int *) 0xC36C6F0, &csCtrl_crazy_DC_pop_C_22_tbl },
    { (NLpoint3 *) 0xC36C6F4, (int *) 0xC36C838, &csCtrl_crazy_DC_pop_C_23_tbl },
    { (NLpoint3 *) 0xC36C83C, (int *) 0xC36C968, &csCtrl_crazy_DC_pop_C_24_tbl },
    { (NLpoint3 *) 0xC36C96C, (int *) 0xC36CB88, &csCtrl_crazy_DC_pop_C_25_tbl },
    { (NLpoint3 *) 0xC36CB8C, (int *) 0xC36CBC8, &csCtrl_crazy_DC_pop_C_26_tbl },
    { (NLpoint3 *) 0xC36CBCC, (int *) 0xC36CD94, &csCtrl_crazy_DC_pop_C_27_tbl },
    { (NLpoint3 *) 0xC36CD98, (int *) 0xC36CEC4, &csCtrl_crazy_DC_pop_C_28_tbl },
    { (NLpoint3 *) 0xC36CEC8, (int *) 0xC36D324, &csCtrl_crazy_DC_pop_C_29_tbl },
    { (NLpoint3 *) 0xC36D328, (int *) 0xC36D454, &csCtrl_crazy_DC_pop_C_30_tbl },
    { (NLpoint3 *) 0xC36D458, (int *) 0xC36D4B8, &csCtrl_crazy_DC_pop_C_31_tbl },
    { (NLpoint3 *) 0xC36D4BC, (int *) 0xC36D60C, &csCtrl_crazy_DC_pop_C_32_tbl },
    { (NLpoint3 *) 0xC36D610, (int *) 0xC36D694, &csCtrl_crazy_DC_pop_C_33_tbl },
    { (NLpoint3 *) 0xC36D698, (int *) 0xC36D824, &csCtrl_crazy_DC_pop_C_34_tbl },
    { (NLpoint3 *) 0xC36D828, (int *) 0xC36D960, &csCtrl_crazy_DC_pop_C_35_tbl },
    { (NLpoint3 *) 0xC36D964, (int *) 0xC36DAB4, &csCtrl_crazy_DC_pop_C_36_tbl },
    { (NLpoint3 *) 0xC36DAB8, (int *) 0xC36DAE8, &csCtrl_crazy_DC_pop_C_37_tbl },
    { (NLpoint3 *) 0xC36DAEC, (int *) 0xC36E320, &csCtrl_crazy_DC_pop_C_38_tbl },
    { (NLpoint3 *) 0xC36E50C, (int *) 0xC36E68C, &csCtrl_crazy_DC_pop_C_41_tbl },
    { (NLpoint3 *) 0xC36E690, (int *) 0xC36E7A4, &csCtrl_crazy_DC_pop_C_42_tbl },
    { (NLpoint3 *) 0xC36E7A8, (int *) 0xC36E9D0, &csCtrl_crazy_DC_pop_C_43_tbl },
    { (NLpoint3 *) 0xC36E9D4, (int *) 0xC36EB24, &csCtrl_crazy_DC_pop_C_44_tbl },
    { (NLpoint3 *) 0xC36EB28, (int *) 0xC36EC3C, &csCtrl_crazy_DC_pop_C_45_tbl },
    { (NLpoint3 *) 0xC36EC40, (int *) 0xC36EE5C, &csCtrl_crazy_DC_pop_C_46_tbl },
    { (NLpoint3 *) 0xC36EE60, (int *) 0xC36EE9C, &csCtrl_crazy_DC_pop_C_47_tbl },
    { (NLpoint3 *) 0xC36EEA0, (int *) 0xC36F080, &csCtrl_crazy_DC_pop_C_48_tbl },
    { (NLpoint3 *) 0xC36F084, (int *) 0xC36F1B0, &csCtrl_crazy_DC_pop_C_49_tbl },
    { (NLpoint3 *) 0xC36F1B4, (int *) 0xC36F658, &csCtrl_crazy_DC_pop_C_50_tbl },
    { (NLpoint3 *) 0xC36F65C, (int *) 0xC36F788, &csCtrl_crazy_DC_pop_C_51_tbl },
    { (NLpoint3 *) 0xC36F78C, (int *) 0xC36F7F8, &csCtrl_crazy_DC_pop_C_52_tbl },
    { (NLpoint3 *) 0xC36F7FC, (int *) 0xC36F940, &csCtrl_crazy_DC_pop_C_53_tbl },
    { (NLpoint3 *) 0xC36F944, (int *) 0xC36F9B0, &csCtrl_crazy_DC_pop_C_54_tbl },
    { (NLpoint3 *) 0xC36F9B4, (int *) 0xC36FB4C, &csCtrl_crazy_DC_pop_C_55_tbl },
    { (NLpoint3 *) 0xC36FB50, (int *) 0xC36FC7C, &csCtrl_crazy_DC_pop_C_56_tbl },
    { (NLpoint3 *) 0xC36FC80, (int *) 0xC36FDD0, &csCtrl_crazy_DC_pop_C_57_tbl },
    { (NLpoint3 *) 0xC36FDD4, (int *) 0xC36FE10, &csCtrl_crazy_DC_pop_C_58_tbl },
    { (NLpoint3 *) 0xC36FE14, (int *) 0xC3705F4, &csCtrl_crazy_DC_pop_C_59_tbl },
    { (NLpoint3 *) 0xC3707E0, (int *) 0xC37096C, &csCtrl_crazy_DC_pop_C_62_tbl },
    { (NLpoint3 *) 0xC370970, (int *) 0xC370A78, &csCtrl_crazy_DC_pop_C_63_tbl },
    { (NLpoint3 *) 0xC370A7C, (int *) 0xC370C98, &csCtrl_crazy_DC_pop_C_64_tbl },
    { (NLpoint3 *) 0xC370C9C, (int *) 0xC370DEC, &csCtrl_crazy_DC_pop_C_65_tbl },
    { (NLpoint3 *) 0xC370DF0, (int *) 0xC370EF8, &csCtrl_crazy_DC_pop_C_66_tbl },
    { (NLpoint3 *) 0xC370EFC, (int *) 0xC37110C, &csCtrl_crazy_DC_pop_C_67_tbl },
    { (NLpoint3 *) 0xC371110, (int *) 0xC371140, &csCtrl_crazy_DC_pop_C_68_tbl },
    { (NLpoint3 *) 0xC371144, (int *) 0xC371324, &csCtrl_crazy_DC_pop_C_69_tbl },
    { (NLpoint3 *) 0xC371328, (int *) 0xC371448, &csCtrl_crazy_DC_pop_C_70_tbl },
    { (NLpoint3 *) 0xC37144C, (int *) 0xC371920, &csCtrl_crazy_DC_pop_C_71_tbl },
    { (NLpoint3 *) 0xC371924, (int *) 0xC371A44, &csCtrl_crazy_DC_pop_C_72_tbl },
    { (NLpoint3 *) 0xC371A48, (int *) 0xC371A9C, &csCtrl_crazy_DC_pop_C_73_tbl },
    { (NLpoint3 *) 0xC371AA0, (int *) 0xC371BD8, &csCtrl_crazy_DC_pop_C_74_tbl },
    { (NLpoint3 *) 0xC371BDC, (int *) 0xC371C48, &csCtrl_crazy_DC_pop_C_75_tbl },
    { (NLpoint3 *) 0xC371C4C, (int *) 0xC371DCC, &csCtrl_crazy_DC_pop_C_76_tbl },
    { (NLpoint3 *) 0xC371DD0, (int *) 0xC371EF0, &csCtrl_crazy_DC_pop_C_77_tbl },
    { (NLpoint3 *) 0xC371EF4, (int *) 0xC37202C, &csCtrl_crazy_DC_pop_C_78_tbl },
    { (NLpoint3 *) 0xC372030, (int *) 0xC372060, &csCtrl_crazy_DC_pop_C_79_tbl },
    { (NLpoint3 *) 0xC372064, (int *) 0xC3727D8, &csCtrl_crazy_DC_pop_C_80_tbl },
    { (NLpoint3 *) 0xC3729B8, (int *) 0xC372B20, &csCtrl_crazy_DC_pop_C_83_tbl },
    { (NLpoint3 *) 0xC372B24, (int *) 0xC372C20, &csCtrl_crazy_DC_pop_C_84_tbl },
    { (NLpoint3 *) 0xC372C24, (int *) 0xC372E58, &csCtrl_crazy_DC_pop_C_85_tbl },
    { (NLpoint3 *) 0xC372E5C, (int *) 0xC373054, &csCtrl_crazy_DC_pop_C_86_tbl },
    { (NLpoint3 *) 0xC373058, (int *) 0xC374FC0, &csCtrl_crazy_DC_pop_D_01_tbl },
    { (NLpoint3 *) 0xC374FC4, (int *) 0xC376EFC, &csCtrl_crazy_DC_pop_D_02_tbl },
    { (NLpoint3 *) 0xC376F00, (int *) 0xC378E2C, &csCtrl_crazy_DC_pop_D_03_tbl },
    { (NLpoint3 *) 0xC378E30, (int *) 0xC37AE04, &csCtrl_crazy_DC_pop_D_04_tbl },
    { (NLpoint3 *) 0xC37AE08, (int *) 0xC37D52C, &csCtrl_crazy_DC_train_01_tbl },
    { (NLpoint3 *) 0xC37D530, (int *) 0xC37FCCC, &csCtrl_crazy_DC_train_02_tbl },
    { (NLpoint3 *) 0xC37FCD0, (int *) 0xC3822F8, &csCtrl_crazy_DC_train_03_tbl },
    { (NLpoint3 *) 0xC3822FC, (int *) 0xC3848A0, &csCtrl_crazy_DC_train_04_tbl },
    { cs_crazy_DC_guide_01_tbl, cs_crazy_DC_guide_tbl_Num, &csCtrl_crazy_DC_guide_01_tbl },
    { cs_crazy_DC_guide_02_tbl, &cs_crazy_DC_guide_tbl_Num[1], &csCtrl_crazy_DC_guide_02_tbl },
    { cs_crazy_DC_guide_03_tbl, &cs_crazy_DC_guide_tbl_Num[2], &csCtrl_crazy_DC_guide_03_tbl },
    { cs_crazy_DC_guide_04_tbl, &cs_crazy_DC_guide_tbl_Num[3], &csCtrl_crazy_DC_guide_04_tbl },
    { cs_crazy_DC_guide_05_tbl, &cs_crazy_DC_guide_tbl_Num[4], &csCtrl_crazy_DC_guide_05_tbl },
    { cs_crazy_DC_guide_06_tbl, &cs_crazy_DC_guide_tbl_Num[5], &csCtrl_crazy_DC_guide_06_tbl },
    { cs_crazy_DC_guide_07_tbl, &cs_crazy_DC_guide_tbl_Num[6], &csCtrl_crazy_DC_guide_07_tbl },
    { cs_crazy_DC_guide_08_tbl, &cs_crazy_DC_guide_tbl_Num[7], &csCtrl_crazy_DC_guide_08_tbl },
    { cs_crazy_DC_guide_09_tbl, &cs_crazy_DC_guide_tbl_Num[8], &csCtrl_crazy_DC_guide_09_tbl }
};
const COURSE_TABLE CourseTable_BOX[] = {
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC3539B8, (int *) 0xC355410, &csCtrl_crazy_DCM12_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC328000, (int *) 0xC328BF4, &csCtrl_crazy_DCM22_guide_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC328BF8, (int *) 0xC3292B8, &csCtrl_crazy_DCM8_pop_01_tbl },
    { (NLpoint3 *) 0xC3292BC, (int *) 0xC329670, &csCtrl_crazy_DCM8_pop_02_tbl },
    { (NLpoint3 *) 0xC329674, (int *) 0xC329D34, &csCtrl_crazy_DCM8_pop_03_tbl },
    { (NLpoint3 *) 0xC329D38, (int *) 0xC32A0E0, &csCtrl_crazy_DCM8_pop_04_tbl },
    { (NLpoint3 *) 0xC32A0E4, (int *) 0xC32A75C, &csCtrl_crazy_DCM8_pop_05_tbl },
    { (NLpoint3 *) 0xC32A760, (int *) 0xC32AB14, &csCtrl_crazy_DCM8_pop_06_tbl },
    { (NLpoint3 *) 0xC32AB18, (int *) 0xC32B19C, &csCtrl_crazy_DCM8_pop_07_tbl },
    { (NLpoint3 *) 0xC32B1A0, (int *) 0xC32B554, &csCtrl_crazy_DCM8_pop_08_tbl },
    { (NLpoint3 *) 0xC32B558, (int *) 0xC32B90C, &csCtrl_crazy_DCM8_pop_09_tbl },
    { (NLpoint3 *) 0xC32B910, (int *) 0xC32BF4C, &csCtrl_crazy_DCM8_pop_10_tbl },
    { (NLpoint3 *) 0xC32BF50, (int *) 0xC32C304, &csCtrl_crazy_DCM8_pop_11_tbl },
    { (NLpoint3 *) 0xC32C308, (int *) 0xC32C944, &csCtrl_crazy_DCM8_pop_12_tbl },
    { (NLpoint3 *) 0xC32C948, (int *) 0xC32CCFC, &csCtrl_crazy_DCM8_pop_13_tbl },
    { (NLpoint3 *) 0xC32CD00, (int *) 0xC32D300, &csCtrl_crazy_DCM8_pop_14_tbl },
    { (NLpoint3 *) 0xC32D304, (int *) 0xC32D6B8, &csCtrl_crazy_DCM8_pop_15_tbl },
    { (NLpoint3 *) 0xC32D6BC, (int *) 0xC32DCB0, &csCtrl_crazy_DCM8_pop_16_tbl },
    { (NLpoint3 *) 0xC32DCB4, (int *) 0xC32EC44, &csCtrl_crazy_DCM8_pop_17_tbl },
    { (NLpoint3 *) 0xC32EC48, (int *) 0xC32F380, &csCtrl_crazy_DCM8_pop_18_tbl },
    { (NLpoint3 *) 0xC32F384, (int *) 0xC330314, &csCtrl_crazy_DCM8_pop_19_tbl },
    { (NLpoint3 *) 0xC330318, (int *) 0xC330A5C, &csCtrl_crazy_DCM8_pop_20_tbl },
    { (NLpoint3 *) 0xC330A60, (int *) 0xC3319F0, &csCtrl_crazy_DCM8_pop_21_tbl },
    { (NLpoint3 *) 0xC3319F4, (int *) 0xC3320F0, &csCtrl_crazy_DCM8_pop_22_tbl },
    { (NLpoint3 *) 0xC3320F4, (int *) 0xC333084, &csCtrl_crazy_DCM8_pop_23_tbl },
    { (NLpoint3 *) 0xC333088, (int *) 0xC333784, &csCtrl_crazy_DCM8_pop_24_tbl },
    { (NLpoint3 *) 0xC333788, (int *) 0xC334718, &csCtrl_crazy_DCM8_pop_25_tbl },
    { (NLpoint3 *) 0xC33471C, (int *) 0xC334DD0, &csCtrl_crazy_DCM8_pop_26_tbl },
    { (NLpoint3 *) 0xC334DD4, (int *) 0xC335D64, &csCtrl_crazy_DCM8_pop_27_tbl },
    { (NLpoint3 *) 0xC335D68, (int *) 0xC336428, &csCtrl_crazy_DCM8_pop_28_tbl },
    { (NLpoint3 *) 0xC33642C, (int *) 0xC336A98, &csCtrl_crazy_DCM8_pop_29_tbl },
    { (NLpoint3 *) 0xC336A9C, (int *) 0xC336E44, &csCtrl_crazy_DCM8_pop_30_tbl },
    { (NLpoint3 *) 0xC336E48, (int *) 0xC3374C0, &csCtrl_crazy_DCM8_pop_31_tbl },
    { (NLpoint3 *) 0xC3374C4, (int *) 0xC33786C, &csCtrl_crazy_DCM8_pop_32_tbl },
    { (NLpoint3 *) 0xC337870, (int *) 0xC337C18, &csCtrl_crazy_DCM8_pop_33_tbl },
    { (NLpoint3 *) 0xC337C1C, (int *) 0xC33824C, &csCtrl_crazy_DCM8_pop_34_tbl },
    { (NLpoint3 *) 0xC338250, (int *) 0xC3385F8, &csCtrl_crazy_DCM8_pop_35_tbl },
    { (NLpoint3 *) 0xC3385FC, (int *) 0xC338C2C, &csCtrl_crazy_DCM8_pop_36_tbl },
    { (NLpoint3 *) 0xC338C30, (int *) 0xC3391AC, &csCtrl_crazy_DCM8_pop_37_tbl },
    { (NLpoint3 *) 0xC3391B0, (int *) 0xC339558, &csCtrl_crazy_DCM8_pop_38_tbl },
    { (NLpoint3 *) 0xC33955C, (int *) 0xC339AD8, &csCtrl_crazy_DCM8_pop_39_tbl },
    { (NLpoint3 *) 0xC339ADC, (int *) 0xC339E84, &csCtrl_crazy_DCM8_pop_40_tbl },
    { (NLpoint3 *) 0xC339E88, (int *) 0xC33A3BC, &csCtrl_crazy_DCM8_pop_41_tbl },
    { (NLpoint3 *) 0xC33A3C0, (int *) 0xC33A774, &csCtrl_crazy_DCM8_pop_42_tbl },
    { (NLpoint3 *) 0xC33A778, (int *) 0xC33ACB8, &csCtrl_crazy_DCM8_pop_43_tbl },
    { (NLpoint3 *) 0xC33ACBC, (int *) 0xC33B064, &csCtrl_crazy_DCM8_pop_44_tbl },
    { (NLpoint3 *) 0xC33B068, (int *) 0xC33B974, &csCtrl_crazy_DCM8_pop_45_tbl },
    { (NLpoint3 *) 0xC33B978, (int *) 0xC33BD20, &csCtrl_crazy_DCM8_pop_46_tbl },
    { (NLpoint3 *) 0xC33BD24, (int *) 0xC33C63C, &csCtrl_crazy_DCM8_pop_47_tbl },
    { (NLpoint3 *) 0xC33C640, (int *) 0xC33C9E8, &csCtrl_crazy_DCM8_pop_48_tbl },
    { (NLpoint3 *) 0xC33C9EC, (int *) 0xC33D2BC, &csCtrl_crazy_DCM8_pop_49_tbl },
    { (NLpoint3 *) 0xC33D2C0, (int *) 0xC33D668, &csCtrl_crazy_DCM8_pop_50_tbl },
    { (NLpoint3 *) 0xC33D66C, (int *) 0xC33DF3C, &csCtrl_crazy_DCM8_pop_51_tbl },
    { (NLpoint3 *) 0xC33DF40, (int *) 0xC33E2E8, &csCtrl_crazy_DCM8_pop_52_tbl },
    { (NLpoint3 *) 0xC33E2EC, (int *) 0xC33EB74, &csCtrl_crazy_DCM8_pop_53_tbl },
    { (NLpoint3 *) 0xC33EB78, (int *) 0xC33EF2C, &csCtrl_crazy_DCM8_pop_54_tbl },
    { (NLpoint3 *) 0xC33EF30, (int *) 0xC33F7C4, &csCtrl_crazy_DCM8_pop_55_tbl },
    { (NLpoint3 *) 0xC33F7C8, (int *) 0xC33FB70, &csCtrl_crazy_DCM8_pop_56_tbl },
    { (NLpoint3 *) 0xC33FB74, (int *) 0xC3403C0, &csCtrl_crazy_DCM8_pop_57_tbl },
    { (NLpoint3 *) 0xC3403C4, (int *) 0xC34076C, &csCtrl_crazy_DCM8_pop_58_tbl },
    { (NLpoint3 *) 0xC340770, (int *) 0xC340FC8, &csCtrl_crazy_DCM8_pop_59_tbl },
    { (NLpoint3 *) 0xC340FCC, (int *) 0xC341374, &csCtrl_crazy_DCM8_pop_60_tbl },
    { (NLpoint3 *) 0xC341378, (int *) 0xC344B70, &csCtrl_crazy_DCM21_pop_01_tbl },
    { (NLpoint3 *) 0xC344B74, (int *) 0xC3482E8, &csCtrl_crazy_DCM21_pop_02_tbl },
    { (NLpoint3 *) 0xC3482EC, (int *) 0xC34B7E4, &csCtrl_crazy_DCM21_pop_03_tbl },
    { (NLpoint3 *) 0xC34B7E8, (int *) 0xC34EC5C, &csCtrl_crazy_DCM21_pop_04_tbl },
    { (NLpoint3 *) 0xC34EC60, (int *) 0xC34ECCC, &csCtrl_crazy_DCM22_pop_01_tbl },
    { (NLpoint3 *) 0xC34ECD0, (int *) 0xC34EFDC, &csCtrl_crazy_DCM22_pop_02_tbl },
    { (NLpoint3 *) 0xC34EFE0, (int *) 0xC34F268, &csCtrl_crazy_DCM22_pop_03_tbl },
    { (NLpoint3 *) 0xC34F26C, (int *) 0xC34F47C, &csCtrl_crazy_DCM22_pop_04_tbl },
    { (NLpoint3 *) 0xC34F480, (int *) 0xC34F708, &csCtrl_crazy_DCM22_pop_05_tbl },
    { (NLpoint3 *) 0xC34F70C, (int *) 0xC34F778, &csCtrl_crazy_DCM22_pop_06_tbl },
    { (NLpoint3 *) 0xC34F77C, (int *) 0xC34FA04, &csCtrl_crazy_DCM22_pop_07_tbl },
    { (NLpoint3 *) 0xC34FA08, (int *) 0xC34FA74, &csCtrl_crazy_DCM22_pop_08_tbl },
    { (NLpoint3 *) 0xC34FA78, (int *) 0xC34FC88, &csCtrl_crazy_DCM22_pop_09_tbl },
    { (NLpoint3 *) 0xC34FC8C, (int *) 0xC34FCF8, &csCtrl_crazy_DCM22_pop_10_tbl },
    { (NLpoint3 *) 0xC34FCFC, (int *) 0xC350008, &csCtrl_crazy_DCM22_pop_11_tbl },
    { (NLpoint3 *) 0xC35000C, (int *) 0xC350294, &csCtrl_crazy_DCM22_pop_12_tbl },
    { (NLpoint3 *) 0xC350298, (int *) 0xC3504A8, &csCtrl_crazy_DCM22_pop_13_tbl },
    { (NLpoint3 *) 0xC3504AC, (int *) 0xC350794, &csCtrl_crazy_DCM22_pop_14_tbl },
    { (NLpoint3 *) 0xC350798, (int *) 0xC35099C, &csCtrl_crazy_DCM22_pop_15_tbl },
    { (NLpoint3 *) 0xC3509A0, (int *) 0xC351AE0, &csCtrl_crazy_DCM14_pop_01_tbl },
    { (NLpoint3 *) 0xC351AE4, (int *) 0xC351FE8, &csCtrl_crazy_DCM24_pop_01_tbl },
    { (NLpoint3 *) 0xC351FEC, (int *) 0xC35210C, &csCtrl_crazy_DCM17_pop_01_tbl },
    { (NLpoint3 *) 0xC352110, (int *) 0xC352134, &csCtrl_crazy_DCM16_pop_01_tbl },
    { (NLpoint3 *) 0xC352138, (int *) 0xC3523E4, &csCtrl_crazy_DCM23_pop_01_tbl },
    { (NLpoint3 *) 0xC3523E8, (int *) 0xC3539B4, &csCtrl_crazy_DCM15_pop_01_tbl },
    { (NLpoint3 *) 0xC3539B8, (int *) 0xC355410, &csCtrl_crazy_DCM12_pop_01_tbl },
    { (NLpoint3 *) 0xC355414, (int *) 0xC35650C, &csCtrl_crazy_DCM6_pop_01_tbl },
    { (NLpoint3 *) 0xC356510, (int *) 0xC3567EC, &csCtrl_crazy_DCM18_pop_01_tbl },
    { (NLpoint3 *) 0xC3567F0, (int *) 0xC358218, &csCtrl_crazy_DCM13_pop_01_tbl },
    { (NLpoint3 *) 0xC35821C, (int *) 0xC358660, &csCtrl_crazy_DCM20_pop_01_tbl }
};
const int COURSETABLE[][2] = {
    { (int) CourseTable_ARCADE, sizeof(CourseTable_ARCADE) / sizeof(COURSE_TABLE) },
    { (int) CourseTable_DC, sizeof(CourseTable_DC) / sizeof(COURSE_TABLE) },
    { (int) CourseTable_BOX, sizeof(CourseTable_BOX) / sizeof(COURSE_TABLE) }
};
COURSE_TABLE *CourseTable;
int COURSETBL_TYPE_MAX;

/*
================
CourseTableSet

Chooses the roads of a course: 0 the arcade version's town, 1 the console's own, 2 the Crazy Box
================
*/
void CourseTableSet(int courseMode)
{
    CourseTable = (COURSE_TABLE *) *COURSETABLE[courseMode];
    COURSETBL_TYPE_MAX = *(COURSETABLE[courseMode] + 1);
}

/*
================
CourseTableGet
================
*/
COURSE_TABLE *CourseTableGet(int courseNo)
{
    return &CourseTable[courseNo];
}

/*
================
CourseControlGet
================
*/
COURSE_CONTROL *CourseControlGet(int courseNo)
{
    return CourseTable[courseNo].csCtrl;
}

/*
================
CourseSplineGet

The points of a lane, in the order in which the cars drive over them
================
*/
NLpoint3 *CourseSplineGet(int courseNo)
{
    return CourseTable[courseNo].csTbl;
}

/*
================
CourseSplineNumGet

How many points a lane has
================
*/
int CourseSplineNumGet(int courseNo)
{
    return *CourseTable[courseNo].num;
}

/*
================
CourseFlagGet
================
*/
int CourseFlagGet(int courseNo)
{
    return CourseTable[courseNo].csCtrl->flag;
}
