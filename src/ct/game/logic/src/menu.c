// menu.c -- the menus, the windows that come up over the game, and the records of the four players

#include "common.h"

void Rdr_AANoClearEnable(int enable);                       // functions.h says why these two aren't there
void callLoadData(int check);

// MenuSystem.flag
#define MENU_BACK 0x1                                       // our names. The menu above comes next, or the end
#define MENU_OPEN 0x2                                       // it comes in
#define MENU_READY 0x4                                      // it takes the buttons
#define MENU_CLOSE 0x8                                      // it goes out

// MenuInterface.press and .on: the buttons, whatever controller they are on
#define BTN_START 0x1                                       // our names
#define BTN_OK 0x2
#define BTN_CANCEL 0x4
#define BTN_UP 0x8
#define BTN_DOWN 0x10
#define BTN_LEFT 0x20
#define BTN_RIGHT 0x40
#define BTN_X 0x80                                          // by their names on the Dreamcast's controller
#define BTN_Y 0x100
#define BTN_L 0x200
#define BTN_R 0x400

// our name: the buttons of the Dreamcast's controller in sw as those above
#define MENU_BUTTONS(sw) \
    ((((sw) & PDD_DGT_ST) ? BTN_START : 0) | (((sw) & PDD_DGT_KU) ? BTN_UP : 0) | (((sw) & PDD_DGT_KD) ? BTN_DOWN : 0) \
        | (((sw) & PDD_DGT_KL) ? BTN_LEFT : 0) | (((sw) & PDD_DGT_KR) ? BTN_RIGHT : 0) | (((sw) & PDD_DGT_TX) ? BTN_X : 0) \
        | (((sw) & PDD_DGT_TY) ? BTN_Y : 0) | (((sw) & PDD_DGT_TL) ? BTN_L : 0) | (((sw) & PDD_DGT_TR) ? BTN_R : 0) \
        | (((sw) & PDD_DGT_TY) ? BTN_CANCEL : 0) | (((sw) & PDD_DGT_ST) ? BTN_OK : 0) | (((sw) & PDD_DGT_TA) ? BTN_OK : 0))

#define BIKE_STOP 30.0f                                     // our name. YouGotBikeFunc: when bikeTimer is there the bicycle has arrived

// SetScreen: how dark the picture behind the menu is
#define SCREEN_INIT 0                                       // our names
#define SCREEN_CLEAR 1                                      // these three at once
#define SCREEN_BLACK 2
#define SCREEN_DIM 3
#define SCREEN_TO_CLEAR 4                                   // these little by little
#define SCREEN_TO_BLACK 5
#define SCREEN_TO_DIM 6

// SetWindow: the windows that come up over the menu or the game
#define WINDOW_NONE 0                                       // our names
#define WINDOW_PAUSE 1
#define WINDOW_RETRY 2
#define WINDOW_GO_BACK_MENU 3
#define WINDOW_LOAD 4
#define WINDOW_SAVE 5
#define WINDOW_MISS_ACCESS 6
#define WINDOW_NO_VMS 7
#define WINDOW_NO_BLOCK 8
#define WINDOW_NO_SAVE_GAME 9
#define WINDOW_RECORD_ENTRY 10
#define WINDOW_NAME_SELECT 11
#define WINDOW_NAME_DELETE 12
#define WINDOW_NAME_ENTRY 13
#define WINDOW_NAME_WARNING 14
#define WINDOW_BOX_ADVICE 15
#define WINDOW_GOT_BIKE 16
#define WINDOW_NO_MC_SAVE 17
#define WINDOW_LANGUAGE 18
#define WINDOW_LOADED 19
#define WINDOW_SAVED 20
#define WINDOW_UNFORMATTED 21

struct _stringname {
    float x;
    float y;
    float scale;
    char name[32];
};

static void selectNameFunc(int flag, int mode);
static void selectCharaFunc(int flag, int mode);
static void selectTimeSetFunc(int flag, int mode);
static void selectDifficultyFunc(int flag, int mode);
static void selectVolumeFunc(int flag, int mode);
static void selectAudioFunc(int flag, int mode);
static void selectVibrationFunc(int flag, int mode);
static void selectTypeFunc(int flag, int mode);
static void putRecordFunc(int flag, int mode);
static void putRecordEasyFunc(int flag, int mode);
static void ExitWinMenuAllFunc(void);
static void ExitWinMenuFunc(void);
static void GoBackGameFunc(void);
static void GoBackMenuFunc(void);
static void LoadBackupFunc(void);
static void SaveBackupFunc(void);
static void WarningNoMCSaveFunc(void);
static void ReportMemoryCardIsUnformatted(void);
static void ReportLoadSuccessfulFunc(void);
static void ReportSaveSuccessfulFunc(void);
static void WarningMissAccessFunc(void);
static void WarningNoVMSFunc(void);
static void WarningNoBlockFunc(void);
static void WarningNoSaveGameFunc(void);
static void PauseOnGameFunc(void);
static void ConfirmQuitGameFunc(void);
static void ConfirmRestartGameFunc(void);
static void PauseRetryFunc(void);
static void RecordEntryFunc(void);
static void NameSelectFunc(void);
static void NameDeleteReadyFunc(void);
static void NameDeleteEndFunc(void);
static void NameEntryFunc(void);
static void NameEntryReadyFunc(void);
static void NameEntryEndFunc(void);
static void NameEntryWarningFunc(void);
static void BoxAdviceFunc(void);
static void YouGotBikeFunc(void);
static void GameStartFunc(void);
static void ExitMenuFunc(void);
static void PutRecordFunc(void);
static void DeviceFunc(void);
static void SelectRuleFunc(void);
static void SelectMiniGameFunc(void);
static void OptionFunc(void);
static void RecordFunc(void);
static void SaveLoadFunc(void);
static void MainMenuFunc(void);
static int CT_GetPS2DefaultLanguage(void);
static void LanguageMenuFunc(void);
static void init_Menu(void);
static void exec_Menu(void);
static void callGoBackAdvertise(void);
static int GetLanguageNo(int select);
static void NameEntrySimple(int init);
static void SecretFunc(int init);

static int modeCounter = 0;
static int windowCounter = 0;
static VOICEENTRY VoiceTbl[] = {
    { 0, 0, 0x7FFFFFFF },
    { 0, 0, 0 }
};
static int yesno = 1;
int gNameEntryLRPos = 100;
int gNameEntryUDPos = 340;
int gNameEntryTriPos = 117;
int gNameEntryXPos = 356;
int gNameEntryYPos1 = 404;
int gNameEntryYPos2 = 440;
Uint32 gNewYPos1 = 180;
Uint32 gNewYPos2 = 244;
static const Uint rcdBoxDefaultTop[16][3] = {
    { 17000, 16000, 15000 },
    { 1000, 1500, 2000 },
    { 3200, 3800, 4500 },
    { 2800, 2900, 3000 },
    { 25, 20, 15 },
    { 2800, 3100, 3500 },
    { 3200, 3600, 4000 },
    { 1950, 2150, 2500 },
    { 10000, 10500, 11000 },
    { 3800, 4200, 4500 },
    { 5000, 10000, 11000 },
    { 3600, 3800, 4000 },
    { 50, 40, 30 },
    { 2000, 2200, 2500 },
    { 13000, 13500, 14000 },
    { 35000, 35500, 40000 }
};
static const MenuFunction ExitWinMenuAll_funcTable[] = { { (int) ExitWinMenuAllFunc, 0 } };
static const MenuFunction ExitWinMenu_funcTable[] = { { (int) ExitWinMenuFunc, 0 } };
static const MenuFunction GoBackGame_funcTable[] = { { (int) GoBackGameFunc, 0 } };
static const MenuFunction GoBackMenu_funcTable[] = { { (int) GoBackMenuFunc, 0 } };
static const MenuFunction LoadBackup_funcTable[] = {
    { (int) LoadBackupFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction SaveBackup_funcTable[] = {
    { (int) SaveBackupFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction WarningMissAccess_funcTable[] = {
    { (int) WarningMissAccessFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction WarningNoVMS_funcTable[] = {
    { (int) WarningNoVMSFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction WarningNoBlock_funcTable[] = {
    { (int) WarningNoBlockFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction WarningNoSaveGame_funcTable[] = {
    { (int) WarningNoSaveGameFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction NameEntryWarning_funcTable[] = { { (int) NameEntryWarningFunc, 0 } };
static const MenuFunction NameDeleteEnd_funcTable[] = {
    { (int) NameDeleteEndFunc, 0 },
    { (int) ExitWinMenuAll_funcTable, 0 }
};
static const MenuFunction NameDeleteReady_funcTable[] = {
    { (int) NameDeleteReadyFunc, 2 },
    { (int) NameDeleteEnd_funcTable, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction NameEntryEnd_funcTable[] = {
    { (int) NameEntryEndFunc, 0 },
    { (int) ExitWinMenuAll_funcTable, 0 }
};
static const MenuFunction NameEntryReady_funcTable[] = {
    { (int) NameEntryReadyFunc, 2 },
    { (int) NameEntryEnd_funcTable, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction NameEntry_funcTable[] = {
    { (int) NameEntryFunc, 1 },
    { (int) NameEntryReady_funcTable, 0 }
};
static const MenuFunction NameSelect_funcTable[] = {
    { (int) NameSelectFunc, 4 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 }
};
static const MenuFunction RecordEntry_funcTable[] = {
    { (int) RecordEntryFunc, 6 },
    { (int) NameEntryEnd_funcTable, 0 },
    { (int) NameEntryEnd_funcTable, 0 },
    { (int) NameEntryEnd_funcTable, 0 },
    { (int) NameEntryEnd_funcTable, 0 },
    { 0, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction BoxAdvice_funcTable[] = {
    { (int) BoxAdviceFunc, 1 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction YouGotBike_funcTable[] = {
    { (int) YouGotBikeFunc, 1 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction PauseRetry_funcTable[] = {
    { (int) PauseRetryFunc, 2 },
    { (int) GoBackGame_funcTable, 0 },
    { (int) GoBackMenu_funcTable, 0 }
};
static const MenuFunction ConfirmQuitGame_funcTable[] = {
    { (int) ConfirmQuitGameFunc, 2 },
    { (int) GoBackMenu_funcTable, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction ConfirmRestartGame_funcTable[] = {
    { (int) ConfirmRestartGameFunc, 2 },
    { (int) GoBackGame_funcTable, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction PauseOnGame_funcTable[] = {
    { (int) PauseOnGameFunc, 4 },
    { (int) ExitWinMenu_funcTable, 0 },
    { (int) ConfirmRestartGame_funcTable, 0 },
    { (int) ConfirmQuitGame_funcTable, 0 },
    { 0, (int) selectVibrationFunc }
};
static const MenuFunction WarningNoMCSave_funcTable[] = {
    { (int) WarningNoMCSaveFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction ReportLoadSuccessful_funcTable[] = {
    { (int) ReportLoadSuccessfulFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction ReportSaveSuccessful_funcTable[] = {
    { (int) ReportSaveSuccessfulFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction ReportMemoryCardIsUnformatted_funcTable[] = {
    { (int) ReportMemoryCardIsUnformatted, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction GameStart_funcTable[] = { { (int) GameStartFunc, 0 } };
static const MenuFunction ExitMenu_funcTable[] = { { (int) ExitMenuFunc, 0 } };
static const MenuFunction SelectRule_funcTable[6] = {
    { (int) SelectRuleFunc, 5 },
    { (int) GameStart_funcTable, 0 },
    { (int) GameStart_funcTable, 0 },
    { (int) GameStart_funcTable, 0 },
    { (int) GameStart_funcTable, 0 },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction SelectMiniGame_funcTable[20] = {
    { (int) SelectMiniGameFunc, 19 },
    { 0, (int) selectNameFunc },
    { 0, (int) selectCharaFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) GameStart_funcTable, (int) putRecordEasyFunc },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction Device_funcTable[] = {
    { (int) DeviceFunc, 2 },
    { 0, (int) selectTypeFunc },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction LanguageMenu_funcTable[] = {
    { (int) LanguageMenuFunc, 0 },
    { (int) ExitWinMenu_funcTable, 0 }
};
static const MenuFunction Option_funcTable[10] = {
    { (int) OptionFunc, 9 },
    { 0, (int) selectTimeSetFunc },
    { 0, (int) selectDifficultyFunc },
    { 0, (int) selectDifficultyFunc },
    { 0, (int) selectAudioFunc },
    { 0, (int) selectVolumeFunc },
    { 0, (int) selectVolumeFunc },
    { (int) Device_funcTable, 0 },
    { 0, (int) selectVibrationFunc },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction PutRecord_funcTable[] = {
    { (int) PutRecordFunc, 4 },
    { 0, (int) putRecordFunc },
    { 0, (int) putRecordFunc },
    { 0, (int) putRecordFunc },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction Record_funcTable[7] = {
    { (int) RecordFunc, 6 },
    { (int) PutRecord_funcTable, 0 },
    { (int) PutRecord_funcTable, 0 },
    { (int) PutRecord_funcTable, 0 },
    { (int) PutRecord_funcTable, 0 },
    { (int) PutRecord_funcTable, 0 },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction SaveLoad_funcTable[7] = {
    { (int) SaveLoadFunc, 6 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { (int) ExitMenu_funcTable, 0 }
};
static const MenuFunction MainMenu_funcTable[8] = {
    { (int) MainMenuFunc, 7 },
    { (int) SelectRule_funcTable, 0 },
    { (int) SelectRule_funcTable, 0 },
    { (int) SelectMiniGame_funcTable, 0 },
    { (int) Option_funcTable, 0 },
    { (int) Record_funcTable, 0 },
    { (int) SaveLoad_funcTable, 0 },
    { (int) ExitMenu_funcTable, 0 }
};
static StringMenu PauseRetry_strmTbl[] = {
    { 320.0f, 232.0f, 1.0f, "yes" },
    { 320.0f, 280.0f, 1.0f, "no" },
    { 320.0f, 148.0f, 1.0f, "try again ?" }
};
static StringMenu PauseOnGame_strmTbl[] = {
    { 290.0f, 192.0f, 1.0f, "RESUME" },
    { 290.0f, 212.0f, 1.0f, "RESTART" },
    { 290.0f, 232.0f, 1.0f, "QUIT" },
    { 290.0f, 252.0f, 1.0f, "VIBRATION" }
};
static StringMenu vibrationPause_strmTbl[] = {
    { 400.0f, 252.0f, 1.0f, "   - OFF" },
    { 400.0f, 252.0f, 1.0f, " - ON" }
};
static StringMenu ReadySet_strmTbl[] = {
    { 308.0f, 280.0f, 1.0f, "YES" },
    { 312.0f, 312.0f, 1.0f, "NO" }
};
static StringMenu SelectRule_strmTbl[] = {
    { 224.0f, 176.0f, 1.0f, "PLAY  BY ARCADE RULES" },
    { 272.0f, 212.0f, 1.0f, "WORK  FOR   3 MINUTES" },
    { 320.0f, 248.0f, 1.0f, "WORK  FOR   5 MINUTES" },
    { 368.0f, 284.0f, 1.0f, "WORK  FOR  10 MINUTES" },
    { 504.0f, 320.0f, 1.0f, "EXIT" }
};
static StringMenu SelectName_strmTbl[] = {
    { 232.0f, 112.0f, 1.0f, "         " },
    { 232.0f, 112.0f, 1.0f, "         " },
    { 232.0f, 112.0f, 1.0f, "         " },
    { 232.0f, 112.0f, 1.0f, "         " }
};
static StringMenu SelectChara_strmTbl[] = {
    { 232.0f, 152.0f, 1.0f, "AXEL" },
    { 232.0f, 152.0f, 1.0f, "B.D.JOE" },
    { 232.0f, 152.0f, 1.0f, "GENA" },
    { 232.0f, 152.0f, 1.0f, "GUS" },
    { 232.0f, 152.0f, 1.0f, "" },
    { 232.0f, 152.0f, 1.0f, "" },
    { 232.0f, 152.0f, 1.0f, "" },
    { 232.0f, 152.0f, 1.0f, "" }
};
static StringMenu SelectMiniGame_strmTbl[] = {
    { 96.0f, 112.0f, 1.0f, "YOUR NAME" },
    { 80.0f, 152.0f, 1.0f, "CABBIE" },
    { 48.0f, 200.0f, 1.0f, "1-1" },
    { 48.0f, 240.0f, 1.0f, "1-2" },
    { 48.0f, 280.0f, 1.0f, "1-3" },
    { 48.0f, 320.0f, 1.0f, "1-S" },
    { 120.0f, 200.0f, 1.0f, "2-1" },
    { 120.0f, 240.0f, 1.0f, "2-2" },
    { 120.0f, 280.0f, 1.0f, "2-3" },
    { 120.0f, 320.0f, 1.0f, "2-S" },
    { 192.0f, 200.0f, 1.0f, "3-1" },
    { 192.0f, 240.0f, 1.0f, "3-2" },
    { 192.0f, 280.0f, 1.0f, "3-3" },
    { 192.0f, 320.0f, 1.0f, "3-S" },
    { 264.0f, 200.0f, 1.0f, "S-1" },
    { 264.0f, 240.0f, 1.0f, "S-2" },
    { 264.0f, 280.0f, 1.0f, "S-3" },
    { 264.0f, 320.0f, 1.0f, "S-S" },
    { 80.0f, 368.0f, 1.0f, "EXIT" }
};
static StringMenu timeSetting_strmTbl[] = {
    { 478.0f, 112.0f, 1.0f, "70" },
    { 478.0f, 112.0f, 1.0f, "65" },
    { 478.0f, 112.0f, 1.0f, "60" },
    { 478.0f, 112.0f, 1.0f, "55" },
    { 478.0f, 112.0f, 1.0f, "50" },
    { 478.0f, 112.0f, 1.0f, "45" },
    { 478.0f, 112.0f, 1.0f, "40" },
    { 478.0f, 112.0f, 1.0f, "35" }
};
static StringMenu audio_strmTbl[] = {
    { 478.0f, 214.0f, 1.0f, "STEREO" },
    { 478.0f, 214.0f, 1.0f, "MONO" }
};
static StringMenu vibration_strmTbl[] = {
    { 478.0f, 350.0f, 1.0f, "OFF" },
    { 478.0f, 350.0f, 1.0f, "ON" }
};
static StringMenu deviceAssignList_strmTbl[] = {
    { 24.0f, 0.0f, 1.0f, "Horn" },
    { 24.0f, 0.0f, 1.0f, "" },
    { -52.0f, -8.0f, 1.0f, "left analog stick / directional" },
    { 24.0f, 8.0f, 1.0f, "buttons for steering" },
    { 24.0f, 0.0f, 1.0f, "Accelerator" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "Brake" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "D gear" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "R gear" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, -8.0f, 1.0f, "Confirm" },
    { 24.0f, 8.0f, 1.0f, "destination" }
};
static SpriteBlock deviceAssignPad_Tbl_JAP[] = {
    { txn_ST_L2but_icon, 0, 1, 198, 136 },
    { txn_ST_R2but_icon, 0, 1, 443, 136 },
    { txn_ST_O_buttonps2, 0, 1, 508, 264 },
    { txn_ST_X_buttonps2, 0, 1, 508, 296 },
    { txn_ST_Tri_buttonps2, 0, 1, 508, 200 },
    { txn_ST_Squ_buttonps2, 0, 1, 508, 232 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock deviceAssignPad_Tbl_ENG[] = {
    { txn_ST_L2but_icon, 0, 1, 198, 136 },
    { txn_ST_R2but_icon, 0, 1, 443, 136 },
    { txn_ST_O_buttonps2, 0, 1, 508, 264 },
    { txn_ST_X_buttonps2, 0, 1, 508, 296 },
    { txn_ST_Tri_buttonps2, 0, 1, 508, 200 },
    { txn_ST_Squ_buttonps2, 0, 1, 508, 232 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock deviceAssignPad_Tbl_GER[] = {
    { txn_ST_L2but_icon_DE, 0, 1, 198, 136 },
    { txn_ST_R2but_icon_DE, 0, 1, 443, 136 },
    { txn_ST_O_buttonps2_DE, 0, 1, 476, 264 },
    { txn_ST_X_buttonps2_DE, 0, 1, 476, 296 },
    { txn_ST_Tri_buttonps2_DE, 0, 1, 476, 200 },
    { txn_ST_Squ_buttonps2_DE, 0, 1, 476, 232 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock deviceAssignPad_Tbl_FRE[] = {
    { txn_ST_L2but_icon_FR, 0, 1, 198, 136 },
    { txn_ST_R2but_icon_FR, 0, 1, 443, 136 },
    { txn_ST_O_buttonps2_FR, 0, 1, 508, 264 },
    { txn_ST_X_buttonps2_FR, 0, 1, 508, 296 },
    { txn_ST_Tri_buttonps2_FR, 0, 1, 508, 200 },
    { txn_ST_Squ_buttonps2_FR, 0, 1, 508, 232 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock deviceAssignPad_Tbl_SPA[] = {
    { txn_ST_L2but_icon_SP, 0, 1, 198, 136 },
    { txn_ST_R2but_icon_SP, 0, 1, 443, 136 },
    { txn_ST_O_buttonps2_SP, 0, 1, 508, 264 },
    { txn_ST_X_buttonps2_SP, 0, 1, 508, 296 },
    { txn_ST_Tri_buttonps2_SP, 0, 1, 508, 200 },
    { txn_ST_Squ_buttonps2_SP, 0, 1, 508, 232 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *deviceAssignPad_Tbl[] = {
    deviceAssignPad_Tbl_JAP, deviceAssignPad_Tbl_ENG, deviceAssignPad_Tbl_GER, deviceAssignPad_Tbl_FRE,
    deviceAssignPad_Tbl_SPA
};
static StringMenu deviceAssignPad_strmTbl[] = {
    { 96.0f, 128.0f, 1.0f, "" },
    { 448.0f, 128.0f, 1.0f, "" },
    { 508.0f, 256.0f, 1.0f, "" },
    { 508.0f, 288.0f, 1.0f, "" },
    { 96.0f, 280.0f, 1.0f, "" },
    { 508.0f, 192.0f, 1.0f, "" },
    { 508.0f, 224.0f, 1.0f, "" }
};
static StringMenu deviceAssignPad_strmTbl_French[] = {
    { 80.0f, 128.0f, 1.0f, "" },
    { 448.0f, 128.0f, 1.0f, "" },
    { 508.0f, 256.0f, 1.0f, "" },
    { 508.0f, 288.0f, 1.0f, "" },
    { 96.0f, 280.0f, 1.0f, "" },
    { 508.0f, 192.0f, 1.0f, "" },
    { 508.0f, 224.0f, 1.0f, "" }
};
static StringMenu deviceAssignPad_strmTbl_German[] = {
    { 64.0f, 128.0f, 1.0f, "" },
    { 448.0f, 128.0f, 1.0f, "" },
    { 476.0f, 256.0f, 1.0f, "" },
    { 476.0f, 288.0f, 1.0f, "" },
    { 96.0f, 280.0f, 1.0f, "" },
    { 476.0f, 192.0f, 1.0f, "" },
    { 476.0f, 224.0f, 1.0f, "" }
};
static StringMenu deviceAssignPad_strmTbl_Spanish[] = {
    { 74.0f, 128.0f, 1.0f, "" },
    { 448.0f, 128.0f, 1.0f, "" },
    { 508.0f, 256.0f, 1.0f, "" },
    { 508.0f, 288.0f, 1.0f, "" },
    { 96.0f, 280.0f, 1.0f, "" },
    { 508.0f, 192.0f, 1.0f, "" },
    { 508.0f, 224.0f, 1.0f, "" }
};
static StringMenu deviceAssignRC_strmTbl[] = {
    { 88.0f, 120.0f, 1.0f, "L" },
    { 448.0f, 120.0f, 1.0f, "R" },
    { 88.0f, 200.0f, 1.0f, "B" },
    { 448.0f, 200.0f, 1.0f, "A" },
    { 88.0f, 160.0f, 1.0f, "-" },
    { 448.0f, 160.0f, 1.0f, "+" }
};
static int deviceAssignPad_typeTable[][7] = {
    { 3, 2, 4, 5, 1, 0, 6 },
    { 5, 4, 3, 2, 1, 0, 6 }
};
static int deviceAssignRC_typeTable[][6] = {
    { 3, 2, 6, 0, 5, 4 },
    { 3, 2, 5, 4, 6 }
};
static StringMenu deviceType_strmTbl[] = {
    { 320.0f, 332.0f, 1.0f, "A" },
    { 320.0f, 332.0f, 1.0f, "B" }
};
static StringMenu Device_strmTbl[] = {
    { 140.0f, 332.0f, 1.0f, "TYPE" },
    { 140.0f, 368.0f, 1.0f, "EXIT" }
};
static StringMenu Option_strmTbl[] = {
    { 184.0f, 112.0f, 1.0f, "TIME SETTING" },
    { 184.0f, 146.0f, 1.0f, "TIME DIFFICULTY" },
    { 184.0f, 180.0f, 1.0f, "TRAFFIC DIFFICULTY" },
    { 184.0f, 214.0f, 1.0f, "AUDIO" },
    { 184.0f, 248.0f, 1.0f, "MUSIC VOLUME" },
    { 184.0f, 282.0f, 1.0f, "SE VOLUME" },
    { 184.0f, 316.0f, 1.0f, "CONTROLLER SETTING" },
    { 184.0f, 350.0f, 1.0f, "VIBRATION" },
    { 96.0f, 384.0f, 1.0f, "EXIT" }
};
static StringMenu Record_strmTbl[] = {
    { 200.0f, 160.0f, 1.0f, "TOTAL  RECORDS" },
    { 248.0f, 196.0f, 1.0f, "         RECORDS" },
    { 296.0f, 232.0f, 1.0f, "         RECORDS" },
    { 344.0f, 268.0f, 1.0f, "         RECORDS" },
    { 392.0f, 304.0f, 1.0f, "         RECORDS" },
    { 504.0f, 340.0f, 1.0f, "EXIT" }
};
static StringMenu PutRecord_strmTbl[] = {
    { 60.0f, 112.0f, 1.0f, "AC" },
    { 60.0f, 148.0f, 1.0f, "OR" },
    { 60.0f, 184.0f, 1.0f, "CB" },
    { 60.0f, 220.0f, 1.0f, "EXIT" }
};
static StringMenu selectRule_strmTbl[] = {
    { 144.0f, 104.0f, 1.0f, "PLAY  BY ARCADE RULES" },
    { 144.0f, 104.0f, 1.0f, "WORK  FOR   3 MINUTES" },
    { 144.0f, 104.0f, 1.0f, "WORK  FOR   5 MINUTES" },
    { 144.0f, 104.0f, 1.0f, "WORK  FOR  10 MINUTES" }
};
static StringMenu crazyBoxName1_strmTbl[] = {
    { 144.0f, 104.0f, 1.0f, "(1-1)  CRAZY JUMP" },
    { 144.0f, 104.0f, 1.0f, "(1-3)  CRAZY BALLOONS" },
    { 144.0f, 104.0f, 1.0f, "(2-1)  CRAZY DRIFT" },
    { 144.0f, 104.0f, 1.0f, "(2-3)  CRAZY BOUND" },
    { 144.0f, 104.0f, 1.0f, "(3-1)  CRAZY RUSH" },
    { 144.0f, 104.0f, 1.0f, "(3-3)  CRAZY POLE" },
    { 144.0f, 104.0f, 1.0f, "(S-1)  CRAZY THROUGH" },
    { 144.0f, 104.0f, 1.0f, "(S-3)  CRAZY PARTY" }
};
static StringMenu crazyBoxName2_strmTbl[] = {
    { 144.0f, 248.0f, 1.0f, "(1-2)  CRAZY FLAG" },
    { 144.0f, 248.0f, 1.0f, "(1-S)  CRAZY BOWLING" },
    { 144.0f, 248.0f, 1.0f, "(2-2)  CRAZY TURN" },
    { 144.0f, 248.0f, 1.0f, "(2-S)  CRAZY ZIGZAG" },
    { 144.0f, 248.0f, 1.0f, "(3-2)  CRAZY JAM" },
    { 144.0f, 248.0f, 1.0f, "(3-S)  CRAZY ZIGZAG 2  " },
    { 144.0f, 248.0f, 1.0f, "(S-2)  CRAZY PARKING" },
    { 144.0f, 248.0f, 1.0f, "(S-S)  CRAZY ATTACK" }
};
static StringMenu SaveLoad_strmTbl[] = {
    { 144.0f, 136.0f, 1.0f, "SAVE" },
    { 144.0f, 172.0f, 1.0f, "LOAD" },
    { 144.0f, 236.0f, 1.0f, "ENTER NAME" },
    { 144.0f, 272.0f, 1.0f, "DELETE NAME" },
    { 144.0f, 308.0f, 1.0f, "MODIFY NAME" },
    { 80.0f, 344.0f, 1.0f, "EXIT" }
};
static StringMenu MainMenu_strmTbl[] = {
    { 176.0f, 144.0f, 1.0f, "ARCADE" },
    { 224.0f, 180.0f, 1.0f, "ORIGINAL" },
    { 272.0f, 216.0f, 1.0f, "CRAZY BOX" },
    { 320.0f, 252.0f, 1.0f, "OPTIONS" },
    { 368.0f, 288.0f, 1.0f, "RECORDS" },
    { 416.0f, 324.0f, 1.0f, "SAVE & LOAD" },
    { 528.0f, 360.0f, 1.0f, "EXIT" }
};
static String CrazyBoxName_strTbl[] = {
    { "SELECT NAME" },
    { "PROFILE" },
    { "1-1  CRAZY JUMP" },
    { "1-2  CRAZY FLAG" },
    { "1-3  CRAZY BALLOONS" },
    { "1-S  CRAZY BOWLING" },
    { "2-1  CRAZY DRIFT" },
    { "2-2  CRAZY TURN" },
    { "2-3  CRAZY BOUND" },
    { "2-S  CRAZY ZIGZAG" },
    { "3-1  CRAZY RUSH" },
    { "3-2  CRAZY JAM" },
    { "3-3  CRAZY POLE" },
    { "3-S  CRAZY ZIGZAG 2" },
    { "S-1  CRAZY THROUGH" },
    { "S-2  CRAZY PARKING" },
    { "S-3  CRAZY PARTY" },
    { "S-S  CRAZY ATTACK" },
    { "EXIT" }
};
static String License_strTbl[] = {
    { "CRAZY" },
    { "AWESOME" },
    { "S" },
    { "A" },
    { "B" },
    { "C" },
    { "D" },
    { "E" },
    { "NON" }
};
static String GenaWeight_strTbl[] = {
    { ": ??kg" },
    { ": ???lbs" }
};
static String CharaProfile_strTbl[10][5] = {
    {
        { "age" },
        { "sex" },
        { "height" },
        { "weight" },
        { "blood type" }
    },
    {
        { ": 21" },
        { ": male" },
        { ": 183cm" },
        { ": 72kg" },
        { ": B" }
    },
    {
        { ": 25" },
        { ": male" },
        { ": 179cm" },
        { ": 68kg" },
        { ": O" }
    },
    {
        { ": 23" },
        { ": female" },
        { ": 175cm" },
        { ": 52kg" },
        { ": AB" }
    },
    {
        { ": 42" },
        { ": male" },
        { ": 176cm" },
        { ": 85kg" },
        { ": B" }
    },
    {
        { "age" },
        { "sex" },
        { "height" },
        { "weight" },
        { "blood type" }
    },
    {
        { ": 21" },
        { ": male" },
        { ": 6' 0\"" },
        { ": 158.4lbs" },
        { ": B" }
    },
    {
        { ": 25" },
        { ": male" },
        { ": 5' 9\"" },
        { ": 149.6lbs" },
        { ": O" }
    },
    {
        { ": 23" },
        { ": female" },
        { ": 5' 7\"" },
        { ": 114.4lbs" },
        { ": AB" }
    },
    {
        { ": 42" },
        { ": male" },
        { ": 5' 8\"" },
        { ": 187.0lbs" },
        { ": B" }
    }
};
StringMenu PauseRetry_strmTblGerman[] = {
    { 320.0f, 232.0f, 1.0f, "ja" },
    { 320.0f, 280.0f, 1.0f, "nein" },
    { 320.0f, 148.0f, 1.0f, "nochmal versuchen ?" }
};
StringMenu PauseOnGame_strmTblGerman[] = {
    { 290.0f, 192.0f, 1.0f, "FORTSETZEN" },
    { 290.0f, 212.0f, 1.0f, "NEUSTART" },
    { 290.0f, 232.0f, 1.0f, "BEENDEN" },
    { 290.0f, 252.0f, 1.0f, "VIBRATION" }
};
StringMenu vibrationPause_strmTblGerman[] = {
    { 400.0f, 252.0f, 1.0f, "   - AUS" },
    { 400.0f, 252.0f, 1.0f, " - EIN" }
};
StringMenu ReadySet_strmTblGerman[] = {
    { 308.0f, 280.0f, 1.0f, "JA" },
    { 312.0f, 312.0f, 1.0f, "NEIN" }
};
static StringMenu SelectRule_strmTblGerman[] = {
    { 224.0f, 176.0f, 1.0f, "ARCADE-REGELN" },
    { 272.0f, 212.0f, 1.0f, "3-MINUTEN-FAHRT" },
    { 320.0f, 248.0f, 1.0f, "5-MINUTEN-FAHRT" },
    { 368.0f, 284.0f, 1.0f, "10-MINUTEN-FAHRT" },
    { 504.0f, 320.0f, 1.0f, "BEENDEN" }
};
static StringMenu SelectMiniGame_strmTblGerman[] = {
    { 96.0f, 128.0f, 1.0f, "DEIN NAME" },
    { 80.0f, 168.0f, 1.0f, "TAXI" },
    { 48.0f, 216.0f, 1.0f, "1-1" },
    { 48.0f, 256.0f, 1.0f, "1-2" },
    { 48.0f, 296.0f, 1.0f, "1-3" },
    { 48.0f, 336.0f, 1.0f, "1-S" },
    { 120.0f, 216.0f, 1.0f, "2-1" },
    { 120.0f, 256.0f, 1.0f, "2-2" },
    { 120.0f, 296.0f, 1.0f, "2-3" },
    { 120.0f, 336.0f, 1.0f, "2-S" },
    { 192.0f, 216.0f, 1.0f, "3-1" },
    { 192.0f, 256.0f, 1.0f, "3-2" },
    { 192.0f, 296.0f, 1.0f, "3-3" },
    { 192.0f, 336.0f, 1.0f, "3-S" },
    { 264.0f, 216.0f, 1.0f, "S-1" },
    { 264.0f, 256.0f, 1.0f, "S-2" },
    { 264.0f, 296.0f, 1.0f, "S-3" },
    { 264.0f, 336.0f, 1.0f, "S-S" },
    { 80.0f, 384.0f, 1.0f, "BEENDEN" }
};
static StringMenu vibration_strmTblGerman[] = {
    { 478.0f, 350.0f, 1.0f, "AUS" },
    { 478.0f, 350.0f, 1.0f, "EIN" }
};
static StringMenu deviceAssignList_strmTblGerman[] = {
    { 24.0f, 0.0f, 1.0f, "Hupe" },
    { 24.0f, 0.0f, 1.0f, "" },
    {
        -52.0f, -8.0f, 1.0f,
        {
            76, 101, 110, 107, 101, 32, 109, 105, 116, 32, 100, 101, 109, 32, 108, 105, 110, 107, 101, 110, 32, 65,
            110, 97, 108, 111, 103, 45, 83, 116, 105, 99
        }
    },
    { 24.0f, 8.0f, 1.0f, "order den Richtungstasten" },
    { 20.0f, 0.0f, 1.0f, "Beschleunigen" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 20.0f, 0.0f, 1.0f, "Bremse" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 20.0f, -8.0f, 1.0f, "Vorwarts-" },
    { 33.0f, 8.0f, 1.0f, "gang" },
    { 20.0f, -8.0f, 1.0f, "Ruckwarts-" },
    { 33.0f, 8.0f, 1.0f, "gang" },
    { 20.0f, -8.0f, 1.0f, "Richtung" },
    { 20.0f, 8.0f, 1.0f, "Bestatigen" }
};
static StringMenu Device_strmTblGerman[] = {
    { 140.0f, 348.0f, 1.0f, "TYP" },
    { 140.0f, 384.0f, 1.0f, "BEENDEN" }
};
static StringMenu Option_strmTblGerman[] = {
    { 184.0f, 112.0f, 1.0f, "ZEITEINSTELLUNG" },
    { 184.0f, 146.0f, 1.0f, "SCHWIERIGKEIT \"ZEIT\"" },
    { 184.0f, 180.0f, 0.9f, "SCHWIERIGKEIT \"VERKEHR\"" },
    { 184.0f, 214.0f, 1.0f, "AUDIO" },
    { 184.0f, 248.0f, 1.0f, { 77, 85, 83, 73, 75, 76, 65, 85, 84, 83, 84, 2, 82, 75, 69 } },
    { 184.0f, 282.0f, 1.0f, { 83, 79, 85, 78, 68, 76, 65, 85, 84, 83, 84, 2, 82, 75, 69 } },
    { 184.0f, 316.0f, 1.0f, "STEUERUNG" },
    { 184.0f, 350.0f, 1.0f, "VIBRATION" },
    { 272.0f, 384.0f, 1.0f, "BEENDEN" }
};
static StringMenu Record_strmTblGerman[] = {
    { 200.0f, 160.0f, 1.0f, "ALLE REKORDE" },
    { 248.0f, 196.0f, 1.0f, "         REKORDE" },
    { 296.0f, 232.0f, 1.0f, "         REKORDE" },
    { 344.0f, 268.0f, 1.0f, "         REKORDE" },
    { 392.0f, 304.0f, 1.0f, "         REKORDE" },
    { 504.0f, 340.0f, 1.0f, "BEENDEN" }
};
static StringMenu PutRecord_strmTblGerman[] = {
    { 60.0f, 112.0f, 1.0f, "AC" },
    { 60.0f, 148.0f, 1.0f, "OR" },
    { 60.0f, 184.0f, 1.0f, "CB" },
    { 60.0f, 220.0f, 0.8f, "BEENDEN" }
};
static StringMenu selectRule_strmTblGerman[] = {
    { 144.0f, 104.0f, 1.0f, "ARCADE-REGELN" },
    { 144.0f, 104.0f, 1.0f, "3-MINUTEN-FAHRT" },
    { 144.0f, 104.0f, 1.0f, "5-MINUTEN-FAHRT" },
    { 144.0f, 104.0f, 1.0f, "10-MINUTEN-FAHRT" }
};
static StringMenu crazyBoxName1_strmTblGerman[] = {
    { 144.0f, 104.0f, 1.0f, "(1-1)  CRAZY JUMP" },
    { 144.0f, 104.0f, 1.0f, "(1-3)  CRAZY BALLOONS" },
    { 144.0f, 104.0f, 1.0f, "(2-1)  CRAZY DRIFT" },
    { 144.0f, 104.0f, 1.0f, "(2-3)  CRAZY BOUND" },
    { 144.0f, 104.0f, 1.0f, "(3-1)  CRAZY RUSH" },
    { 144.0f, 104.0f, 1.0f, "(3-3)  CRAZY POLE" },
    { 144.0f, 104.0f, 1.0f, "(S-1)  CRAZY THROUGH" },
    { 144.0f, 104.0f, 1.0f, "(S-3)  CRAZY PARTY" }
};
static StringMenu crazyBoxName2_strmTblGerman[] = {
    { 144.0f, 248.0f, 1.0f, "(1-2)  CRAZY FLAG" },
    { 144.0f, 248.0f, 1.0f, "(1-S)  CRAZY BOWLING" },
    { 144.0f, 248.0f, 1.0f, "(2-2)  CRAZY TURN" },
    { 144.0f, 248.0f, 1.0f, "(2-S)  CRAZY ZIGZAG" },
    { 144.0f, 248.0f, 1.0f, "(3-2)  CRAZY JAM" },
    { 144.0f, 248.0f, 1.0f, "(3-S)  CRAZY ZIGZAG 2  " },
    { 144.0f, 248.0f, 1.0f, "(S-2)  CRAZY PARKING" },
    { 144.0f, 248.0f, 1.0f, "(S-S)  CRAZY ATTACK" }
};
static StringMenu SaveLoad_strmTblGerman[] = {
    { 144.0f, 136.0f, 1.0f, "SPEICHERN" },
    { 144.0f, 172.0f, 1.0f, "LADEN" },
    { 144.0f, 236.0f, 1.0f, "NAMEN EINGEBEN" },
    { 144.0f, 272.0f, 1.0f, { 78, 65, 77, 69, 78, 32, 76, 5, 83, 67, 72, 69, 78 } },
    { 144.0f, 308.0f, 1.0f, { 78, 65, 77, 69, 78, 32, 2, 78, 68, 69, 82, 78 } },
    { 80.0f, 344.0f, 1.0f, "BEENDEN" }
};
static StringMenu MainMenu_strmTblGerman[] = {
    { 176.0f, 144.0f, 1.0f, "ARCADE" },
    { 224.0f, 180.0f, 1.0f, "ORIGINAL" },
    { 272.0f, 216.0f, 1.0f, "CRAZY BOX" },
    { 320.0f, 252.0f, 1.0f, "OPTIONEN" },
    { 368.0f, 288.0f, 1.0f, "REKORDE" },
    { 416.0f, 324.0f, 1.0f, "SPEICHERN & LADEN" },
    { 528.0f, 360.0f, 1.0f, "BEENDEN" }
};
static String CrazyBoxName_strTblGerman[] = {
    { "NAME" },
    { "PROFIL" },
    { "1-1  CRAZY JUMP" },
    { "1-2  CRAZY FLAG" },
    { "1-3  CRAZY BALLOONS" },
    { "1-S  CRAZY BOWLING" },
    { "2-1  CRAZY DRIFT" },
    { "2-2  CRAZY TURN" },
    { "2-3  CRAZY BOUND" },
    { "2-S  CRAZY ZIGZAG" },
    { "3-1  CRAZY RUSH" },
    { "3-2  CRAZY JAM" },
    { "3-3  CRAZY POLE" },
    { "3-S  CRAZY ZIGZAG 2" },
    { "S-1  CRAZY THROUGH" },
    { "S-2  CRAZY PARKING" },
    { "S-3  CRAZY PARTY" },
    { "S-S  CRAZY ATTACK" },
    { "BEENDEN" }
};
static String License_strTblGerman[] = {
    { "CRAZY" },
    { "AWESOME" },
    { "S" },
    { "A" },
    { "B" },
    { "C" },
    { "D" },
    { "E" },
    { "NON" }
};
static String GenaWeight_strTblGerman[] = {
    { ": ??kg" },
    { ": ???lbs" }
};
static String CharaProfile_strTblGerman[][5] = {
    {
        { "alter" },
        { "geschlecht" },
        { "grobe" },
        { "gewicht" },
        { "blutgruppe" }
    },
    {
        { ": 21" },
        { ": mannlich" },
        { ": 183cm" },
        { ": 72kg" },
        { ": B" }
    },
    {
        { ": 25" },
        { ": mannlich" },
        { ": 179cm" },
        { ": 68kg" },
        { ": O" }
    },
    {
        { ": 23" },
        { ": weiblich" },
        { ": 175cm" },
        { ": 52kg" },
        { ": AB" }
    },
    {
        { ": 42" },
        { ": mannlich" },
        { ": 176cm" },
        { ": 85kg" },
        { ": B" }
    },
    {
        { "alter" },
        { "geschlecht" },
        { "grobe" },
        { "gewicht" },
        { "blutgruppe" }
    },
    {
        { ": 21" },
        { ": mannlich" },
        { ": 6' 0\"" },
        { ": 158.4lbs" },
        { ": B" }
    },
    {
        { ": 25" },
        { ": mannlich" },
        { ": 5' 9\"" },
        { ": 149.6lbs" },
        { ": O" }
    },
    {
        { ": 23" },
        { ": weiblich" },
        { ": 5' 7\"" },
        { ": 114.4lbs" },
        { ": AB" }
    },
    {
        { ": 42" },
        { ": mannlich" },
        { ": 5' 8\"" },
        { ": 187.0lbs" },
        { ": B" }
    }
};
static StringMenu PauseRetry_strmTblFrench[] = {
    { 320.0f, 232.0f, 1.0f, "oui" },
    { 320.0f, 280.0f, 1.0f, "non" },
    { 320.0f, 148.0f, 1.0f, "retenter ?" }
};
static StringMenu PauseOnGame_strmTblFrench[] = {
    { 290.0f, 192.0f, 1.0f, "REPRENDRE" },
    { 290.0f, 212.0f, 1.0f, "RECOMMENCER" },
    { 290.0f, 232.0f, 1.0f, "QUITTER" },
    { 290.0f, 252.0f, 1.0f, "VIBRATIONS" }
};
static StringMenu vibrationPause_strmTblFrench[] = {
    { 400.0f, 252.0f, 1.0f, "   - OFF" },
    { 400.0f, 252.0f, 1.0f, " - ON" }
};
static StringMenu ReadySet_strmTblFrench[] = {
    { 308.0f, 280.0f, 1.0f, "OUI" },
    { 312.0f, 312.0f, 1.0f, "NON" }
};
StringMenu SelectRule_strmTblFrench[] = {
    { 224.0f, 176.0f, 1.0f, "REGLES MODE ARCADE" },
    { 272.0f, 212.0f, 1.0f, "PARTIE DE 3 MIN" },
    { 320.0f, 248.0f, 1.0f, "PARTIE DE 5 MIN" },
    { 368.0f, 284.0f, 1.0f, "PARTIE DE 10 MIN" },
    { 504.0f, 320.0f, 1.0f, "QUITTER" }
};
StringMenu SelectMiniGame_strmTblFrench[] = {
    { 96.0f, 128.0f, 1.0f, "VOTRE NOM" },
    { 80.0f, 168.0f, 1.0f, "TAXI" },
    { 48.0f, 216.0f, 1.0f, "1-1" },
    { 48.0f, 256.0f, 1.0f, "1-2" },
    { 48.0f, 296.0f, 1.0f, "1-3" },
    { 48.0f, 336.0f, 1.0f, "1-S" },
    { 120.0f, 216.0f, 1.0f, "2-1" },
    { 120.0f, 256.0f, 1.0f, "2-2" },
    { 120.0f, 296.0f, 1.0f, "2-3" },
    { 120.0f, 336.0f, 1.0f, "2-S" },
    { 192.0f, 216.0f, 1.0f, "3-1" },
    { 192.0f, 256.0f, 1.0f, "3-2" },
    { 192.0f, 296.0f, 1.0f, "3-3" },
    { 192.0f, 336.0f, 1.0f, "3-S" },
    { 264.0f, 216.0f, 1.0f, "S-1" },
    { 264.0f, 256.0f, 1.0f, "S-2" },
    { 264.0f, 296.0f, 1.0f, "S-3" },
    { 264.0f, 336.0f, 1.0f, "S-S" },
    { 80.0f, 384.0f, 1.0f, "QUITTER" }
};
StringMenu audio_strmTblFrench[] = {
    { 478.0f, 214.0f, 1.0f, "STEREO" },
    { 478.0f, 214.0f, 1.0f, "MONO" }
};
StringMenu vibration_strmTblFrench[] = {
    { 478.0f, 350.0f, 1.0f, "OFF" },
    { 478.0f, 350.0f, 1.0f, "ON" }
};
StringMenu deviceAssignList_strmTblFrench[] = {
    { 24.0f, 0.0f, 1.0f, "Klaxon" },
    { 24.0f, 0.0f, 1.0f, "" },
    { -52.0f, -8.0f, 1.0f, "joystick analogique gauche /" },
    { -24.0f, 8.0f, 1.0f, "directionnelles pour conduire" },
    { 24.0f, 0.0f, 1.0f, "accelerateur" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "frein" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, -8.0f, 1.0f, "marche" },
    { 33.0f, 8.0f, 1.0f, "avant" },
    { 24.0f, -8.0f, 1.0f, "marche" },
    { 33.0f, 8.0f, 1.0f, "arriere" },
    { 24.0f, -8.0f, 1.0f, "confirmer" },
    { 24.0f, 8.0f, 1.0f, "destination" }
};
StringMenu Device_strmTblFrench[] = {
    { 140.0f, 348.0f, 1.0f, "TYPE" },
    { 140.0f, 384.0f, 1.0f, "QUITTER" }
};
StringMenu Option_strmTblFrench[] = {
    { 184.0f, 112.0f, 1.0f, "DUREE" },
    { 184.0f, 146.0f, 1.0f, "DIFF. DUREE" },
    { 184.0f, 180.0f, 1.0f, "DENSITE TRAFIC" },
    { 184.0f, 214.0f, 1.0f, "AUDIO" },
    { 184.0f, 248.0f, 1.0f, "MUSIQUE" },
    { 184.0f, 282.0f, 1.0f, "EFF. SON." },
    { 184.0f, 316.0f, 1.0f, "CONFIGURATION" },
    { 184.0f, 350.0f, 1.0f, "VIBRATIONS" },
    { 272.0f, 384.0f, 1.0f, "QUITTER" }
};
StringMenu Record_strmTblFrench[] = {
    { 200.0f, 160.0f, 1.0f, "TOUS SCORES" },
    { 248.0f, 196.0f, 1.0f, "         SCORES" },
    { 296.0f, 232.0f, 1.0f, "         SCORES" },
    { 344.0f, 268.0f, 1.0f, "         SCORES" },
    { 392.0f, 304.0f, 1.0f, "         SCORES" },
    { 504.0f, 340.0f, 1.0f, "QUITTER" }
};
StringMenu PutRecord_strmTblFrench[] = {
    { 60.0f, 112.0f, 1.0f, "AC" },
    { 60.0f, 148.0f, 1.0f, "OR" },
    { 60.0f, 184.0f, 1.0f, "CB" },
    { 60.0f, 220.0f, 1.0f, "QUITTER" }
};
StringMenu selectRule_strmTblFrench[] = {
    { 144.0f, 104.0f, 1.0f, "REGLES MODE ARCADE" },
    { 144.0f, 104.0f, 1.0f, "PARTIE DE 3 MIN" },
    { 144.0f, 104.0f, 1.0f, "PARTIE DE 5 MIN" },
    { 144.0f, 104.0f, 1.0f, "PARTIE DE 10 MIN" }
};
StringMenu crazyBoxName1_strmTblFrench[] = {
    { 144.0f, 104.0f, 1.0f, "(1-1)  CRAZY SAUT" },
    { 144.0f, 104.0f, 1.0f, "(1-3)  CRAZY BALLONS" },
    { 144.0f, 104.0f, 1.0f, "(2-1)  CRAZY DRIFT" },
    { 144.0f, 104.0f, 1.0f, "(2-3)  CRAZY BOND" },
    { 144.0f, 104.0f, 1.0f, "(3-1)  CRAZY RUSH" },
    { 144.0f, 104.0f, 1.0f, "(3-3)  CRAZY POTEAU" },
    { 144.0f, 104.0f, 1.0f, "(S-1)  CRAZY SLALOM" },
    { 144.0f, 104.0f, 1.0f, "(S-3)  CRAZY PARTY" }
};
StringMenu crazyBoxName2_strmTblFrench[] = {
    { 144.0f, 248.0f, 1.0f, "(1-2)  CRAZY DRAPEAU" },
    { 144.0f, 248.0f, 1.0f, "(1-S)  CRAZY BOWLING" },
    { 144.0f, 248.0f, 1.0f, "(2-2)  CRAZY TOURNEE" },
    { 144.0f, 248.0f, 1.0f, "(2-S)  CRAZY ZIGZAG" },
    { 144.0f, 248.0f, 1.0f, "(3-2)  CRAZY TRAFIC" },
    { 144.0f, 248.0f, 1.0f, "(3-S)  CRAZY ZIGZAG 2  " },
    { 144.0f, 248.0f, 1.0f, "(S-2)  CRAZY PARKING" },
    { 144.0f, 248.0f, 1.0f, "(S-S)  CRAZY COURSE" }
};
StringMenu SaveLoad_strmTblFrench[] = {
    { 144.0f, 136.0f, 1.0f, "SAUV." },
    { 144.0f, 172.0f, 1.0f, "CHARG." },
    { 144.0f, 236.0f, 1.0f, "SAISIR NOM" },
    { 144.0f, 272.0f, 1.0f, "EFFACER NOM" },
    { 144.0f, 308.0f, 1.0f, "MODIF. NOM" },
    { 80.0f, 344.0f, 1.0f, "QUITTER" }
};
StringMenu MainMenu_strmTblFrench[] = {
    { 176.0f, 144.0f, 1.0f, "ARCADE" },
    { 224.0f, 180.0f, 1.0f, "ORIGINAL" },
    { 272.0f, 216.0f, 1.0f, "CRAZY BOX" },
    { 320.0f, 252.0f, 1.0f, "OPTIONS" },
    { 368.0f, 288.0f, 1.0f, "SCORES" },
    { 416.0f, 324.0f, 1.0f, "SAUV. & CHARG." },
    { 528.0f, 360.0f, 1.0f, "QUITTER" }
};
String CrazyBoxName_strTblFrench[] = {
    { "NOM" },
    { "PROFIL" },
    { "1-1  CRAZY SAUT" },
    { "1-2  CRAZY DRAPEAU" },
    { "1-3  CRAZY BALLONS" },
    { "1-S  CRAZY BOWLING" },
    { "2-1  CRAZY DRIFT" },
    { "2-2  CRAZY TOURNEE" },
    { "2-3  CRAZY BOND" },
    { "2-S  CRAZY ZIGZAG" },
    { "3-1  CRAZY RUSH" },
    { "3-2  CRAZY TRAFIC" },
    { "3-3  CRAZY POTEAU" },
    { "3-S  CRAZY ZIGZAG 2" },
    { "S-1  CRAZY SLALOM" },
    { "S-2  CRAZY PARKING" },
    { "S-3  CRAZY PARTY" },
    { "S-S  CRAZY COURSE" },
    { "EXIT" }
};
String License_strTblFrench[] = {
    { "CRAZY" },
    { "AWESOME" },
    { "S" },
    { "A" },
    { "B" },
    { "C" },
    { "D" },
    { "E" },
    { "NON" }
};
String GenaWeight_strTblFrench[] = {
    { ": ??kg" },
    { ": ???lbs" }
};
String CharaProfile_strTblFrench[][5] = {
    {
        { "age" },
        { "sexe" },
        { "taille" },
        { "poids" },
        { "groupe sanguin" }
    },
    {
        { ": 21" },
        { ": masculin" },
        { ": 183cm" },
        { ": 72kg" },
        { "     : B" }
    },
    {
        { ": 25" },
        { ": masculin" },
        { ": 179cm" },
        { ": 68kg" },
        { "     : O" }
    },
    {
        { ": 23" },
        { ": feminin" },
        { ": 175cm" },
        { ": 52kg" },
        { "     : AB" }
    },
    {
        { ": 42" },
        { ": masculin" },
        { ": 176cm" },
        { ": 85kg" },
        { "     : B" }
    },
    {
        { "age" },
        { "sexe" },
        { "taille" },
        { "poids" },
        { "groupe sanguin" }
    },
    {
        { ": 21" },
        { ": masculin" },
        { ": 6' 0\"" },
        { ": 158.4lbs" },
        { "     : B" }
    },
    {
        { ": 25" },
        { ": masculin" },
        { ": 5' 9\"" },
        { ": 149.6lbs" },
        { "     : O" }
    },
    {
        { ": 23" },
        { ": feminin" },
        { ": 5' 7\"" },
        { ": 114.4lbs" },
        { "     : AB" }
    },
    {
        { ": 42" },
        { ": masculin" },
        { ": 5' 8\"" },
        { ": 187.0lbs" },
        { "     : B" }
    }
};
StringMenu PauseRetry_strmTblSpanish[] = {
    { 320.0f, 232.0f, 1.0f, "Si" },
    { 320.0f, 280.0f, 1.0f, "No" },
    { 320.0f, 148.0f, 1.0f, "Repitimos?" }
};
StringMenu PauseOnGame_strmTblSpanish[] = {
    { 290.0f, 192.0f, 1.0f, "REANUDAR" },
    { 290.0f, 212.0f, 1.0f, "REINICIAR" },
    { 290.0f, 232.0f, 1.0f, "SALIR" },
    { 290.0f, 252.0f, 1.0f, "VIBRACION" }
};
StringMenu vibrationPause_strmTblSpanish[] = {
    { 400.0f, 252.0f, 1.0f, "   - OFF" },
    { 400.0f, 252.0f, 1.0f, " - ON" }
};
StringMenu ReadySet_strmTblSpanish[] = {
    { 308.0f, 280.0f, 1.0f, "SI" },
    { 312.0f, 312.0f, 1.0f, "NO" }
};
StringMenu SelectRule_strmTblSpanish[] = {
    { 224.0f, 176.0f, 0.9f, "JUGAR CON REGLAS ARCADE" },
    { 272.0f, 212.0f, 1.0f, "TRABAJAR 3 MINUTOS" },
    { 320.0f, 248.0f, 1.0f, "TRABAJAR 5 MINUTOS" },
    { 368.0f, 284.0f, 1.0f, "TRABAJAR 10 MINUTOS" },
    { 504.0f, 320.0f, 1.0f, "SALIR" }
};
StringMenu SelectMiniGame_strmTblSpanish[] = {
    { 96.0f, 128.0f, 1.0f, "TU NOMBRE" },
    { 80.0f, 168.0f, 1.0f, "TAXISTA" },
    { 48.0f, 216.0f, 1.0f, "1-1" },
    { 48.0f, 256.0f, 1.0f, "1-2" },
    { 48.0f, 296.0f, 1.0f, "1-3" },
    { 48.0f, 336.0f, 1.0f, "1-S" },
    { 120.0f, 216.0f, 1.0f, "2-1" },
    { 120.0f, 256.0f, 1.0f, "2-2" },
    { 120.0f, 296.0f, 1.0f, "2-3" },
    { 120.0f, 336.0f, 1.0f, "2-S" },
    { 192.0f, 216.0f, 1.0f, "3-1" },
    { 192.0f, 256.0f, 1.0f, "3-2" },
    { 192.0f, 296.0f, 1.0f, "3-3" },
    { 192.0f, 336.0f, 1.0f, "3-S" },
    { 264.0f, 216.0f, 1.0f, "S-1" },
    { 264.0f, 256.0f, 1.0f, "S-2" },
    { 264.0f, 296.0f, 1.0f, "S-3" },
    { 264.0f, 336.0f, 1.0f, "S-S" },
    { 80.0f, 384.0f, 1.0f, "SALIR" }
};
StringMenu audio_strmTblSpanish[] = {
    { 478.0f, 214.0f, 1.0f, "STEREO" },
    { 478.0f, 214.0f, 1.0f, "MONO" }
};
StringMenu vibration_strmTblSpanish[] = {
    { 478.0f, 350.0f, 1.0f, "OFF" },
    { 478.0f, 350.0f, 1.0f, "ON" }
};
StringMenu deviceAssignList_strmTblSpanish[] = {
    { 24.0f, 0.0f, 1.0f, "claxon" },
    { 24.0f, 0.0f, 1.0f, "" },
    { -52.0f, -8.0f, 1.0f, "joystick analogico derecho /" },
    { 24.0f, 8.0f, 1.0f, "botones de direccion" },
    { 24.0f, 0.0f, 1.0f, "acelerador" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "freno" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "C. Cambios" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, 0.0f, 1.0f, "marcha R" },
    { 24.0f, 0.0f, 1.0f, "" },
    { 24.0f, -8.0f, 1.0f, "confirmar" },
    { 24.0f, 8.0f, 1.0f, "destino" }
};
StringMenu Device_strmTblSpanish[] = {
    { 140.0f, 348.0f, 1.0f, "TIPO" },
    { 140.0f, 384.0f, 1.0f, "SALIR" }
};
StringMenu Option_strmTblSpanish[] = {
    { 184.0f, 112.0f, 1.0f, "TIEMPO" },
    { 184.0f, 146.0f, 1.0f, "DIFICULTAD TIEMPO" },
    { 184.0f, 180.0f, 1.0f, "DIFICULTAD TRAFICO" },
    { 184.0f, 214.0f, 1.0f, "AUDIO" },
    { 184.0f, 248.0f, 1.0f, { 86, 79, 76, 85, 77, 69, 78, 32, 77, 6, 83, 73, 67, 65 } },
    { 184.0f, 282.0f, 1.0f, "VOLUMEN ES" },
    { 184.0f, 316.0f, 1.0f, "AJUSTE DEL MANDO" },
    { 184.0f, 350.0f, 1.0f, { 86, 73, 66, 82, 65, 67, 73, 4, 78 } },
    { 272.0f, 384.0f, 1.0f, "SALIR" }
};
StringMenu Record_strmTblSpanish[] = {
    { 200.0f, 160.0f, 1.0f, { 82, 3, 67, 79, 82, 68, 83, 32, 84, 79, 84, 65, 76, 69, 83 } },
    { 248.0f, 196.0f, 1.0f, { 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 3, 67, 79, 82, 68, 83 } },
    { 296.0f, 232.0f, 1.0f, { 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 3, 67, 79, 82, 68, 83 } },
    { 344.0f, 268.0f, 1.0f, { 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 3, 67, 79, 82, 68, 83 } },
    { 392.0f, 304.0f, 1.0f, { 32, 32, 32, 32, 32, 32, 32, 32, 32, 82, 3, 67, 79, 82, 68, 83 } },
    { 504.0f, 340.0f, 1.0f, "SALIR" }
};
StringMenu PutRecord_strmTblSpanish[] = {
    { 60.0f, 112.0f, 1.0f, "AC" },
    { 60.0f, 148.0f, 1.0f, "OR" },
    { 60.0f, 184.0f, 1.0f, "CB" },
    { 60.0f, 220.0f, 1.0f, "SALIR" }
};
StringMenu selectRule_strmTblSpanish[] = {
    { 144.0f, 104.0f, 0.9f, "JUGAR CON REGLAS ARCADE" },
    { 144.0f, 104.0f, 1.0f, "TRABAJAR 3 MINUTOS" },
    { 144.0f, 104.0f, 1.0f, "TRABAJAR 5 MINUTOS" },
    { 144.0f, 104.0f, 1.0f, "TRABAJAR 10 MINUTOS" }
};
StringMenu crazyBoxName1_strmTblSpanish[] = {
    { 144.0f, 104.0f, 1.0f, "(1-1)  SALTO LOCO" },
    { 144.0f, 104.0f, 1.0f, "(1-3)  GLOBOS LOCOS" },
    { 144.0f, 104.0f, 1.0f, "(2-1)  DERRAPE LOCO" },
    { 144.0f, 104.0f, 1.0f, "(2-3)  REBOTE LOCO" },
    { 144.0f, 104.0f, 1.0f, "(3-1)  VELOCIDAD LOCO" },
    { 144.0f, 104.0f, 1.0f, "(3-3)  POSTE LOCO" },
    { 144.0f, 104.0f, 1.0f, "(S-1)  CRUCE LOCO" },
    { 144.0f, 104.0f, 1.0f, "(S-3)  FIESTA LOCO" }
};
StringMenu crazyBoxName2_strmTblSpanish[] = {
    { 144.0f, 248.0f, 1.0f, "(1-2)  BANDERA LOCO" },
    { 144.0f, 248.0f, 1.0f, "(1-S)  BOLERA LOCA" },
    { 144.0f, 248.0f, 1.0f, "(2-2)  CURVA LOCA" },
    { 144.0f, 248.0f, 1.0f, "(2-S)  ZIGZAG LOCO" },
    { 144.0f, 248.0f, 1.0f, "(3-2)  ATASCO LOCO" },
    { 144.0f, 248.0f, 1.0f, "(3-S)  ZIGZAG LOCO 2  " },
    { 144.0f, 248.0f, 1.0f, "(S-2)  APARCAMIENTO LOCO" },
    { 144.0f, 248.0f, 1.0f, "(S-S)  ATAQUE LOCO" }
};
StringMenu SaveLoad_strmTblSpanish[] = {
    { 144.0f, 136.0f, 1.0f, "SALVAR" },
    { 144.0f, 172.0f, 1.0f, "CARGAR" },
    { 144.0f, 236.0f, 1.0f, "INTRO. NOMBRE" },
    { 144.0f, 272.0f, 1.0f, "BORRAR NOMBRE" },
    { 144.0f, 308.0f, 1.0f, "MODIF. NOMBRE" },
    { 80.0f, 344.0f, 1.0f, "SALIR" }
};
StringMenu MainMenu_strmTblSpanish[] = {
    { 176.0f, 144.0f, 1.0f, "ARCADE" },
    { 224.0f, 180.0f, 1.0f, "ORIGINAL" },
    { 272.0f, 216.0f, 1.0f, "CRAZY BOX" },
    { 320.0f, 252.0f, 1.0f, "OPCIONES" },
    { 368.0f, 288.0f, 1.0f, { 82, 3, 67, 79, 82, 68, 83 } },
    { 416.0f, 324.0f, 1.0f, "GUARDAR Y CARGAR" },
    { 528.0f, 360.0f, 1.0f, "SALIR" }
};
String CrazyBoxName_strTblSpanish[] = {
    { "NOMBRE" },
    { "PERFIL" },
    { "1-1  SALTO LOCO" },
    { "1-2  BANDERA LOCO" },
    { "1-3  GLOBOS LOCOS" },
    { "1-S  BOLERA LOCA" },
    { "2-1  DERRAPE LOCO" },
    { "2-2  CURVA LOCA" },
    { "2-3  REBOTE LOCO" },
    { "2-S  ZIGZAG LOCO" },
    { "3-1  VELOCIDAD LOCA" },
    { "3-2  ATASCO LOCO" },
    { "3-3  POSTE LOCO" },
    { "3-S  ZIGZAG LOCO 2" },
    { "S-1  CRUCE LOCO" },
    { "S-2  APARCAMIENTO LOCO" },
    { "S-3  FIESTA LOCA" },
    { "S-S  ATAQUE LOCO" },
    { "SALIR" }
};
String License_strTblSpanish[] = {
    { "CRAZY" },
    { "AWESOME" },
    { "S" },
    { "A" },
    { "B" },
    { "C" },
    { "D" },
    { "E" },
    { "NON" }
};
String GenaWeight_strTblSpanish[] = {
    { ": ??kg" },
    { ": ???lbs" }
};
String CharaProfile_strTblSpanish[][5] = {
    {
        { "edad" },
        { "sexo" },
        { "altura" },
        { "peso" },
        { "T. Sanguineo." }
    },
    {
        { ": 21" },
        { ": hombre" },
        { ": 183cm" },
        { ": 72kg" },
        { "     : B" }
    },
    {
        { ": 25" },
        { ": hombre" },
        { ": 179cm" },
        { ": 68kg" },
        { "     : O" }
    },
    {
        { ": 23" },
        { ": mujer" },
        { ": 175cm" },
        { ": 52kg" },
        { "     : AB" }
    },
    {
        { ": 42" },
        { ": hombre" },
        { ": 176cm" },
        { ": 85kg" },
        { "     : B" }
    },
    {
        { "edad" },
        { "sexo" },
        { "altura" },
        { "peso" },
        { "T. Sanguineo." }
    },
    {
        { ": 21" },
        { ": hombre" },
        { ": 183cm" },
        { ": 72kg" },
        { "     : B" }
    },
    {
        { ": 25" },
        { ": hombre" },
        { ": 179cm" },
        { ": 68kg" },
        { "     : O" }
    },
    {
        { ": 23" },
        { ": mujer" },
        { ": 175cm" },
        { ": 52kg" },
        { "     : AB" }
    },
    {
        { ": 42" },
        { ": hombre" },
        { ": 176cm" },
        { ": 85kg" },
        { "     : B" }
    }
};
static int SpriteList_Tbl[][2] = {
    { 0, 3204040 },
    { 125, 3206312 },
    { 150, 3206632 },
    { 175, 3206824 },
    { 200, 3207016 },
    { 225, 3207208 },
    { 285, 3222760 },
    { 300, 3207432 },
    { 520, 3210920 },
    { 530, 3211048 },
    { 540, 3222344 },
    { 570, 3222728 },
    { 575, 3222744 },
    { 580, 3211128 },
    { 640, 3212440 },
    { 740, 3213992 },
    { 880, 3217336 },
    { 1020, 3219016 },
    { 1160, 3220696 }
};
static const SpriteBlockParam SpriteBlockParam_Tbl[] = {
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0 },
    { 1.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 0 },
    { 1.0f, 0.5f, 0.0f, 0.5f, 1.0f, 1.0f, 0 },
    { 0.7f, 0.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0 },
    { 38.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0 },
    { 76.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0 },
    { 10.0f, 4.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0 },
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1 },
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 2 },
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 3 },
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 4 },
    { 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 5 },
    { 32.0f, 1.25f, 0.0f, 0.0f, 1.0f, 1.0f, 2 },
    { 32.0f, 1.25f, 0.0f, 0.0f, 1.0f, 1.0f, 3 },
    { 0.7f, 0.7f, 0.0f, 0.0f, 1.0f, 1.0f, 0 }
};
static const SpriteBlock TitleBack_Tbl[] = {
    { txn_ST_Title_1_1, 0, 1, -256, 0 },
    { txn_ST_Title_1_2, 0, 1, -128, 0 },
    { txn_ST_Title_1_3, 0, 1, 0, 0 },
    { txn_ST_Title_1_4, 0, 1, 128, 0 },
    { txn_ST_Title_1_5_1, 0, 1, 224, -32 },
    { txn_ST_Title_1_5_2, 0, 1, 224, 32 },
    { txn_ST_Title_2_1, 0, 1, -288, 96 },
    { txn_ST_Title_2_1_2, 0, 1, -224, 96 },
    { txn_ST_Title_2_2_1, 0, 1, -160, 96 },
    { txn_ST_Title_2_2_2, 0, 1, -96, 96 },
    { txn_ST_Title_2_3_1, 0, 1, -32, 96 },
    { txn_ST_Title_2_3_2, 0, 1, 32, 96 },
    { txn_ST_Title_2_4, 0, 1, 96, 96 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeBack_Tbl[] = {
    { txn_ST_Select_White, 0, 40, 8, 8 },
    { txn_ST_Select_White, 0, 40, 8, 24 },
    { txn_ST_Select_White, 0, 40, 8, 40 },
    { txn_ST_Select_White, 0, 40, 8, 56 },
    { txn_ST_Select_White, 0, 40, 8, 72 },
    { txn_ST_Select_White, 0, 40, 8, 88 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeSelectTitle_Tbl[] = {
    { txn_ST_mode_title_mode1, 0, 1, 128, 32 },
    { txn_ST_mode_title_mode2, 0, 1, 320, 32 },
    { txn_ST_mode_title_mode3, 0, 1, 448, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeSelectTitle_Tbl_French[] = {
    { txn_STF_mode_title_mode1, 0, 1, 256, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeSelectTitle_Tbl_German[] = {
    { txn_STG_mode_title_mode1, 0, 1, 256, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeSelectTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_mode1, 0, 1, 256, 32 },
    { 0, 0, 0, 0, 0 }
};
static const StringMenu LanguageMenu_strmTbl[] = {
    { 208.0f, 140.0f, 1.0f, "" },
    { 304.0f, 216.0f, 1.0f, "" },
    { 400.0f, 292.0f, 1.0f, "" },
    { 496.0f, 368.0f, 0.9f, "" },
    { 720.0f, 368.0f, 1.0f, "" }
};
static const SpriteBlock LanguageMenu_Tbl[] = {
    { txn_ST_lang_UK, 14, 1, 290, 146 },
    { txn_ST_lang_French, 14, 1, 378, 224 },
    { txn_ST_lang_German, 14, 1, 480, 298 },
    { txn_ST_lang_Spain, 14, 1, 576, 374 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ModeLanguageTitle_Tbl[] = {
    { txn_ST_mode_title_lang, 0, 1, 160, 32 },
    { txn_ST_UK, 0, 1, -8, 122 },
    { txn_ST_France, 0, 1, 88, 198 },
    { txn_ST_Germany, 0, 1, 184, 274 },
    { txn_ST_Spain, 0, 1, 280, 350 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ArcadeTitle_Tbl_French[] = {
    { txn_STF_mode_title_ac, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ArcadeTitle_Tbl_German[] = {
    { txn_STG_mode_title_ac, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ArcadeTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_ac, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ArcadeTitle_Tbl[] = {
    { txn_ST_mode_title_ac, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OriginalTitle_Tbl_French[] = {
    { txn_STF_mode_title_or, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OriginalTitle_Tbl_German[] = {
    { txn_STG_mode_title_or, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OriginalTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_or, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OriginalTitle_Tbl[] = {
    { txn_ST_mode_title_or, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxTitle_Tbl_French[] = {
    { txn_STF_mode_title_cb1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxTitle_Tbl_German[] = {
    { txn_STG_mode_title_cb1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_cb1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxTitle_Tbl[] = {
    { txn_ST_mode_title_cb1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxClear_Tbl[] = {
    { txn_ST_box_clear, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxAdviceButtonX_Tbl[] = {
    { txn_ST_box_rbutton, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxAdviceButtonB_Tbl[] = {
    { txn_ST_box_bbutton, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectChara1_Tbl[] = {
    { txn_ST_box_bike_ax, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectChara2_Tbl[] = {
    { txn_ST_box_bike_bd, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectChara3_Tbl[] = {
    { txn_ST_box_bike_ge, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectChara4_Tbl[] = {
    { txn_ST_box_bike_gu, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *SelectChara_Tbl[] = { SelectChara1_Tbl, SelectChara2_Tbl, SelectChara3_Tbl, SelectChara4_Tbl };
static const SpriteBlock Charactor01_Tbl[] = {
    { txn_ST_Select_Chara_AXL01, 3, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock Charactor02_Tbl[] = {
    { txn_ST_Select_Chara_BDJ01, 3, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock Charactor03_Tbl[] = {
    { txn_ST_Select_Chara_Gena01, 3, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock Charactor04_Tbl[] = {
    { txn_ST_Select_Chara_GS01, 3, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OptionTitle_Tbl_French[] = {
    { txn_STF_mode_title_op, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OptionTitle_Tbl_German[] = {
    { txn_STG_mode_title_op, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OptionTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_op, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *Charactor_Tbl[] = { Charactor01_Tbl, Charactor02_Tbl, Charactor03_Tbl, Charactor04_Tbl };
static const SpriteBlock OptionTitle_Tbl[] = {
    { txn_ST_mode_title_op, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OptionMeter_Tbl[] = {
    { txn_ST_options_masu, 11, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock OptionMeter2_Tbl[] = {
    { txn_ST_options_masu, 9, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock DevicePicturePad_Tbl[] = {
    { txn_ST_ds_pad, 0, 1, 320, 224 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordTitle_Tbl_French[] = {
    { txn_STF_mode_title_rc, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordTitle_Tbl_German[] = {
    { txn_STG_mode_title_rc, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_rc, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordTitle_Tbl[] = {
    { txn_ST_mode_title_rc, 0, 1, 160, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock PutRecordTitle_Tbl[] = {
    { txn_ST_mode_title_rc, 0, 1, 64, 32 },
    { txn_ST_mode_title_rc, 0, 1, 192, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SaveLoadTitle_Tbl_French[] = {
    { txn_STF_mode_title_sl1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SaveLoadTitle_Tbl_German[] = {
    { txn_STG_mode_title_sl1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SaveLoadTitle_Tbl_Spanish[] = {
    { txn_STS_mode_title_sl1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SaveLoadTitle_Tbl[] = {
    { txn_ST_mode_title_sl1, 0, 1, 288, 32 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxNewEntry_Tbl[] = {
    { txn_ST_box_new, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxNewEntry_Tbl_German[] = {
    { txn_STG_box_new, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxNewEntry_Tbl_French[] = {
    { txn_STF_box_new, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock CrazyBoxNewEntry_Tbl_Spanish[] = {
    { txn_STS_box_new, 8, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J01_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J02_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 1, 16, 16 },
    { txn_ST_mode_sousa01b, 0, 1, 160, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J03_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02b, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03b, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J04_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01c, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J05_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01d, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J06_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 1, 16, 16 },
    { txn_ST_mode_sousa01e, 0, 1, 160, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J07_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01d, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02c, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03c, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J08_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 1, 16, 16 },
    { txn_ST_mode_sousa01f, 0, 1, 160, 16 },
    { txn_ST_mode_sousa02, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J09_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 9, 16, 16 },
    { txn_ST_mode_sousa02d, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03d, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_J10_Tbl[] = {
    { txn_ST_Maesetu_01, 0, 5, 16, 16 },
    { txn_ST_mode_sousa01h, 0, 1, 224, 16 },
    { txn_ST_mode_sousa02e, 0, 1, 352, 16 },
    { txn_ST_mode_sousa03d, 0, 1, 448, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_PS2_Options_Tbl[] = {
    { txn_ST_menubar, 0, 14, 140, 16 },
    { txn_ST_menubar_endr, 0, 1, 108, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_PS2_Lang_Tbl[] = {
    { txn_ST_menubar, 0, 10, 16, 16 },
    { txn_ST_menubar_end, 0, 1, 336, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E01_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel, 0, 1, 140, 16 },
    { txn_ST_tri_cancel, 0, 1, 320, 16 },
    { txn_ST_X_confirm, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E02_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2, 0, 1, 172, 16 },
    { txn_ST_tri_cancel, 0, 1, 320, 16 },
    { txn_ST_x_confirm, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E03_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel, 0, 1, 140, 16 },
    { txn_ST_dpad_set, 0, 1, 320, 16 },
    { txn_ST_tri_cancel, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E04_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3, 0, 1, 140, 16 },
    { txn_ST_X_confirm, 0, 1, 448, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E05_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel, 0, 1, 140, 16 },
    { txn_ST_tri_cancel, 0, 1, 320, 16 },
    { txn_ST_x_confirm, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E06_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2, 0, 1, 172, 16 },
    { txn_ST_tri_cancel, 0, 1, 320, 16 },
    { txn_ST_x_confirm, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E07_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel, 0, 1, 140, 16 },
    { txn_ST_dpad_set, 0, 1, 320, 16 },
    { txn_ST_tri_cancel, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E08_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3, 0, 1, 140, 16 },
    { txn_ST_tri_cancel, 0, 1, 320, 16 },
    { txn_ST_x_confirm, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E09_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2, 0, 1, 172, 16 },
    { txn_ST_tri_cancel, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_E10_Tbl[] = {
    { txn_ST_menubar, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2, 0, 1, 172, 16 },
    { txn_ST_tri_cancel, 0, 1, 460, 16 },
    { txn_ST_menubar_end, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G01_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_DE, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 340, 16 },
    { txn_ST_X_confirm_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G02_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_DE, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 365, 16 },
    { txn_ST_x_confirm_DE, 0, 1, 515, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G03_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_DE, 0, 1, 150, 16 },
    { txn_ST_dpad_set_DE, 0, 1, 336, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G04_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_DE, 0, 1, 150, 16 },
    { txn_ST_X_confirm_DE, 0, 1, 480, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G05_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_DE, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 335, 16 },
    { txn_ST_x_confirm_DE, 0, 1, 500, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G06_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_DE, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 365, 16 },
    { txn_ST_x_confirm_DE, 0, 1, 515, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G07_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_DE, 0, 1, 150, 16 },
    { txn_ST_dpad_set_DE, 0, 1, 340, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G08_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_DE, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 340, 16 },
    { txn_ST_x_confirm_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G09_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_DE, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_G10_Tbl[] = {
    { txn_ST_menubar_DE, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_DE, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_DE, 0, 1, 505, 16 },
    { txn_ST_menubar_end_DE, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F01_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_FR, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 304, 16 },
    { txn_ST_X_confirm_FR, 0, 1, 520, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F02_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_FR, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 324, 16 },
    { txn_ST_x_confirm_FR, 0, 1, 520, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F03_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_FR, 0, 1, 150, 16 },
    { txn_ST_dpad_set_FR, 0, 1, 364, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 472, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F04_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_FR, 0, 1, 150, 16 },
    { txn_ST_X_confirm_FR, 0, 1, 496, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F05_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_FR, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 335, 16 },
    { txn_ST_x_confirm_FR, 0, 1, 500, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F06_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_FR, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 365, 16 },
    { txn_ST_x_confirm_FR, 0, 1, 515, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F07_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_FR, 0, 1, 150, 16 },
    { txn_ST_dpad_set_FR, 0, 1, 340, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 505, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F08_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_FR, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 340, 16 },
    { txn_ST_x_confirm_FR, 0, 1, 505, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F09_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_FR, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 456, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_F10_Tbl[] = {
    { txn_ST_menubar_FR, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_FR, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_FR, 0, 1, 505, 16 },
    { txn_ST_menubar_end_FR, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S01_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_SP, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 352, 16 },
    { txn_ST_X_confirm_SP, 0, 1, 505, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S02_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_SP, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 376, 16 },
    { txn_ST_x_confirm_SP, 0, 1, 515, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S03_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_SP, 0, 1, 150, 16 },
    { txn_ST_dpad_set_SP, 0, 1, 344, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 520, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S04_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_SP, 0, 1, 150, 16 },
    { txn_ST_X_confirm_SP, 0, 1, 496, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S05_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_SP, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 335, 16 },
    { txn_ST_x_confirm_SP, 0, 1, 500, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S06_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_SP, 0, 1, 145, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 365, 16 },
    { txn_ST_x_confirm_SP, 0, 1, 515, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S07_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel_SP, 0, 1, 150, 16 },
    { txn_ST_dpad_set_SP, 0, 1, 340, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 505, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S08_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel3_SP, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 340, 16 },
    { txn_ST_x_confirm_SP, 0, 1, 505, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S09_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_SP, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 505, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock HowToSelect_S10_Tbl[] = {
    { txn_ST_menubar_SP, 0, 17, 16, 16 },
    { txn_ST_dpad_sel2_SP, 0, 1, 150, 16 },
    { txn_ST_tri_cancel_SP, 0, 1, 505, 16 },
    { txn_ST_menubar_end_SP, 0, 1, 560, 16 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *HowToSelect_Tbl[5][2][5] = {
    {
        { HowToSelect_J01_Tbl, HowToSelect_E01_Tbl, HowToSelect_G01_Tbl, HowToSelect_F01_Tbl, HowToSelect_S01_Tbl },
        { HowToSelect_J05_Tbl, HowToSelect_E05_Tbl, HowToSelect_G05_Tbl, HowToSelect_F05_Tbl, HowToSelect_S05_Tbl }
    },
    {
        { HowToSelect_J02_Tbl, HowToSelect_E02_Tbl, HowToSelect_G02_Tbl, HowToSelect_F02_Tbl, HowToSelect_S02_Tbl },
        { HowToSelect_J06_Tbl, HowToSelect_E06_Tbl, HowToSelect_G06_Tbl, HowToSelect_F06_Tbl, HowToSelect_S06_Tbl }
    },
    {
        { HowToSelect_J03_Tbl, HowToSelect_E03_Tbl, HowToSelect_G03_Tbl, HowToSelect_F03_Tbl, HowToSelect_S03_Tbl },
        { HowToSelect_J07_Tbl, HowToSelect_E07_Tbl, HowToSelect_G07_Tbl, HowToSelect_F07_Tbl, HowToSelect_S07_Tbl }
    },
    {
        { HowToSelect_J04_Tbl, HowToSelect_E04_Tbl, HowToSelect_G04_Tbl, HowToSelect_F04_Tbl, HowToSelect_S04_Tbl },
        { HowToSelect_J08_Tbl, HowToSelect_E08_Tbl, HowToSelect_G08_Tbl, HowToSelect_F08_Tbl, HowToSelect_S08_Tbl }
    },
    {
        { HowToSelect_J09_Tbl, HowToSelect_E09_Tbl, HowToSelect_G09_Tbl, HowToSelect_F09_Tbl, HowToSelect_S09_Tbl },
        { HowToSelect_J10_Tbl, HowToSelect_E10_Tbl, HowToSelect_G10_Tbl, HowToSelect_F10_Tbl, HowToSelect_S10_Tbl }
    }
};
static const SpriteBlock BoxRule_J11_Tbl[] = {
    { txn_ST_boxw_r1_1, 0, 1, 128, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J12_Tbl[] = {
    { txn_ST_boxw_r1_2a, 0, 1, 128, 0 },
    { txn_ST_boxw_r1_2b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J13_Tbl[] = {
    { txn_ST_boxw_r1_3, 0, 1, 128, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J1S_Tbl[] = {
    { txn_ST_boxw_r1_sa, 0, 1, 128, 0 },
    { txn_ST_boxw_r1_sb, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J21_Tbl[] = {
    { txn_ST_boxw_r2_1a, 0, 1, 128, 0 },
    { txn_ST_boxw_r2_1b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J22_Tbl[] = {
    { txn_ST_boxw_r2_2, 0, 1, 128, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J23_Tbl[] = {
    { txn_ST_boxw_r2_3a, 0, 1, 128, 0 },
    { txn_ST_boxw_r2_3b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J31_Tbl[] = {
    { txn_ST_boxw_r3_1a, 0, 1, 128, 0 },
    { txn_ST_boxw_r3_1b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_J3S_Tbl[] = {
    { txn_ST_boxw_r3_sa, 0, 1, 128, 0 },
    { txn_ST_boxw_r3_sb, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_JS1_Tbl[] = {
    { txn_ST_boxw_rs_1a, 0, 1, 128, 0 },
    { txn_ST_boxw_rs_1b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_JS3_Tbl[] = {
    { txn_ST_boxw_rs_3a, 0, 1, 128, 0 },
    { txn_ST_boxw_rs_3b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_JSS_Tbl[] = {
    { txn_ST_boxw_rs_sa, 0, 1, 128, 0 },
    { txn_ST_boxw_rs_sb, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E11_Tbl[] = {
    { txn_ST_boxeng_r1_1, 0, 1, 128, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E12_Tbl[] = {
    { txn_ST_boxeng_r1_2a, 0, 1, 128, 0 },
    { txn_ST_boxeng_r1_2b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E13_Tbl[] = {
    { txn_ST_boxeng_r1_3, 0, 1, 128, 0 },
    { txn_ST_boxeng_r1_3b, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E1S_Tbl[] = {
    { txn_ST_boxeng_r1_sa, 0, 1, 128, 0 },
    { txn_ST_boxeng_r1_sb, 0, 1, 128, 20 },
    { txn_ST_boxeng_r1_3b, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E21_Tbl[] = {
    { txn_ST_boxeng_r2_1a, 0, 1, 128, 0 },
    { txn_ST_boxeng_r2_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r2_1c, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E22_Tbl[] = {
    { txn_ST_boxeng_r2_2a, 0, 1, 128, 0 },
    { txn_ST_boxeng_r2_2b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r2_2c, 0, 1, 32, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E23_Tbl[] = {
    { txn_ST_boxeng_r2_3a, 0, 1, 128, 0 },
    { txn_ST_boxeng_r2_3b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r2_3c, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E31_Tbl[] = {
    { txn_ST_boxeng_r3_1a, 0, 1, 128, 0 },
    { txn_ST_boxeng_r3_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r1_3b, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_E3S_Tbl[] = {
    { txn_ST_boxeng_r3_sa, 0, 1, 128, 0 },
    { txn_ST_boxeng_r3_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r1_3b, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_ES1_Tbl[] = {
    { txn_ST_boxeng_rs_1a, 0, 1, 128, 0 },
    { txn_ST_boxeng_rs_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_r2_1c, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_ES3_Tbl[] = {
    { txn_ST_boxeng_rs_3a, 0, 1, 128, 0 },
    { txn_ST_boxeng_rs_3b, 0, 1, 128, 20 },
    { txn_ST_boxeng_rs_3c, 0, 1, 128, 40 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_ESS_Tbl[] = {
    { txn_ST_boxeng_rs_sa, 0, 1, 128, 0 },
    { txn_ST_boxeng_rs_sb, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G11_Tbl[] = {
    { txn_ST_boxDE_R1_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G12_Tbl[] = {
    { txn_ST_boxDE_R1_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G13_Tbl[] = {
    { txn_ST_boxDE_R1_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G1S_Tbl[] = {
    { txn_ST_boxDE_R1_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G21_Tbl[] = {
    { txn_ST_boxDE_R2_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G22_Tbl[] = {
    { txn_ST_boxDE_R2_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G23_Tbl[] = {
    { txn_ST_boxDE_R2_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G2S_Tbl[] = {
    { txn_ST_boxDE_R2_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G31_Tbl[] = {
    { txn_ST_boxDE_R3_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G32_Tbl[] = {
    { txn_ST_boxDE_R3_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G33_Tbl[] = {
    { txn_ST_boxDE_R3_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_G3S_Tbl[] = {
    { txn_ST_boxDE_R3_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_GS1_Tbl[] = {
    { txn_ST_boxDE_RS_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_GS2_Tbl[] = {
    { txn_ST_boxDE_RS_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_GS3_Tbl[] = {
    { txn_ST_boxDE_RS_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_GSS_Tbl[] = {
    { txn_ST_boxDE_RS_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F11_Tbl[] = {
    { txn_ST_boxFR_R1_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F12_Tbl[] = {
    { txn_ST_boxFR_R1_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F13_Tbl[] = {
    { txn_ST_boxFR_R1_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F1S_Tbl[] = {
    { txn_ST_boxFR_R1_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F21_Tbl[] = {
    { txn_ST_boxFR_R2_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F22_Tbl[] = {
    { txn_ST_boxFR_R2_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F23_Tbl[] = {
    { txn_ST_boxFR_R2_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F2S_Tbl[] = {
    { txn_ST_boxFR_R2_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F31_Tbl[] = {
    { txn_ST_boxFR_R3_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F32_Tbl[] = {
    { txn_ST_boxFR_R3_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F33_Tbl[] = {
    { txn_ST_boxFR_R3_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_F3S_Tbl[] = {
    { txn_ST_boxFR_R3_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_FS1_Tbl[] = {
    { txn_ST_boxFR_RS_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_FS2_Tbl[] = {
    { txn_ST_boxFR_RS_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_FS3_Tbl[] = {
    { txn_ST_boxFR_RS_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_FSS_Tbl[] = {
    { txn_ST_boxFR_RS_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S11_Tbl[] = {
    { txn_ST_boxSP_R1_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S12_Tbl[] = {
    { txn_ST_boxSP_R1_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S13_Tbl[] = {
    { txn_ST_boxSP_R1_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S1S_Tbl[] = {
    { txn_ST_boxSP_R1_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S21_Tbl[] = {
    { txn_ST_boxSP_R2_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S22_Tbl[] = {
    { txn_ST_boxSP_R2_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S23_Tbl[] = {
    { txn_ST_boxSP_R2_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S2S_Tbl[] = {
    { txn_ST_boxSP_R2_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S31_Tbl[] = {
    { txn_ST_boxSP_R3_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S32_Tbl[] = {
    { txn_ST_boxSP_R3_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S33_Tbl[] = {
    { txn_ST_boxSP_R3_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_S3S_Tbl[] = {
    { txn_ST_boxSP_R3_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_SS1_Tbl[] = {
    { txn_ST_boxSP_RS_1, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_SS2_Tbl[] = {
    { txn_ST_boxSP_RS_2, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_SS3_Tbl[] = {
    { txn_ST_boxSP_RS_3, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxRule_SSS_Tbl[] = {
    { txn_ST_boxSP_RS_S, 0, 1, 128, 20 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *BoxRule_Tbl[][5] = {
    { BoxRule_J11_Tbl, BoxRule_E11_Tbl, BoxRule_G11_Tbl, BoxRule_F11_Tbl, BoxRule_S11_Tbl },
    { BoxRule_J12_Tbl, BoxRule_E12_Tbl, BoxRule_G12_Tbl, BoxRule_F12_Tbl, BoxRule_S12_Tbl },
    { BoxRule_J13_Tbl, BoxRule_E13_Tbl, BoxRule_G13_Tbl, BoxRule_F13_Tbl, BoxRule_S13_Tbl },
    { BoxRule_J1S_Tbl, BoxRule_E1S_Tbl, BoxRule_G1S_Tbl, BoxRule_F1S_Tbl, BoxRule_S1S_Tbl },
    { BoxRule_J21_Tbl, BoxRule_E21_Tbl, BoxRule_G21_Tbl, BoxRule_F21_Tbl, BoxRule_S21_Tbl },
    { BoxRule_J22_Tbl, BoxRule_E22_Tbl, BoxRule_G22_Tbl, BoxRule_F22_Tbl, BoxRule_S22_Tbl },
    { BoxRule_J23_Tbl, BoxRule_E23_Tbl, BoxRule_G23_Tbl, BoxRule_F23_Tbl, BoxRule_S23_Tbl },
    { BoxRule_J23_Tbl, BoxRule_E23_Tbl, BoxRule_G2S_Tbl, BoxRule_F2S_Tbl, BoxRule_S2S_Tbl },
    { BoxRule_J31_Tbl, BoxRule_E31_Tbl, BoxRule_G31_Tbl, BoxRule_F31_Tbl, BoxRule_S31_Tbl },
    { BoxRule_J31_Tbl, BoxRule_E31_Tbl, BoxRule_G32_Tbl, BoxRule_F32_Tbl, BoxRule_S32_Tbl },
    { BoxRule_J31_Tbl, BoxRule_E31_Tbl, BoxRule_G33_Tbl, BoxRule_F33_Tbl, BoxRule_S33_Tbl },
    { BoxRule_J3S_Tbl, BoxRule_E3S_Tbl, BoxRule_G3S_Tbl, BoxRule_F3S_Tbl, BoxRule_S3S_Tbl },
    { BoxRule_JS1_Tbl, BoxRule_ES1_Tbl, BoxRule_GS1_Tbl, BoxRule_FS1_Tbl, BoxRule_SS1_Tbl },
    { BoxRule_J22_Tbl, BoxRule_E22_Tbl, BoxRule_GS2_Tbl, BoxRule_FS2_Tbl, BoxRule_SS2_Tbl },
    { BoxRule_JS3_Tbl, BoxRule_ES3_Tbl, BoxRule_GS3_Tbl, BoxRule_FS3_Tbl, BoxRule_SS3_Tbl },
    { BoxRule_JSS_Tbl, BoxRule_ESS_Tbl, BoxRule_GSS_Tbl, BoxRule_FSS_Tbl, BoxRule_SSS_Tbl }
};
static const SpriteBlock BoxAdvice_J11_Tbl[] = {
    { txn_ST_boxw_a1_1_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a1_1_2a, 0, 1, 128, 48 },
    { txn_ST_boxw_a1_1_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J12_Tbl[] = {
    { txn_ST_boxw_a1_2_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a1_2_2a, 0, 1, 128, 48 },
    { txn_ST_boxw_a1_2_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J13_Tbl[] = {
    { txn_ST_boxw_a1_3_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a1_3_2a, 0, 1, 256, 48 },
    { txn_ST_boxw_a1_3_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J1S_Tbl[] = {
    { txn_ST_boxw_a1_s_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a1_s_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J21_Tbl[] = {
    { txn_ST_boxw_a2_1_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a1_2_2a, 0, 1, 128, 48 },
    { txn_ST_boxw_a1_2_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J22_Tbl[] = {
    { txn_ST_boxw_a2_2_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a2_2_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J23_Tbl[] = {
    { txn_ST_boxw_a2_3_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a2_3_2a, 0, 1, 128, 48 },
    { txn_ST_boxw_a2_3_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J2S_Tbl[] = {
    { txn_ST_boxw_a2_s_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a2_s_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J31_Tbl[] = {
    { txn_ST_boxw_a3_1_1a, 0, 1, 256, 0 },
    { txn_ST_boxw_a3_1_1b, 0, 1, 128, 20 },
    { txn_ST_boxw_a3_1_2a, 0, 1, 128, 48 },
    { txn_ST_boxw_a3_1_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J32_Tbl[] = {
    { txn_ST_boxw_a3_2_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a3_2_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J33_Tbl[] = {
    { txn_ST_boxw_a3_3_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a3_3_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_J3S_Tbl[] = {
    { txn_ST_boxw_a3_s_1, 0, 1, 256, 0 },
    { txn_ST_boxw_a3_s_2a, 0, 1, 256, 48 },
    { txn_ST_boxw_a3_s_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_JS1_Tbl[] = {
    { txn_ST_boxw_as_1_1a, 0, 1, 256, 0 },
    { txn_ST_boxw_as_1_1b, 0, 1, 128, 20 },
    { txn_ST_boxw_as_1_2a, 0, 1, 256, 48 },
    { txn_ST_boxw_as_1_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_JS3_Tbl[] = {
    { txn_ST_boxw_as_3_1, 0, 1, 256, 0 },
    { txn_ST_boxw_as_3_2, 0, 1, 128, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_JSS_Tbl[] = {
    { txn_ST_boxw_as_s_1, 0, 1, 128, 0 },
    { txn_ST_boxw_as_s_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E11_Tbl[] = {
    { txn_ST_boxeng_a1_1_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a1_1_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_a1_1_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a1_1_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E12_Tbl[] = {
    { txn_ST_boxeng_a1_2_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a1_2_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_a1_2_2, 0, 1, 128, 48 },
    { txn_ST_boxeng_a1_2_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E13_Tbl[] = {
    { txn_ST_boxeng_a1_3_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a1_3_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a1_3_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E1S_Tbl[] = {
    { txn_ST_boxeng_a1_s_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a1_s_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_a1_s_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a1_s_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E21_Tbl[] = {
    { txn_ST_boxeng_a2_1_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a1_2_2, 0, 1, 128, 48 },
    { txn_ST_boxeng_a1_2_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E22_Tbl[] = {
    { txn_ST_boxeng_a2_2_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a2_2_1b, 0, 1, 64, 20 },
    { txn_ST_boxeng_a2_2_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a2_2_2b, 0, 1, 64, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E23_Tbl[] = {
    { txn_ST_boxeng_a2_3_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a2_3_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E2S_Tbl[] = {
    { txn_ST_boxeng_a2_s_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a2_s_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a2_s_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E31_Tbl[] = {
    { txn_ST_boxeng_a3_1_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a3_1_1b, 0, 1, 256, 20 },
    { txn_ST_boxeng_a3_1_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a3_1_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E32_Tbl[] = {
    { txn_ST_boxeng_a3_2_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a3_2_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a3_2_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E33_Tbl[] = {
    { txn_ST_boxeng_a3_3_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a3_3_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_a3_3_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_a3_3_2b, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_E3S_Tbl[] = {
    { txn_ST_boxeng_a3_s_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_a3_s_1b, 0, 1, 64, 20 },
    { txn_ST_boxeng_a3_s_2a, 0, 1, 256, 48 },
    { txn_ST_boxeng_a3_s_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_ES1_Tbl[] = {
    { txn_ST_boxeng_as_1_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_as_1_1b, 0, 1, 128, 20 },
    { txn_ST_boxeng_as_1_2a, 0, 1, 256, 48 },
    { txn_ST_boxeng_as_1_2b, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_ES3_Tbl[] = {
    { txn_ST_boxeng_as_3_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_as_3_2, 0, 1, 256, 48 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_ESS_Tbl[] = {
    { txn_ST_boxeng_as_s_1, 0, 1, 256, 0 },
    { txn_ST_boxeng_as_s_2, 0, 1, 256, 48 },
    { txn_ST_boxeng_as_s_2b, 0, 1, 64, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G11_Tbl[] = {
    { txn_ST_boxDE_A1_1, 0, 1, 256, 20 },
    { txn_ST_boxDE_A1_1a, 0, 1, 256, 84 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G12_Tbl[] = {
    { txn_ST_boxDE_A1_2, 0, 1, 256, 20 },
    { txn_ST_boxDE_A1_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G13_Tbl[] = {
    { txn_ST_boxDE_A1_3, 0, 1, 256, 20 },
    { txn_ST_boxDE_A1_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G1S_Tbl[] = {
    { txn_ST_boxDE_A1_S, 0, 1, 256, 20 },
    { txn_ST_boxDE_A1_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G21_Tbl[] = {
    { txn_ST_boxDE_A2_1, 0, 1, 256, 20 },
    { txn_ST_boxDE_A2_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G22_Tbl[] = {
    { txn_ST_boxDE_A2_2, 0, 1, 256, 20 },
    { txn_ST_boxDE_A2_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G23_Tbl[] = {
    { txn_ST_boxDE_A2_3, 0, 1, 256, 20 },
    { txn_ST_boxDE_A2_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G2S_Tbl[] = {
    { txn_ST_boxDE_A2_S, 0, 1, 256, 20 },
    { txn_ST_boxDE_A2_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G31_Tbl[] = {
    { txn_ST_boxDE_A3_1, 0, 1, 256, 20 },
    { txn_ST_boxDE_A3_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G32_Tbl[] = {
    { txn_ST_boxDE_A3_2, 0, 1, 256, 20 },
    { txn_ST_boxDE_A3_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G33_Tbl[] = {
    { txn_ST_boxDE_A3_3, 0, 1, 256, 20 },
    { txn_ST_boxDE_A3_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_G3S_Tbl[] = {
    { txn_ST_boxDE_A3_S, 0, 1, 256, 20 },
    { txn_ST_boxDE_A3_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_GS1_Tbl[] = {
    { txn_ST_boxDE_AS_1, 0, 1, 256, 20 },
    { txn_ST_boxDE_AS_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_GS2_Tbl[] = {
    { txn_ST_boxDE_AS_2, 0, 1, 256, 20 },
    { txn_ST_boxDE_AS_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_GS3_Tbl[] = {
    { txn_ST_boxDE_AS_3, 0, 1, 256, 20 },
    { txn_ST_boxDE_AS_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_GSS_Tbl[] = {
    { txn_ST_boxDE_AS_S, 0, 1, 256, 20 },
    { txn_ST_boxDE_AS_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F11_Tbl[] = {
    { txn_ST_boxFR_A1_1, 0, 1, 256, 20 },
    { txn_ST_boxFR_A1_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F12_Tbl[] = {
    { txn_ST_boxFR_A1_2, 0, 1, 256, 20 },
    { txn_ST_boxFR_A1_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F13_Tbl[] = {
    { txn_ST_boxFR_A1_3, 0, 1, 256, 20 },
    { txn_ST_boxFR_A1_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F1S_Tbl[] = {
    { txn_ST_boxFR_A1_S, 0, 1, 256, 20 },
    { txn_ST_boxFR_A1_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F21_Tbl[] = {
    { txn_ST_boxFR_A2_1, 0, 1, 256, 20 },
    { txn_ST_boxFR_A2_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F22_Tbl[] = {
    { txn_ST_boxFR_A2_2, 0, 1, 256, 20 },
    { txn_ST_boxFR_A2_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F23_Tbl[] = {
    { txn_ST_boxFR_A2_3, 0, 1, 256, 20 },
    { txn_ST_boxFR_A2_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F2S_Tbl[] = {
    { txn_ST_boxFR_A2_S, 0, 1, 256, 20 },
    { txn_ST_boxFR_A2_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F31_Tbl[] = {
    { txn_ST_boxFR_A3_1, 0, 1, 256, 20 },
    { txn_ST_boxFR_A3_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F32_Tbl[] = {
    { txn_ST_boxFR_A3_2, 0, 1, 256, 20 },
    { txn_ST_boxFR_A3_2a, 0, 1, 256, 84 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F33_Tbl[] = {
    { txn_ST_boxFR_A3_3, 0, 1, 256, 20 },
    { txn_ST_boxFR_A3_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_F3S_Tbl[] = {
    { txn_ST_boxFR_A3_S, 0, 1, 256, 20 },
    { txn_ST_boxFR_A3_Sa, 0, 1, 256, 84 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_FS1_Tbl[] = {
    { txn_ST_boxFR_AS_1, 0, 1, 256, 20 },
    { txn_ST_boxFR_AS_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_FS2_Tbl[] = {
    { txn_ST_boxFR_AS_2, 0, 1, 256, 20 },
    { txn_ST_boxFR_AS_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_FS3_Tbl[] = {
    { txn_ST_boxFR_AS_3, 0, 1, 256, 20 },
    { txn_ST_boxFR_AS_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_FSS_Tbl[] = {
    { txn_ST_boxFR_AS_S, 0, 1, 256, 20 },
    { txn_ST_boxFR_AS_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S11_Tbl[] = {
    { txn_ST_boxSP_A1_1, 0, 1, 256, 20 },
    { txn_ST_boxSP_A1_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S12_Tbl[] = {
    { txn_ST_boxSP_A1_2, 0, 1, 256, 20 },
    { txn_ST_boxSP_A1_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S13_Tbl[] = {
    { txn_ST_boxSP_A1_3, 0, 1, 256, 20 },
    { txn_ST_boxSP_A1_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S1S_Tbl[] = {
    { txn_ST_boxSP_A1_S, 0, 1, 256, 20 },
    { txn_ST_boxSP_A1_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S21_Tbl[] = {
    { txn_ST_boxSP_A2_1, 0, 1, 256, 20 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S22_Tbl[] = {
    { txn_ST_boxSP_A2_2, 0, 1, 256, 20 },
    { txn_ST_boxSP_A2_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S23_Tbl[] = {
    { txn_ST_boxSP_A2_3, 0, 1, 256, 20 },
    { txn_ST_boxSP_A2_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S2S_Tbl[] = {
    { txn_ST_boxSP_A2_S, 0, 1, 256, 20 },
    { txn_ST_boxSP_A2_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S31_Tbl[] = {
    { txn_ST_boxSP_A3_1, 0, 1, 256, 20 },
    { txn_ST_boxSP_A3_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S32_Tbl[] = {
    { txn_ST_boxSP_A3_2, 0, 1, 256, 20 },
    { txn_ST_boxSP_A3_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S33_Tbl[] = {
    { txn_ST_boxSP_A3_3, 0, 1, 256, 20 },
    { txn_ST_boxSP_A3_3a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_S3S_Tbl[] = {
    { txn_ST_boxSP_A3_S, 0, 1, 256, 20 },
    { txn_ST_boxSP_A3_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_SS1_Tbl[] = {
    { txn_ST_boxSP_AS_1, 0, 1, 256, 20 },
    { txn_ST_boxSP_AS_1a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_SS2_Tbl[] = {
    { txn_ST_boxSP_AS_2, 0, 1, 256, 20 },
    { txn_ST_boxSP_AS_2a, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_SS3_Tbl[] = {
    { txn_ST_boxSP_AS_3, 0, 1, 256, 20 },
    { txn_ST_boxSP_AS_3a, 0, 1, 128, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock BoxAdvice_SSS_Tbl[] = {
    { txn_ST_boxSP_AS_S, 0, 1, 128, 20 },
    { txn_ST_boxSP_AS_Sa, 0, 1, 256, 68 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_VMS_AC10[] = {
    { txn_ST_VMS_AC10, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A1[] = {
    { txn_ST_ASCII_A1, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A2[] = {
    { txn_ST_ASCII_A2, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A3[] = {
    { txn_ST_ASCII_A3, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A4[] = {
    { txn_ST_ASCII_A4, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A5[] = {
    { txn_ST_ASCII_A5, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A6[] = {
    { txn_ST_ASCII_A6, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII_A7[] = {
    { txn_ST_ASCII_A7, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A1[] = {
    { txn_ST_mode_ASCII16_1, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A2[] = {
    { txn_ST_mode_ASCII16_2, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A3[] = {
    { txn_ST_mode_ASCII16_3, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A4[] = {
    { txn_ST_mode_ASCII16_4, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A5[] = {
    { txn_ST_mode_ASCII16_5, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A6[] = {
    { txn_ST_mode_ASCII16_6, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock ST_ASCII16_A7[] = {
    { txn_ST_mode_ASCII16_7, 0, 1, 328, 248 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *BoxAdvice_Tbl[][5] = {
    { BoxAdvice_J11_Tbl, BoxAdvice_E11_Tbl, BoxAdvice_G11_Tbl, BoxAdvice_F11_Tbl, BoxAdvice_S11_Tbl },
    { BoxAdvice_J12_Tbl, BoxAdvice_E12_Tbl, BoxAdvice_G12_Tbl, BoxAdvice_F12_Tbl, BoxAdvice_S12_Tbl },
    { BoxAdvice_J13_Tbl, BoxAdvice_E13_Tbl, BoxAdvice_G13_Tbl, BoxAdvice_F13_Tbl, BoxAdvice_S13_Tbl },
    { BoxAdvice_J1S_Tbl, BoxAdvice_E1S_Tbl, BoxAdvice_G1S_Tbl, BoxAdvice_F1S_Tbl, BoxAdvice_S1S_Tbl },
    { BoxAdvice_J21_Tbl, BoxAdvice_E21_Tbl, BoxAdvice_G21_Tbl, BoxAdvice_F21_Tbl, BoxAdvice_S21_Tbl },
    { BoxAdvice_J22_Tbl, BoxAdvice_E22_Tbl, BoxAdvice_G22_Tbl, BoxAdvice_F22_Tbl, BoxAdvice_S22_Tbl },
    { BoxAdvice_J23_Tbl, BoxAdvice_E23_Tbl, BoxAdvice_G23_Tbl, BoxAdvice_F23_Tbl, BoxAdvice_S23_Tbl },
    { BoxAdvice_J2S_Tbl, BoxAdvice_E2S_Tbl, BoxAdvice_G2S_Tbl, BoxAdvice_F2S_Tbl, BoxAdvice_S2S_Tbl },
    { BoxAdvice_J31_Tbl, BoxAdvice_E31_Tbl, BoxAdvice_G31_Tbl, BoxAdvice_F31_Tbl, BoxAdvice_S31_Tbl },
    { BoxAdvice_J32_Tbl, BoxAdvice_E32_Tbl, BoxAdvice_G32_Tbl, BoxAdvice_F32_Tbl, BoxAdvice_S32_Tbl },
    { BoxAdvice_J33_Tbl, BoxAdvice_E33_Tbl, BoxAdvice_G33_Tbl, BoxAdvice_F33_Tbl, BoxAdvice_S33_Tbl },
    { BoxAdvice_J3S_Tbl, BoxAdvice_E3S_Tbl, BoxAdvice_G3S_Tbl, BoxAdvice_F3S_Tbl, BoxAdvice_S3S_Tbl },
    { BoxAdvice_JS1_Tbl, BoxAdvice_ES1_Tbl, BoxAdvice_GS1_Tbl, BoxAdvice_FS1_Tbl, BoxAdvice_SS1_Tbl },
    { BoxAdvice_J23_Tbl, BoxAdvice_E23_Tbl, BoxAdvice_GS2_Tbl, BoxAdvice_FS2_Tbl, BoxAdvice_SS2_Tbl },
    { BoxAdvice_JS3_Tbl, BoxAdvice_ES3_Tbl, BoxAdvice_GS3_Tbl, BoxAdvice_FS3_Tbl, BoxAdvice_SS3_Tbl },
    { BoxAdvice_JSS_Tbl, BoxAdvice_ESS_Tbl, BoxAdvice_GSS_Tbl, BoxAdvice_FSS_Tbl, BoxAdvice_SSS_Tbl }
};
static const int VM_Message_noTbl[][5][3] = {
    {
        { 699 },
        { 815, -64 },
        { 1020, -64 },
        { 880, -13 },
        { 1160, -64 }
    },
    {
        { 702 },
        { 816, -64 },
        { 1021, -35 },
        { 881, -4 },
        { 1161, -4 }
    },
    {
        { 703 },
        { 817, -64 },
        { 1022, -98 },
        { 882 }
    },
    {
        { 704 },
        { 818, 78 },
        { 1023, 60 },
        { 883, 28 },
        { 1162, 28 }
    },
    {
        { 705 },
        { 819, -64 },
        { 1024, -46 },
        { 884, -42 },
        { 1163, -42 }
    },
    {
        { 706, 42, 8 },
        { 820, -64, 85 },
        { 1025, -94, 56 },
        { 885, -84, 172 },
        { 1164, -84, 81 }
    },
    {
        { 707, 42, 8 },
        { 821, -64, 231 },
        { 1026, -13, 162 },
        { 886, -35, 237 },
        { 1165, -35, 284 }
    },
    {
        { 709, 42, 8 },
        { 822, 45, 339 },
        { 1027, -23, 265 },
        { 887, -29, 311 },
        { 1166, -29, 372 }
    },
    {
        { 710, 42, 8 },
        { 823, -37, 283 },
        { 1028, -23, 173 },
        { 888, -6, 248 },
        { 1167, -6, 294 }
    },
    {
        { 711 },
        { 824, -64 },
        { 1029, -56 },
        { 889, -3 },
        { 1168, -3 }
    },
    {
        { 141 },
        { 158, -60 },
        { 208, -21 },
        { 183, -81 },
        { 234, -81 }
    },
    {
        { 0 },
        { 0 },
        { 0 },
        { 0, 217 },
        { 235, 217 }
    },
    {
        { 712 },
        { 825, 86 },
        { 1030, -12 },
        { 890, -61 },
        { 1169, -61 }
    },
    {
        { 713 },
        { 826, -64 },
        { 1031, -64 },
        { 891, -34 },
        { 1170, -34 }
    },
    {
        { 714, 42, 8 },
        { 827, -3, 285 },
        { 1032, -39, 197 },
        { 892, 28, 231 },
        { 1171, 28, 298 }
    },
    {
        { 715 },
        { 828, -64 },
        { 1033, -6 },
        { 893, -8 },
        { 1172, -8 }
    },
    {
        { 716 },
        { 829, -20 },
        { 1034, -28 },
        { 894, -32 },
        { 1173, -32 }
    },
    {
        { 717, 56, 8 },
        { 830, 28, 156 },
        { 1035, -1 },
        { 895, -23, 190 },
        { 1174, -23, 162 }
    },
    {
        { 718 },
        { 831, -65 },
        { 1036, -16 },
        { 896 },
        { 1175, -39 }
    },
    {
        { 719, 56, 8 },
        { 832, 22, -26 },
        { 1037, -58, 5 },
        { 897, 23, 1 },
        { 1176, 23, -11 }
    },
    {
        { 720 },
        { 833, -59 },
        { 1038, -92 },
        { 898, -92 },
        { 1177, -92 }
    },
    {
        { 721, 56, 8 },
        { 834, 49, 137 },
        { 1039, -97, 1 },
        { 899, -56, 34 },
        { 1178, -56, 134 }
    },
    {
        { 722, 56, 8 },
        { 835, 31, -17 },
        { 1040, -16, 6 },
        { 900, -19, 8 },
        { 1179, -114, 45 }
    },
    {
        { 723 },
        { 836, -62 },
        { 1041, -94 },
        { 901, -85 },
        { 1180, -85 }
    },
    {
        { 724, 56, 1 },
        { 837, 11, 157 },
        { 1042, -8, 56 },
        { 902, 32, 213 },
        { 1181, 32, 131 }
    },
    {
        { 725, 56, 1 },
        { 838, -114, 212 },
        { 1043, -40, 70 },
        { 903, -65, 36 },
        { 1182, -65, 42 }
    },
    {
        { 726 },
        { 839 },
        { 1044, -20 },
        { 904, -1 },
        { 1183, -1 }
    },
    {
        { 727, 56, 8 },
        { 840, 0, 132 },
        { 1045, -15, 157 },
        { 905, 0, 194 },
        { 1184, -49, 100 }
    },
    {
        { 728 },
        { 841 },
        { 1046, -16 },
        { 906, 1 },
        { 1185, -19 }
    },
    {
        { 729 },
        { 842 },
        { 1047, -16 },
        { 907, 1 },
        { 1186, -14 }
    },
    {
        { 730, 56, 8 },
        { 843, 3, 179 },
        { 1048, -11, 100 },
        { 908, -68, 250 },
        { 1187, -4, 181 }
    },
    {
        { 731, 56, 8 },
        { 844, -43, 149 },
        { 1049, -93, 73 },
        { 909, -68, 236 },
        { 1188, -21, 132 }
    },
    {
        { 732 },
        { 845 },
        { 1050, -28 },
        { 910, -18 },
        { 1189, -18 }
    },
    {
        { 733 },
        { 846 },
        { 1051, -28 },
        { 911, -18 },
        { 1190, -18 }
    },
    {
        { 734, 0, 8 },
        { 847, -33, 207 },
        { 1052, -23, 137 },
        { 912, -6, 210 },
        { 1191, -6, 257 }
    },
    {
        { 735 },
        { 848, -11 },
        { 1053, -2 },
        { 913, -2 },
        { 1192, -2 }
    },
    {
        { 855 },
        { 855 },
        { 1060, 24 },
        { 920, 28 },
        { 1199, 28 }
    },
    {
        { 856 },
        { 856 },
        { 1061, -32 },
        { 921, -22 },
        { 1200, 38 }
    },
    {
        { 858 },
        { 858 },
        { 1062, -28 },
        { 922, -22 },
        { 1201, 38 }
    },
    {
        { 859, -11 },
        { 859, -11 },
        { 1063, -31 },
        { 923, -6 },
        { 1202, -6 }
    },
    {
        { 860, -11 },
        { 860, -11 },
        { 1064, -13 },
        { 924, -15 },
        { 1203, -15 }
    },
    {
        { 861 },
        { 861 },
        { 1065, -64 },
        { 925, -86 },
        { 1204, -86 }
    },
    {
        { 862 },
        { 862 },
        { 1066, -17 },
        { 926, -14 },
        { 1205, -14 }
    },
    {
        { 863 },
        { 863 },
        { 1067, -16 },
        { 927, -3 },
        { 1206, -3 }
    },
    {
        { 864 },
        { 864 },
        { 1068, -11 },
        { 928, -29 },
        { 1207, -29 }
    },
    {
        { 865 },
        { 865 },
        { 1069, -1 },
        { 929, -106 },
        { 1208, -106 }
    },
    {
        { 866 },
        { 866 },
        { 1070, -43 },
        { 930, -32 },
        { 1209, -32 }
    },
    {
        { 867 },
        { 867 },
        { 1071, -86 },
        { 931, -42 },
        { 1210, -42 }
    },
    {
        { 868 },
        { 868 },
        { 1072, -4 },
        { 932, -9 },
        { 1211, -15 }
    },
    {
        { 869 },
        { 869 },
        { 1073, -2 },
        { 933, -8 },
        { 1212, -3 }
    },
    {
        { 157 },
        { 157 },
        { 207 },
        { 182 },
        { 232 }
    },
    {
        { 871 },
        { 871 },
        { 1075 },
        { 935 },
        { 1214 }
    },
    {
        { 153 },
        { 153 },
        { 203 },
        { 178 },
        { 228 }
    },
    {
        { 154 },
        { 154 },
        { 204 },
        { 179 },
        { 229 }
    }
};
static int VM_Message_NameSpace_Tbl[][5] = {
    { 4, 4, 5, 4, 4 },
    { 4, 4, 8, 10, 12 }
};
static const SpriteBlock SelectBack_304A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -148, 0 },
    { txn_ST_mode_waku_c, 0, 36, -140, 0 },
    { txn_ST_mode_waku_r, 0, 1, 148, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_304B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -148, 0 },
    { txn_ST_mode_waku2_c, 0, 36, -140, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 148, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_256A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -124, 0 },
    { txn_ST_mode_waku_c, 0, 30, -116, 0 },
    { txn_ST_mode_waku_r, 0, 1, 124, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_256B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -124, 0 },
    { txn_ST_mode_waku2_c, 0, 30, -116, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 124, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_160A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -76, 0 },
    { txn_ST_mode_waku_c, 0, 18, -68, 0 },
    { txn_ST_mode_waku_r, 0, 1, 76, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_160B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -76, 0 },
    { txn_ST_mode_waku2_c, 0, 18, -68, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 76, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_128A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -60, 0 },
    { txn_ST_mode_waku_c, 0, 14, -52, 0 },
    { txn_ST_mode_waku_r, 0, 1, 60, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_128B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -60, 0 },
    { txn_ST_mode_waku2_c, 0, 14, -52, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 60, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_96A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -44, 0 },
    { txn_ST_mode_waku_c, 0, 10, -36, 0 },
    { txn_ST_mode_waku_r, 0, 1, 44, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_96B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -44, 0 },
    { txn_ST_mode_waku2_c, 0, 10, -36, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 44, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_64A_Tbl[] = {
    { txn_ST_mode_waku_l, 0, 1, -28, 0 },
    { txn_ST_mode_waku_c, 0, 6, -20, 0 },
    { txn_ST_mode_waku_r, 0, 1, 28, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock SelectBack_64B_Tbl[] = {
    { txn_ST_mode_waku2_l, 0, 1, -28, 0 },
    { txn_ST_mode_waku2_c, 0, 6, -20, 0 },
    { txn_ST_mode_waku2_r, 0, 1, 28, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameBack_A_Tbl[] = {
    { txn_ST_Select_White, 6, 1, 0, 0 },
    { txn_ST_sl_wakuhaji1, 0, 1, 96, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameBack_B_Tbl[] = {
    { txn_ST_Select_White, 6, 1, 0, 0 },
    { txn_ST_sl_wakuhaji2, 0, 1, 96, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameBack_C_Tbl[] = {
    { txn_ST_Select_White, 6, 1, 0, 0 },
    { txn_ST_sl_wakuhaji3, 0, 1, 96, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameBack_D_Tbl[] = {
    { txn_ST_Select_White, 6, 1, 0, 0 },
    { txn_ST_sl_wakuhaji4, 0, 1, 96, 0 },
    { 0, 0, 0, 0, 0 }
};
static SpriteBlock *NameBack_Tbl[] = { NameBack_A_Tbl, NameBack_B_Tbl, NameBack_C_Tbl, NameBack_D_Tbl };
SpriteBlock RecordListTitle_A_Tbl_German[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STG_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STG_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STG_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STG_rec_obi_name, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_B_Tbl_German[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STG_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STG_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STG_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STG_rec_obi_date, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_C_Tbl_German[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STG_rec_obi_ranking, 0, 1, 80, 8 },
    { txn_ST_rec_obi_space, 0, 0, 88, 8 },
    { txn_STG_rec_obi_score, 0, 1, 208, 8 },
    { txn_ST_rec_obi_space, 0, 0, 216, 8 },
    { txn_STG_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STG_rec_obi_name, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_D_Tbl_German[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STG_rec_obi_ranking, 0, 1, 80, 8 },
    { txn_ST_rec_obi_space, 0, 0, 88, 8 },
    { txn_STG_rec_obi_score, 0, 1, 176, 8 },
    { txn_ST_rec_obi_space, 0, 0, 216, 8 },
    { txn_STG_rec_obi_cabbie, 0, 1, 336, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STG_rec_obi_date, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_A_Tbl_French[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STF_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STF_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STF_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STF_rec_obi_name, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_B_Tbl_French[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STF_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STF_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STF_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STF_rec_obi_date, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_C_Tbl_French[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STF_rec_obi_ranking, 0, 1, 80, 8 },
    { txn_ST_rec_obi_space, 0, 0, 88, 8 },
    { txn_STF_rec_obi_score, 0, 1, 176, 8 },
    { txn_ST_rec_obi_space, 0, 4, 216, 8 },
    { txn_STF_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STF_rec_obi_name, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_D_Tbl_French[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STF_rec_obi_ranking, 0, 1, 80, 8 },
    { txn_ST_rec_obi_space, 0, 0, 88, 8 },
    { txn_STF_rec_obi_score, 0, 1, 176, 8 },
    { txn_ST_rec_obi_space, 0, 4, 216, 8 },
    { txn_STF_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STF_rec_obi_date, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_A_Tbl_Spanish[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STS_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STS_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STS_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STS_rec_obi_name, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_B_Tbl_Spanish[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_STS_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_STS_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_STS_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_STS_rec_obi_date, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_C_Tbl_Spanish[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STS_rec_obi_ranking, 0, 1, 48, 8 },
    { txn_ST_rec_obi_space, 0, 4, 88, 8 },
    { txn_STS_rec_obi_score, 0, 1, 208, 8 },
    { txn_ST_rec_obi_space, 0, 0, 216, 8 },
    { txn_STS_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STS_rec_obi_name, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
SpriteBlock RecordListTitle_D_Tbl_Spanish[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_STS_rec_obi_ranking, 0, 1, 48, 8 },
    { txn_ST_rec_obi_space, 0, 4, 88, 8 },
    { txn_STS_rec_obi_score, 0, 1, 208, 8 },
    { txn_ST_rec_obi_space, 0, 0, 216, 8 },
    { txn_STS_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_STS_rec_obi_date, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameNoBack_Tbl[] = {
    { txn_ST_sl_maru, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock NameNoBackG_Tbl[] = {
    { txn_ST_sl_maru, 9, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock Vector32R_Tbl[] = {
    { txn_ST_sl_ya32_r, 0, 1, 0, 0 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListTitle_A_Tbl[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_ST_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_ST_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_ST_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_ST_rec_obi_name, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListTitle_B_Tbl[] = {
    { txn_ST_rec_obi_space, 0, 2, 8, 8 },
    { txn_ST_rec_obi_license, 0, 1, 64, 8 },
    { txn_ST_rec_obi_space, 0, 4, 104, 8 },
    { txn_ST_rec_obi_earned, 0, 1, 192, 8 },
    { txn_ST_rec_obi_space, 0, 4, 232, 8 },
    { txn_ST_rec_obi_cabbie, 0, 1, 320, 8 },
    { txn_ST_rec_obi_space, 0, 4, 360, 8 },
    { txn_ST_rec_obi_date, 0, 1, 448, 8 },
    { txn_ST_rec_obi_space, 0, 2, 488, 8 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListTitle_C_Tbl[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_ST_rec_obi_ranking, 0, 1, 48, 8 },
    { txn_ST_rec_obi_space, 0, 4, 88, 8 },
    { txn_ST_rec_obi_score, 0, 1, 176, 8 },
    { txn_ST_rec_obi_space, 0, 4, 216, 8 },
    { txn_ST_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_ST_rec_obi_name, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListTitle_D_Tbl[] = {
    { txn_ST_rec_obi_space, 0, 1, 8, 8 },
    { txn_ST_rec_obi_ranking, 0, 1, 48, 8 },
    { txn_ST_rec_obi_space, 0, 4, 88, 8 },
    { txn_ST_rec_obi_score, 0, 1, 176, 8 },
    { txn_ST_rec_obi_space, 0, 4, 216, 8 },
    { txn_ST_rec_obi_cabbie, 0, 1, 304, 8 },
    { txn_ST_rec_obi_space, 0, 4, 344, 8 },
    { txn_ST_rec_obi_date, 0, 1, 432, 8 },
    { txn_ST_rec_obi_space, 0, 3, 472, 8 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListBack_A_Tbl[] = {
    { txn_ST_Select_White, 12, 1, 256, 10 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock RecordListBack_B_Tbl[] = {
    { txn_ST_Select_White, 13, 1, 256, 10 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_A_U_Tbl[] = {
    { txn_ST_window_corner_ul, 0, 1, 4, 4 },
    { txn_ST_window_fuchi_u, 4, 1, 160, 4 },
    { txn_ST_window_corner_ur, 0, 1, 316, 4 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_A_C_Tbl[] = {
    { txn_ST_window_fuchi_l, 0, 1, 4, 4 },
    { txn_ST_window_nakami, 4, 1, 160, 4 },
    { txn_ST_window_fuchi_r, 0, 1, 316, 4 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_A_D_Tbl[] = {
    { txn_ST_window_corner_dl, 0, 1, 4, 4 },
    { txn_ST_window_fuchi_d, 4, 1, 160, 4 },
    { txn_ST_window_corner_dr, 0, 1, 316, 4 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_B_U_Tbl[] = {
    { txn_ST_window_corner_ul, 0, 1, 4, 4 },
    { txn_ST_window_fuchi_u, 5, 1, 312, 4 },
    { txn_ST_window_corner_ur, 0, 1, 620, 4 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_B_C_Tbl[] = {
    { txn_ST_window_fuchi_l, 0, 1, 4, 4 },
    { txn_ST_window_nakami, 5, 1, 312, 4 },
    { txn_ST_window_fuchi_r, 0, 1, 620, 4 },
    { 0, 0, 0, 0, 0 }
};
static const SpriteBlock WindowBack_B_D_Tbl[] = {
    { txn_ST_window_corner_dl, 0, 1, 4, 4 },
    { txn_ST_window_fuchi_d, 5, 1, 312, 4 },
    { txn_ST_window_corner_dr, 0, 1, 620, 4 },
    { 0, 0, 0, 0, 0 }
};
static const Uint32 SoundDecideGame_Tbl[] =
        { 673, 674, 675, 677, 606, 639, 608, 609, 652, 653, 654, 653, 655, 656, 657, 615, 661, 662, 663, 665 };
static const Uint32 SoundDecideAdvice_Tbl[] = { 634, 636, 638 };
int PauseDC;
int PauseDC_bk;
int NowDrive;
Sint32 NowAudio;
Sint32 NowLanguage;
int NowEntryNameNo;
int NowGetScore;
static MenuInterface menuSW;
static MenuSystem MenuSys[2];
static MenuFunction *winFuncTbl;
static int WindowOn;
static int NextWindowMode;
static int SetVMS;
static int vmsAccessWait;
static int AccessType;
static int MainModeBK;
static int SubModeBK;
static int boxLineBK;
static int SecretFlag;
static char SaveBlocksNum[3];
static int NowPeriType;
static int NowEntryChara;
static int NowSelectRanking;
static char entryName[4];
static char entryNameBK[4];
static int strNo;
static int chrNo;
static PERSONAL_DATA TotalRecords;
static int timer;
static NLsprarg spr_Screen;
static NLsprarg spr_Time;
static NLsprarg spr_Block;
static float sprZ;
static int sprMovingX;
static int sprMovingX2;
static int NowAdviceVoiceNo;
static int screenMode;
static int languageSelect;
static float scrTrnsl_Target;
static Sint32 retBK;
static int bikeTimer;
static NLpoint2 slideP;
static NLpoint3 chariP;
static AngleR chariR;
static float scale;
static float susY;
static SETUP_DATA undoSetupBackup;

/*
================
initSpriteBase

A picture in its own size at the top left, to be changed from there
================
*/
static void initSpriteBase(NLsprarg *spr)
{
    spr->x = 0.0f;
    spr->y = 0.0f;
    spr->z = 1.0f;
    spr->zm_x = 1.0f;
    spr->zm_y = 1.0f;
    spr->u0 = 0.0f;
    spr->v0 = 0.0f;
    spr->u1 = 1.0f;
    spr->v1 = 1.0f;
    spr->ang = 0;
    spr->attr = 0x300A;
    spr->trnsl = 1.0f;
    spr->listType = -1;
}

/*
================
putSpriteBlock

Draws a list of pictures, whose end has the number 0, at bx and by. num of them stand side by side
================
*/
static void putSpriteBlock(SpriteBlock *tbl, NLsprarg *spr, int bx, int by)
{
    SpriteBlockParam *paramTbl;
    int rpt;
    int i;
    NLthd *thdTbl;
    Uint16 no;                                              // our name

    spr->z = sprZ;
    no = tbl->spriteNo;
    while (tbl->spriteNo) {
        spr->sprno = no;
        paramTbl = &SpriteBlockParam_Tbl[tbl->param];
        spr->zm_x = paramTbl->zm_x;
        spr->zm_y = paramTbl->zm_y;
        spr->u0 = paramTbl->u0;
        spr->v0 = paramTbl->v0;
        spr->u1 = paramTbl->u1;
        spr->v1 = paramTbl->v1;
        rpt = tbl->num;
        spr->x = bx + tbl->x;
        spr->y = by + tbl->y;

        switch (paramTbl->col) {
        case 0:
            break;
        case 1:
            nlObjPutSetFadeColor(1.0f, 1.0f, 1.0f);
            break;
        case 2:
            nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
            break;
        case 3:
            nlObjPutSetFadeColor(0.5f, 0.5f, 0.5f);
            break;
        case 4:
            nlObjPutSetFadeColor(1.0f, 0.77f, 0.0f);
            break;
        case 5:
            nlObjPutSetFadeColor(0.1f, 0.4f, 1.0f);
            break;
        }
        while (rpt--) {
            nlSprPut(spr);

            // the next one begins where this one ends
            for (i = 18; i >= 0; i--) {
                if (spr->sprno >= SpriteList_Tbl[i][0]) {
                    thdTbl = (NLthd *) SpriteList_Tbl[i][1];
                    spr->x += thdTbl[spr->sprno - SpriteList_Tbl[i][0]].width;
                    break;
                }
            }
        }
        ResetFadeColor();
        tbl++;
        no = tbl->spriteNo;
    }
}

/*
================
putString

Writes a text. The lowest two bits of flag are the font; 0x4 puts x in its middle and 0x8 at its end; 0x10, 0x20, 0x40 and 0x80 make it black,
white, orange and grey; 0x20000 makes it half as high again.
================
*/
static void putString(int flag, float x, float y, float scale, char *name)
{
    float d;
    float d2;

    if (*name) {
        pfSetFilterMode(1);
        pfSetFont(flag & 3);
        if (flag & 0x20000) {
            d2 = scale * 1.5f;
        } else {
            d2 = scale;
        }
        pfSize(scale, d2);
        if (flag & 0x10) {
            pfColor(0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        } else if (flag & 0x20) {
            pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        } else if (flag & 0x40) {
            pfColor(0xFFFFC500, 0xFFFFC500, 0xFFFFC500, 0xFFFFC500);
        } else if (flag & 0x80) {
            pfColor(0xFF707070, 0xFF707070, 0xFF707070, 0xFF707070);
        }
        d = x;
        if (flag & 4) {
            d -= pfLength(name) * 0.5f;
        } else if (flag & 8) {
            d -= pfLength(name);
        }
        pfLocate(d, y);
        pfPuts(name);
        pfSetFilterMode(0);
    }
}

/*
================
PutStringFixPfont

Writes a text whose letters all have the same distance, space. flag is that of putString
================
*/
void PutStringFixPfont(int flag, float x, float y, char *string, float space, float scale)
{
    int i;
    int j;
    char disp_char[2];
    float scaleY;

    pfSetFont(flag & 3);
    scaleY = (flag & 0x20000) ? scale * 1.5f : scale;
    pfSize(scale, scaleY);

    for (i = 0; string[i]; i++) {
    }
    if (flag & 4) {
        x -= space * (i - 1) * 0.5f;
    } else if (flag & 8) {
        x -= space * (i - 1);
    }

    disp_char[1] = 0;
    for (j = 0; j < i; j++) {
        disp_char[0] = string[j];
        flag &= ~8;
        flag |= 4;
        putString(flag, x, y, scale, disp_char);
        x += space;
    }
}

/*
================
SetScreen

Darkens the picture behind the menu or makes it light again: mode is one of SCREEN_. ExecScreen draws it
================
*/
void SetScreen(int mode)
{
    screenMode = mode;
    switch (mode) {
    case SCREEN_INIT:
        spr_Screen.sprno = txn_ST_Select_White;
        spr_Screen.x = 0.0f;
        spr_Screen.y = 0.0f;
        spr_Screen.z = 0.4f;
        spr_Screen.zm_x = 40.0f;
        spr_Screen.zm_y = 32.0f;
        spr_Screen.u0 = 0.0f;
        spr_Screen.v0 = 0.0f;
        spr_Screen.u1 = 1.0f;
        spr_Screen.v1 = 1.0f;
        spr_Screen.ang = 0;
        spr_Screen.attr = 0x3005;
        spr_Screen.listType = 2;
        spr_Screen.trnsl = 0.0f;
        scrTrnsl_Target = 0.0f;
        pfSetZ(0.1f);
        break;
    case SCREEN_CLEAR:
        spr_Screen.trnsl = 0.0f;
    case SCREEN_TO_CLEAR:
        scrTrnsl_Target = 0.0f;
        break;
    case SCREEN_BLACK:
        spr_Screen.trnsl = 1.0f;
    case SCREEN_TO_BLACK:
        scrTrnsl_Target = 1.0f;
        break;
    case SCREEN_DIM:
        spr_Screen.trnsl = 0.75f;
    case SCREEN_TO_DIM:
        scrTrnsl_Target = 0.75f;
        break;
    }
}

/*
================
ExecScreen

Draws the dark picture behind the menu, one step nearer to what SetScreen wants
================
*/
void ExecScreen(void)
{
    if (nlAbs(scrTrnsl_Target - spr_Screen.trnsl) < 0.05f) {
        spr_Screen.trnsl = scrTrnsl_Target;
    } else {
        spr_Screen.trnsl += (scrTrnsl_Target - spr_Screen.trnsl > 0.0f) ? 0.05f : (scrTrnsl_Target - spr_Screen.trnsl < 0.0f) ? -0.05f : 0.0f;
    }
    if (spr_Screen.trnsl != 0.0f) {
        nlObjPutSetFadeColor(0.0f, 0.0f, 0.0f);
        nlSprPut(&spr_Screen);
        ResetFadeColor();
    }
}

/*
================
NextWindow

The window that comes when the one that is open now closes
================
*/
void NextWindow(int mode)
{
    NextWindowMode = mode;
}

/*
================
SetWindow

Opens a window, one of WINDOW_, in place of the one that was open. Those of the pause stop the game
================
*/
void SetWindow(int mode)
{
    MenuSystem *ms;
    int i;

    pdVibSetStopTime(0, NULL, NULL, 0);

    ms = &MenuSys[1];
    switch (mode) {
    case WINDOW_NONE:
    default:
        winFuncTbl = NULL;
        break;
    case WINDOW_PAUSE:
        winFuncTbl = PauseOnGame_funcTable;
        PauseDC = 1;
        break;
    case WINDOW_RETRY:
        winFuncTbl = PauseRetry_funcTable;
        PauseDC = 1;
        break;
    case WINDOW_GO_BACK_MENU:
        winFuncTbl = GoBackMenu_funcTable;
        break;
    case WINDOW_RECORD_ENTRY:
        winFuncTbl = RecordEntry_funcTable;
        break;
    case WINDOW_NAME_SELECT:
        winFuncTbl = NameSelect_funcTable;
        break;
    case WINDOW_NAME_ENTRY:
        winFuncTbl = NameEntry_funcTable;
        break;
    case WINDOW_NAME_WARNING:
        winFuncTbl = NameEntryWarning_funcTable;
        break;
    case WINDOW_NAME_DELETE:
        yesno = 0;
        winFuncTbl = NameDeleteReady_funcTable;
        break;
    case WINDOW_LOAD:
        winFuncTbl = LoadBackup_funcTable;
        break;
    case WINDOW_SAVE:
        winFuncTbl = SaveBackup_funcTable;
        break;
    case WINDOW_MISS_ACCESS:
        winFuncTbl = WarningMissAccess_funcTable;
        break;
    case WINDOW_NO_VMS:
        winFuncTbl = WarningNoVMS_funcTable;
        break;
    case WINDOW_NO_BLOCK:
        winFuncTbl = WarningNoBlock_funcTable;
        break;
    case WINDOW_NO_SAVE_GAME:
        if ((!ms->class && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD || GetMenuMode(0) == MM_MINI_GAME))
                || (MainModeBK && SubModeBK != 0 && SubModeBK != 1)) {
            winFuncTbl = ExitWinMenu_funcTable;
        } else {
            winFuncTbl = WarningNoSaveGame_funcTable;
        }
        break;
    case WINDOW_BOX_ADVICE:
        winFuncTbl = BoxAdvice_funcTable;
        break;
    case WINDOW_GOT_BIKE:
        winFuncTbl = YouGotBike_funcTable;
        break;
    case WINDOW_NO_MC_SAVE:
        winFuncTbl = WarningNoMCSave_funcTable;
        break;
    case WINDOW_LANGUAGE:
        languageSelect = CT_GetPS2DefaultLanguage();
        winFuncTbl = LanguageMenu_funcTable;
        break;
    case WINDOW_LOADED:
        winFuncTbl = ReportLoadSuccessful_funcTable;
        break;
    case WINDOW_SAVED:
        winFuncTbl = ReportSaveSuccessful_funcTable;
        break;
    case WINDOW_UNFORMATTED:
        winFuncTbl = ReportMemoryCardIsUnformatted_funcTable;
        break;
    }

    if (mode == WINDOW_NONE) {
        ms->flag = 0;
        PauseDC = 0;
        WindowOn = 0;
    } else {
        ms->flag &= ~0xF;
        ms->flag |= MENU_OPEN;
        WindowOn = 1;
    }
    ms->class = 0;
    for (i = 0; i < 4; i++) {
        ms->mode[i] = 0;
    }
    NextWindow(WINDOW_NONE);
}

/*
================
ExecWindow

Runs the window that is open. The first entry of its table has the function of the window itself and the number of its lines, the others
have the table that a line leads to and the line's own function.
================
*/
void ExecWindow(void)
{
    MenuSystem *ms;
    void (*func)();
    int i;

    ms = &MenuSys[1];
    if (winFuncTbl) {
        sprZ = 0.2f;
        ms->funcTbl = winFuncTbl;
        for (i = 0; i < ms->class; i++) {
            ms->funcTbl = (MenuFunction *) ms->funcTbl[ms->mode[i] + 1].f1;
        }
        for (i = 0; i < ms->funcTbl->f2; i++) {
            func = (void (*)()) ms->funcTbl[i + 1].f2;
            if (func) {
                if (i != ms->mode[ms->class]) {
                    (*func)(0, i);
                } else {
                    (*func)(1, i);
                }
            }
        }
        func = (void (*)()) ms->funcTbl->f1;
        if (func) {
            (*func)();
        }
    }
}

/*
================
menuInterfaceFilter

Reads the controller into menuSW, once in each frame. The stick counts as the four directions. With init 0 it forgets what was pressed.
counter is 0 when a button that is held down counts as pressed again: after 20 frames, and then every 6
================
*/
static void menuInterfaceFilter(int init)
{
    static Sint16 adBK[2];
    Sint16 ad[2];
    int ifBK;

    if (init == 0) {
        menuSW.press = 0;
        menuSW.on = 0;
        menuSW.counter = 0;
        adBK[0] = adBK[1] = 0;
        return;
    }

    menuSW.press = MENU_BUTTONS(TaxiSW[0].On);
    ifBK = menuSW.on;
    menuSW.on = MENU_BUTTONS(TaxiSW[0].New);

    ad[0] = (TaxiSW[0].ad[0] >> 8) - 128;
    ad[1] = (TaxiSW[0].ad[3] >> 8) - 128;
    if (adBK[0] > -100 && adBK[0] < 100) {
        if (ad[0] < -100) {
            menuSW.press |= BTN_LEFT;
        } else if (ad[0] > 100) {
            menuSW.press |= BTN_RIGHT;
        }
    }
    if (adBK[1] > -100 && adBK[1] < 100) {
        if (ad[1] < -100) {
            menuSW.press |= BTN_UP;
        } else if (ad[1] > 100) {
            menuSW.press |= BTN_DOWN;
        }
    }
    adBK[0] = ad[0];
    adBK[1] = ad[1];
    if (ad[0] < -100) {
        menuSW.on |= BTN_LEFT;
    } else if (ad[0] > 100) {
        menuSW.on |= BTN_RIGHT;
    }
    if (ad[1] < -100) {
        menuSW.on |= BTN_UP;
    } else if (ad[1] > 100) {
        menuSW.on |= BTN_DOWN;
    }

    if (menuSW.press == 0 && menuSW.on != 0 && menuSW.on == ifBK) {
        if (menuSW.counter == 0) {
            menuSW.counter = 6;
        } else {
            menuSW.counter--;
        }
    } else {
        menuSW.counter = 20;
    }
}

/*
================
selectMode

Lets the player choose one of modeMax lines with up and down. A line whose bit in skip_flag is set is passed over. The button opens the line,
if its table leads anywhere, the other one goes back. 1 when another line was chosen
================
*/
static Bool selectMode(int system, int modeMax, int skip_flag)
{
    MenuSystem *ms;
    MenuFunction *fTbl;
    int *modeRam;
    int modeRamBK;
    int ud;

    ud = 0;
    ms = &MenuSys[system];
    modeRam = &ms->mode[ms->class];
    modeRamBK = *modeRam;

    if (WindowOn == 1 && system == 0) {
        return 0;
    }

    if (ms->flag & MENU_READY) {
        if (menuSW.press & BTN_OK) {
            fTbl = (MenuFunction *) ms->funcTbl[*modeRam + 1].f1;
            if (fTbl) {
                ms->flag |= MENU_CLOSE;
                nlsndSeqRequest(0x100002E);
            }
        } else if (menuSW.press & BTN_CANCEL) {
            ms->flag |= MENU_BACK | MENU_CLOSE;
            nlsndSeqRequest(0x1000019);
        } else {
again:
            if ((menuSW.press & BTN_UP) || (menuSW.counter == 0 && (menuSW.on & BTN_UP))) {
                ud = -1;
                if (--*modeRam < 0) {
                    *modeRam = modeMax - 1;
                }
            } else if ((menuSW.press & BTN_DOWN) || (menuSW.counter == 0 && (menuSW.on & BTN_DOWN))) {
                ud = 1;
next:
                if (++*modeRam >= modeMax) {
                    *modeRam = 0;
                }
            }
        }
    }

    // a line that is passed over: up or down once more, as the player moves, or one down when nobody moved
    if (skip_flag & (1 << *modeRam)) {
        if (ud) {
            goto again;
        } else {
            goto next;
        }
    }

    if (*modeRam != modeRamBK) {
        nlsndSeqRequest(0x1000013);
        return 1;
    }
    return 0;
}

/*
================
selectMode_miniG

The same for the page of the Crazy Box, where the 16 games, lines 2 to 17, stand in four columns of four: left and right go from one column to
the next, and boxLineBK keeps the column for the way back from the lines above and below
================
*/
static Bool selectMode_miniG(int system, int modeMax, int skip_flag)
{
    MenuSystem *ms;
    MenuFunction *fTbl;
    int *modeRam;
    int modeRamBK;
    int ramBox;
    Bool inBox;

    ramBox = 0;
    ms = &MenuSys[system];
    modeRam = &ms->mode[ms->class];
    modeRamBK = *modeRam;

    if (WindowOn == 1 && system == 0) {
        return 0;
    }

    if (ms->flag & MENU_READY) {
        if ((menuSW.press & (BTN_START | BTN_OK)) == BTN_OK) {
            fTbl = (MenuFunction *) ms->funcTbl[*modeRam + 1].f1;
            if (fTbl) {
                ms->flag |= MENU_CLOSE;
                nlsndSeqRequest(0x100002E);
            }
        } else if (menuSW.press & BTN_CANCEL) {
            ms->flag |= MENU_BACK | MENU_CLOSE;
            nlsndSeqRequest(0x1000019);
        } else {
again:
            inBox = 0;
            if (*modeRam >= SM_MINI_1 && *modeRam <= SM_MINI_16) {
                inBox = 1;
            }
            if (inBox == 1) {
                ramBox = *modeRam - SM_MINI_1;
                if ((menuSW.press & BTN_LEFT) || (menuSW.counter == 0 && (menuSW.on & BTN_LEFT))) {
                    ramBox -= 4;
                }
                if ((menuSW.press & BTN_RIGHT) || (menuSW.counter == 0 && (menuSW.on & BTN_RIGHT))) {
                    ramBox += 4;
                }
                if (ramBox < 0) {
                    ramBox += 16;
                } else if (ramBox >= 16) {
                    ramBox -= 16;
                }
                *modeRam = ramBox + SM_MINI_1;
                boxLineBK = ramBox / 4;
            }
            if ((menuSW.press & BTN_UP) || (menuSW.counter == 0 && (menuSW.on & BTN_UP))) {
                if (*modeRam == SM_MINI_EXIT) {
                    *modeRam = SM_MINI_16 - (3 - boxLineBK) * 4;
                } else if (inBox == 1 && ramBox % 4 == 0) {
                    *modeRam = SM_MINI_CHARA;
                } else if (--*modeRam < 0) {
                    *modeRam = modeMax - 1;
                }
            }
            if ((menuSW.press & BTN_DOWN) || (menuSW.counter == 0 && (menuSW.on & BTN_DOWN))) {
                if (*modeRam == SM_MINI_CHARA) {
                    *modeRam = boxLineBK * 4 + SM_MINI_1;
                } else if (inBox == 1 && ramBox % 4 == 3) {
                    *modeRam = SM_MINI_EXIT;
                } else if (++*modeRam >= modeMax) {
                    *modeRam = 0;
                }
            }
        }
    }

    // a line that is passed over: the same move once more
    if (skip_flag & (1 << *modeRam)) {
        goto again;
    }
    if (boxLineBK == 3 && (skip_flag & (15 << 14)) == (15 << 14)) {
        boxLineBK = 0;
    }

    if (*modeRam != modeRamBK) {
        nlsndSeqRequest(0x1000013);
        return 1;
    }
    return 0;
}

/*
================
selectLevel

Lets the player change *level with left and right, from 0 to levelMax - 1. 1 when it changed
================
*/
static Bool selectLevel(int system, int *level, int levelMax)
{
    MenuSystem *ms;
    int rtn;

    rtn = 0;
    ms = &MenuSys[system];
    if (WindowOn == 1 && system == 0) {
        return 0;
    }

    if (ms->flag & MENU_READY) {
        if (*level < 0 || *level >= levelMax) {
            *level = 0;
        }
        if ((menuSW.press & BTN_LEFT) || (menuSW.counter == 0 && (menuSW.on & BTN_LEFT))) {
            if (*level > 0) {
                (*level)--;
                rtn++;
            }
        }
        if ((menuSW.press & BTN_RIGHT) || (menuSW.counter == 0 && (menuSW.on & BTN_RIGHT))) {
            if (*level < levelMax - 1) {
                (*level)++;
                rtn++;
            }
        }
    }

    if (rtn) {
        nlsndSeqRequest(0x1000014);
    }
    return rtn != 0;
}

/*
================
initWinFuncCheck

A window calls it first. 0 while the window isn't there yet; it takes the buttons after timing frames
================
*/
static Bool initWinFuncCheck(int timing)
{
    MenuSystem *ms;

    ms = &MenuSys[1];
    if (!(ms->flag & MENU_OPEN)) {
        return 0;
    }

    if (--windowCounter < 0) {
        windowCounter = timing;
    }
    if (windowCounter == 0) {
        ms->flag &= ~(MENU_BACK | MENU_OPEN | MENU_CLOSE);
        ms->flag |= MENU_READY;
    }
    return 1;
}

/*
================
exitWinFuncCheck

A window calls it last. 1 while the window closes, for timing frames. Then the table of the line that was chosen comes next, or the window
that NextWindow has named, or none
================
*/
static Bool exitWinFuncCheck(int timing)
{
    MenuSystem *ms;

    ms = &MenuSys[1];
    if (!(ms->flag & MENU_CLOSE)) {
        return 0;
    }

    ms->flag &= ~MENU_READY;
    if (--windowCounter < 0) {
        windowCounter = timing;
    }
    if (windowCounter == 0) {
        ms->mode[++ms->class] = 0;
        if ((ms->flag & MENU_BACK) || NextWindowMode) {
            ExitWinMenuFunc();
        }
        ms->flag &= ~(MENU_BACK | MENU_CLOSE);
        ms->flag |= MENU_OPEN;
    }
    return 1;
}

/*
================
initFuncCheck

The same as initWinFuncCheck for the pages of the main menu, which slide in from the side
================
*/
static Bool initFuncCheck(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    if (WindowOn == 1) {
        return 0;
    }
    if (!(ms->flag & MENU_OPEN)) {
        return 0;
    }

    if (--modeCounter < 0) {
        modeCounter = 20;
    } else if (modeCounter == 0) {
        ms->flag &= ~(MENU_BACK | MENU_OPEN | MENU_CLOSE);
        ms->flag |= MENU_READY;
    }

    sprMovingX -= 64;
    if (sprMovingX < 0) {
        sprMovingX = 0;
    }
    if (modeCounter < 15) {
        sprMovingX2 -= 64;
        if (sprMovingX2 < 0) {
            sprMovingX2 = 0;
        }
    }
    return 1;
}

/*
================
exitFuncCheck

The same as exitWinFuncCheck for the pages of the main menu, which slide out again
================
*/
static Bool exitFuncCheck(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    if (WindowOn == 1) {
        return 0;
    }
    if (!(ms->flag & MENU_CLOSE)) {
        return 0;
    }

    ms->flag &= ~MENU_READY;
    if (--modeCounter < 0) {
        modeCounter = 20;
    } else if (modeCounter == 0) {
        ms->mode[++ms->class] = 0;
        if (ms->flag & MENU_BACK) {
            ExitMenuFunc();
        }
        ms->flag &= ~(MENU_BACK | MENU_CLOSE);
        ms->flag |= MENU_OPEN;
    }

    sprMovingX += 64;
    if (sprMovingX > 640) {
        sprMovingX = 640;
    }
    if (modeCounter < 15) {
        sprMovingX2 += 64;
        if (sprMovingX2 > 640) {
            sprMovingX2 = 640;
        }
    }
    return 1;
}

/*
================
PutTitleLogoBack

The game's sign, pale, behind the pages of the menu
================
*/
static void PutTitleLogoBack(void)
{
    float sprZbk;

    sprZbk = sprZ;
    if (MainMode != 1) {
        sprZ = 100.0f;
        spr_Block.trnsl = 0.5f;
        putSpriteBlock(TitleBack_Tbl, &spr_Block, 368, 208);
        spr_Block.trnsl = 1.0f;
        sprZ = sprZbk;
    }
}

/*
================
PutTitleBack

What lies behind the page's title. It slides in and out with the page
================
*/
static void PutTitleBack(void)
{
    float sprZbk;

    sprZbk = sprZ;
    sprZ = 99.9f;
    putSpriteBlock(ModeBack_Tbl, &spr_Block, sprMovingX, 0);
    sprZ = sprZbk;
}

/*
================
PutHowToSelect

Tells at the lower edge which button does what, in the player's language and for their controller
================
*/
void PutHowToSelect(float x, float y, int no)
{
    SetFadeColorBase(1.0f, 1.0f, 1.0f);
    SetFadeColorOffset(1.0f, 1.0f, 1.0f);
    putSpriteBlock(HowToSelect_Tbl[no][NowPeriType][GetLanguageNo(1)], &spr_Block, x, y - 20.0f);
}

/*
================
PutVM_Message

Shows a message, no of _VM_MSG_, as a picture in the player's language. If the picture has a gap for a number or a name, string is put there
================
*/
void PutVM_Message(int flag, float x, float y, int no, char *string)
{
    float sprZbk;
    SpriteBlock sb;

    sprZbk = sprZ;
    sprZ = 0.1f;
    if (VM_Message_noTbl[no][GetLanguageNo(0)][0]) {
        sb.spriteNo = VM_Message_noTbl[no][GetLanguageNo(0)][0];
        sb.param = 0;
        if (flag & 0x10) {
            sb.param = 8;
        } else if (flag & 0x20) {
            sb.param = 7;
        } else if (flag & 0x40) {
            sb.param = 10;
        }
        sb.num = 1;
        sb.x = VM_Message_noTbl[no][GetLanguageNo(0)][1];
        sb.y = 0;
        spr_Block.attr = 0x3009;
        putSpriteBlock(&sb, &spr_Block, x, y);
        spr_Block.attr = 0x300A;
        if (VM_Message_noTbl[no][GetLanguageNo(0)][2]) {
            if (NowLanguage == _LANG_JAPANESE) {
                y -= 6.0f;
            } else {
                y -= 8.0f;
            }
            flag &= 0x73;
            PutStringFixPfont(flag, x + VM_Message_noTbl[no][GetLanguageNo(0)][2], y, string, 14.0f, 1.0f);
        }
        sprZ = sprZbk;                                      // BUG: stays 0.1 without a picture, as for _VM_MSG_003b in Spanish
    }
}

/*
================
putMenu

Writes the lines of a page or window, the chosen one, mode, in another color. Lines whose bit in skip_flag is set are grey. The colors and
places of flag are those of putString, and 0x100 to 0x1000 put a bar behind each line, 0x1000 for the page of the Crazy Box: there the games
that aren't open yet are left out, and those that were won have a mark. Without 0x2000 the lines slide in from both sides.
================
*/
static void putMenu(int flag, StringMenu *sTbl, int tblMax, int mode, int skip_flag)
{
    int i;
    int j;
    float x;
    float mx;
    SpriteBlock *sb;
    SpriteBlock *sb2;

    pfSetFilterMode(1);
    pfSetZ(sprZ);
    pfSetFont(flag & 3);
    for (i = 0; i < tblMax; i++) {
        if (flag & 0x1000) {
            j = CheckBoxFlag(NowEntryNameNo) << 2;
            if (j & (1 << i)) {
                continue;
            }
        }
        if (!sTbl[i].name) {
            continue;
        }
        x = sTbl[i].scale;
        if (flag & 0x10) {
            pfColor(0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        } else if (flag & 0x20) {
            if (i == mode) {
                pfColor(0xFFFFC500, 0xFFFFC500, 0xFFFFC500, 0xFFFFC500);
            } else if (skip_flag & (1 << i)) {
                pfColor(0xFF707070, 0xFF707070, 0xFF707070, 0xFF707070);
            } else {
                pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
            }
        }
        if ((flag & 2) && sTbl == PauseRetry_strmTbl) {
            pfSize(x, x * 2.0f);
        } else {
            pfSize(x, x);
        }

        x = sTbl[i].x;
        if (flag & 4) {
            x -= pfLength(sTbl[i].name) * 0.5f;
        } else if (flag & 8) {
            x -= pfLength(sTbl[i].name);
        }
        mx = 0.0f;
        if (!(flag & 0x2000)) {
            if (i & 1) {
                mx = sprMovingX2;
            } else {
                mx = -sprMovingX2;
            }
        }

        if (flag & 0x1000) {
            if (i >= 2 && i < 18) {
                spr_Block.listType = 0;
                spr_Block.attr = 0x70A;
                sprZ = 3.0f;
                if (Taxi_BACKUP.personal[NowEntryNameNo].box_flag & (1 << (i - 2))) {
                    putSpriteBlock(CrazyBoxClear_Tbl, &spr_Block, sTbl[i].x + mx, sTbl[i].y + 8.0f);
                }
                spr_Block.listType = 0;
                spr_Block.attr = 0x300A;
            }
        }
        if (flag & 0x1F00) {
            sprZ += 0.01f;
            if (flag & 0x1000) {
                if (i == 0) {
                    sb = SelectBack_160A_Tbl;
                    sb2 = SelectBack_160B_Tbl;
                } else if (i == 1 || i == 18) {
                    sb = SelectBack_128A_Tbl;
                    sb2 = SelectBack_128B_Tbl;
                } else {
                    sb = SelectBack_64A_Tbl;
                    sb2 = SelectBack_64B_Tbl;
                }
            } else if (flag & 0x400) {
                sb = SelectBack_96A_Tbl;
                sb2 = SelectBack_96B_Tbl;
            } else if ((flag & 0x200) || i == tblMax - 1) {
                sb = SelectBack_128A_Tbl;
                sb2 = SelectBack_128B_Tbl;
            } else if (flag & 0x100) {
                sb = SelectBack_256A_Tbl;
                sb2 = SelectBack_256B_Tbl;
            } else if (flag & 0x800) {
                sb = SelectBack_304A_Tbl;
                sb2 = SelectBack_304B_Tbl;
            }

            if (i != mode) {
                spr_Block.trnsl = 0.8f;
                spr_Block.listType = 2;
                if (skip_flag & (1 << i)) {
                    for (j = 0; j < 3; j++) {
                        sb2[j].param = 9;
                    }
                }
                putSpriteBlock(sb2, &spr_Block, sTbl[i].x + mx, sTbl[i].y + 8.0f - 1.0f);
                if (skip_flag & (1 << i)) {
                    for (j = 0; j < 3; j++) {
                        sb2[j].param = 0;
                    }
                }
                spr_Block.trnsl = 1.0f;
            } else {
                spr_Block.listType = 2;
                putSpriteBlock(sb, &spr_Block, sTbl[i].x + mx, sTbl[i].y + 8.0f - 1.0f);
            }
            sprZ -= 0.01f;
        }

        x += mx;
        pfLocate(x, sTbl[i].y);
        pfPuts(sTbl[i].name);

        if (flag & 0x1000) {
            if (i >= 2 && i < 18) {
                spr_Block.listType = 0;
                spr_Block.attr = 0x70A;
                sprZ = 3.0f;
                if (Taxi_BACKUP.personal[NowEntryNameNo].box_flag & (1 << (i - 2))) {
                    putSpriteBlock(CrazyBoxClear_Tbl, &spr_Block, sTbl[i].x + mx, sTbl[i].y + 8.0f);
                }
                spr_Block.listType = 0;
                spr_Block.attr = 0x300A;
            }
        }
    }
    pfSetFilterMode(0);
}

/*
================
putLevel

Writes the value of a setting, line no of sTbl. With 0x8000 in flag it blinks between arrows, as far as there is a value on that side
================
*/
static void putLevel(int flag, StringMenu *sTbl, int tblMax, int no)
{
    int i;
    float len;
    float x;
    float dx;

    dx = 0.0f;
    sTbl += no;
    if (sTbl->name) {
        pfSetFilterMode(1);
        pfSetZ(sprZ);
        pfSetFont(flag & 3);
        x = sTbl->scale;
        pfSize(x, x);
        if (flag & 0x10) {
            pfColor(0xFF000000, 0xFF000000, 0xFF000000, 0xFF000000);
        } else if (flag & 0x20) {
            pfColor(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
        } else if (flag & 0x40) {
            pfColor(0xFFFFC500, 0xFFFFC500, 0xFFFFC500, 0xFFFFC500);
        } else if (flag & 0x80) {
            pfColor(0xFF707070, 0xFF707070, 0xFF707070, 0xFF707070);
        }

        x = sTbl->x;
        if (!(flag & 0x2000)) {
            if (flag & 0x4000) {
                x += sprMovingX2;
            } else {
                x -= sprMovingX2;
            }
        }
        len = pfLength(sTbl->name);
        if (flag & 4) {
            dx = -len * 0.5;
        } else if (flag & 8) {
            dx = -len;
        }
        pfLocate(x + dx, sTbl->y);
        pfPuts(sTbl->name);

        if ((flag & 0x8000) && (GlbCntr & 0x10)) {
            sTbl -= no;
            for (i = 0; i < tblMax; i++) {
                dx = pfLength(sTbl[i].name);
                if (len < dx) {
                    len = dx;
                }
            }
            if (no > 0) {
                if (flag & 4) {
                    dx = -(len * 0.5f) - pfLength(">") - 5.0f;
                } else if (flag & 8) {
                    dx = -len - pfLength(">") - 5.0f;
                } else {
                    dx = -pfLength(">") - 5.0f;
                }
                pfLocate(x + dx, sTbl[0].y);
                pfPuts("<");
            }
            if (no < tblMax - 1) {
                if (flag & 4) {
                    dx = len * 0.5f + 5.0f;
                } else if (flag & 8) {
                    dx = 5.0f;
                } else {
                    dx = len + 5.0f;
                }
                pfLocate(x + dx, sTbl[0].y);
                pfPuts(">");
            }
        }
        pfSetFilterMode(0);
    }
}

/*
================
putRecordUnit

Writes a number of a record, with figure digits that stand space apart. unit is what it is: 1 dollars, 2 a time, 3 a distance, 4 a combo, 5 a
date, as CheckRanking packs it. 0xFFFFFFFF is no record
================
*/
static void putRecordUnit(int flag, float x, float y, Uint32 num, int figure, int unit, int space)
{
    int i;
    int fig_flag;
    char chr[32];
    char *str;
    float x2;

    fig_flag = 1;
    str = &chr[31];
    *str = 0;
    pfSetFont(flag & 3);

    if (unit == 3) {
        for (i = 0; i < 2; i++) {
            *--str = ' ';
        }
        if (NowLanguage == _LANG_ENGLISH) {
            x2 = pfLength(" yd");
        } else {
            x2 = pfLength(" m");
        }
        if (flag & 4) {
            x2 = x + (figure + i) * space / 2 - i * space + x2 * 0.5f;
        } else if (flag & 8) {
            x2 = x - i * space + x2;
        } else {
            x2 = x + (figure + i) * space - i * space;
        }
        if (NowLanguage == _LANG_ENGLISH) {
            putString(flag, x2, y, 1.0f, " yd");
        } else {
            putString(flag, x2, y, 1.0f, " m");
        }
    } else if (unit == 4) {
        for (i = 0; i < 7; i++) {
            *--str = ' ';
        }
        x2 = pfLength(" combo");
        if (flag & 4) {
            x2 = x + (figure + 7) * space / 2 - space * i + x2 * 0.5f;
        } else if (flag & 8) {
            x2 = x - space * i + x2;
        } else {
            x2 = x + (figure + 7) * space - space * i;
        }
        putString(flag, x2, y, 1.0f, " combo");
    } else if (unit == 5 && num != 0xFFFFFFFF) {
        // the date: month, day and year, eight digits
        num = ((num >> 24) & 0x7F) + 1958 + ((num >> 20) & 0xF) * 1000000 + ((num >> 15) & 0x1F) * 10000;
    }

    for (i = 0; i < figure; i++) {
        if (unit == 1) {
            if (i <= 2) {
                fig_flag = 1;
            }
            if (fig_flag) {
                if (i == 2) {
                    *--str = '.';
                } else if (i == 5) {
                    *--str = ',';
                }
            } else if (i == 5) {
                *--str = ' ';
            }
        } else if (unit == 2) {
            if (i <= 4) {
                fig_flag = 1;
            }
            if (i == 2) {
                *--str = '"';
            } else if (i == 4) {
                *--str = '\'';
            }
        } else if (unit == 3) {
            if (i <= 2) {
                fig_flag = 1;
            }
            if (i == 2) {
                *--str = '.';
            }
        } else if (unit == 5) {
            if (i <= 7) {
                fig_flag = 1;
            }
            if (i == 4) {
                *--str = '/';
            } else if (i == 6) {
                *--str = '/';
            }
        }

        if (fig_flag) {
            if (num != 0xFFFFFFFF) {
                *--str = num % 10 + '0';
            } else {
                *--str = '-';
            }
        } else {
            *--str = ' ';
        }
        if (num != 0xFFFFFFFF) {
            num /= 10;
        }
        if (num == 0xFFFFFFFF || num == 0) {
            fig_flag = 0;
        }
    }
    if (unit == 1) {
        *--str = '$';
    }
    PutStringFixPfont(flag, x, y, str, space, 1.0f);
}

/*
================
putCabbie

The driver's name in a list of records. Numbers from 4 on are the same drivers on the bicycle, below 0 is nobody
================
*/
static void putCabbie(int flag, float x, float y, int cabbieNo, int bike)
{
    int i;

    if (cabbieNo < 0) {
        putString(flag, x, y, 1.0f, "- - - -");
    } else {
        i = cabbieNo - 4;
        if (i < 0) {
            putString(flag, x, y, 1.0f, SelectChara_strmTbl[cabbieNo].name);
        } else {
            if (!bike) {
                if (flag & 0x20) {
                    flag &= ~0x20;
                    flag |= 0x40;
                }
            }
            putString(flag, x, y, 1.0f, SelectChara_strmTbl[i].name);
        }
    }
}

/*
================
PutRecordBack

The bars behind a list of listNum records, and its headings: type 0 to 3 is what the columns are
================
*/
static void PutRecordBack(int type, int listNum, float x, float y)
{
    int i;

    if (type == 0) {
        putSpriteBlock(RecordListTitle_A_Tbl, &spr_Block, x, y);
    } else if (type == 1) {
        putSpriteBlock(RecordListTitle_B_Tbl, &spr_Block, x, y);
    } else if (type == 2) {
        putSpriteBlock(RecordListTitle_C_Tbl, &spr_Block, x, y);
    } else if (type == 3) {
        putSpriteBlock(RecordListTitle_D_Tbl, &spr_Block, x, y);
    }

    spr_Block.trnsl = 0.8f;
    sprZ += 0.02f;
    for (i = 0; i < listNum; i++) {
        if (i & 1) {
            putSpriteBlock(RecordListBack_A_Tbl, &spr_Block, x, y + 16.0f + i * 20);
        } else {
            putSpriteBlock(RecordListBack_B_Tbl, &spr_Block, x, y + 16.0f + i * 20);
        }
    }
    spr_Block.trnsl = 1.0f;
    sprZ -= 0.02f;
}

/*
================
PutRecords

Writes the places startRnk to endRnk of a list of records. nameNo is the player, or below 0 for the best of all players. gameNo is Game_No * 4 +
MiniGame_No. In rcdFlag 0x2 is for the bars and the headings, 0x1 for a list with one column less
================
*/
void PutRecords(int flag, float x, float y, int nameNo, int gameNo, int startRnk, int endRnk, int rcdFlag)
{
    PERSONAL_DATA *pd;
    GAME_RECORD *gr;
    int i;
    int j;
    int type;
    int space;

    if (rcdFlag & 2) {
        if (gameNo < 8) {
            i = 0;
        } else {
            i = 2;
        }
        if (nameNo >= 0) {
            i++;
        }
        PutRecordBack(i, endRnk - startRnk + 1, x, y);
        x += 40.0f;
        y += 19.0f;
    }

    space = 12;
    if (flag & 1) {
        space = 14;
    } else if (flag & 2) {
        space = 18;
    }

    if (nameNo < 0) {
        pd = &TotalRecords;
    } else {
        pd = &Taxi_BACKUP.personal[nameNo];
    }

    if (gameNo < 8) {
        if (gameNo < 4) {
            gr = pd->rcdArcade[gameNo];
        } else {
            gr = pd->rcdDC[gameNo - 4];
        }
        for (i = startRnk; i <= endRnk; i++, y += 20.0f) {
            if (gr[i].cabbie < 0) {
                putString(flag, x + 16.0f, y, 1.0f, "--");
            } else {
                j = Level_Calc(gr[i].score);
                if (j == 999) {
                    j = 0;
                } else if (j == 99) {
                    j = 1;
                } else {
                    j += 2;
                }
                putString(flag, x + 16.0f, y, 1.0f, License_strTbl[j].str);
            }
            putRecordUnit(flag, x + 112.0f + 32.0f, y, gr[i].score, 8, 1, space);
            putCabbie(flag, x + 224.0f + 12.0f + 48.0f, y, gr[i].cabbie, 0);
            if (nameNo < 0) {
                if (gr[i].rankNo != -1) {
                    PutStringFixPfont(flag, x + 336.0f + 64.0f, y, Taxi_BACKUP.personal[gr[i].rankNo].name, space * 1.3f, 1.0f);
                } else {
                    PutStringFixPfont(flag, x + 336.0f + 64.0f, y, "---", space * 1.3f, 1.0f);
                }
            } else {
                putRecordUnit(flag, x + 336.0f + 64.0f, y, gr[i].date, 8, 5, space);
            }
        }
    } else {
        gr = pd->rcdBox[gameNo - 8];
        switch (gameNo - 8) {
        case 0:
        default:
            type = 3;
            break;
        case 4:
        case 12:
            type = 4;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
            type = 2;
            break;
        }
        for (i = startRnk; i <= endRnk; i++, y += 20.0f) {
            if (nameNo < 0) {
                // the same score is the same place
                for (j = i; j > 0; j--) {
                    if (gr[i].score == 0xFFFFFFFF || gr[i].score != gr[j - 1].score) {
                        break;
                    }
                }
                putRecordUnit(flag, x, y, j + 1, 3, 0, space);
            } else {
                putRecordUnit(flag, x, y, gr[i].rankNo, 3, 0, space);
            }
            if (!(rcdFlag & 1)) {
                putRecordUnit(flag, x + 128.0f - 12.0f, y, gr[i].score, 8, type, space);
                putCabbie(flag, x + 256.0f + 12.0f, y, gr[i].cabbie, 0);
                if (nameNo < 0) {
                    if (gr[i].rankNo != -1) {
                        PutStringFixPfont(flag, x + 384.0f, y, Taxi_BACKUP.personal[gr[i].rankNo].name, space * 1.3f, 1.0f);
                    } else {
                        PutStringFixPfont(flag, x + 384.0f, y, "---", space * 1.3f, 1.0f);
                    }
                } else {
                    putRecordUnit(flag, x + 384.0f, y, gr[i].date, 8, 5, space);
                }
            } else {
                putRecordUnit(flag, x + 160.0f - 56.0f, y, gr[i].score, 8, type, space);
                if (nameNo < 0) {
                    if (gr[i].rankNo != -1) {
                        PutStringFixPfont(flag, x + 272.0f - 32.0f + 12.0f, y, Taxi_BACKUP.personal[gr[i].rankNo].name, space * 1.3f, 1.0f);
                    } else {
                        PutStringFixPfont(flag, x + 272.0f - 32.0f + 12.0f, y, "---", space * 1.3f, 1.0f);
                    }
                } else {
                    putCabbie(flag, x + 272.0f - 32.0f + 12.0f, y, gr[i].cabbie, 0);
                }
            }
        }
    }
}

/*
================
PutWindow

A window's empty frame. type 3 is twice as wide as 0 to 2
================
*/
int PutWindow(int type, float x, float y)
{
    int i;

    i = -1;
    spr_Block.trnsl = 0.8f;
    sprZ += 0.02f;
    if (type < 3) {
        i = Put_Window_SpriteXtoY(x + 160.0f, y + 72.0f, sprZ, 19.0f, 8.0f, 0.8f, 6, 3, type);
    } else if (type == 3) {
        i = Put_Window_SpriteXtoY(x + 312.0f, y + 72.0f, sprZ, 38.0f, 8.0f, 0.8f, 6, 3, 3);
    }
    spr_Block.trnsl = 1.0f;
    sprZ -= 0.02f;
    return i;
}

/*
================
selectNameFunc

The Crazy Box's line for the player: one of the names, or a new one, for which the window opens
================
*/
static void selectNameFunc(int flag, int mode)
{
    int *ram;
    int max;
    int flg;

    ram = &NowEntryNameNo;
    max = Taxi_BACKUP.setup.entryNum;
    if (flag) {
        if (max < 4) {
            max++;
        }
        if (selectLevel(0, ram, max) == 1) {
            boxLineBK = 0;
        }
        if (MenuSys[0].flag & MENU_READY) {
            if ((menuSW.press & BTN_OK) && !WindowOn) {
                if (NowEntryNameNo >= Taxi_BACKUP.setup.entryNum) {
                    callNameEntry();
                    return;
                }
            }
        }
    } else {
        if (NowEntryNameNo >= max) {
            NowEntryNameNo = 0;
        }
    }

    flg = 0x17;
    if (flag && !WindowOn) {
        flg |= 0x8000;
    }
    putLevel(flg, SelectName_strmTbl, max, *ram);
    if (*ram >= Taxi_BACKUP.setup.entryNum) {
        if (!flag || Taxi_BACKUP.setup.entryNum != 0 || (GlbCntr & 0x10) || WindowOn == 1) {
            putSpriteBlock(CrazyBoxNewEntry_Tbl, &spr_Block, sprMovingX2 + 232, 120);
        }
    } else {
        PutStringFixPfont(0x17, sprMovingX2 + 232, 112.0f, Taxi_BACKUP.personal[*ram].name, 18.0f, 1.0f);
    }
}

/*
================
selectCharaFunc

The Crazy Box's line for the driver. From 4 on they are the same four on the bicycle, once that is won
================
*/
static void selectCharaFunc(int flag, int mode)
{
    int flg;
    int max;
    int *ram;                                               // our name

    max = 8;
    ram = &NowEntryChara;
    if (!(Taxi_BACKUP.setup.flag & 1)) {
        max = 4;
    }
    if (*ram >= max) {
        *ram = 0;
    }
    if (flag) {
        selectLevel(0, ram, max);
    }

    CarType = NowEntryChara;
    if (flag) {
        flg = 0x8017;
    } else {
        flg = 0x17;
    }
    putLevel(flg, SelectChara_strmTbl, max, NowEntryChara);
    max = NowEntryChara - 4;
    if (max >= 0) {
        putSpriteBlock(SelectChara_Tbl[max], &spr_Block, SelectChara_strmTbl[0].x + sprMovingX2, SelectChara_strmTbl[0].y + 8.0f);
    }
}

/*
================
selectTimeSetFunc

The settings' line for the time at the start
================
*/
static void selectTimeSetFunc(int flag, int mode)
{
    Uint8 *ram;                                             // our name
    int lvl;

    ram = &Taxi_BACKUP.setup.time_setting;
    lvl = *ram;
    if (flag) {
        if (selectLevel(0, &lvl, 8) == 1) {
            *ram = lvl;
        }
        putLevel(0x8017, timeSetting_strmTbl, 8, lvl);
    } else {
        putLevel(0x17, timeSetting_strmTbl, 8, lvl);
    }
}

/*
================
selectDifficultyFunc

The settings' lines for the difficulty, one for the time and one for the traffic
================
*/
static void selectDifficultyFunc(int flag, int mode)
{
    Uint8 *ram;
    int max;
    int lvl;
    float x;
    float y;
    int i;

    ram = NULL;
    max = 0;
    y = 0.0f;
    x = 0.0f;
    if (mode == SM_OPT_DIFF_TIME) {
        ram = &Taxi_BACKUP.setup.time_difficulty;
        max = 8;
        x = 478 + sprMovingX2;
        y = 154.0f;
    } else if (mode == SM_OPT_DIFF_TRAFFIC) {
        ram = &Taxi_BACKUP.setup.traffic_difficulty;
        max = 8;
        x = 478 - sprMovingX2;
        y = 188.0f;
    }
    lvl = *ram;
    if (flag) {
        if (selectLevel(0, &lvl, max) == 1) {
            *ram = lvl;
        }
    }

    putString(0x28, x - 78.0f - 4.0f, y - 8.0f + 1.0f, 1.0f, "EASY");
    putString(0x20, x + 78.0f + 4.0f, y - 8.0f + 1.0f, 1.0f, "HARD");
    for (i = 0; i < max; i++) {
        if (i <= lvl) {
            putSpriteBlock(OptionMeter_Tbl, &spr_Block, x + ((i - 3) * 20 - 10), y);
        } else {
            putSpriteBlock(OptionMeter2_Tbl, &spr_Block, x + ((i - 3) * 20 - 10), y);
        }
    }
}

/*
================
selectVolumeFunc

The settings' lines for the volume of the music and of the effects
================
*/
static void selectVolumeFunc(int flag, int mode)
{
    Uint8 *ram;
    int max;                                                // our name
    int lvl;
    float x;
    float y;
    int i;

    if (mode == SM_OPT_VOL_BGM) {
        ram = &Taxi_BACKUP.setup.BGM_volume;
        max = 9;
        x = 478 - sprMovingX2;
        y = 256.0f;
    } else {
        ram = &Taxi_BACKUP.setup.SE_volume;
        max = 9;
        x = 478 + sprMovingX2;
        y = 290.0f;
    }
    lvl = *ram;
    if (flag) {
        if (selectLevel(0, &lvl, max) == 1) {
            *ram = lvl;
            SetSEvolume();
            Voice_Init();
            gdc_VolStreamSong(127);
        }
    }

    putString(0x28, x - 78.0f - 4.0f, y - 8.0f + 1.0f, 1.0f, "MIN");
    putString(0x20, x + 78.0f + 4.0f, y - 8.0f + 1.0f, 1.0f, "MAX");
    for (i = 0; i < max - 1; i++) {
        if (i < lvl) {
            putSpriteBlock(OptionMeter_Tbl, &spr_Block, x + ((i - 3) * 20 - 10), y);
        } else {
            putSpriteBlock(OptionMeter2_Tbl, &spr_Block, x + ((i - 3) * 20 - 10), y);
        }
    }
}

/*
================
selectAudioFunc

The settings' line for stereo or mono
================
*/
static void selectAudioFunc(int flag, int mode)
{
    Uint8 *ram;                                             // our name
    int lvl;

    ram = &Taxi_BACKUP.setup.audio;
    NowAudio = *ram;
    lvl = *ram;
    if (flag) {
        if (selectLevel(0, &lvl, 2) == 1) {
            *ram = lvl;
            SetAudio();
        }
        putLevel(0xC017, audio_strmTbl, 2, lvl);
    } else {
        putLevel(0x4017, audio_strmTbl, 2, lvl);
    }
}

/*
================
selectVibrationFunc

The line that turns the rumbling on and off, among the settings and in the window of the pause. On the page of the settings the controller
rumbles once when it goes on
================
*/
static void selectVibrationFunc(int flag, int mode)
{
    Uint8 *ram;
    int lvl;
    Uint8 dmy;
    int system;

    dmy = 0;
    ram = (CheckSetVib() == 1) ? &Taxi_BACKUP.setup.vibration : &dmy;
    if (WindowOn == 1) {
        system = 1;
    } else {
        system = 0;
    }
    lvl = *ram;
    if (flag) {
        if (selectLevel(system, &lvl, 2) == 1) {
            *ram = lvl;
            if (system == 0) {
                if (lvl) {
                    ndPuru2Start(2, 1, 0);
                } else {
                    ndPuru2Stop(2);
                }
            }
        }
    }

    if (system == 1) {
        if (flag) {
            putLevel(0xA044, vibrationPause_strmTbl, 2, lvl);
        } else {
            if (CheckSetVib() == 1) {
                putLevel(0x2024, vibrationPause_strmTbl, 2, lvl);
            } else {
                putLevel(0x2084, vibrationPause_strmTbl, 2, lvl);
            }
        }
    } else {
        if (flag) {
            putLevel(0xC017, vibration_strmTbl, 2, lvl);
        } else {
            putLevel(0x4017, vibration_strmTbl, 2, lvl);
        }
    }
}

/*
================
selectTypeFunc

The line for one of two ways to use the buttons, with a picture of the controller that tells what each of them does
================
*/
static void selectTypeFunc(int flag, int mode)
{
    Uint8 *ram;                                             // our name
    int *typeTBL;
    SpriteBlock *picTBL;                                    // our name
    SpriteBlock *sprTBL;
    StringMenu *strmTBL;
    StringMenu *listTBL;
    int lvl;
    int i;

    ram = &Taxi_BACKUP.setup.device_type;
    lvl = *ram;
    if (flag) {
        if (selectLevel(0, &lvl, 2) == 1) {
            *ram = lvl;
        }
    }
    if (CheckSetPeri() == 1) {
        if (flag) {
            putLevel(0x8013, deviceType_strmTbl, 2, lvl);
        } else {
            putLevel(0x13, deviceType_strmTbl, 2, lvl);
        }

        picTBL = DevicePicturePad_Tbl;
        sprTBL = deviceAssignPad_Tbl[GetLanguageNo(1)];
        typeTBL = deviceAssignPad_typeTable[Taxi_BACKUP.setup.device_type];
        strmTBL = deviceAssignPad_strmTbl;
        listTBL = deviceAssignList_strmTbl;
        putSpriteBlock(picTBL, &spr_Block, -sprMovingX2, 0);
        putSpriteBlock(sprTBL, &spr_Block, sprMovingX2, 0);
        for (i = 0; i < KEY_PAD_MAX; i++) {
            putString(0x13, strmTBL[i].x + sprMovingX2, strmTBL[i].y, 1.0f, strmTBL[i].name);
            listTBL = &deviceAssignList_strmTbl[typeTBL[i] * 2];
            putString(0x20, strmTBL[i].x + listTBL->x + sprMovingX2, strmTBL[i].y + listTBL->y, 1.0f, listTBL->name);
            listTBL++;
            putString(0x20, strmTBL[i].x + listTBL->x + sprMovingX2, strmTBL[i].y + listTBL->y, 1.0f, listTBL->name);
        }
    }
}

/*
================
putRecordFunc

The records of a line of PutRecordFunc's page. Left and right change the time to play, or for the Crazy Box to the next two games. A pair that
isn't open yet is passed over
================
*/
static void putRecordFunc(int flag, int mode)
{
    MenuSystem *ms;
    int nameNo;
    int i;
    int bflag;
    int max;

    if (!flag) {
        return;
    }

    ms = &MenuSys[0];
    nameNo = ms->mode[1] - 1;
    if (mode != 2) {
        selectLevel(0, &NowSelectRanking, 4);
        putLevel(0x8013, selectRule_strmTbl, 4, NowSelectRanking);
        PutRecords(0x24, sprMovingX2 + 120, 128.0f, nameNo, mode * 4 + NowSelectRanking, 0, 9, 2);
    } else {
        if (nameNo < 0) {
            bflag = 0xFFFF;
            for (i = 0; i < 4; i++) {
                bflag &= CheckBoxFlag(i);
            }
        } else {
            bflag = CheckBoxFlag(nameNo);
        }
        max = 8;
        if ((bflag & 0x3000) == 0x3000) {
            max--;
        }
        if ((bflag & 0xC000) == 0xC000) {
            max--;
        }
        selectLevel(0, &NowSelectRanking, max);
        i = NowSelectRanking;
        if ((bflag & 0x3000) == 0x3000 && (bflag & 0xC000) != 0xC000) {
            if (i == max - 1) {
                i++;
            }
        }
        if (!(bflag & (1 << (i * 2)))) {
            putLevel(0x8013, crazyBoxName1_strmTbl, max, i);
            PutRecords(0x24, sprMovingX2 + 120, 128.0f, nameNo, mode * 4 + i * 2, 0, 4, 2);
        }
        if (!(bflag & (1 << (i * 2 + 1)))) {
            putLevel(0x8013, crazyBoxName2_strmTbl, max, i);
            PutRecords(0x24, sprMovingX2 + 120, 268.0f, nameNo, mode * 4 + i * 2 + 1, 0, 4, 2);
        }
    }
}

/*
================
putRecordEasyFunc

The window on the page of the Crazy Box with the player's records of a game, or with those of all players while L or R is held
================
*/
static void putRecordEasyFunc(int flag, int mode)
{
    if (!flag) {
        return;
    }

    if (PutWindow(2, sprMovingX2 + 308, 248.0f) == 1) {
        if (!(menuSW.on & (BTN_L | BTN_R))) {
            putString(0x23, sprMovingX2 + 324, 256.0f, 1.0f, "RECORDS");
            PutRecords(0x24, sprMovingX2 + 324, 284.0f, NowEntryNameNo, mode + 6, 0, 4, 1);
        } else {
            putString(0x23, sprMovingX2 + 324, 256.0f, 1.0f, "TOTAL RECORDS");
            PutRecords(0x24, sprMovingX2 + 324, 284.0f, -1, mode + 6, 0, 4, 1);
        }
    }
}

/*
================
ExitWinMenuAllFunc

Closes the window and goes back to what was there before it, or opens the window that NextWindow has named
================
*/
static void ExitWinMenuAllFunc(void)
{
    if (NextWindowMode) {
        SetWindow(NextWindowMode);
        NextWindowMode = WINDOW_NONE;
    } else {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
        PauseDC = 0;
        MainMode = MainModeBK;
        SubMode = SubModeBK;
        if (MainMode == 0) {
            Game_No = 0;
            MiniGame_No = 0;
            CourseMode = 0;
        }
    }
}

/*
================
ExitWinMenuFunc

Goes back from a table that a line of the window has led to. From the first one it closes the window, as ExitWinMenuAllFunc does
================
*/
static void ExitWinMenuFunc(void)
{
    MenuSystem *ms;                                         // our name

    ms = &MenuSys[1];
    if (NextWindowMode) {
        SetWindow(NextWindowMode);
        NextWindowMode = WINDOW_NONE;
    } else if (ms->class < 2) {
        ExitWinMenuAllFunc();
    } else {
        ms->class -= 2;
    }
}

/*
================
GoBackGameFunc

The pause's RESTART, and "yes" to "try again ?": loads the course once more and begins again
================
*/
static void GoBackGameFunc(void)
{
    SubMode = 0;
    gdc_FileLoadStop();
    gdc_FileLoadInit();
    gdc_CourseStartLoadReq();

    SetScreen(SCREEN_TO_CLEAR);
    SetWindow(WINDOW_NONE);
    PauseDC = 0;
    gdc_StopStreamSongDisk();
}

/*
================
GoBackMenuFunc

The pause's QUIT: back to the main menu, or to the page where the course or the game of the Crazy Box was chosen
================
*/
static void GoBackMenuFunc(void)
{
    MainMode = 3;
    SubMode = 0;
    if (GetMenuMode(0) < MM_MINI_GAME) {
        SetMenuClass(0);
    } else {
        SetMenuClass(1);
    }

    SetScreen(SCREEN_TO_CLEAR);
    SetWindow(WINDOW_NONE);
    PauseDC = 0;
    gdc_StopStreamSongDisk();
}

/*
================
LoadBackupFunc

Loads the saved game. The message stands on the screen for some frames first, because the game stops while it loads. Without a saved game it
offers to make one, but from the main menu it only says what is wrong
================
*/
static void LoadBackupFunc(void)
{
    MenuSystem *ms;
    Sint32 ret;

    ms = &MenuSys[1];
    if (vmsAccessWait) {
        return;
    }

    if (SetVMS == 1) {
        SetVMS = 2;
        ms->flag = MENU_OPEN;
    }

    while (!Ps2mc_CardSetOps(STATE_CHECKING)) {
        Ps2mc_Update();
    }
    while (gCardOps.status != STATE_WAITING) {
        Ps2mc_Update();
    }
    if (Ps2mc_CheckCardChange() && MainModeBK) {
        SetWindow(WINDOW_NONE);
        SetScreen(SCREEN_CLEAR);
        return;
    }

    if (initWinFuncCheck(0) == 1) {
        ret = buIsExistFile(NowDrive, "CRAZYTAXI_DC");
        if (ret) {
            if (ms->class == 0 && GetMenuMode(0) == MM_SAVELOAD) {
                SetWindow(WINDOW_NONE);
                MainMode = MainModeBK;
                SubMode = SubModeBK;
                if (ret == (Uint32) BUD_UNFORMATTED) {
                    SetWindow(WINDOW_UNFORMATTED);
                } else {
                    SetWindow(WINDOW_NO_MC_SAVE);
                }
                return;
            }
            if (ret == (Uint32) BUD_NO_FILE || ret == (Uint32) BUD_UNFORMATTED) {
                SetWindow(WINDOW_NONE);
                MainMode = MainModeBK;
                SubMode = SubModeBK;
                AccessType = 1;
                callSaveData(0);
                return;
            }
            callWarnning(ret);
            return;
        }
        timer = 3;
        return;
    }

    if (Taxi_BACKUP.setup.entryNum) {
        NowEntryNameNo = 0;
    }
    if (MainModeBK == 0 && SubModeBK == 0) {
        PutVM_Message(0x20, 98.0f, 240.0f, _VM_MSG_009, "");
    } else {
        PutVM_Message(0x20, 134.0f, 240.0f, _VM_MSG_014, NULL);
    }
    if (!Ps2mc_CheckCardChange()) {
        PutVM_Message(0x20, 220.0f, 368.0f, _VM_MSG_006, "");
    } else {
        PutVM_Message(0x20, 220.0f, 368.0f, _VM_MSG_001, "");
    }

    if (timer > 0) {
        timer--;
        return;
    }
    ret = LoadBackupData(NowDrive);
    if (ret) {
        callWarnning(ret);
        return;
    }
    exitWinFuncCheck(20);
    SetTotalRecords();
    SetWindow(WINDOW_LOADED);
    if (SetVMS == 2) {
        SetVMS = 3;
    }
}

static int formatMC = 0;                                    // 1 while the card is formatted
int gMenuPhaseMC = 0;                                       // how far that is

/*
================
SaveBackupFunc

Saves the game. First it asks: whether the saved game that is there may go (retBK is 0), or whether the card may be formatted. Without a
saved game it only waits for the button. Then it formats the card if it has to, shows the message for some frames, and saves
================
*/
static void SaveBackupFunc(void)
{
    MenuSystem *ms;
    Sint32 ret;

    ms = &MenuSys[1];
    if (vmsAccessWait) {
        return;
    }

    if (SetVMS == 1) {
        ms->flag = MENU_OPEN;
        SetVMS = 2;
        if (AccessType == 0) {
            SetWindow(WINDOW_LOAD);
        }
        return;
    }

    if (initWinFuncCheck(0) == 1) {
        do {
            ret = buIsExistFile(NowDrive, "CRAZYTAXI_DC");
        } while (ret == (Uint32) BUD_BUSY);
        retBK = ret;
        if (ret) {
            if (ret == (Uint32) BUD_UNFORMATTED) {
                yesno = 0;
                return;
            }
            if (ret != (Uint32) BUD_NO_FILE) {
                callWarnning(ret);
                return;
            }
        }
        yesno = 0;
        timer = 3;
        return;
    }

    if (ms->flag & MENU_READY) {
        if (retBK == 0) {
            if (menuSW.press & (BTN_UP | BTN_DOWN)) {
                yesno++;
                yesno &= 1;
            } else if (menuSW.press & BTN_CANCEL) {
                yesno = 0;
            }
            PutVM_Message(0x20, 112.0f, 176.0f, _VM_MSG_033, NULL);
            PutVM_Message(0x20, 112.0f, 208.0f, _VM_MSG_034, NULL);
            putMenu(0x2024, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);
            if (!Ps2mc_CheckCardChange()) {
                PutVM_Message(0x20, 178.0f, 128.0f, _VM_MSG_006, "");
            } else {
                PutVM_Message(0x20, 178.0f, 128.0f, _VM_MSG_001, "");
            }
            PutVM_Message(0x20, 112.0f, 407.0f, _VM_CANCEL, "");
            PutVM_Message(0x20, 400.0f, 407.0f, _VM_CONFIRM, "");
            if (!(menuSW.press & (BTN_OK | BTN_CANCEL))) {
                if (Ps2mc_CheckCardChange()) {
                    yesno = 0;
                    if (ms->class == 0 && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD)) {
                        SetWindow(WINDOW_NO_SAVE_GAME);
                    } else {
                        SetWindow(WINDOW_LOAD);
                    }
                }
                return;
            }
        } else if (retBK == (Uint32) BUD_UNFORMATTED) {
            if (menuSW.press & (BTN_UP | BTN_DOWN)) {
                yesno++;
                yesno &= 1;
            } else if (menuSW.press & BTN_CANCEL) {
                yesno = 0;
            }
            PutVM_Message(0x20, 90.0f, gNewYPos1, _VM_MSG_101, "");
            PutVM_Message(0x20, 90.0f, gNewYPos2, _VM_MSG_102, "");
            putMenu(0x2024, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);
            if (!Ps2mc_CheckCardChange()) {
                PutVM_Message(0x20, 154.0f, 128.0f, _VM_MSG_006, "");
            } else {
                PutVM_Message(0x20, 154.0f, 128.0f, _VM_MSG_001, "");
            }
            PutVM_Message(0x20, 80.0f, 407.0f, _VM_CANCEL, "");
            PutVM_Message(0x20, 384.0f, 407.0f, _VM_CONFIRM, "");
            if (!(menuSW.press & (BTN_OK | BTN_CANCEL))) {
                if (Ps2mc_CheckCardChange()) {
                    yesno = 0;
                    if (ms->class == 0 && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD)) {
                        SetWindow(WINDOW_NO_SAVE_GAME);
                    } else {
                        SetWindow(WINDOW_LOAD);
                    }
                }
                return;
            } else if (yesno == 1) {
                formatMC = 1;
                gMenuPhaseMC = 1;
            }
        } else if (retBK == (Uint32) BUD_NO_FILE) {
            if (menuSW.press & BTN_OK) {
                yesno = 1;
            } else {
                PutVM_Message(0x20, 63.0f, 240.0f, _VM_MSG_004, "");
                if (!Ps2mc_CheckCardChange()) {
                    PutVM_Message(0x20, 178.0f, 128.0f, _VM_MSG_006, "");
                } else {
                    PutVM_Message(0x20, 178.0f, 128.0f, _VM_MSG_001, "");
                }
                PutVM_Message(0x20, 64.0f, 407.0f, _VM_CANCEL, "");
                PutVM_Message(0x20, 384.0f, 407.0f, _VM_CONFIRM, "");
                if (Ps2mc_CheckCardChange()) {
                    yesno = 0;
                    if (ms->class == 0 && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD)) {
                        SetWindow(WINDOW_NO_SAVE_GAME);
                    } else {
                        SetWindow(WINDOW_LOAD);
                    }
                    return;
                }
                if (menuSW.press & BTN_CANCEL) {
                    yesno = 0;
                    SetWindow(WINDOW_NO_SAVE_GAME);
                }
                return;
            }
        } else {
            yesno = 1;
        }
        ms->flag &= ~MENU_READY;
        ms->flag |= MENU_CLOSE;
    }

    if (yesno == 0) {
        SetWindow(WINDOW_NO_SAVE_GAME);
        return;
    }

    if (formatMC == 1) {
        switch (buFormatDiskPS2(0, NULL, 0, NULL, 0, &gMenuPhaseMC)) {
        case BUD_BUSY:
            PutVM_Message(0x20, 256.0f, 240.0f, _VM_MSG_104, "");
            PutVM_Message(0x20, 64.0f, 304.0f, _VM_MSG_100, "");
            return;
        case BUD_FORMAT_FAILED:
            timer = 240;
            retBK = BUD_FORMAT_FAILED;
            formatMC = 0;
            return;
        default:
            retBK = BUD_NO_FILE;
            timer = 3;
            formatMC = 0;
            break;
        }
    }

    if (retBK == (Uint32) BUD_FORMAT_FAILED) {
        PutVM_Message(0x20, 256.0f, 240.0f, _VM_MSG_103, "");
        if (timer > 0) {
            timer--;
            return;
        }
        AccessType = 1;
        callWarnning(ret);                                  // BUG: ret has no value here. retBK has the error
        return;
    }

    while (!Ps2mc_CardSetOps(STATE_CHECKING)) {
        Ps2mc_Update();
    }
    while (gCardOps.status != STATE_WAITING) {
        Ps2mc_Update();
    }
    if (!Ps2mc_CheckCardChange()) {
        if (retBK == (Uint32) BUD_NO_FILE) {
            PutVM_Message(0x20, 135.0f, 176.0f, _VM_MSG_005, "");
        } else {
            PutVM_Message(0x20, 135.0f, 176.0f, _VM_MSG_005, NULL);
        }
        if (!Ps2mc_CheckCardChange()) {
            PutVM_Message(0x20, 178.0f, 368.0f, _VM_MSG_006, "");
        } else {
            PutVM_Message(0x20, 178.0f, 368.0f, _VM_MSG_001, "");
        }
        PutVM_Message(0x20, 64.0f, 272.0f, _VM_MSG_100, "");
    }
    if (timer > 1) {
        SetScreen(SCREEN_TO_DIM);
    } else {
        SetScreen(SCREEN_CLEAR);
    }
    if (timer > 0) {
        timer--;
        return;
    }

    Rdr_AANoClearEnable(1);
    if (Ps2mc_CheckCardChange()) {
        if (ms->class == 0 && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD)) {
            Rdr_AANoClearEnable(0);
            SetWindow(WINDOW_NO_SAVE_GAME);
        } else {
            Rdr_AANoClearEnable(0);
            SetWindow(WINDOW_LOAD);
        }
        return;
    }

    ret = SaveBackupData(NowDrive);
    SetScreen(SCREEN_DIM);
    if (ret) {
        callWarnning(ret);
        return;
    }
    SetWindow(WINDOW_SAVED);
    if (GetMenuMode(0) != MM_SAVELOAD) {
        SetScreen(SCREEN_CLEAR);
    }
    if (yesno == 1 && SetVMS == 2) {
        SetVMS = 3;
    }
}

/*
================
WarningNoMCSaveFunc

There is no memory card, so nothing can be saved
================
*/
static void WarningNoMCSaveFunc(void)
{
    initWinFuncCheck(240);

    PutVM_Message(0x20, 192.0f, 240.0f, _VM_MSG_105, "");

    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    }
    if (exitWinFuncCheck(0) == 1) {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
        SetVMS = 0;
    }
}

/*
================
ReportMemoryCardIsUnformatted

Tells that the memory card isn't formatted, and closes by itself
================
*/
static void ReportMemoryCardIsUnformatted(void)
{
    initWinFuncCheck(60);

    PutVM_Message(0x20, 100.0f, 176.0f, _VM_MSG_101, "");
    if (!Ps2mc_CheckCardChange()) {
        PutVM_Message(0x20, 180.0f, 368.0f, _VM_MSG_006, "");
    } else {
        PutVM_Message(0x20, 180.0f, 368.0f, _VM_MSG_001, "");
    }

    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    }
    if (exitWinFuncCheck(0) == 1) {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
        SetVMS = 0;
    }
}

/*
================
ReportLoadSuccessfulFunc

Tells that the data were loaded, and closes by itself
================
*/
static void ReportLoadSuccessfulFunc(void)
{
    initWinFuncCheck(240);

    PutVM_Message(0x20, 134.0f, 240.0f, _VM_MSG_014, NULL);
    PutVM_Message(0x20, 256.0f, 336.0f, _VM_MSG_107, "");

    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    }
    if (exitWinFuncCheck(0) == 1) {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
    }
}

/*
================
ReportSaveSuccessfulFunc

Tells that the data were saved, and closes by itself
================
*/
static void ReportSaveSuccessfulFunc(void)
{
    initWinFuncCheck(120);

    PutVM_Message(0x20, 256.0f, 240.0f, _VM_MSG_110, "");

    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    }
    if (exitWinFuncCheck(0) == 1) {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
    }
}

/*
================
WarningMissAccessFunc

Tells that loading (AccessType 0) or saving went wrong, and waits for the START button
================
*/
static void WarningMissAccessFunc(void)
{
    initWinFuncCheck(240);

    if (AccessType == 0) {
        PutVM_Message(0x20, 160.0f, 208.0f, _VM_MSG_016, NULL);
    } else {
        PutVM_Message(0x20, 160.0f, 208.0f, _VM_MSG_011, NULL);
    }
    if (!Ps2mc_CheckCardChange()) {
        PutVM_Message(0x20, 160.0f, 368.0f, _VM_MSG_006, "");
    } else {
        PutVM_Message(0x20, 160.0f, 368.0f, _VM_MSG_001, "");
    }
    switch (NowLanguage) {
    case _LANG_JAPANESE:
    case _LANG_ENGLISH:
        putString(0x24, 252.0f, 280.0f, 1.16f, "Push START button to continue.");
        break;
    case _LANG_GERMAN:
        putString(0x24, 177.0f, 280.0f, 1.16f, "DRUECKE START");
        break;
    case _LANG_FRENCH:
        putString(0x24, 252.0f, 280.0f, 1.16f, "APP. TOUCHE START");
        break;
    case _LANG_SPANISH:
        putString(0x24, 252.0f, 280.0f, 1.16f, "Pulsa el boton START");
        break;
    default:
        putString(0x24, 252.0f, 280.0f, 1.16f, "Push START button to continue.");
        break;
    }

    if (MenuSys[1].flag & MENU_READY) {
        if ((menuSW.press & BTN_START) || (menuSW.on & BTN_START)) {
            MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
            SetVMS = 0;
        }
    }
    exitWinFuncCheck(20);
}

/*
================
WarningNoVMSFunc

There is no memory card: asks whether to go on without saving. If a card is put in meanwhile (SetVMS 1) it goes on loading or saving
================
*/
static void WarningNoVMSFunc(void)
{
    initWinFuncCheck(20);

    PutVM_Message(0x20, 75.0f, 112.0f, _VM_MSG_113, NULL);
    PutVM_Message(0x20, 75.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 442.0f, 407.0f, _VM_CONFIRM, "");

    if (menuSW.press & (BTN_UP | BTN_DOWN)) {
        yesno++;
        yesno &= 1;
    } else if (menuSW.press & BTN_CANCEL) {
        yesno = 0;
    }
    putMenu(0x2024, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);

    if (MenuSys[1].flag & MENU_READY) {
        if (yesno == 1) {
            if (SetVMS == 1) {
                SetVMS = 2;
                MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
                if (AccessType == 0) {
                    NextWindow(WINDOW_LOAD);
                } else {
                    NextWindow(WINDOW_SAVE);
                }
            } else if (menuSW.press & BTN_OK) {
                MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
                SetVMS = 0;
                NextWindow(WINDOW_NO_SAVE_GAME);
            }
        } else if (menuSW.press & BTN_OK) {
            MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
            if (AccessType == 0) {
                NextWindow(WINDOW_LOAD);
            } else {
                NextWindow(WINDOW_SAVE);
            }
        }
    }
    exitWinFuncCheck(20);
}

/*
================
WarningNoBlockFunc

The card has no room for the saved game: waits for the START button or another card
================
*/
static void WarningNoBlockFunc(void)
{
    MenuSystem *ms;                                         // our name

    ms = &MenuSys[1];
    initWinFuncCheck(20);

    PutVM_Message(0x20, 120.0f, 144.0f, _VM_MSG_115, "");
    putString(0x24, 320.0f, 240.0f, 1.16f, "Press the START button to continue.");

    if (!Ps2mc_CheckCardChange()) {
        PutVM_Message(0x20, 196.0f, 368.0f, _VM_MSG_006, "");
    } else if (!ms->class && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD || GetMenuMode(0) == MM_MINI_GAME)) {
        PutVM_Message(0x20, 196.0f, 368.0f, _VM_MSG_001, "");
        if (GetMenuMode(0) == MM_MINI_GAME) {
            SetWindow(5);
        } else {
            SetWindow(WINDOW_NONE);
            SetScreen(4);
        }
    } else {
        SetWindow(WINDOW_LOAD);
    }

    if (MenuSys[1].flag & MENU_READY) {
        if (SetVMS == 1) {
            SetVMS = 2;
            MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
            if (AccessType == 0) {
                NextWindow(WINDOW_LOAD);
            } else {
                NextWindow(WINDOW_SAVE);
            }
        } else if (menuSW.press & BTN_START) {
            MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
            SetVMS = 0;
            NextWindow(WINDOW_NO_SAVE_GAME);
        }
    }
    exitWinFuncCheck(20);
}

/*
================
WarningNoSaveGameFunc

guess: warns that the game can't be saved. Closes by itself
================
*/
static void WarningNoSaveGameFunc(void)
{
    initWinFuncCheck(240);

    PutVM_Message(0x20, 209.0f, 240.0f, _VM_MSG_036, NULL);

    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    }
    if (exitWinFuncCheck(0) == 1) {
        SetScreen(SCREEN_TO_CLEAR);
        SetWindow(WINDOW_NONE);
        SetVMS = 0;
    }
}

/*
================
PauseOnGameFunc

The window of the pause. Without a controller that can rumble the line for that is grey
================
*/
static void PauseOnGameFunc(void)
{
    int flag;

    flag = 0;
    initWinFuncCheck(1);

    yesno = 0;
    if (!CheckSetVib()) {
        flag = 1 << 3;
    }
    if (!(menuSW.press & BTN_CANCEL)) {
        selectMode(1, 4, flag);
    }
    putMenu(0x2020, PauseOnGame_strmTbl, 4, MenuSys[1].mode[MenuSys[1].class], flag);
    PutVM_Message(0x20, 120.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 428.0f, 407.0f, _VM_CONFIRM, "");
    putString(0x25, 332.0f, 146.0f, 1.2f, "PAUSE");

    exitWinFuncCheck(20);
}

/*
================
ConfirmQuitGameFunc

The pause's QUIT asks first
================
*/
static void ConfirmQuitGameFunc(void)
{
    initWinFuncCheck(1);

    selectMode(1, 2, 0);
    if (menuSW.press & (BTN_UP | BTN_DOWN)) {
        yesno++;
        yesno &= 1;
    } else if (menuSW.press & BTN_CANCEL) {
        yesno = 0;
    }
    putMenu(0x2020, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);
    MenuSys[1].mode[MenuSys[1].class] = yesno == 0;

    switch (NowLanguage) {
    case _LANG_JAPANESE:
    case _LANG_ENGLISH:
        putString(0x24, 320.0f, 240.0f, 1.2f, "ARE YOU SURE YOU WANT TO QUIT?");
        break;
    }

    PutVM_Message(0x20, 120.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 428.0f, 407.0f, _VM_CONFIRM, "");
    exitWinFuncCheck(20);

    {
        MenuSystem *ms;

        ms = &MenuSys[1];
        if ((ms->flag & MENU_CLOSE) && yesno == 1) {
            Rdr_AANoClearEnable(1);
        }
    }
}

/*
================
ConfirmRestartGameFunc

The pause's RESTART asks first
================
*/
static void ConfirmRestartGameFunc(void)
{
    initWinFuncCheck(1);

    selectMode(1, 2, 0);
    if (menuSW.press & (BTN_UP | BTN_DOWN)) {
        yesno++;
        yesno &= 1;
    } else if (menuSW.press & BTN_CANCEL) {
        yesno = 0;
    }
    putMenu(0x2020, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);
    MenuSys[1].mode[MenuSys[1].class] = yesno == 0;

    switch (NowLanguage) {
    case _LANG_JAPANESE:
    case _LANG_ENGLISH:
        putString(0x24, 320.0f, 240.0f, 1.2f, "ARE YOU SURE YOU WANT TO RESTART?");
        break;
    }

    PutVM_Message(0x20, 120.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 428.0f, 407.0f, _VM_CONFIRM, "");
    exitWinFuncCheck(20);
}

/*
================
PauseRetryFunc

Asks "try again ?" after a game. The driver comments on the answer
================
*/
static void PauseRetryFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[1];
    initWinFuncCheck(1);

    selectMode(1, 2, 0);
    putMenu(0x2026, PauseRetry_strmTbl, 3, MenuSys[1].mode[MenuSys[1].class], 0);

    if (ms->flag & MENU_READY) {
        if ((menuSW.press & BTN_OK) && ms->mode[ms->class] == 0) {
            VoiceTbl[0].Addr = 631;
            Voice_Request(VoiceTbl, 0, 127, 0);
        } else if (((menuSW.press & BTN_OK) && ms->mode[ms->class] == 1) || (menuSW.press & BTN_CANCEL)) {
            VoiceTbl[0].Addr = 605;
            Voice_Request(VoiceTbl, 0, 127, 0);
            NextWindow(WINDOW_GO_BACK_MENU);
        }
    }
    exitWinFuncCheck(90);
}

/*
================
RecordEntryFunc

Asks whose record it was, when there are names already: one of the players, a new name, or nobody
================
*/
static void RecordEntryFunc(void)
{
    MenuSystem *ms;
    int i;
    int j;
    int sflg;
    int flag;

    ms = &MenuSys[1];
    initWinFuncCheck(10);

    // the players that there are, 4 for a new name while there is room for one, and 5 for nobody
    sflg = 0xFFFFFFFF << Taxi_BACKUP.setup.entryNum;
    if (Taxi_BACKUP.setup.entryNum < 4) {
        sflg &= ~(1 << 4);
    }
    sflg &= ~(1 << 5);
    selectMode(1, 6, sflg);

    PutVM_Message(0x20, 223.0f, 112.0f, _VM_MSG_027, NULL);
    for (i = 0, j = 0; i < 6; i++) {
        if (sflg & (1 << i)) {
            continue;
        }
        flag = 0x2024;
        if (i == ms->mode[ms->class]) {
            flag = 0x2044;
        }
        if (i < Taxi_BACKUP.setup.entryNum) {
            PutVM_Message(flag, 240.0f, j * 32 + 144, _VM_MSG_028, Taxi_BACKUP.personal[i].name);
            j++;
        } else if (i == 4) {
            PutVM_Message(flag, 240.0f, j * 32 + 144, _VM_MSG_029, NULL);
            j++;
        } else if (i == 5) {
            PutVM_Message(flag, 240.0f, j * 32 + 144, _VM_MSG_030, NULL);
            j++;
        }
    }

    if (ms->flag & MENU_READY) {
        if (menuSW.press & BTN_OK) {
            if (ms->mode[ms->class] < 4) {
                NowEntryNameNo = ms->mode[ms->class];
                memcpy(entryName, Taxi_BACKUP.personal[NowEntryNameNo].name, sizeof(entryName));
                memcpy(entryNameBK, Taxi_BACKUP.personal[NowEntryNameNo].name, sizeof(entryNameBK));
            } else if (ms->mode[ms->class] == 4) {
                NowEntryNameNo = Taxi_BACKUP.setup.entryNum;
                callNameEntry();
                return;
            }
        }
    }
    exitWinFuncCheck(20);
}

/*
================
NameSelectFunc

An arrow on the page for the memory card: which of the four places the new name is for, or whose name is deleted or changed
================
*/
static void NameSelectFunc(void)
{
    MenuSystem *ms;
    int flag;
    int modeBK;

    flag = 0;
    initWinFuncCheck(10);

    ms = &MenuSys[0];
    if (ms->mode[ms->class] >= SM_SVLD_ENTRY) {
        if (ms->mode[ms->class] == SM_SVLD_ENTRY) {
            flag = ~(1 << Taxi_BACKUP.setup.entryNum);
        } else if (ms->mode[ms->class] < SM_SVLD_EXIT) {
            flag = 0xFFFFFFFF << Taxi_BACKUP.setup.entryNum;
        } else {
            flag = 0xF;
        }
    }
    ms = &MenuSys[1];
    modeBK = ms->mode[ms->class];
    selectMode(1, 4, flag);
    NowEntryNameNo = ms->mode[ms->class];
    if ((GlbCntr & 0x10) || NowEntryNameNo != modeBK) {
        putSpriteBlock(Vector32R_Tbl, &spr_Block, 400, NowEntryNameNo * 72 + 136);
    }

    if (ms->flag & MENU_READY) {
        if (menuSW.press & BTN_OK) {
            memcpy(entryName, Taxi_BACKUP.personal[NowEntryNameNo].name, sizeof(entryName));
            ms = &MenuSys[0];
            if (ms->mode[ms->class] == SM_SVLD_ENTRY) {
                callNameEntry();
                return;
            }
            if (ms->mode[ms->class] == SM_SVLD_DELETE) {
                callNameDelete();
                return;
            }
            if (ms->mode[ms->class] == SM_SVLD_MODIFY) {
                callNameEntry();
                return;
            }
        }
    }
    exitWinFuncCheck(20);
}

/*
================
NameDeleteReadyFunc

Asks whether the player may be deleted
================
*/
static void NameDeleteReadyFunc(void)
{
    initWinFuncCheck(10);

    selectMode(1, 2, 0);
    PutVM_Message(0x20, 40.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 390.0f, 407.0f, _VM_CANCEL, "");
    PutVM_Message(0x20, 498.0f, 407.0f, _VM_CONFIRM, "");
    if (menuSW.press & (BTN_UP | BTN_DOWN)) {
        yesno++;
        yesno &= 1;
    } else if (menuSW.press & BTN_CANCEL) {
        yesno = 0;
    }
    putMenu(0x2024, ReadySet_strmTbl, 2, (yesno + 1) & 1, 0);
    MenuSys[1].mode[MenuSys[1].class] = yesno == 0;
    PutVM_Message(0x20, 195.0f, 208.0f, _VM_MSG_022, entryName);

    exitWinFuncCheck(20);
}

/*
================
NameDeleteEndFunc

Deletes the player with all their records. Those behind move up
================
*/
static void NameDeleteEndFunc(void)
{
    int i;

    initWinFuncCheck(60);

    PutVM_Message(0x20, 240.0f, 240.0f, _VM_MSG_023, entryName);
    if (MenuSys[1].flag & MENU_READY) {
        MenuSys[1].flag |= MENU_CLOSE;
        for (i = NowEntryNameNo + 1; i < Taxi_BACKUP.setup.entryNum; i++) {
            Taxi_BACKUP.personal[i - 1] = Taxi_BACKUP.personal[i];
        }
        InitOne_TaxiBackup(&Taxi_BACKUP.personal[i - 1]);
        Taxi_BACKUP.setup.entryNum--;
    }
    NextWindow(WINDOW_NONE);

    exitWinFuncCheck(0);
}

/*
================
NameEntryFunc

The player enters a name of three letters. One that somebody has already isn't taken
================
*/
static void NameEntryFunc(void)
{
    MenuSystem *ms;
    int i;
    int j;
    int k;
    char *str;

    ms = &MenuSys[1];
    initWinFuncCheck(20);

    PutVM_Message(0x20, 175.0f, 407.0f, _VM_SET_LR, "");
    PutVM_Message(0x20, 40.0f, 407.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 390.0f, 407.0f, _VM_CANCEL, "");
    PutVM_Message(0x20, 498.0f, 407.0f, _VM_CONFIRM, "");
    selectMode(1, 1, 0);

    if (ms->flag & MENU_READY) {
        NameEntrySimple(1);
        if ((menuSW.press & BTN_CANCEL) && MenuSys[0].mode[0] < MM_MINI_GAME) {
            NextWindow(WINDOW_RECORD_ENTRY);
        }
        if (menuSW.press & BTN_OK) {
            CheckXWord(entryName);
            for (i = 0; i < 4; i++) {
                str = Taxi_BACKUP.personal[i].name;
                k = 0;
                for (j = 0; j < 3; j++) {
                    if (*str++ == entryName[j]) {
                        k++;
                    }
                }
                if (k >= 3) {
                    NextWindow(WINDOW_NAME_WARNING);
                    break;
                }
            }
        }
    }
    exitWinFuncCheck(20);
}

/*
================
NameEntryReadyFunc

Shows the name that was entered, or the old and the new one, and asks whether it is right. entryNameBK is the old name, "---" for a new player
================
*/
static void NameEntryReadyFunc(void)
{
    MenuSystem *ms;
    int i;

    ms = &MenuSys[1];
    if (initWinFuncCheck(10) == 1) {
        memcpy(entryNameBK, Taxi_BACKUP.personal[NowEntryNameNo].name, sizeof(entryNameBK));
    }
    selectMode(1, 2, 0);

    if (!memcmp(entryNameBK, "---", sizeof(entryNameBK))) {
        if (MenuSys[0].mode[0] < MM_MINI_GAME) {
            putMenu(0x2024, ReadySet_strmTbl, 2, ms->mode[ms->class], 0);
            PutVM_Message(0x20, 197.0f, 208.0f, _VM_MSG_031, entryName);
        } else {
            putMenu(0x2024, ReadySet_strmTbl, 2, ms->mode[ms->class], 0);
            PutVM_Message(0x20, 197.0f, 208.0f, _VM_MSG_018, "");
            switch (NowLanguage) {
            case _LANG_JAPANESE:
            case _LANG_ENGLISH:
                putString(0x20, 340.0f, 196.0f, 1.5f, entryName);
                break;
            }
            PutVM_Message(0x20, 40.0f, 407.0f, _VM_SEL_UPDWN, "");
            PutVM_Message(0x20, 390.0f, 407.0f, _VM_CANCEL, "");
            PutVM_Message(0x20, 498.0f, 407.0f, _VM_CONFIRM, "");
        }
    } else if (MenuSys[0].mode[0] < MM_MINI_GAME) {
        putMenu(0x2024, ReadySet_strmTbl, 2, ms->mode[ms->class], 0);
        PutVM_Message(0x20, 197.0f, 208.0f, _VM_MSG_031, entryName);
    } else {
        String string;
        char *str;

        putMenu(0x2024, ReadySet_strmTbl, 2, ms->mode[ms->class], 0);
        str = string.str;
        for (i = 0; i < 3; i++) {
            *str++ = entryNameBK[i];
        }
        for (i = 0; i < 4; i++) {
            *str++ = ' ';
        }
        for (i = 0; i < 3; i++) {
            *str++ = entryName[i];
        }
        *str = 0;
        PutVM_Message(0x20, 154.0f, 208.0f, _VM_MSG_025, string.str);
        PutVM_Message(0x20, 40.0f, 407.0f, _VM_SEL_UPDWN, "");
        PutVM_Message(0x20, 390.0f, 407.0f, _VM_CANCEL, "");
        PutVM_Message(0x20, 498.0f, 407.0f, _VM_CONFIRM, "");
    }
    exitWinFuncCheck(20);
}

/*
================
NameEntryEndFunc

Gives the player the name and says so. After a game the record that they have made goes into the ranking, and the game is saved
================
*/
static void NameEntryEndFunc(void)
{
    MenuSystem *ms;
    int i;

    ms = &MenuSys[1];
    initWinFuncCheck(60);

    if (ms->flag & MENU_READY) {
        if (!memcmp(entryNameBK, "---", sizeof(entryNameBK))) {
            Taxi_BACKUP.setup.entryNum++;
        }
        memcpy(Taxi_BACKUP.personal[NowEntryNameNo].name, entryName, sizeof(entryName));
        ms->flag |= MENU_CLOSE;
    }
    NextWindow(WINDOW_NONE);

    if (!memcmp(entryNameBK, "---", sizeof(entryNameBK))) {
        if (MenuSys[0].mode[0] < MM_MINI_GAME) {
            PutVM_Message(0x20, 238.0f, 240.0f, _VM_MSG_032, entryName);
        } else {
            PutVM_Message(0x20, 237.0f, 240.0f, _VM_MSG_020, "");
            putString(0x20, 198.0f, 228.0f, 1.5f, entryName);
        }
    } else if (MenuSys[0].mode[0] < MM_MINI_GAME) {
        PutVM_Message(0x20, 238.0f, 240.0f, _VM_MSG_032, entryName);
    } else {
        String string;
        char *str;

        str = string.str;
        for (i = 0; i < 3; i++) {
            *str++ = entryNameBK[i];
        }
        for (i = 0; i < 4; i++) {
            *str++ = ' ';
        }
        for (i = 0; i < 3; i++) {
            *str++ = entryName[i];
        }
        *str = 0;
        PutVM_Message(0x20, 191.0f, 240.0f, _VM_MSG_026, string.str);
    }

    if (exitWinFuncCheck(0) == 1 && MenuSys[0].mode[0] < MM_MINI_GAME) {
        if (ms->flag & MENU_OPEN) {
            CheckRanking(&NowGetScore);
            callSaveData(1);
        }
        SetScreen(SCREEN_TO_CLEAR);
    }
}

/*
================
NameEntryWarningFunc

The name that was entered is taken: back to entering one
================
*/
static void NameEntryWarningFunc(void)
{
    initWinFuncCheck(20);

    if (MenuSys[1].flag & MENU_READY) {
        if (menuSW.press & (BTN_OK | BTN_CANCEL)) {
            MenuSys[1].flag |= MENU_CLOSE;
        }
    }
    NextWindow(WINDOW_NAME_ENTRY);
    PutVM_Message(0x20, 149.0f, 240.0f, _VM_MSG_019, NULL);
    exitWinFuncCheck(20);
}

/*
================
BoxAdviceFunc

How to win the game of the Crazy Box that the player looks at
================
*/
static void BoxAdviceFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[1];
    if (initWinFuncCheck(1) == 1) {
        Init_Window_Sprite(3);
    }

    if ((ms->flag & MENU_READY) && (menuSW.press & (BTN_START | BTN_CANCEL))) {
        ms->flag |= MENU_CLOSE;
    }
    NextWindow(WINDOW_NONE);

    if (PutWindow(3, 8.0f, 264.0f) == 1) {
        putString(0x23, 415.0f, 272.0f, 1.0f, "BACK >");
        putString(0x20, 507.0f, 272.0f, 1.0f, "START button");
        putString(0x23, 32.0f, 272.0f, 1.0f, "ADVICE");
        putSpriteBlock(BoxAdvice_Tbl[MenuSys[0].mode[MenuSys[0].class] - 2][GetLanguageNo(1)], &spr_Block, 64, 304);
    }
    exitWinFuncCheck(20);
}

// the bicycle: CZ_CHARI_Rtire.shp, CZ_CHARI_Ftire.shp, CZ_CHARI.shp, CZ_CHARI_taxiON.shp of ps2_objmgr.c
static int *car_modelXDX[] = { (int *) 18, (int *) 17, (int *) 16, (int *) 23 };
static const NLvector car_modelX_bias[] = {
    { 0.0f, 3.6f, -15.5f },
    { 0.0f, 3.6f, 13.5f },
    { 0.0f, 3.6f, 0.0f },
    { 0.0f, 3.6f, 0.0f }
};

/*
================
YouGotBikeFunc

The reward for all games of the Crazy Box: a bicycle comes rolling in, turns round and comes to a stop, and the text follows it
================
*/
static void YouGotBikeFunc(void)
{
    MenuSystem *ms;
    int i;

    ms = &MenuSys[1];
    if (TaxiSW[1].On & PDD_DGT_TX) {                        // a test: once more
        ms->flag = MENU_OPEN;
    }
    if (initWinFuncCheck(0) == 1) {
        slideP.x = 2560.0f;
        slideP.y = -32.0f;
        chariP.x = 150.0f;
        chariP.y = 0.0f;
        chariP.z = 500.0f;
        chariR.x = 0;
        chariR.y = 0x4000;
        chariR.z = 2048;
        scale = 10.0f;
        susY = -1.0f;
        bikeTimer = 180;
        VoiceTbl[0].Addr = 698;
        Voice_Request(VoiceTbl, 0, 127, 0);
    }

    if (ms->flag & MENU_READY) {
        i = bikeTimer;
        i -= BIKE_STOP;
        if (i > 0) {
            slideP.x -= 40.0f;
            chariR.y = nlFastSin(0x10000 - i * 128) * 65536.0f;
            if (chariP.x > 0.0f) {
                chariP.x -= chariP.x / i;
            }
            if (chariP.z > 0.0f) {
                chariP.z -= chariP.z / i;
            }
            if (i == 30) {
                nlsndSeqRequest(0x9000027);
            }
        } else {
            scale = 1.0f;
            if (bikeTimer == 0) {
                slideP.x = 0.0f;
            } else {
                slideP.x -= slideP.x / bikeTimer;
            }
            slideP.y = 32.0f;
            chariP.x = 0.0f;
            chariP.z = 0.0f;
            chariR.y = 0;
            if (susY < 0.0f) {
                susY += 0.1f;
            }
            if (chariR.x) {
                chariR.x -= 256;
            }
            if (chariR.z) {
                chariR.z -= 256;
            }
            if (bikeTimer == 10) {
                nlsndSeqRequest(0x1000018);
            }
        }
        if (bikeTimer > 0) {
            if (bikeTimer == 1) {
                ms->flag |= MENU_CLOSE;
                nlsndSeqRequest(0x1000035);
            }
            bikeTimer--;
        }
    }

    switch (NowLanguage) {
    case _LANG_JAPANESE:
    case _LANG_ENGLISH:
        if (bikeTimer > BIKE_STOP) {
            if (slideP.x <= 320.0f && slideP.x > -1040.0f) {
                putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "You're");
            }
            if (slideP.x <= -360.0f && slideP.x > -2360.0f) {
                putString(0x26, slideP.x + 320.0f + 1360.0f, slideP.y + 240.0f, scale, "unbelie");
            }
            if (slideP.x <= -1800.0f && slideP.x > -3000.0f) {
                putString(0x26, slideP.x + 320.0f + 2640.0f, slideP.y + 240.0f, scale, "vable!!");
            }
        } else if (slideP.x >= -344.0f) {
            putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "You've got a bike!!");
        }
        break;
    case _LANG_GERMAN:
        if (bikeTimer > BIKE_STOP) {
            if (slideP.x <= 320.0f && slideP.x > -1040.0f) {
                putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "Du bist");
            }
            if (slideP.x <= -360.0f && slideP.x > -2360.0f) {
                putString(0x26, slideP.x + 320.0f + 1360.0f, slideP.y + 240.0f, scale, "  unglaub");
            }
            if (slideP.x <= -1800.0f && slideP.x > -3000.0f) {
                putString(0x26, slideP.x + 320.0f + 2500.0f, slideP.y + 240.0f, scale, "  lich!!");
            }
        } else if (slideP.x >= -344.0f) {
            putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "Du hast es!!");
        }
        break;
    case _LANG_FRENCH:
        if (bikeTimer > BIKE_STOP) {
            if (slideP.x <= 320.0f && slideP.x > -1040.0f) {
                putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "VOUS ");
            }
            if (slideP.x <= -360.0f && slideP.x > -2360.0f) {
                putString(0x26, slideP.x + 320.0f + 1360.0f, slideP.y + 240.0f, scale, "ETES GE");
            }
            if (slideP.x <= -1800.0f && slideP.x > -3000.0f) {
                putString(0x26, slideP.x + 320.0f + 2640.0f, slideP.y + 240.0f, scale, "NIAL !");
            }
        } else if (slideP.x >= -344.0f) {
            putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "VOUS AVEZ UN VELO !");
        }
        break;
    case _LANG_SPANISH:
        if (bikeTimer > BIKE_STOP) {
            if (slideP.x <= 320.0f && slideP.x > -1040.0f) {
                putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "!!Eres ");
            }
            if (slideP.x <= -360.0f && slideP.x > -2360.0f) {
                putString(0x26, slideP.x + 320.0f + 1360.0f, slideP.y + 240.0f, scale, "increib");
            }
            if (slideP.x <= -1800.0f && slideP.x > -3000.0f) {
                putString(0x26, slideP.x + 320.0f + 2240.0f, slideP.y + 240.0f, scale, "le!!");
            }
        } else if (slideP.x >= -344.0f) {
            putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "!!Tienes una bici!!");
        }
        break;
    default:
        if (bikeTimer > BIKE_STOP) {
            if (slideP.x <= 320.0f && slideP.x > -1040.0f) {
                putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "You're");
            }
            if (slideP.x <= -360.0f && slideP.x > -2360.0f) {
                putString(0x26, slideP.x + 320.0f + 1360.0f, slideP.y + 240.0f, scale, "unbelie");
            }
            if (slideP.x <= -1800.0f && slideP.x > -3000.0f) {
                putString(0x26, slideP.x + 320.0f + 2640.0f, slideP.y + 240.0f, scale, "vable!!");
            }
        } else if (slideP.x >= -344.0f) {
            putString(0x26, slideP.x + 320.0f, slideP.y + 240.0f, scale, "You've got a bike!!");
        }
        break;
    }

    nlPushUnitMatrix();
    nlSetTranslate(&chariP);
    nlTranslate(0.0f, -8.0f, -60.0f);
    nlRotateAY(chariR.y + 0xF000);
    nlRotateAY(chariR.y);
    for (i = 0; i < 4; i++) {
        nlPushMatrix(MATRIX_CURRENT);
        nlTranslate(car_modelX_bias[i].x, car_modelX_bias[i].y, car_modelX_bias[i].z);
        if (i < 2 && bikeTimer > BIKE_STOP) {
            nlRotateAX((GlbCntr << 10) & 0xFC00);           // the wheels turn
        }
        if (i > 0) {
            nlRotateAX(chariR.x);
            nlRotateAZ(chariR.z);
        }
        if (i >= 2) {
            nlTranslate(0.0f, -3.5f + susY, 0.0f);
        }
        nlObjPut(car_modelXDX[i]);
        nlPopMatrix(1);
    }
    nlPopMatrix(1);

    NextWindow(WINDOW_NONE);
    exitWinFuncCheck(60);
}

/*
================
GameStartFunc

The player has chosen: loads the course and leaves the menu
================
*/
static void GameStartFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    MainMode = 1;
    switch (ms->mode[0]) {
    case MM_ARCADE_GAME:
    default:
        SubMode = 4;
        Game_No = 0;
        MiniGame_No = 0;
        break;
    case MM_DC_GAME:
        SubMode = 4;
        Game_No = 1;
        MiniGame_No = 0;
        break;
    case MM_MINI_GAME:
        SubMode = 0;
        Game_No = GAME_CRAZY_BOX;
        MiniGame_No = ms->mode[1] - SM_MINI_1;
        break;
    }

    NowGetScore = 0;
    ShowMode = 0;
    if (Game_No == GAME_CRAZY_BOX && MiniGame_No == BOX_ATTACK) {
        CourseMode = 0;
    } else {
        CourseMode = Game_No;
    }
    GameLoadAll();
    SetScreen(SCREEN_INIT);
    End_Adv_Title_LOGO();
}

/*
================
ExitMenuFunc

Goes back to the page before, from the main menu to the demonstration. The settings and the page for the memory card save first
================
*/
static void ExitMenuFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    if (ms->class < 2) {
        callGoBackAdvertise();
    } else {
        ms->class -= 2;
        if (ms->class == 0 && (GetMenuMode(0) == MM_OPTION || GetMenuMode(0) == MM_SAVELOAD)) {
            if (ms->mode[ms->class] == MM_OPTION) {
                syCfgSetSoundMode(NowAudio);
            }
            callSaveData(1);
        }
    }
}

/*
================
PutRecordFunc

The menu's page with the records, of all players or of the one who was chosen. The lines are the arcade version, the console's own game and
the Crazy Box
================
*/
static void PutRecordFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    if (initFuncCheck() == 1) {
        NowSelectRanking = 0;
    }
    if (selectMode(0, 4, 0) == 1) {
        NowSelectRanking = 0;
    }

    PutTitleBack();
    if (ms->mode[1] == SM_RCD_TOTAL) {
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "TOTAL  RECORDS");
    } else {
        PutStringFixPfont(0x20013, sprMovingX + 32, 36.0f, Taxi_BACKUP.personal[ms->mode[1] - SM_RCD_NAME1].name, 30.0f, 1.52f);
        putString(0x20013, sprMovingX + 132, 36.0f, 1.52f, "RECORDS");
    }
    if (ms->mode[ms->class] == 3) {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    } else {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UDLR);
    }
    putMenu(0x417, PutRecord_strmTbl, 4, ms->mode[ms->class], 0);
    exitFuncCheck();
}

/*
================
CT_PS2_UpdateUndoSetupBackup

Notes the settings, for the button that takes back what was changed
================
*/
static void CT_PS2_UpdateUndoSetupBackup(void)
{
    undoSetupBackup = Taxi_BACKUP.setup;
}

/*
================
DeviceFunc

The menu's page for the controller. The button that goes back also takes back what was changed, the other one keeps it
================
*/
static void DeviceFunc(void)
{
    MenuSystem *ms;
    int flag;

    ms = &MenuSys[0];
    initFuncCheck();

    flag = !CheckSetPeri();
    selectMode(0, 2, flag);

    PutTitleBack();
    switch (NowLanguage) {
    case _LANG_JAPANESE:
    case _LANG_ENGLISH:
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "CONTROLLER  SETTING");
        break;
    case _LANG_GERMAN:
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "STEUERUNG");
        break;
    case _LANG_FRENCH:
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "CONFIGURATION");
        break;
    case _LANG_SPANISH:
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "AJUSTE DEL MANDO");
        break;
    default:
        putString(0x20013, sprMovingX + 32, 36.0f, 1.52f, "CONTROLLER  SETTING");
        break;
    }
    if (ms->mode[ms->class] == 0) {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_LR);
    } else {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    }
    putMenu(0x217, Device_strmTbl, 2, ms->mode[ms->class], flag);

    if ((menuSW.on & BTN_CANCEL) || (menuSW.press & BTN_CANCEL) || (menuSW.press & BTN_Y) || (menuSW.on & BTN_Y)) {
        Taxi_BACKUP.setup = undoSetupBackup;
    } else if ((menuSW.on & BTN_OK) || (menuSW.press & BTN_OK) || (menuSW.press & BTN_X) || (menuSW.on & BTN_X)) {
        undoSetupBackup.device_type = Taxi_BACKUP.setup.device_type;
    }
    exitFuncCheck();
}

/*
================
SelectRuleFunc

The menu's page for the time to play, in the arcade version's town or in the console's own
================
*/
static void SelectRuleFunc(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    initFuncCheck();
    selectMode(0, SM_RULE_MAX, 0);

    PutTitleBack();
    if (ms->mode[0] == MM_ARCADE_GAME) {
        putSpriteBlock(ArcadeTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    } else {
        putSpriteBlock(OriginalTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    }
    PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    putMenu(0x817, SelectRule_strmTbl, SM_RULE_MAX, ms->mode[ms->class], 0);

    if (ms->flag & MENU_READY) {
        if ((menuSW.press & BTN_OK) && WindowOn == 0 && ms->mode[ms->class] < SM_RULE_EXIT) {
            VoiceTbl[0].Addr = SoundDecideGame_Tbl[ms->mode[ms->class]];
            Voice_Request(VoiceTbl, 0, 127, 0);
        }
    }
    exitFuncCheck();
}

/*
================
SelectMiniGameFunc

The menu's page of the Crazy Box. On the right it tells about the driver, or about the game that the player looks at
================
*/
static void SelectMiniGameFunc(void)
{
    MenuSystem *ms;
    int flag;
    int i;
    int lang;

    if (NowLanguage == _LANG_ENGLISH) {
        lang = 1;
    } else {
        lang = 0;
    }
    ms = &MenuSys[0];
    SetVMS = 3;
    AccessType = 1;
    if (initFuncCheck() == 1) {
        boxLineBK = 0;
    }

    flag = CheckBoxFlag(NowEntryNameNo) << SM_MINI_1;
    if (Taxi_BACKUP.setup.entryNum == 0) {
        flag = 0x3FFFE;
    }
    selectMode_miniG(0, SM_MINI_MAX, flag);

    PutTitleBack();
    putSpriteBlock(CrazyBoxTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    if (ms->mode[ms->class] == SM_MINI_NAME || ms->mode[ms->class] == SM_MINI_CHARA) {
        if (screenMode != SCREEN_TO_DIM) {
            PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_LR);
        }
    } else if (ms->mode[ms->class] == SM_MINI_EXIT) {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    } else {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UDLR_A);
    }
    putMenu(0x1017, SelectMiniGame_strmTbl, SM_MINI_MAX, ms->mode[ms->class], flag);

    if (ms->mode[ms->class] == SM_MINI_CHARA) {
        Init_Window_Sprite(2);
        if (PutWindow(1, sprMovingX2 + 308, 102.0f) == 1) {
            putString(0x4023, sprMovingX2 + 324, 112.0f, 1.0f, CrazyBoxName_strTbl[ms->mode[ms->class]].str);
            putString(0x4020, sprMovingX2 + 324, 132.0f, 1.0f, SelectChara_strmTbl[NowEntryChara & 3].name);
            putSpriteBlock(Charactor_Tbl[NowEntryChara & 3], &spr_Block, sprMovingX2 + 568, 192);
            for (i = 0; i < 5; i++) {
                putString(0x4020, sprMovingX2 + 340, i * 18 + 150, 1.0f, CharaProfile_strTbl[lang * 5][i].str);
                if (i == 3 && (NowEntryChara & 3) == 2 && !(Taxi_BACKUP.setup.flag & 0x20)) {
                    putString(0x4020, sprMovingX2 + 440, i * 18 + 150, 1.0f, GenaWeight_strTbl[lang].str);
                } else {
                    putString(0x4020, sprMovingX2 + 440, i * 18 + 150, 1.0f, CharaProfile_strTbl[lang * 5 + 1 + (NowEntryChara & 3)][i].str);
                }
            }
        }
    } else if (ms->mode[ms->class] >= SM_MINI_1 && ms->mode[ms->class] <= SM_MINI_16) {
        if (PutWindow(1, sprMovingX2 + 308, 102.0f) == 1) {
            putString(0x23, sprMovingX2 + 396, 222.0f, 1.0f, "ADVICE >");
            putString(0x20, sprMovingX2 + 506, 222.0f, 1.0f, "START button");
            putString(0x4023, sprMovingX2 + 324, 110.0f, 1.0f, CrazyBoxName_strTbl[ms->mode[ms->class]].str);
            putString(0x23, sprMovingX2 + 324, 136.0f, 1.0f, "RULE");
            putSpriteBlock(BoxRule_Tbl[ms->mode[ms->class] - 2][GetLanguageNo(1)], &spr_Block, sprMovingX2 + 340, 168);
        }
        if ((ms->flag & MENU_READY) && WindowOn == 0) {
            if (menuSW.press & BTN_START) {
                callBoxAdvice();
            } else if (menuSW.press & BTN_OK) {
                VoiceTbl[0].Addr = SoundDecideGame_Tbl[ms->mode[ms->class] + 2];
                Voice_Request(VoiceTbl, 0, 127, 0);
            }
        }
    } else {
        Init_Window_Sprite(1);
        Init_Window_Sprite(2);
    }
    exitFuncCheck();
}

/*
================
OptionFunc

The menu's page for the settings. The button that goes back also takes back what was changed
================
*/
static void OptionFunc(void)
{
    MenuSystem *ms;
    int flag;

    ms = &MenuSys[0];
    initFuncCheck();
    SetVMS = 1;

    flag = 0;
    if (!CheckSetVib()) {
        flag = 1 << SM_OPT_VIBRATION;
    }
    selectMode(0, SM_OPT_MAX, flag);

    PutTitleBack();
    putSpriteBlock(OptionTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    if (ms->mode[ms->class] == SM_OPT_DEVICE || ms->mode[ms->class] == SM_OPT_EXIT) {
        putSpriteBlock(HowToSelect_PS2_Options_Tbl, &spr_Block, 112, 391);
        PutVM_Message(0x20, 250.0f, 407.0f, _VM_SEL_UPDWN, "");
        PutVM_Message(0x20, 390.0f, 407.0f, _VM_CANCEL, "");
        PutVM_Message(0x20, 498.0f, 407.0f, _VM_CONFIRM, "");
    } else {
        putSpriteBlock(HowToSelect_PS2_Options_Tbl, &spr_Block, 112, 391);
        PutVM_Message(0x20, 250.0f, 407.0f, _VM_SEL_UPDWN, "");
        PutVM_Message(0x20, 390.0f, 407.0f, _VM_SET_LR, "");
        PutVM_Message(0x20, 498.0f, 407.0f, _VM_CANCEL, "");
    }
    putMenu(0x817, Option_strmTbl, SM_OPT_MAX, ms->mode[ms->class], flag);

    if ((menuSW.on & BTN_CANCEL) || (menuSW.press & BTN_CANCEL) || (menuSW.press & BTN_Y) || (menuSW.on & BTN_Y)) {
        Taxi_BACKUP.setup = undoSetupBackup;
    }
    exitFuncCheck();
}

/*
================
RecordFunc

The menu's page that asks whose records to show: those of all players or of one of them
================
*/
static void RecordFunc(void)
{
    int i;
    float mx;
    int flag;

    flag = 0;
    initFuncCheck();

    for (i = Taxi_BACKUP.setup.entryNum + SM_RCD_NAME1; i < SM_RCD_EXIT; i++) {
        flag |= 1 << i;
    }
    selectMode(0, SM_RCD_MAX, flag);

    PutTitleBack();
    putSpriteBlock(RecordTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    putMenu(0x117, Record_strmTbl, SM_RCD_MAX, MenuSys[0].mode[MenuSys[0].class], flag);
    for (i = SM_RCD_NAME1; i < SM_RCD_EXIT; i++) {
        if (i & 1) {
            mx = sprMovingX2 - 64;
        } else {
            mx = -64 - sprMovingX2;
        }
        PutStringFixPfont(0x17, Record_strmTbl[i].x + mx, Record_strmTbl[i].y, Taxi_BACKUP.personal[i - SM_RCD_NAME1].name, 20.0f, 1.0f);
    }
    exitFuncCheck();
}

/*
================
SaveLoadFunc

The menu's page for the memory card and the players' names. On the right are the four places for names. Those that a line is of no use for are pale
================
*/
static void SaveLoadFunc(void)
{
    MenuSystem *ms;
    int flag;
    int i;
    int j;
    float mx;
    float y;

    ms = &MenuSys[0];
    initFuncCheck();

    flag = 0;
    if (!buIsReady(NowDrive)) {
        flag |= (1 << SM_SVLD_SAVE) | (1 << SM_SVLD_LOAD);
    }
    if (Taxi_BACKUP.setup.entryNum >= 4) {
        flag |= 1 << SM_SVLD_ENTRY;
    } else if (Taxi_BACKUP.setup.entryNum == 0) {
        flag |= (1 << SM_SVLD_DELETE) | (1 << SM_SVLD_MODIFY);
    }
    selectMode(0, SM_SVLD_MAX, flag);

    PutTitleBack();
    putSpriteBlock(SaveLoadTitle_Tbl, &spr_Block, sprMovingX + 8, 24);
    if (screenMode != SCREEN_TO_DIM) {
        PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    }
    putMenu(0x117, SaveLoad_strmTbl, SM_SVLD_MAX, ms->mode[ms->class], flag);

    // the places that the chosen line can use
    if (ms->mode[ms->class] < SM_SVLD_ENTRY) {
        j = 0;
    } else if (ms->mode[ms->class] == SM_SVLD_ENTRY) {
        j = ~(0xFFFFFFFF << Taxi_BACKUP.setup.entryNum);
    } else if (ms->mode[ms->class] < SM_SVLD_EXIT) {
        j = 0xFFFFFFFF << Taxi_BACKUP.setup.entryNum;
    } else {
        j = 0xF;
    }
    for (i = 0; i < 4; i++) {
        if (i & 1) {
            mx = sprMovingX2;
        } else {
            mx = -sprMovingX2;
        }
        y = i * 72 + 136;
        sprZ += 0.02f;
        putSpriteBlock(NameBack_Tbl[i], &spr_Block, mx + 504.0f, y);
        if (!(j & (1 << i))) {
            putSpriteBlock(NameNoBack_Tbl, &spr_Block, mx + 364.0f, y);
        } else {
            spr_Block.trnsl = 0.8f;
            putSpriteBlock(NameNoBackG_Tbl, &spr_Block, mx + 364.0f, y);
            spr_Block.trnsl = 1.0f;
        }
        sprZ -= 0.02f;
        putRecordUnit(0x17, mx + 364.0f, y - 8.0f, i + 1, 1, 0, 16);
        if (i < Taxi_BACKUP.setup.entryNum) {
            PutStringFixPfont(0x17, mx + 504.0f, y - 8.0f, Taxi_BACKUP.personal[i].name, 20.0f, 1.0f);
        } else {
            putString(0x17, mx + 504.0f, y - 8.0f, 1.0f, "NO ENTRY");
        }
    }

    if (ms->flag & MENU_READY) {
        if ((menuSW.press & BTN_OK) && WindowOn == 0) {
            switch (ms->mode[ms->class]) {
            case SM_SVLD_SAVE:
                SetScreen(SCREEN_DIM);
                callSaveData(0);
                break;
            case SM_SVLD_LOAD:
                SetScreen(SCREEN_DIM);
                callLoadData(0);
                break;
            case SM_SVLD_ENTRY:
            case SM_SVLD_DELETE:
            case SM_SVLD_MODIFY:
                MainModeBK = MainMode;
                SubModeBK = SubMode;
                SetWindow(WINDOW_NAME_SELECT);
                nlsndSeqRequest(0x100002E);
                break;
            }
        }
    }
    exitFuncCheck();
}

/*
================
MainMenuFunc

The first page of the menu
================
*/
static void MainMenuFunc(void)
{
    initFuncCheck();
    selectMode(0, MM_MAX, 0);

    PutTitleBack();
    putSpriteBlock(ModeSelectTitle_Tbl, &spr_Block, sprMovingX + 40, 24);
    PutHowToSelect(-sprMovingX, 416.0f, _HOWTO_UD_A);
    putMenu(0x117, MainMenu_strmTbl, MM_MAX, MenuSys[0].mode[MenuSys[0].class], 0);

    if (MenuSys[0].mode[MenuSys[0].class] == MM_OPTION && (menuSW.press & BTN_OK)) {
        CT_PS2_UpdateUndoSetupBackup();
    }
    exitFuncCheck();
}

/*
================
CT_ConvPS2Lang2CT

The language of a line of the language menu, as the game counts them
================
*/
static int CT_ConvPS2Lang2CT(int menuID)
{
    switch (menuID) {
    case 0:
        return _LANG_ENGLISH;
    case 1:
        return _LANG_FRENCH;
    case 2:
        return _LANG_GERMAN;
    case 3:
        return _LANG_SPANISH;
    case 4:
        return _LANG_JAPANESE;
    }
    return _LANG_ENGLISH;
}

/*
================
CT_GetPS2DefaultLanguage

The line of the language menu that fits the language of the console
================
*/
static int CT_GetPS2DefaultLanguage(void)
{
    sceScfT10kConfig ttenkConfig;

    // only on a development machine: a console that was sold keeps its language
    ttenkConfig.Language = SCE_ENGLISH_LANGUAGE;
    sceScfSetT10kConfig(&ttenkConfig);

    switch (sceScfGetLanguage()) {
    case SCE_JAPANESE_LANGUAGE:
        return 4;
    case SCE_ENGLISH_LANGUAGE:
        return 0;
    case SCE_FRENCH_LANGUAGE:
        return 1;
    case SCE_SPANISH_LANGUAGE:
        return 3;
    case SCE_GERMAN_LANGUAGE:
        return 2;
    }
    return 0;
}

/*
================
ChangeTables

Does nothing: the menus' texts don't follow the chosen language
================
*/
static void ChangeTables(void)
{
}

/*
================
LanguageMenuFunc

The first window of all: the player chooses the language, and then the saved game is loaded
================
*/
static void LanguageMenuFunc(void)
{
    initWinFuncCheck(20);

    if (menuSW.press & BTN_UP) {
        languageSelect--;
    } else if (menuSW.press & BTN_DOWN) {
        languageSelect++;
    }
    if (languageSelect < 0) {
        languageSelect = 3;
    }
    // the last line of the table stands outside of the picture
    if (languageSelect >= sizeof(LanguageMenu_strmTbl) / sizeof(LanguageMenu_strmTbl[0]) - 1) {
        languageSelect = 0;
    }
    putSpriteBlock(ModeBack_Tbl, &spr_Block, 0, 0);
    putSpriteBlock(ModeLanguageTitle_Tbl, &spr_Block, 128, 24);
    putMenu(0x2113, LanguageMenu_strmTbl, 5, languageSelect, 0);
    putSpriteBlock(LanguageMenu_Tbl, &spr_Block, 0, 0);
    putSpriteBlock(HowToSelect_PS2_Lang_Tbl, &spr_Block, 0, 415);
    PutVM_Message(0x20, 42.0f, 431.0f, _VM_SEL_UPDWN, "");
    PutVM_Message(0x20, 188.0f, 431.0f, _VM_CONFIRM, "");

    if (MenuSys[1].flag & MENU_READY) {
        if (menuSW.press & BTN_OK) {
            CheckLanguage();
            ChangeTables();
            gdc_SpriteSetInit();
            SetWindow(WINDOW_LOAD);
        }
    }
    exitWinFuncCheck(20);
}

/*
================
init_Menu

Sets up the heap, sprites, sound and state when entering the menu, and starts its music or voice
================
*/
static void init_Menu(void)
{
    gdc_SpriteSetInit();
    AreaTop = NL_area;
    nlInitHeapMemory(NL_area, 0x30000);
    nlInitEvent();

    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();

    gdc_SpriteSetMenu();
    Init_Adv_Sprite();
    Init_Window_Sprite(4);
    Coin_disp_mode = 17;
    nlSetBackColor(0xFFFFC500, 0xFFFFC500, 0xFFFFC500);
    LightEffect(0);

    MenuSys[0].flag = MENU_OPEN;
    sprMovingX = sprMovingX2 = 640;
    modeCounter = 0;
    windowCounter = 0;
    if (winFuncTbl == PauseOnGame_funcTable) {
        SetWindow(WINDOW_NONE);
    }
    menuInterfaceFilter(0);
    initSpriteBase(&spr_Block);

    if (PauseDC == 0 && (MainModeBK != 0 || SubModeBK != 0)) {
        gdc_PlayStreamSong(0);
        gdc_VolStreamSong(127);
    }
    if (MainModeBK == 0 && (SubModeBK == 7 || SubModeBK == 9)) {
        gdc_PlayStreamVoice(0, 672);
    }
    if (WindowOn == 0) {
        SecretFunc(1);
    }
    SubMode++;
}

/*
================
exec_Menu

Runs the page of the main menu that the player is on, as ExecWindow does for a window
================
*/
static void exec_Menu(void)
{
    void (*func)();
    int i;
    MenuSystem *ms;

    ms = &MenuSys[0];
    sprZ = 1.0f;
    ms->funcTbl = MainMenu_funcTable;
    for (i = 0; i < ms->class; i++) {
        ms->funcTbl = (MenuFunction *) ms->funcTbl[ms->mode[i] + 1].f1;
    }
    for (i = 0; i < ms->funcTbl->f2; i++) {
        func = (void (*)()) ms->funcTbl[i + 1].f2;
        if (func) {
            if (i != ms->mode[ms->class]) {
                (*func)(0, i);
            } else {
                (*func)(1, i);
            }
        }
    }
    func = (void (*)()) ms->funcTbl->f1;
    if (func) {
        (*func)();
    }
}

/*
================
callPause

Stops the game and opens the pause's window
================
*/
void callPause(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    Sound_Init();
    SetWindow(WINDOW_PAUSE);
}

/*
================
callTryAgain

Asks "try again ?" after a game
================
*/
void callTryAgain(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    SetWindow(WINDOW_RETRY);
    VoiceTbl[0].Addr = 629;
    Voice_Request(VoiceTbl, 0, 127, 0);
}

/*
================
callRecordEntry

Asks whose record it was. With ReverseMode 1 nothing happens
================
*/
void callRecordEntry(void)
{
    if (ReverseMode != 1) {
        MainModeBK = MainMode;
        SubModeBK = SubMode;
        if (MainMode != 3) {
            MainMode = 3;
            SubMode = 0;
            SetMenuClass(0);
        }
        SetScreen(SCREEN_TO_DIM);
        SetWindow(WINDOW_RECORD_ENTRY);
    }
}

/*
================
callNameEntry

Lets the player NowEntryNameNo enter a name
================
*/
void callNameEntry(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    if (MainMode != 3) {
        MainMode = 3;
        SubMode = 0;
    }
    SetScreen(SCREEN_TO_DIM);
    SetWindow(WINDOW_NAME_ENTRY);
    NameEntrySimple(0);
    nlsndSeqRequest(0x100002E);
}

/*
================
callNameDelete

Asks whether the player NowEntryNameNo may be deleted
================
*/
void callNameDelete(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    if (MainMode != 3) {
        MainMode = 3;
        SubMode = 0;
    }
    SetScreen(SCREEN_TO_DIM);
    SetWindow(WINDOW_NAME_DELETE);
    nlsndSeqRequest(0x100002E);
}

/*
================
callBoxAdvice

Opens the window with the advice for the game of the Crazy Box that was chosen. Three voices take turns
================
*/
void callBoxAdvice(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    if (MainMode != 3) {
        MainMode = 3;
        SubMode = 0;
    }
    SetScreen(SCREEN_TO_DIM);
    SetWindow(WINDOW_BOX_ADVICE);
    NowAdviceVoiceNo = (NowAdviceVoiceNo + 1) % 3;
    VoiceTbl[0].Addr = SoundDecideAdvice_Tbl[NowAdviceVoiceNo];
    Voice_Request(VoiceTbl, 0, 127, 0);
}

/*
================
callSelectLanguage

Asks for the language. SetVMS 0 is a game without a memory card: then check must be 0 for it to come up
================
*/
void callSelectLanguage(int check)
{
    if (check == 0 && SetVMS == 0) {
        SetVMS = 1;
    }
    if (SetVMS) {
        MainModeBK = MainMode;
        SubModeBK = SubMode;
        if (MainMode != 3) {
            MainMode = 3;
            SubMode = 0;
        }
        SetWindow(WINDOW_LANGUAGE);
    }
}

/*
================
callLoadData

Loads the saved game. After "no saving" (SetVMS 0) only with check 0. With another check the demonstration comes next
================
*/
void callLoadData(int check)
{
    AccessType = 0;
    if (check == 0 && SetVMS == 0) {
        SetVMS = 1;
    }
    if (SetVMS) {
        MainModeBK = MainMode;
        SubModeBK = SubMode;
        if (MainMode != 3) {
            MainMode = 3;
            SubMode = 0;
        }
        if (check) {
            MainModeBK = 0;
            SubModeBK = 1;
        }
        SetWindow(WINDOW_LOAD);
    }
}

/*
================
callSaveData

Saves the game. With check 0 the player has asked for it. Otherwise it only does when something has changed, and not after "no saving"
(SetVMS 0)
================
*/
void callSaveData(int check)
{
    AccessType = 1;
    if (check == 0 && SetVMS == 0) {
        SetVMS = 1;
    }
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    if (MainMode != 3) {
        MainMode = 3;
        SubMode = 0;
    }
    SetTotalRecords();
    if (SetVMS == 0) {
        CopyBackupBuffer();
        return;
    }
    if (check) {
        if (CompBackupBuffer() != 1) {
            SetWindow(WINDOW_NONE);
            return;
        }
    }
    SetWindow(WINDOW_SAVE);
}

/*
================
callWarnning

Tells what is wrong with the memory card: error is one of BUD_
================
*/
void callWarnning(Sint32 error)
{
    SetWindow(WINDOW_NONE);
    switch (error) {
    case BUD_NO_CARD:
        yesno = 0;
        SetWindow(WINDOW_NO_VMS);
        break;
    case BUD_CARD_FULL:
        SetWindow(WINDOW_NO_BLOCK);
        break;
    default:
        SetWindow(WINDOW_MISS_ACCESS);
        break;
    }
}

/*
================
callGoBackAdvertise

Leaves the menu for the demonstration
================
*/
static void callGoBackAdvertise(void)
{
    MenuSystem *ms;

    ms = &MenuSys[0];
    MainMode = 0;
    SubMode = 8;
    ms->class = 0;
    ms->mode[0] = 0;
    SetScreen(SCREEN_INIT);
    SetWindow(WINDOW_NONE);
    Voice_Clear();
    gdc_StopStreamVoiceAll();
    gdc_StopStreamSongAll();
    Sound_Init();
    pfSetZ(0.1f);
    Game_No = 0;
    MiniGame_No = 0;
    CourseMode = 0;
}

/*
================
CheckBoxFlag

Which of the 16 games of the Crazy Box aren't open yet for the player nameNo, one bit each. The last game of a column opens when the other
three are won, the last of a row as well, and the last of all when the other fifteen are
================
*/
int CheckBoxFlag(int nameNo)
{
    int i;
    int j;
    int flag;

    flag = 0xF888;
    j = Taxi_BACKUP.personal[nameNo].box_flag & 0xFFFF;
    for (i = 0; i < 4; i++) {
        if ((j & (0x7 << (i * 4))) == (0x7 << (i * 4))) {
            flag &= ~(0x8 << (i * 4));
        }
    }
    for (i = 0; i < 4; i++) {
        if ((j & (0x111 << i)) == (0x111 << i)) {
            flag &= ~(0x1000 << i);
        }
    }

    if ((j & 0x7FFF) == 0x7FFF) {
        flag &= ~0x8000;
    } else {
        flag |= 0x8000;
    }
    return flag;
}

/*
================
CheckSetPeri

1 if there is a controller
================
*/
Bool CheckSetPeri(void)
{
    PDS_PERIPHERALINFO *info;                               // our name

    info = pdGetPeripheralInfo(0);
    return info->type != 0;
}

/*
================
CheckSetDrive

The library has done something with the card in drive: CheckDrive is to look for the card again, after 32 frames. Not when it was another card
than the one in use, and that one is still there
================
*/
void CheckSetDrive(Sint32 drive, Sint32 op)
{
    if (SetVMS == 3 && drive != NowDrive && buIsReady(NowDrive) == 1) {
        return;
    }
    if (op == 2) {                                          // guess: the arms were the same. Only the comparison is sure
        vmsAccessWait = 32;
    } else {
        vmsAccessWait = 32;
    }
}

/*
================
CheckDrive

Looks for a memory card, when vmsAccessWait has run down: takes the one whose saved game was loaded or saved last (LastBackupTime), or else
the first
================
*/
void CheckDrive(void)
{
    BUS_FILEINFO bfi;
    int i;
    int j;

    j = -1;
    if (vmsAccessWait > 0) {
        if (--vmsAccessWait) {
            return;
        }
        SetVMS = 1;
    }
    if (SetVMS != 1) {
        return;
    }

    for (i = 0; i < 8; i++) {
        if (buIsReady(i) != 1) {
            continue;
        }
        if (j == -1) {
            j = i;
        }
        while (buStat(i) == (Uint32) BUD_BUSY) {
        }
        if (buGetFileInfo(i, "CRAZYTAXI_DC", &bfi) == 0) {
            if (memcmp(&bfi.time, &LastBackupTime, sizeof(BUS_TIME)) == 0) {
                j = i;
                break;
            }
        }
    }

    if (j != -1) {
        if (NowDrive != j) {
            SetVMS = 1;
        }
        NowDrive = j;
    }
}

/*
================
PutVMSMessage

Stops the game when the controller has been pulled out. The original says nothing about a missing memory card here, it only looks
================
*/
void PutVMSMessage(void)
{
    if (MainModeBK != 0 || SubModeBK != 0) {
        if ((SetVMS && !buIsReady(NowDrive)) || !CheckSetPeri()) {
            if (MainMode != 0 || (SubMode & 0xFFFFFFFE)) {
                if (GlbCntr & 0x20) {
                    if (MainMode == 1 && !CheckSetPeri()) {
                        callPause();
                    }
                }
            }
        }
    }
}

/*
================
CheckSetVib

1 if the controller can rumble
================
*/
Bool CheckSetVib(void)
{
    return pdVibIsReady(2) == 1;
}

/*
================
CheckLanguage

Sets the language to the one that was chosen in the language menu (languageSelect), and the sound to the console's setting. LOCATION is 0 for
Japan and 1 for everywhere else
================
*/
void CheckLanguage(void)
{
    if (syCfgGetSoundMode(&NowAudio) != 0) {
        NowAudio = 0;
    }

    NowLanguage = CT_ConvPS2Lang2CT(languageSelect);
    switch (NowLanguage) {
    case _LANG_JAPANESE:
    default:
        NowLanguage = _LANG_JAPANESE;
        break;
    case _LANG_ENGLISH:
        break;
    }

    if (NowLanguage == _LANG_JAPANESE) {
        LOCATION = 0;
    } else {
        LOCATION = 1;
    }
}

/*
================
GetLanguageNo

The number of the pictures and texts to use: 0 for Japanese and 1 for English, which the other languages get, too. select makes no
difference
================
*/
static int GetLanguageNo(int select)
{
    int lang;

    lang = NowLanguage;
    if (select) {
        if (lang != _LANG_JAPANESE) {
            lang = _LANG_ENGLISH;
        }
    } else {
        if (lang != _LANG_JAPANESE) {
            lang = _LANG_ENGLISH;
        }
    }
    return lang;
}

/*
================
SetAudio

Tells the sound driver whether to play mono (NowAudio 1) or stereo
================
*/
void SetAudio(void)
{
    if (NowAudio == 1) {
        nlsndSystemControl(0, 0x900A0, 0);
    } else {
        nlsndSystemControl(0, 0x800A0, 0);
    }
}

/*
================
SetSEvolume

Tells the sound driver the volume of the effects: 0 to 8 in the settings are 0 to 117 there
================
*/
void SetSEvolume(void)
{
    Sint8 vol;                                              // our name

    vol = Taxi_BACKUP.setup.SE_volume * 14.625f;
    nlsndSystemControl(8, 0x10A0, vol);
}

static int SoftResetOn = 0;

/*
================
CheckSoftReset

START with A, B, X and Y at once, or on the Dreamcast's wheel (PeriType 1) with A and B, goes back to the demonstration from anywhere, and
from there out of the game. 1 when that happened just now. SoftResetOn keeps it from happening again while the buttons are held
================
*/
Bool CheckSoftReset(void)
{
    int swflag;

    // not while the memory card is at work
    if (SetVMS && buStat(NowDrive)) {
        return;                                             // BUG: without a value. The caller gets what buStat has returned, which isn't 0
    }

    if (TaxiSW[0].PeriType == 1) {
        NowPeriType = 1;
    } else {
        NowPeriType = 0;
    }
    if (NowPeriType == 1) {
        if ((TaxiSW[0].New & (PDD_DGT_TA | PDD_DGT_TB)) == (PDD_DGT_TA | PDD_DGT_TB)) {
            swflag = 1;
        } else {
            swflag = 0;
        }
    } else {
        if ((TaxiSW[0].New & (PDD_DGT_TA | PDD_DGT_TB | PDD_DGT_TX | PDD_DGT_TY)) == (PDD_DGT_TA | PDD_DGT_TB | PDD_DGT_TX | PDD_DGT_TY)) {
            swflag = 1;
        } else {
            swflag = 0;
        }
    }

    if (((TaxiSW[0].On & PDD_DGT_ST) || (TaxiSW[0].New & PDD_DGT_ST)) && swflag == 1) {
        if (SoftResetOn) {
            return 0;
        }
        ndPuru2Reset(2);
        if (MainMode == 0 || MainMode == 2 || (MainModeBK == 0 && SubModeBK == 0)) {
            usr_gd_err_func(NULL, -23);
        } else {
            callGoBackAdvertise();
        }
        Voice_Clear();
        gdc_StopStreamVoiceAll();
        gdc_StopStreamSongAll();
        Sound_Init();
        EndingFlag = 0;
        SecretFunc(0);
        pfOffsetOff();
        SoftResetOn = 1;
        return 1;
    }
    SoftResetOn = 0;
    return 0;
}

/*
================
NameEntrySimple

The three letters of a name: left and right go to another letter, up and down change it. With init 0 it begins with "AAA"
================
*/
static void NameEntrySimple(int init)
{
    int i;

    if (init == 0) {
        strNo = 0;
        chrNo = 0;
        entryName[0] = 'A';
        entryName[1] = 'A';
        entryName[2] = 'A';
        entryName[3] = 0;
        return;
    }

    if ((menuSW.press & BTN_LEFT) || (menuSW.counter == 0 && (menuSW.on & BTN_LEFT))) {
        if (--strNo < 0) {
            strNo = 2;
        }
        chrNo = char2num(entryName[strNo]);
        nlsndSeqRequest(0x1000016);
    }
    if ((menuSW.press & BTN_RIGHT) || (menuSW.counter == 0 && (menuSW.on & BTN_RIGHT))) {
        if (++strNo > 2) {
            strNo = 0;
        }
        chrNo = char2num(entryName[strNo]);
        nlsndSeqRequest(0x1000016);
    }
    if ((menuSW.press & BTN_UP) || (menuSW.counter == 0 && (menuSW.on & BTN_UP))) {
        if (++chrNo > 42) {
            chrNo = 0;
        }
        nlsndSeqRequest(0x1000014);
    } else if ((menuSW.press & BTN_DOWN) || (menuSW.counter == 0 && (menuSW.on & BTN_DOWN))) {
        if (--chrNo < 0) {
            chrNo = 42;
        }
        nlsndSeqRequest(0x1000014);
    }
    entryName[strNo] = num2char(chrNo);

    PutVM_Message(0x20, 235.0f, 208.0f, _VM_MSG_017, NULL);
    PutStringFixPfont(0x20026, 320.0f, 260.0f, entryName, 32.0f, 1.0f);
    for (i = 0; i < 3; i++) {
        if (i == strNo) {
            if (GlbCntr & 0x10) {
                putString(0x20046, i * 32 + 288, 276.0f, 1.0f, "-");
            }
        } else {
            putString(0x20026, i * 32 + 288, 276.0f, 1.0f, "-");
        }
    }
}

/*
================
InsertRankCheck

Puts a record into a list of max places, if it is good enough. With flag 1 more is better, with -1 less is. Of two equal scores the older one
is first. Returns the place, from 0 on, or -1
================
*/
static int InsertRankCheck(int flag, GAME_RECORD *record, GAME_RECORD *ranklist, int max)
{
    int rnkIn;
    int i;

    rnkIn = 0;
    for (i = max - 1; i >= 0; i--) {
        if (flag > 0) {
            if (record->score > ranklist[i].score || (record->score == ranklist[i].score && record->date < ranklist[i].date)
                    || ranklist[i].score == 0xFFFFFFFF) {
                if (i < max - 1) {
                    ranklist[i + 1] = ranklist[i];
                }
                rnkIn++;
            } else {
                break;
            }
        } else {
            if (record->score < ranklist[i].score || (record->score == ranklist[i].score && record->date < ranklist[i].date)
                    || ranklist[i].score == 0xFFFFFFFF) {
                if (i < max - 1) {
                    ranklist[i + 1] = ranklist[i];
                }
                rnkIn++;
            } else {
                break;
            }
        }
    }

    if (rnkIn) {
        ranklist[i + 1] = *record;
        return i + 1;
    }
    return -1;
}

/*
================
SetTotalRecords

Works out the best records of all four players from their own. There rankNo is the player. The Crazy Box starts with three records of the
game's own for each of its games, and each player's record gets its place among all of them
================
*/
void SetTotalRecords(void)
{
    int i;
    int j;
    int k;
    GAME_RECORD gr;
    GAME_RECORD *rcd;
    GAME_RECORD grBox[20];
    int nameNo;
    int rnk;

    for (i = 0; i < 4; i++) {
        memset(TotalRecords.rcdArcade[i], -1, sizeof(TotalRecords.rcdArcade[i]));
        for (nameNo = 0; nameNo < 4; nameNo++) {
            for (j = 0; j < 10; j++) {
                gr = Taxi_BACKUP.personal[nameNo].rcdArcade[i][j];
                if (gr.score == 0xFFFFFFFF) {
                    break;
                }
                gr.rankNo = nameNo;
                InsertRankCheck(1, &gr, TotalRecords.rcdArcade[i], 10);
            }
        }
    }

    for (i = 0; i < 4; i++) {
        memset(TotalRecords.rcdDC[i], -1, sizeof(TotalRecords.rcdDC[i]));
        for (nameNo = 0; nameNo < 4; nameNo++) {
            for (j = 0; j < 10; j++) {
                gr = Taxi_BACKUP.personal[nameNo].rcdDC[i][j];
                if (gr.score == 0xFFFFFFFF) {
                    break;
                }
                gr.rankNo = nameNo;
                InsertRankCheck(1, &gr, TotalRecords.rcdDC[i], 10);
            }
        }
    }

    for (i = 0; i < 16; i++) {
        memset(TotalRecords.rcdBox[i], -1, sizeof(TotalRecords.rcdBox[i]));
        memset(grBox, -1, sizeof(grBox));
        for (j = 0; j < 3; j++) {
            grBox[j].score = rcdBoxDefaultTop[i][j];
        }

        // 1 where more is better, -1 where less is
        switch (i) {
        case 0:
        case 4:
        case 12:
        default:
            k = 1;
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
            k = -1;
            break;
        }

        for (nameNo = 0; nameNo < 4; nameNo++) {
            for (j = 0; j < 5; j++) {
                gr = Taxi_BACKUP.personal[nameNo].rcdBox[i][j];
                if (gr.score == 0xFFFFFFFF) {
                    break;
                }
                gr.rankNo = nameNo;
                InsertRankCheck(k, &gr, grBox, 20);
            }
        }
        memcpy(TotalRecords.rcdBox[i], grBox, sizeof(TotalRecords.rcdBox[i]));

        for (nameNo = 0; nameNo < 4; nameNo++) {
            for (j = 0; j < 5; j++) {
                rcd = &Taxi_BACKUP.personal[nameNo].rcdBox[i][j];
                rcd->rankNo = -1;
                if (rcd->score == 0xFFFFFFFF) {
                    break;
                }
                for (rnk = 0; rnk < 20; rnk++) {
                    if (rcd->score == grBox[rnk].score) {
                        rcd->rankNo = rnk + 1;
                        break;
                    }
                }
            }
        }
    }
}

/*
================
SeachRankTotal

The place that a player's record, rank of their own list, has among those of all players, from 0 on, or -1. gameNo is 0 or 1 for the arcade
version and the console's own game, with the time to play that was chosen in the menu, and from 2 on a game of the Crazy Box
================
*/
int SeachRankTotal(int nameNo, int gameNo, int rank)
{
    GAME_RECORD *gr;
    GAME_RECORD *tgr;
    int max;
    int i;

    if (nameNo >= 0 && rank >= 0) {
        if (gameNo == 0) {
            i = GetMenuMode(1);
            gr = &Taxi_BACKUP.personal[nameNo].rcdArcade[i][rank];
            tgr = TotalRecords.rcdArcade[i];
            max = 10;
        } else if (gameNo == 1) {
            i = GetMenuMode(1);
            gr = &Taxi_BACKUP.personal[nameNo].rcdDC[i][rank];
            tgr = TotalRecords.rcdDC[i];
            max = 10;
        } else {
            i = gameNo - 2;
            gr = &Taxi_BACKUP.personal[nameNo].rcdBox[i][rank];
            tgr = TotalRecords.rcdBox[i];
            max = 5;
        }
        for (i = 0; i < max; i++) {
            if (gr->score == tgr[i].score && gr->date == tgr[i].date && nameNo == tgr[i].rankNo) {
                return i;
            }
        }
    }
    return -1;
}

/*
================
CheckRanking

Puts the score of the game that was just played into the records of the player NowEntryNameNo, with the driver and the time. A game of the
Crazy Box that gets into them is won. Returns the place, from 0 on, or -1
================
*/
int CheckRanking(int *score)
{
    PERSONAL_DATA *bupd;
    GAME_RECORD rcd;
    SYS_RTC_DATE rtc;
    MenuSystem *ms;
    int flag;

    flag = -1;
    ms = &MenuSys[0];
    bupd = &Taxi_BACKUP.personal[NowEntryNameNo];
    syRtcGetDate(&rtc);
    rcd.rankNo = -1;
    rcd.score = *score;
    rcd.cabbie = CarType;
    // seven bits for the year, so that a later date is a larger number. putRecordUnit takes it apart
    rcd.date = (abs(rtc.year - 1958) << 24) | (rtc.month << 20) | (rtc.day << 15) | (rtc.hour << 10) | (rtc.minute << 4) | (rtc.second >> 2);

    switch (ms->mode[0]) {
    case MM_ARCADE_GAME:
    default:
        rcd.rankNo = PlayerRank;
        flag = InsertRankCheck(1, &rcd, bupd->rcdArcade[ms->mode[1]], 10);
        break;
    case MM_DC_GAME:
        rcd.rankNo = PlayerRank;
        flag = InsertRankCheck(1, &rcd, bupd->rcdDC[ms->mode[1]], 10);
        break;
    case MM_MINI_GAME:
        switch (ms->mode[1] - SM_MINI_1) {
        case 0:
        case 4:
        case 12:
        default:
            flag = InsertRankCheck(1, &rcd, bupd->rcdBox[ms->mode[1] - SM_MINI_1], 5);
            break;
        case 1:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
            flag = InsertRankCheck(-1, &rcd, bupd->rcdBox[ms->mode[1] - SM_MINI_1], 5);
            break;
        }
        if (flag >= 0) {
            bupd->box_flag |= 1 << (ms->mode[1] - SM_MINI_1);
        }
        break;
    }
    return flag;
}

/*
================
SecretFunc

Shows what the player has won, as CheckSecretFlag has noted it in SecretFlag: the bicycle, or a word of a driver. With init 0 it forgets it
================
*/
static void SecretFunc(int init)
{
    static const int VOICE_1st[4] = { 38, 75, 148, 111 };
    int i;

    if (init == 0) {
        SecretFlag = 0;
        return;
    }

    if (SecretFlag & 1) {
        SetWindow(WINDOW_GOT_BIKE);
        SecretFlag &= ~1;
        return;
    }
    for (i = 0; i < 4; i++) {
        if (SecretFlag & (2 << i)) {
            Voice_ShutUp(0);
            VoiceTbl[0].Addr = VOICE_1st[i];
            Voice_Request(VoiceTbl, 0, 127, 0);
            SecretFlag &= ~(2 << i);
        }
    }
    if (SecretFlag & 0x20) {
        Voice_ShutUp(0);
        VoiceTbl[0].Addr = 161;
        Voice_Request(VoiceTbl, 0, 127, 0);
        SecretFlag &= ~0x20;
    }
}

/*
================
CheckSecretFlag

Has the player won something that they didn't have yet? Bits 1 to 4 are for a driver who holds the best records of all games of the Crazy
Box, 5 is for the third driver on all places of all games, in the taxi or on the bicycle (from 4 on), and 0 is the bicycle, for all games won
================
*/
void CheckSecretFlag(void)
{
    PERSONAL_DATA *bupd;
    int i;
    int j;
    int k;

    bupd = &TotalRecords;
    for (j = 0; j < 4; j++) {
        if (!(Taxi_BACKUP.setup.flag & (2 << j))) {
            for (i = 0; i < 16 && bupd->rcdBox[i][0].cabbie == j; i++) {
            }
            if (i < 16) {
                continue;
            }
            Taxi_BACKUP.setup.flag |= 2 << j;
            SecretFlag |= 2 << j;
        }
    }

    if (!(Taxi_BACKUP.setup.flag & 0x20)) {
        k = 0;
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 5; j++) {
                if (bupd->rcdBox[i][j].cabbie == 2 || bupd->rcdBox[i][j].cabbie == 6) {
                    k++;
                } else {
                    break;
                }
            }
        }
        if (k >= 16 * 5) {
            Taxi_BACKUP.setup.flag |= 0x20;
            SecretFlag |= 0x20;
        }
    }

    bupd = &Taxi_BACKUP.personal[NowEntryNameNo];
    if (!(Taxi_BACKUP.setup.flag & 1)) {
        if ((bupd->box_flag & 0xFFFF) == 0xFFFF) {
            Taxi_BACKUP.setup.flag |= 1;
            SecretFlag |= 1;
        }
    }
}

/*
================
Pause_ExecRenderTexture1st

Called at the beginning of each frame of the game. START stops it: that frame is drawn into a texture (Pause_ExecRenderTexture2nd ends it),
and until the game goes on this only draws the texture and the window. 1 while the game stands still
================
*/
Bool Pause_ExecRenderTexture1st(void)
{
    extern void SetMotionBlurColor(Float r, Float g, Float b);

    menuInterfaceFilter(1);

    if (PauseDC_bk == 0) {
        if ((menuSW.press & BTN_START) && WindowOn == 0) {
            callPause();
        }
        if (PauseDC == 1) {
            PauseDC_bk = 1;
            MotionBlurOff();
            SetMotionBlurColor(0.4f, 0.4f, 0.4f);
            pfSetAspectRatio(0.8f);
            nlRenderTextureBegin(0);
        }
        return 0;
    }

    if (winFuncTbl == PauseOnGame_funcTable) {
        if (menuSW.press & BTN_START) {
            PauseDC = 0;
        }
    }
    if (PauseDC == 0) {
        PauseDC_bk = 0;
        SetWindow(WINDOW_NONE);
    } else {
        PutRenderTexture(3);
        ExecWindow();
        return 1;
    }
    return 0;
}

/*
================
Pause_ExecRenderTexture2nd

Finishes drawing the paused frame into a texture and shows it, paired with Pause_ExecRenderTexture1st
================
*/
void Pause_ExecRenderTexture2nd(void)
{
    if (PauseDC == 1) {
        nlRenderTextureEnd();
        pfSetAspectRatio(1.0f);
        PutRenderTexture(3);
    }
}

/*
================
PS2_KickStartMenuFunc

guess: draws a message once where nobody sees it, so that its pictures are there when the first window comes
================
*/
static void PS2_KickStartMenuFunc(void)
{
    PutVM_Message(0x20, 640.0f, 512.0f, _VM_MSG_013, "");
    MenuSys[1].flag |= MENU_BACK | MENU_CLOSE;
    SetScreen(SCREEN_TO_CLEAR);
    SetWindow(WINDOW_NONE);
}

// by SubMode
static void *const MenuEventTable[] = { init_Menu, exec_Menu, NULL, NULL };

/*
================
GetMenuMode

The line that was chosen last on a page of the menu: class is 0 for the first page and 1 for the one behind it
================
*/
int GetMenuMode(int class)
{
    return MenuSys[0].mode[class];
}

/*
================
SetMenuClass

The menu goes on at its first page (0) or the one behind it
================
*/
void SetMenuClass(int class)
{
    MenuSys[0].class = class;
}

/*
================
GotoMenu

From the demonstration to the menu
================
*/
void GotoMenu(void)
{
    MainModeBK = MainMode;
    SubModeBK = SubMode;
    MainMode = 3;
    SubMode = 0;
    TitleWaitSet(0);
}

/*
================
InitMenu

At the start of the program. The saved game isn't loaded yet
================
*/
void InitMenu(void)
{
    MenuSystem *ms;
    int i;

    ms = &MenuSys[0];
    ms->class = 0;
    for (i = 0; i < 4; i++) {
        ms->mode[i] = 0;
    }
    PauseDC = PauseDC_bk = 0;
    WindowOn = 0;
    NextWindow(WINDOW_NONE);
    MainModeBK = 0;
    SubModeBK = 0;
    AccessType = -1;
    NowDrive = 0;
    NowPeriType = 0;
    CheckLanguage();
    NowEntryNameNo = 0;
    NowEntryChara = 0;
    NowSelectRanking = 0;
    NowAdviceVoiceNo = 0;
    NowGetScore = 0;

    SetVMS = 1;
    vmsAccessWait = 0;
    CheckDrive();
    CopyBackupBuffer();
    InitOne_TaxiBackup(&TotalRecords);
    SetTotalRecords();
    SaveBlocksNum[0] = '2';
    SaveBlocksNum[1] = '3';
    SaveBlocksNum[2] = 0;
    SecretFunc(0);
    menuInterfaceFilter(0);

    sprZ = 1.0f;
    sprMovingX = sprMovingX2 = 640;
    SetScreen(SCREEN_INIT);
    SetWindow(WINDOW_NONE);
    PS2_KickStartMenuFunc();
}

/*
================
Menu

Called in each frame while MainMode is 3. A window can be open over a page of the menu
================
*/
void Menu(void)
{
    void (*func)();

    menuInterfaceFilter(1);
    if (SubMode) {
        PutTitleLogoBack();
    }
    func = MenuEventTable[SubMode];
    if (!func) {
        SubMode = 0;
    } else {
        (*func)();
    }
    ExecScreen();
    ExecWindow();
    if (WindowOn == 1) {
        DO_NOT_LCDAccess();
    } else {
        LCDAccessOK();
    }
}
