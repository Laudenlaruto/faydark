// Unit main/vblankHandler: the engine's frame loop support (vertical blank, display lists, task list, IOP reboot).

extern "C" int scePadEnd(void);
extern "C" int WaitSema(int sema);

void UnpreparePowerOff(void);
void soundSleep(void);
void soundRestore(bool restart);
void initSif(void);
void padInit(void);
void cdInit(void);

extern int vblankCount;                 // counts the vertical blanks (written by the vblank handler)
extern int vblankSemaphore2;            // signalled by the vblank handler
extern unsigned char vblankField;       // the field the last blank ended
extern int trippleBufferMode;
extern char nextFrameDrop;
extern int lastFrameVBlankCount_00486A38;

#ifdef NONMATCHING
// FAKEMATCH: matches (18/18) only with `volatile` on vblankCount and vblankField (retail reads the count twice and loads the
// field with lbu + sign extension). Both are written by the vblank handler, so they are volatile for real; they need an entry
// in config/volatile_globals.txt (a file this run may not edit) before the declaration can say so.
// Waits for the next vertical blank. Returns the field it belongs to.
char engineSyncVBlank(void)
{
    int count = vblankCount;
    while (vblankCount == count)
        WaitSema(vblankSemaphore2);
    return vblankField;
}
#endif

// Restarts the IOP side after a module reload: the pad, the power-off hook, the sound and the disc get initialised again.
void engineRebootIOP(void)
{
    scePadEnd();
    UnpreparePowerOff();
    soundSleep();
    initSif();
    soundRestore(false);
    padInit();
    cdInit();
}

// How many vertical blanks the AI steps of a frame cover: the frames the last frame took (plus a frame being dropped when
// triple buffering), between 1 and 2.
inline int atLeast(int value, int limit) { return value < limit ? limit : value; }
inline int atMost(int value, int limit) { return limit < value ? limit : value; }

inline int clampSteps(int steps) { return atMost(atLeast(steps, 1), 2); }

int engineGetAIStepCount(void)
{
    if (!trippleBufferMode)
        return clampSteps(lastFrameVBlankCount_00486A38);
    return clampSteps(nextFrameDrop + 1);
}
