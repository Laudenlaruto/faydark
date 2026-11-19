// The debug menus (unit main/debugRecall).
#ifndef DEBUGRECALL_H
#define DEBUGRECALL_H

// One line of a debug menu (16 bytes); a menu ends with a line without name.
struct Menu {
    char *name;                 // 0x00
    int color;                  // 0x04: text colour index
    char pad08[8];
};

int MC_NameToAct(char *name);
void colorLevelNames(Menu *menu);

extern Menu mainMenu[];
extern Menu superMainMenu[];
extern Menu raceMainMenu[];
extern Menu *menu_004842D4;             // the menu being shown
extern int menuNm_004842D0;             // its selected line
extern char menuPlayerNm;               // the player who opened it
extern char useRaceMenu;                // the level is the race level
extern char waitNetExitCount;
extern char hudNetWaiting;
extern int coreLoading;
extern char recallOn;
extern char cutMode;
int MC_Busy(void);
void menuSetPos(Menu *menu, int line);
void coreInterfaceFlare(int a);
void gameMaybeSaveConfig(int a, int b);
int gameIsPaused(void);
int jumpGateJumping(void);
int DLG_Active(void);
void debugCheckForPauseMenuStart(void);

#endif
