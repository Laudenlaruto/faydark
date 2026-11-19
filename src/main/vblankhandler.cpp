// Unit main/vblankHandler: the engine's frame loop support (vertical blank, display lists, task list, IOP reboot).
#include "resource.h"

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
int engineSyncVBlank(void)
{
    int count = vblankCount;
    while (vblankCount == count)
        WaitSema(vblankSemaphore2);
    return vblankField;
}
#endif

// A task of the engine's frame loop (0x10 bytes); the list is kept sorted by priority.
struct EngineTask {
    void (*func)(void);         // 0x00
    int priority;               // 0x04
    char *name;                 // 0x08
    int flags;                  // 0x0C: the kinds of run it takes no part in
};

extern EngineTask taskList[];
extern int nmTasks;
extern int currentTask;                 // the task being run: removing or adding a task before it keeps it in place
void enginePrintTasks(void);
extern "C" int strcmp(const char *a, const char *b);

// Adds a task by priority (lowest first); a task already in the list is left alone.
void engineAddTask(void (*func)(void), int priority, char *name, int flags)
{
    for (int i = 0; i < nmTasks; i++) {
        if (taskList[i].func == func)
            return;
    }
    int pos;
    for (pos = nmTasks; pos > 0 && priority < taskList[pos - 1].priority; pos--)
        taskList[pos] = taskList[pos - 1];
    taskList[pos].func = func;
    taskList[pos].priority = priority;
    taskList[pos].name = name;
    taskList[pos].flags = flags;
    if (!(currentTask < pos))
        currentTask++;
    nmTasks++;
    enginePrintTasks();
}

int engineTaskActive(char *name)
{
    for (int i = 0; i < nmTasks; i++) {
        if (!strcmp(taskList[i].name, name))
            return 1;
    }
    return 0;
}

void engineRemoveTask(void (*func)(void))
{
    int i;
    for (i = 0; i < nmTasks; i++) {
        if (taskList[i].func == func)
            break;
    }
    if (i == nmTasks)
        return;
    if (!(currentTask < i))
        currentTask--;
    for (; i < nmTasks - 1; i++)
        taskList[i] = taskList[i + 1];
    nmTasks--;
    enginePrintTasks();
}

#ifdef NONMATCHING
// 43/47 aligned, same size: only the temporary of the `flags & mask` test (v1, with a likely branch) and the address register
// (v1) differ. A 2-minute permuter run found nothing.
// Runs the tasks that take part in this kind of run (`mask` lists the flags that exclude one). `which` picks the tasks whose
// position + 1 shares a bit with it, -1 for all of them.
void engineRunTasks(int mask, int which)
{
    for (currentTask = 0; currentTask < nmTasks; currentTask++) {
        if (taskList[currentTask].flags & mask)
            continue;
        if (which == -1 || ((currentTask + 1) & which))
            taskList[currentTask].func();
    }
}
#endif

extern const char D_00463FD0[];         // "cdrom0:\\bg\\0mod\\%s;1"
extern const char D_00463FE8[];         // "load iop module '%s'\n"
extern const char D_00464328[];         // "stack error!  %s:%d\n"

// The disc path of an IOP module (upper case after the device name), in a buffer of its own.
char *engineGetIOPModuleName(char *name)
{
    static char buffer[0x50];
    sprintf(buffer, D_00463FD0, name);
    for (char *p = buffer + 7; *p; p++)
        *p = toupper(*p);
    scePrintf(D_00463FE8, buffer);
    return buffer;
}

extern unsigned char D_1FC0000[];       // the stack area (0x1FC0000), filled with 0xA5 at start

// Checks that the first 0x1400 bytes of the stack area still hold the 0xA5 fill; crashes on purpose when they don't.
void _engineCheckStack(const char *file, int line)
{
    unsigned char *stack = D_1FC0000;
    for (int i = 0; i < 0x1400; i++) {
        if (stack[i] != 0xA5) {
            scePrintf(D_00464328, file, line);
            *(int *)0 = 0;
        }
    }
}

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
