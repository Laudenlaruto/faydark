// Sound / memory card / pause helpers (8-20 instructions).
extern "C" void *memset(void *p, int c, unsigned int n);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int sceMcSync(int mode, int *cmd, int *result);

struct SoundSlot {
    char pad000[0xC];
    signed char lockLevel;      // 0xC
    char pad00D[3];
};

struct SeqEntry {
    char pad000[0x3B];
    char unpausable;            // 0x3B
    char pad03C[0x44 - 0x3C];
    float atten0;               // 0x44
    float atten1;               // 0x48
};

extern int nmSounds;
extern SoundSlot soundList[];
extern SeqEntry sequence[];
extern float musicDuckAmount;
extern float soundMusicVolume;
extern char vatname[] asm("vatname.844");
extern char engineCurrentLevelName[];
extern const char D_004859A0[];     // "%s.vat"-style format
extern char MC_KickProtect;
extern int ranConfig;
extern int ranBrowser;
extern int MCA_FileOpen;
extern int errorCondition;
extern int checkResults;
extern char playerSelectInfo[];
extern int curPlayer;
extern int namePos;
extern char netNetworkMode;
extern char pauseStack[5];
extern char pauseStackPos;
extern int gamePause;
extern int frontEndRunning;
extern char particlesPaused;

int soundGetStreamPlayStatus(int stream);
void soundSetStreamVolume(int stream, float vol);
void newMode(int mode, int keep);
int MCA_Busy();
void resetWithClose();
void MCA_Reset();
int MCA_Cmd(int a, int b, int c, int d);
int MCA_Process(int *p);
int commandQueueEmpty();

void soundUpdateMusicVolume()
{
    if (soundGetStreamPlayStatus(0) & 0x20)
        soundSetStreamVolume(0, musicDuckAmount * soundMusicVolume * 0.46875f);
}

void soundLock(int level)
{
    for (int i = 0; i < nmSounds; i++) {
        SoundSlot *s = &soundList[i];
        if (s->lockLevel < level)
            s->lockLevel = level;
    }
}

char *soundGetDialogFilename()
{
    sprintf(vatname, D_004859A0, engineCurrentLevelName);
    return vatname;
}

void soundMakeSequenceUnpausable(int id)
{
    if (id != -1 && (id & 0x8000)) {
        id &= 0xFF;
        sequence[id].unpausable = 1;
    }
}

struct SeqAtten {
    int f0;
    float a;                    // +4
    float b;                    // +8
};

#ifdef NONMATCHING
// retail keeps `sequence + (id * 76 + 0x40)` as a separate add and stores at +4/+8; GCC folds 0x40 into the
// symbol offset (lui/addiu), and the store order differs
void soundSetSequenceAttenuation(int id, float a, float b)
{
    if (id != -1) {
        id &= 0xFF;
        int off = id * 76 + 0x40;
        SeqAtten *s = (SeqAtten *)((char *)sequence + off);
        s->a = a;
        s->b = b;
    }
}
#endif

void MC_Kick()
{
    if (!MC_KickProtect) {
        ranConfig = 0;
        ranBrowser = 0;
        newMode(-1, 0);
        if (MCA_Busy())
            resetWithClose();
    }
}

int MCA_Sync(int *p);

void resetWithClose()
{
    MCA_Reset();
    if (MCA_FileOpen) {
        MCA_Cmd(1, 0, 0, 0);
        MCA_Sync(&errorCondition);
    }
}

int MCA_Busy()
{
    if (checkResults == 1)
        return 1;
    if (sceMcSync(1, 0, 0) == 0)
        return 1;
    return commandQueueEmpty() == 0;
}

int MCA_Sync(int *p)
{
    int r;
    do {
        r = MCA_Process(p);
        if (*p)
            return 1;
    } while (r != 0);
    return 0;
}

void resetName()
{
    namePos = 0;
    memset(playerSelectInfo + curPlayer * 41, 0, 0x20);
}

void pushPause()
{
    if (!netNetworkMode) {
        pauseStack[pauseStackPos] = gamePause;
        pauseStackPos++;
        if (!frontEndRunning) {
            particlesPaused = 1;
            gamePause = 1;
        }
    }
}
