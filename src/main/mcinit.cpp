// MC_Init (unit main/convertPointersToIndicies): sets up the memory card layer: the state variables, the save slot footprints
// (the largest level of any act), the save icon header and the two card tasks, then probes the card in port 0.
struct ActLevel {
    char *name;
    int size;
};
struct Str9 {
    char b[9];
};

extern int actLevelCount[];
extern ActLevel *allActs[];
extern int actCount;
extern int curAct;
extern int disableMC;
extern int flareAlpha_00486CB0;
extern int flareDelta_00486CB4;
extern char frontEndWasRunning;
extern int asyncMode;
extern int oldAsyncMode;
extern int configState;
extern int lastCardPort;
extern int lastCardSlot;
extern signed char pauseStackPos;
extern char keepPlayerPositions;
extern char MC_SavingOrLoading;
extern int browserState;
extern char MC_LastModeSuccessful;
extern int saveCheckPointCount;
extern char killPlayer;
extern char MC_KickProtect;
extern int MC_CheckPointAge;
extern char markFileName[];
extern char configFileName[];
extern char D_00485AB0[];
extern char D_00474BE8[];
extern char D_00474BF8[];
extern char D_00474C08[];
extern Str9 D_00474C20;
extern char D_00474C30[];
extern char D_00474C50[];
extern char D_00474C70[];
extern float D_00482034, D_00482038, D_0048203C, D_00482040, D_00482044, D_00482048;
extern int _3map$autoMapBitsSize;
extern int slotFootPrint;
extern int bareSlotFootPrint;
extern int slotClusters;
extern int totalClusters;
extern int totalFootPrint;
extern char iconHeader[];
extern char MC_Debug;
extern int MCA_Port;
extern int MCA_Slot;
extern int MCA_LastDirCount;
extern int errorCondition;
extern char MCA_Present[];
extern char MCA_Formatted[];

extern "C" int sceMcInit(void);
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" void *memset(void *, int, unsigned int);
void MCA_Init(void);
int MCA_Sync(int *p);
int MCA_Cmd(int a, int b, int c, int d);
void gameSetDefaultGameConfig(int which);
void MC_NewGame(int a);
int AsciiString2Sjis(unsigned char *s, unsigned short *d);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void mcHeartBeatRun(void);
void mcHeartBeat(void);

#ifdef NONMATCHING
// NONMATCHING draft, 158/251 aligned (0x3e4 vs 0x3ec): retail takes the act loop counter/base in s8/s5 (we use s6/s1) and hoists the string pointer, schedules the icon header stores differently, and keeps the 0x1A byte at +6 live across the Sjis call; the icon header is poked by byte offset (unit-private layout), the footprint scan
// rounds each level's size up to 0x80 after adding the map bits and keeps the longest name in a stack buffer.
void MC_Init(int disable)
{
    char name[0x100];
    int i, j, maxSize;

    MCA_Init();
    disableMC = disable;
    gameSetDefaultGameConfig(-1);
    if (disableMC == 0 && sceMcInit() != 0) {
        disableMC = 1;
        return;
    }
    flareAlpha_00486CB0 = 0x80;
    frontEndWasRunning = -1;
    maxSize = 0;
    i = 0;
    curAct = -1;
    asyncMode = -1;
    oldAsyncMode = -1;
    configState = -1;
    lastCardPort = -1;
    lastCardSlot = -1;
    pauseStackPos = 0;
    keepPlayerPositions = 0;
    MC_SavingOrLoading = 0;
    browserState = 0;
    MC_LastModeSuccessful = 0;
    saveCheckPointCount = 0;
    flareDelta_00486CB4 = 0;
    killPlayer = 0;
    MC_KickProtect = 0;
    MC_CheckPointAge = 0;
    MC_NewGame(1);
    sprintf(markFileName, D_00485AB0, D_00474BE8);
    sprintf(configFileName, D_00474BF8, D_00474BE8);
    slotFootPrint = 0;
    int base = slotFootPrint;
    for (; i < actCount; i++) {
        int sum = 0;
        for (j = 0; j < actLevelCount[i]; j++) {
            ActLevel *a = &allActs[i][j];
            a->size = (a->size + _3map$autoMapBitsSize + 0x3E8) & ~0x7F;
            if (maxSize < a->size) {
                maxSize = a->size;
                strcpy(name, a->name);
            }
            sum += allActs[i][j].size;
        }
        slotFootPrint = (slotFootPrint < sum) ? sum : slotFootPrint;
    }
    totalClusters = 0x351;
    bareSlotFootPrint = base + 0x288;
    slotClusters = 0x2CB;
    totalFootPrint = 0xB6F5C;
    slotFootPrint = 0xB29C8;
    memset(iconHeader, 0, 0x3C4);
    iconHeader[3] = 0x44;
    iconHeader[0] = 0x50;
    *(float *)(iconHeader + 0x84) = D_00482034;
    *(float *)(iconHeader + 0x88) = D_00482038;
    *(float *)(iconHeader + 0x50) = D_0048203C;
    *(float *)(iconHeader + 0x54) = 0.5f;
    *(float *)(iconHeader + 0x58) = -0.5f;
    *(float *)(iconHeader + 0xB0) = D_00482040;
    *(float *)(iconHeader + 0xB4) = D_00482044;
    *(float *)(iconHeader + 0xB8) = D_00482048;
    *(float *)(iconHeader + 0xBC) = 1.0f;
    *(float *)(iconHeader + 0x80) = 1.0f;
    *(float *)(iconHeader + 0x8C) = 1.0f;
    *(float *)(iconHeader + 0x5C) = 1.0f;
    iconHeader[1] = 0x53;
    iconHeader[2] = 0x32;
    *(short *)(iconHeader + 6) = AsciiString2Sjis((unsigned char *)D_00474C08, (unsigned short *)(iconHeader + 0xC0));
    *(Str9 *)(iconHeader + 0x104) = D_00474C20;
    *(Str9 *)(iconHeader + 0x144) = D_00474C20;
    *(Str9 *)(iconHeader + 0x184) = D_00474C20;
    engineAddTask(mcHeartBeatRun, 0x14, D_00474C30, 0);
    engineAddTask(mcHeartBeat, 0x14, D_00474C50, 1);
    MC_Debug = 0;
    MCA_Port = 0;
    MCA_Slot = 0;
    MCA_Cmd(8, 0, 0, 0);
    MCA_Sync(&errorCondition);
    if (MCA_Present && MCA_Formatted) {
        MCA_Cmd(6, (int)D_00474C70, 0, 0);
        MCA_Sync(&errorCondition);
        if (MCA_LastDirCount != 0)
            MC_Debug = 1;
    }
    MCA_Slot = -1;
    MCA_Port = -1;
}
#endif
