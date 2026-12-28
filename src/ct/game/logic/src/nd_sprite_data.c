// nd_sprite_data.c -- the numbers of the pictures: digits in several styles, letters, names, faces, headings

#include "common.h"

const int Ranking_Ascii_Table[] = {
    42, 53, 42, 42, 42, 42, 50, 42, 42, 42, 34, 42, 42, 42, 52, 42, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 42, 42,
    42, 42, 42, 64, 51, 20, 21, 23, 24, 25, 27, 28, 29, 30, 31, 32, 33, 35, 36, 37, 38, 39, 40, 41, 43, 44, 45, 46,
    47, 48, 49
};
int Num_Ranking_Ascii = 59;
const int Numeric[] = { txn_ST_Ascii_No_0, txn_ST_Ascii_No_1, txn_ST_Ascii_No_2, txn_ST_Ascii_No_3, txn_ST_Ascii_No_4, txn_ST_Ascii_No_5, txn_ST_Ascii_No_6, txn_ST_Ascii_No_7, txn_ST_Ascii_No_8, txn_ST_Ascii_No_9 };
const int NumericT[] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
const int NumericM[] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
const int NumericSub[] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 };
const int NumericROJ[] = { txn_ST_Ascii_No_0, txn_ST_Ascii_No_1, txn_ST_Ascii_No_2, txn_ST_Ascii_No_3, txn_ST_Ascii_No_4, txn_ST_Ascii_No_5, txn_ST_Ascii_No_6, txn_ST_Ascii_No_7, txn_ST_Ascii_No_8, txn_ST_Ascii_No_9 };
const int NumericPass[] = { txn_ST_Ascii_No_0, txn_ST_Ascii_No_1, txn_ST_Ascii_No_2, txn_ST_Ascii_No_3, txn_ST_Ascii_No_4, txn_ST_Ascii_No_5, txn_ST_Ascii_No_6, txn_ST_Ascii_No_7, txn_ST_Ascii_No_8, txn_ST_Ascii_No_9 };
const int NumericRes[] = { 65, 66, 67, 68, 69, 70, 71, 72, 73, 74 };
const int NumericRank[] = { 80, 81, 82, 83, 84, 85, 86, 87, 88, 89 };
const int Rank_DrvrName[] = { txn_ST_R_B_Axel, txn_ST_R_B_BDJ, txn_ST_R_B_Gena, txn_ST_R_B_Gus };
const int Result_Logo[] = { txn_ST_R_Ascii_t_R, txn_ST_R_Ascii_t_E, txn_ST_R_Ascii_t_S, txn_ST_R_Ascii_t_U, txn_ST_R_Ascii_t_L, txn_ST_R_Ascii_t_T };
const int Result_Face[] = { 94, 95, 97, 96 };
const int Result_Name[] = { txn_ST_R_Ascii_AX, txn_ST_R_Ascii_BDJ, txn_ST_R_Ascii_GN, txn_ST_R_Ascii_GS };
const int ScoreLevel[] = { txn_ST_R_C_S, txn_ST_R_C_A, txn_ST_R_C_B, txn_ST_R_C_C, txn_ST_R_C_D, txn_ST_Result_NL };
const NLmatrix spr = { { 0.0f } };
