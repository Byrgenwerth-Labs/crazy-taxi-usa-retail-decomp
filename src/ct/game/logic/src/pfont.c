// pfont.c -- texts in four fonts whose characters have a width each

#include "common.h"

void *Res_Load(char *fileName, s32 *pLen, char *typeStr);   // functions.h says why it isn't there

static PfChar pf_data1[] = {
    { -1.0f, 6.0f, 0, 0 },
    { 34.0f, 6.0f, 6, 0 },
    { 1.0f, 9.0f, 7, 0 },
    { 51.0f, 11.0f, 6, 0 },
    { 63.0f, 11.0f, 6, 0 },
    { 75.0f, 14.0f, 6, 0 },
    { 90.0f, 13.0f, 6, 0 },
    { 120.0f, 5.0f, 6, 0 },
    { 25.0f, 7.0f, 7, 0 },
    { 33.0f, 7.0f, 7, 0 },
    { 85.0f, 15.0f, 7, 0 },
    { 76.0f, 8.0f, 7, 0 },
    { 13.0f, 5.0f, 6, 0 },
    { 26.0f, 7.0f, 6, 0 },
    { 19.0f, 6.0f, 6, 0 },
    { 65.0f, 10.0f, 7, 0 },
    { 24.0f, 11.0f, 5, 0 },
    { 36.0f, 9.0f, 5, 0 },
    { 46.0f, 11.0f, 5, 0 },
    { 58.0f, 11.0f, 5, 0 },
    { 70.0f, 11.0f, 5, 0 },
    { 82.0f, 11.0f, 5, 0 },
    { 94.0f, 11.0f, 5, 0 },
    { 106.0f, 10.0f, 5, 0 },
    { 117.0f, 11.0f, 5, 0 },
    { 1.0f, 11.0f, 6, 0 },
    { 11.0f, 6.0f, 7, 0 },
    { 18.0f, 6.0f, 7, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 117.0f, 6.0f, 7, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 41.0f, 9.0f, 6, 0 },
    { 101.0f, 15.0f, 7, 0 },
    { 2.0f, 13.0f, 0, 0 },
    { 15.0f, 12.0f, 0, 0 },
    { 28.0f, 12.0f, 0, 0 },
    { 41.0f, 12.0f, 0, 0 },
    { 54.0f, 12.0f, 0, 0 },
    { 67.0f, 11.0f, 0, 0 },
    { 79.0f, 13.0f, 0, 0 },
    { 93.0f, 13.0f, 0, 0 },
    { 107.0f, 6.0f, 0, 0 },
    { 114.0f, 11.0f, 0, 0 },
    { 1.0f, 13.0f, 1, 0 },
    { 15.0f, 10.0f, 1, 0 },
    { 26.0f, 15.0f, 1, 0 },
    { 42.0f, 13.0f, 1, 0 },
    { 56.0f, 13.0f, 1, 0 },
    { 70.0f, 12.0f, 1, 0 },
    { 83.0f, 13.0f, 1, 0 },
    { 97.0f, 12.0f, 1, 0 },
    { 110.0f, 12.0f, 1, 0 },
    { 1.0f, 12.0f, 2, 0 },
    { 14.0f, 13.0f, 2, 0 },
    { 28.0f, 13.0f, 2, 0 },
    { 42.0f, 16.0f, 2, 0 },
    { 59.0f, 13.0f, 2, 0 },
    { 73.0f, 13.0f, 2, 0 },
    { 87.0f, 12.0f, 2, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 104.0f, 15.0f, 6, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 100.0f, 10.0f, 2, 0 },
    { 111.0f, 11.0f, 2, 0 },
    { 1.0f, 11.0f, 3, 0 },
    { 13.0f, 11.0f, 3, 0 },
    { 25.0f, 11.0f, 3, 0 },
    { 37.0f, 8.0f, 3, 0 },
    { 46.0f, 11.0f, 3, 0 },
    { 58.0f, 11.0f, 3, 0 },
    { 70.0f, 6.0f, 3, 0 },
    { 77.0f, 8.0f, 3, 0 },
    { 86.0f, 11.0f, 3, 0 },
    { 98.0f, 7.0f, 3, 0 },
    { 106.0f, 15.0f, 3, 0 },
    { 1.0f, 11.0f, 4, 0 },
    { 13.0f, 11.0f, 4, 0 },
    { 25.0f, 11.0f, 4, 0 },
    { 37.0f, 11.0f, 4, 0 },
    { 49.0f, 9.0f, 4, 0 },
    { 59.0f, 10.0f, 4, 0 },
    { 70.0f, 8.0f, 4, 0 },
    { 79.0f, 10.0f, 4, 0 },
    { 90.0f, 10.0f, 4, 0 },
    { 101.0f, 15.0f, 4, 0 },
    { 117.0f, 11.0f, 4, 0 },
    { 1.0f, 11.0f, 5, 0 },
    { 13.0f, 10.0f, 5, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 51.0f, 13.0f, 7, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 41.0f, 9.0f, 7, 0 },
    { -1.0f, 6.0f, 0, 0 }
};
static PfChar pf_data2[] = {
    { -1.0f, 8.0f, 0, 0 },
    { 156.0f, 8.0f, 4, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { 34.0f, 17.0f, 4, 0 },
    { 52.0f, 9.0f, 4, 0 },
    { 83.0f, 11.0f, 4, 0 },
    { 95.0f, 11.0f, 4, 0 },
    { 184.0f, 18.0f, 4, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { 71.0f, 11.0f, 4, 0 },
    { 62.0f, 8.0f, 4, 0 },
    { 139.0f, 16.0f, 4, 0 },
    { 0.0f, 16.0f, 0, 0 },
    { 17.0f, 14.0f, 0, 0 },
    { 32.0f, 16.0f, 0, 0 },
    { 49.0f, 16.0f, 0, 0 },
    { 66.0f, 16.0f, 0, 0 },
    { 83.0f, 16.0f, 0, 0 },
    { 100.0f, 16.0f, 0, 0 },
    { 117.0f, 16.0f, 0, 0 },
    { 134.0f, 16.0f, 0, 0 },
    { 151.0f, 16.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 122.0f, 16.0f, 4, 0 },
    { 203.0f, 18.0f, 4, 0 },
    { 168.0f, 16.0f, 0, 0 },
    { 185.0f, 16.0f, 0, 0 },
    { 202.0f, 16.0f, 0, 0 },
    { 219.0f, 16.0f, 0, 0 },
    { 236.0f, 16.0f, 0, 0 },
    { 0.0f, 16.0f, 1, 0 },
    { 17.0f, 16.0f, 1, 0 },
    { 34.0f, 16.0f, 1, 0 },
    { 51.0f, 8.0f, 1, 0 },
    { 60.0f, 16.0f, 1, 0 },
    { 77.0f, 16.0f, 1, 0 },
    { 94.0f, 16.0f, 1, 0 },
    { 111.0f, 19.0f, 1, 0 },
    { 131.0f, 16.0f, 1, 0 },
    { 148.0f, 16.0f, 1, 0 },
    { 165.0f, 16.0f, 1, 0 },
    { 182.0f, 16.0f, 1, 0 },
    { 199.0f, 16.0f, 1, 0 },
    { 216.0f, 16.0f, 1, 0 },
    { 233.0f, 16.0f, 1, 0 },
    { 0.0f, 16.0f, 2, 0 },
    { 17.0f, 16.0f, 2, 0 },
    { 34.0f, 18.0f, 2, 0 },
    { 53.0f, 16.0f, 2, 0 },
    { 70.0f, 16.0f, 2, 0 },
    { 87.0f, 16.0f, 2, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { 222.0f, 18.0f, 4, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { -1.0f, 8.0f, 0, 0 },
    { 104.0f, 16.0f, 2, 0 },
    { 121.0f, 16.0f, 2, 0 },
    { 138.0f, 16.0f, 2, 0 },
    { 155.0f, 16.0f, 2, 0 },
    { 172.0f, 16.0f, 2, 0 },
    { 189.0f, 16.0f, 2, 0 },
    { 206.0f, 16.0f, 2, 0 },
    { 223.0f, 16.0f, 2, 0 },
    { 240.0f, 8.0f, 2, 0 },
    { 0.0f, 16.0f, 3, 0 },
    { 17.0f, 16.0f, 3, 0 },
    { 34.0f, 10.0f, 3, 0 },
    { 45.0f, 16.0f, 3, 0 },
    { 62.0f, 16.0f, 3, 0 },
    { 79.0f, 16.0f, 3, 0 },
    { 96.0f, 16.0f, 3, 0 },
    { 113.0f, 16.0f, 3, 0 },
    { 130.0f, 16.0f, 3, 0 },
    { 147.0f, 16.0f, 3, 0 },
    { 164.0f, 16.0f, 3, 0 },
    { 181.0f, 16.0f, 3, 0 },
    { 198.0f, 17.0f, 3, 0 },
    { 216.0f, 18.0f, 3, 0 },
    { 235.0f, 16.0f, 3, 0 },
    { 0.0f, 16.0f, 4, 0 },
    { 17.0f, 16.0f, 4, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 165.0f, 18.0f, 4, 0 },
    { -1.0f, 6.0f, 0, 0 },
    { 107.0f, 14.0f, 4, 0 },
    { 30.0f, 192.0f, 10, 0 }
};
static PfChar pf_data3[] = {
    { -1.0f, 12.0f, 0, 0 },
    { 532.0f, 12.0f, 9, 0 },
    { 707.0f, 16.0f, 9, 0 },
    { 566.0f, 19.0f, 9, 0 },
    { 586.0f, 18.0f, 9, 0 },
    { 605.0f, 28.0f, 9, 0 },
    { 634.0f, 30.0f, 9, 0 },
    { 697.0f, 9.0f, 9, 0 },
    { 750.0f, 12.0f, 9, 0 },
    { 763.0f, 13.0f, 9, 0 },
    { 871.0f, 26.0f, 9, 0 },
    { 852.0f, 19.0f, 9, 0 },
    { 488.0f, 11.0f, 9, 0 },
    { 512.0f, 19.0f, 9, 0 },
    { 500.0f, 11.0f, 9, 0 },
    { 827.0f, 24.0f, 9, 0 },
    { 261.0f, 22.0f, 9, 0 },
    { 284.0f, 15.0f, 9, 0 },
    { 300.0f, 23.0f, 9, 0 },
    { 324.0f, 23.0f, 9, 0 },
    { 348.0f, 23.0f, 9, 0 },
    { 372.0f, 22.0f, 9, 0 },
    { 395.0f, 23.0f, 9, 0 },
    { 419.0f, 22.0f, 9, 0 },
    { 442.0f, 22.0f, 9, 0 },
    { 465.0f, 22.0f, 9, 0 },
    { 724.0f, 12.0f, 9, 0 },
    { 737.0f, 12.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { 924.0f, 14.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { 545.0f, 20.0f, 9, 0 },
    { 897.0f, 26.0f, 9, 0 },
    { 1.0f, 27.0f, 8, 0 },
    { 29.0f, 25.0f, 8, 0 },
    { 55.0f, 25.0f, 8, 0 },
    { 81.0f, 26.0f, 8, 0 },
    { 108.0f, 23.0f, 8, 0 },
    { 132.0f, 24.0f, 8, 0 },
    { 157.0f, 24.0f, 8, 0 },
    { 182.0f, 27.0f, 8, 0 },
    { 210.0f, 12.0f, 8, 0 },
    { 223.0f, 21.0f, 8, 0 },
    { 245.0f, 28.0f, 8, 0 },
    { 274.0f, 21.0f, 8, 0 },
    { 296.0f, 30.0f, 8, 0 },
    { 327.0f, 26.0f, 8, 0 },
    { 354.0f, 25.0f, 8, 0 },
    { 380.0f, 25.0f, 8, 0 },
    { 406.0f, 25.0f, 8, 0 },
    { 432.0f, 25.0f, 8, 0 },
    { 458.0f, 23.0f, 8, 0 },
    { 482.0f, 23.0f, 8, 0 },
    { 506.0f, 26.0f, 8, 0 },
    { 533.0f, 26.0f, 8, 0 },
    { 560.0f, 33.0f, 8, 0 },
    { 594.0f, 30.0f, 8, 0 },
    { 625.0f, 27.0f, 8, 0 },
    { 653.0f, 25.0f, 8, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { 665.0f, 31.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { -1.0f, 12.0f, 8, 0 },
    { 679.0f, 24.0f, 8, 0 },
    { 704.0f, 22.0f, 8, 0 },
    { 727.0f, 22.0f, 8, 0 },
    { 750.0f, 23.0f, 8, 0 },
    { 774.0f, 23.0f, 8, 0 },
    { 798.0f, 15.0f, 8, 0 },
    { 814.0f, 23.0f, 8, 0 },
    { 838.0f, 21.0f, 8, 0 },
    { 860.0f, 12.0f, 8, 0 },
    { 873.0f, 15.0f, 8, 0 },
    { 886.0f, 24.0f, 8, 0 },
    { 914.0f, 12.0f, 8, 0 },
    { 927.0f, 33.0f, 8, 0 },
    { 961.0f, 22.0f, 8, 0 },
    { 984.0f, 21.0f, 8, 0 },
    { 1.0f, 25.0f, 9, 0 },
    { 27.0f, 24.0f, 9, 0 },
    { 52.0f, 17.0f, 9, 0 },
    { 70.0f, 20.0f, 9, 0 },
    { 91.0f, 17.0f, 9, 0 },
    { 109.0f, 23.0f, 9, 0 },
    { 133.0f, 22.0f, 9, 0 },
    { 156.0f, 31.0f, 9, 0 },
    { 188.0f, 26.0f, 9, 0 },
    { 215.0f, 23.0f, 9, 0 },
    { 239.0f, 21.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { 798.0f, 28.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 },
    { 777.0f, 20.0f, 9, 0 },
    { -1.0f, 12.0f, 0, 0 }
};
static PfChar pf_data4[] = {
    { -1.0f, 7.0f, 0, 0 },
    { 14.0f, 7.0f, 5, 0 },
    { 1.0f, 9.0f, 6, 0 },
    { 35.0f, 13.0f, 5, 0 },
    { 48.0f, 13.0f, 5, 0 },
    { 61.0f, 19.0f, 5, 0 },
    { 80.0f, 19.0f, 5, 0 },
    { 118.0f, 5.0f, 5, 0 },
    { 24.0f, 7.0f, 6, 0 },
    { 31.0f, 7.0f, 6, 0 },
    { 93.0f, 16.0f, 6, 0 },
    { 81.0f, 12.0f, 6, 0 },
    { 107.0f, 6.0f, 4, 0 },
    { 1.0f, 13.0f, 5, 0 },
    { 113.0f, 6.0f, 4, 0 },
    { 67.0f, 14.0f, 6, 0 },
    { 74.0f, 15.0f, 3, 0 },
    { 89.0f, 10.0f, 3, 0 },
    { 99.0f, 15.0f, 3, 0 },
    { 1.0f, 15.0f, 4, 0 },
    { 16.0f, 15.0f, 4, 0 },
    { 31.0f, 15.0f, 4, 0 },
    { 46.0f, 16.0f, 4, 0 },
    { 62.0f, 14.0f, 4, 0 },
    { 76.0f, 16.0f, 4, 0 },
    { 92.0f, 15.0f, 4, 0 },
    { 10.0f, 7.0f, 6, 0 },
    { 17.0f, 7.0f, 6, 0 },
    { 1.0f, 17.0f, 7, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { 18.0f, 17.0f, 7, 0 },
    { 21.0f, 14.0f, 5, 0 },
    { 110.0f, 17.0f, 6, 0 },
    { 1.0f, 18.0f, 0, 0 },
    { 19.0f, 16.0f, 0, 0 },
    { 35.0f, 17.0f, 0, 0 },
    { 52.0f, 16.0f, 0, 0 },
    { 68.0f, 14.0f, 0, 0 },
    { 82.0f, 14.0f, 0, 0 },
    { 96.0f, 18.0f, 0, 0 },
    { 1.0f, 16.0f, 1, 0 },
    { 16.0f, 10.0f, 1, 0 },
    { 24.0f, 14.0f, 1, 0 },
    { 38.0f, 17.0f, 1, 0 },
    { 55.0f, 13.0f, 1, 0 },
    { 68.0f, 20.0f, 1, 0 },
    { 88.0f, 17.0f, 1, 0 },
    { 105.0f, 18.0f, 1, 0 },
    { 1.0f, 16.0f, 2, 0 },
    { 17.0f, 18.0f, 2, 0 },
    { 35.0f, 16.0f, 2, 0 },
    { 51.0f, 16.0f, 2, 0 },
    { 67.0f, 16.0f, 2, 0 },
    { 83.0f, 16.0f, 2, 0 },
    { 99.0f, 17.0f, 2, 0 },
    { 1.0f, 22.0f, 3, 0 },
    { 23.0f, 17.0f, 3, 0 },
    { 40.0f, 18.0f, 3, 0 },
    { 58.0f, 16.0f, 3, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { 99.0f, 19.0f, 5, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { 1.0f, 18.0f, 0, 0 },
    { 19.0f, 16.0f, 0, 0 },
    { 35.0f, 17.0f, 0, 0 },
    { 52.0f, 16.0f, 0, 0 },
    { 68.0f, 14.0f, 0, 0 },
    { 82.0f, 14.0f, 0, 0 },
    { 96.0f, 17.0f, 0, 0 },
    { 1.0f, 16.0f, 1, 0 },
    { 17.0f, 7.0f, 1, 0 },
    { 24.0f, 14.0f, 1, 0 },
    { 38.0f, 17.0f, 1, 0 },
    { 55.0f, 13.0f, 1, 0 },
    { 68.0f, 20.0f, 1, 0 },
    { 88.0f, 17.0f, 1, 0 },
    { 105.0f, 18.0f, 1, 0 },
    { 1.0f, 16.0f, 2, 0 },
    { 17.0f, 18.0f, 2, 0 },
    { 35.0f, 16.0f, 2, 0 },
    { 51.0f, 16.0f, 2, 0 },
    { 67.0f, 16.0f, 2, 0 },
    { 83.0f, 16.0f, 2, 0 },
    { 99.0f, 17.0f, 2, 0 },
    { 1.0f, 22.0f, 3, 0 },
    { 23.0f, 17.0f, 3, 0 },
    { 40.0f, 18.0f, 3, 0 },
    { 58.0f, 16.0f, 3, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { 50.0f, 17.0f, 6, 0 },
    { -1.0f, 7.0f, 0, 0 },
    { 38.0f, 12.0f, 6, 0 },
    { -1.0f, 7.0f, 0, 0 }
};
static PfPoint polygon_point[] = {
    { 0.0f, 0.0f, 10.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 10.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 10.0f, 0.1f, 1.0f },
    { 0.0f, 0.0f, 10.0f, 0.1f, 0.0f }
};
static Uint32 polygon_color[] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
static Uint32 polygon_offset[] = { 0, 0, 0, 0 };
static int euro_conv[] = { 75, 89, 80, 88, 79, 90, 85, 70, 76, 0, 0, 0, 0, 0, 0, 0 };
static Float pf_x = 0.0f;
static Float pf_y = 0.0f;
static PfChar *pf_data;
static int pf_font;
static int pf_15k_flag;
static Float pf_size_x;
static Float pf_size_y;
static Float pf_size_x_set;
static Float pf_aspect_ratio;
static Float pf_dy;
static Float pf_v;
static Float pf_inv_tex_u_size;
static char pf_str_buf[256];
static char *pf_str_ptr;
char *PF_STRING = pf_str_buf;
static sGfxTexture *gpEuroTex = NULL;

/*
================
InitProportionalText

flag_15k is set for a television, whose picture has half as many lines: heights and places from top to bottom are halved then.
================
*/
void InitProportionalText(int flag_15k)
{
    pf_15k_flag = flag_15k;
    pf_str_ptr = pf_str_buf;
    pf_str_buf[0] = '\0';
    pfSetFont(0);
    pfSetAspectRatio(1.0f);
    pfSize(1.0f, 1.0f);
}

/*
================
pfSetFont

Chooses one of the four fonts. A number that is too large gives the first one.
================
*/
void pfSetFont(int font)
{
    static int txn[4] = { 3, 0, 113, 118 };
    static PfChar *data[4] = { pf_data1, pf_data2, pf_data3, pf_data4 };
    static Float u_size[4] = { 0.0078125f, 0.00390625f, 0.0009765625f, 0.0078125f };
    static Float v[4] = { 16.0f, 32.0f, 32.0f, 16.0f };

    if (font < 0 || font >= 4) {
        font = 0;
    }

    pf_font = font;
    pf_data = data[font];
    pf_inv_tex_u_size = u_size[font];
    pf_v = v[font];
    pf_dy = pf_size_y * pf_v;
    if (pf_15k_flag) {
        pf_dy *= 0.5f;
    }
}

/*
================
pfLocate

Where the next character goes, in pixels of a picture of 640 by 480.
================
*/
void pfLocate(Float x, Float y)
{
    x *= pf_aspect_ratio;
    pf_x = x;
    if (pf_15k_flag) {
        pf_y = y * 0.5f;
    } else {
        pf_y = y;
    }
}

/*
================
pfSetZ

How far away the characters are, for what lies in front of what.
================
*/
void pfSetZ(Float z)
{
    int i;

    if (z <= 0.0f) {
        return;
    }

    z = 1.0f / z;
    for (i = 0; i < 4; i++) {
        polygon_point[i].z = z;
    }
}

/*
================
pfSize

Sets how wide and tall the characters are drawn.
================
*/
void pfSize(Float x, Float y)
{
    pf_size_x_set = x;
    pf_size_x = x * pf_aspect_ratio;
    pf_size_y = y;
    if (pf_15k_flag) {
        pf_dy = y * 0.5f * pf_v;
    } else {
        pf_dy = y * pf_v;
    }
}

/*
================
pfSetAspectRatio

Makes the characters wider or narrower and moves their places as well.
================
*/
void pfSetAspectRatio(Float aspect_ratio)
{
    pf_aspect_ratio = aspect_ratio;
    pf_size_x = pf_size_x_set * aspect_ratio;
}

/*
================
pfColor

The color of the four corners: left top, left bottom, right top, right bottom. pfPutc uses only the first.
================
*/
void pfColor(Uint32 lt, Uint32 lb, Uint32 rt, Uint32 rb)
{
    polygon_color[0] = lt;
    polygon_color[1] = lb;
    polygon_color[2] = rt;
    polygon_color[3] = rb;
}

/*
================
pfOffsetColor

A color that is added to that of the picture, for the four corners. pfPutc uses only the first.
================
*/
void pfOffsetColor(Uint32 lt, Uint32 lb, Uint32 rt, Uint32 rb)
{
    polygon_offset[0] = lt;
    polygon_offset[1] = lb;
    polygon_offset[2] = rt;
    polygon_offset[3] = rb;
}

/*
================
pfOffsetOff

Turns off the color added to the four corners of a character.
================
*/
void pfOffsetOff(void)
{
    polygon_offset[0] = polygon_offset[1] = polygon_offset[2] = polygon_offset[3] = 0;
}

/*
================
pfLength

How wide a text is in pixels, one character's size more than its characters take. The aspect ratio doesn't count.
================
*/
Float pfLength(char *str)
{
    Float length;
    char n;                                                 // our name

    for (length = 0.0f; *str; str++) {
        if (*str >= ' ') {
            n = *str - ' ';
            length += (pf_data[n].width - 1.0f) * pf_size_x_set;
        }
    }
    return length + pf_size_x_set;
}

/*
================
pfCleanString

Begins a new text in PF_STRING. pfAddChar, pfAddString and pfAddNumber write behind what is there.
================
*/
void pfCleanString(void)
{
    pf_str_ptr = pf_str_buf;
    pf_str_buf[0] = '\0';
}

/*
================
pfAddChar

Appends one character to PF_STRING.
================
*/
void pfAddChar(char c)
{
    *pf_str_ptr++ = c;
    *pf_str_ptr = '\0';
}

/*
================
pfAddString

Appends a text to PF_STRING.
================
*/
void pfAddString(char *str)
{
    while (*str) {
        *pf_str_ptr++ = *str++;
    }
    *pf_str_ptr = '\0';
}

/*
================
pfAddNumber

A number with zeros in front, so that it has at least `figure` digits.
================
*/
void pfAddNumber(int number, int figure)
{
    static int buf[32];
    int n;

    if (number < 0) {
        *pf_str_ptr++ = '-';
        number = -number;
    }

    for (n = 0;; n++) {
        if (number < 10) {
            buf[n++] = number;
            break;
        }
        buf[n] = number % 10;
        number /= 10;
    }

    if (figure - n > 0) {
        for (figure -= n; figure; figure--) {
            *pf_str_ptr++ = '0';
        }
    }

    do {
        n--;
        *pf_str_ptr++ = buf[n] + '0';
    } while (n);
    *pf_str_ptr = '\0';
}

/*
================
pfPutc

Draws one character and moves on to the place of the next. The codes 1 to 9 stand for European letters, which have a
picture of their own. A character that the font doesn't have only takes up its room
================
*/
void pfPutc(char c)
{
    static const Float top[11] = { 1.0f, 0.875f, 0.75f, 0.625f, 0.5f, 0.375f, 0.25f, 0.125f, 1.0f, 0.5f, 0.25f };
    static const Float btm[11] = { 0.875f, 0.75f, 0.625f, 0.5f, 0.375f, 0.25f, 0.125f, 0.0f, 0.5f };
    static int txn[4] = { 3, 0, 113, 118 };
    static float zoom_x = 0.125f;
    static float zoom_y[4] = { 0.125f, 0.125f, 0.25f, 0.125f };
    static unsigned long base_col = 0;
    static unsigned long offset_col = 0;
    Uint32 *color = polygon_color;                          // our name
    Uint32 *offset = polygon_offset;                        // our name
    int euro;                                               // our name
    NLsprarg sp;

    if (c >= ' ') {
        c -= ' ';
        if (pf_data[c].left < 0.0f) {
            pf_x += (pf_data[c].width - 1.0f) * pf_size_x;
            return;
        }
        euro = 0;
    } else {
        if (c < 1 || c > 9) {
            return;
        }
        c -= 1;
        c = euro_conv[c];
        if (pf_data[c].left < 0.0f) {
            pf_x += (pf_data[c].width - 1.0f) * pf_size_x;
            return;
        }
        if (!gpEuroTex) {
            gpEuroTex = Res_Load("st_mode_ascii16_b.tex", NULL, "Euro Font");
            Gfx_TexConstruct(gpEuroTex);
        }
        euro = 1;
    }

    polygon_point[0].x = polygon_point[1].x = pf_x;
    polygon_point[2].x = polygon_point[3].x = pf_x + pf_data[c].width * pf_size_x;
    polygon_point[0].y = polygon_point[2].y = pf_y;
    polygon_point[1].y = polygon_point[3].y = pf_y + pf_dy;
    polygon_point[0].u = polygon_point[1].u = pf_data[c].left * pf_inv_tex_u_size;
    polygon_point[2].u = polygon_point[3].u = (pf_data[c].left + pf_data[c].width) * pf_inv_tex_u_size;
    polygon_point[0].v = polygon_point[2].v = top[pf_data[c].column];
    polygon_point[1].v = polygon_point[3].v = btm[pf_data[c].column];
    pf_x += (pf_data[c].width - 1.0f) * pf_size_x;

    if (euro) {
        sp.sprno = (NLsint32) gpEuroTex | 0x80000000;
    } else {
        sp.sprno = txn[pf_font];
    }
    sp.x = pf_x - pf_data[c].width * pf_size_x * 0.5f;
    sp.y = pf_y;
    if (pf_font == 0) {
        sp.y += 1.0f;
    }
    sp.z = polygon_point[0].z - 0.1f;
    sp.zm_x = pf_data[c].width * pf_inv_tex_u_size * pf_size_x;
    sp.zm_y = zoom_y[pf_font] * pf_size_y;
    // all of the European letters but one reach 4 lines higher. guess: for their accents
    if (euro && c != 70) {
        sp.u0 = pf_data[c].left * pf_inv_tex_u_size;
        sp.v0 = 1.0f - (top[pf_data[c].column] + 0.03125f);
        sp.u1 = (pf_data[c].left + pf_data[c].width) * pf_inv_tex_u_size;
        sp.v1 = 1.0f - btm[pf_data[c].column];
        if (c == 76) {
            sp.u1 += 0.015625f;
        }
    } else {
        sp.u0 = pf_data[c].left * pf_inv_tex_u_size;
        sp.v0 = 1.0f - top[pf_data[c].column];
        sp.u1 = (pf_data[c].left + pf_data[c].width) * pf_inv_tex_u_size;
        sp.v1 = 1.0f - btm[pf_data[c].column];
    }
    if (euro && c != 70) {
        sp.y -= 4.0f;
        sp.zm_y *= (sp.v0 - sp.v1) / (sp.v0 - sp.v1 + 0.03125f);
    }
    sp.ang = 0;
    sp.trnsl = 1.0f;
    sp.attr = 0x20706;
    sp.listType = 2;
    sp.base_color = color[0];
    sp.offset_color = offset[0];
    nlSprPut(&sp);
}

/*
================
pfPuts

Draws a text from where pfLocate has set the place.
================
*/
void pfPuts(char *str)
{
    while (*str) {
        pfPutc(*str++);
    }
}

/*
================
pfSetFilterMode

Does nothing here.
================
*/
void pfSetFilterMode(int flag)
{
}

/*
================
pfPutSEGALogo

Sega's logo is a character of the second font, 1.6 times as high as the others
================
*/
void pfPutSEGALogo(void)
{
    int font;

    font = pf_font;
    pfSetFont(1);
    pf_v = 64.0f;
    pfSize(1.0f, 1.6f);
    if (pf_15k_flag) {
        pf_dy = pf_size_y * pf_v * 0.5f;
    } else {
        pf_dy = pf_size_y * pf_v;
    }
    pfPutc(127);
    pfSetFont(font);
    pfSize(1.0f, 1.0f);
}
