// Unit main/vblankHandler: the engine's frame loop support (vertical blank, display lists, task list, IOP reboot).
//
// Not decompiled, with the reason: vblankHandler (`ei` and `sync` in the interrupt handler), engineRestore and
// engineLoadEnvTex (`sync` between the register write and the DMA), initVIF (`ctc2` to a VU0 control register), engineReboot
// (retail ends in five `nop`s and a branch to itself), the packet builders makeSamplePacket, initSupersample,
// frameStartPacket, doSuperSample, and engineInit/engineFrameEnd (large hardware setup over the `draw` block; see the
// engineFrameStart draft). initSif stays deferred (2676 bytes).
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

extern const char D_00464340[];         // "\n**** memory report\n"
extern const char D_00464358[];         // "%dk program (%dk text,%dk stack)\n"
extern const char D_00464380[];         // "**** total %dk\n"
extern const char D_00464390[];         // "**** %dk left\n"
extern const char D_004643A0[];         // "**** %dk sound ram left\n\n"
extern const char D_004643C0[];         // "**** iop biggest free block=%dk\n"
extern char _start[];                   // the program's first byte
extern char D_8EC91C[];                 // the end of its data
extern char loadVU0Program[];           // the end of the text
void lumpMemoryReport(void);
void memListNonLumpAllocations(void);
int memTotalAllocations(void);
int soundGetFreeRam(void);
extern "C" unsigned int sceSifQueryMaxFreeMemSize(void);

#ifdef NONMATCHING
// 61/62 aligned, same size: retail does the text size's `subu` after the program size's `addu` (ours before it); a 2-minute
// permuter run and the program/text order found nothing.
// Prints how the 32 MB are used (program, lumps, other allocations, sound and IOP memory); returns the main memory left.
int engineMemReport(void)
{
    scePrintf(D_00464340);
    int program = D_8EC91C - _start + 0x55C00;
    int text = loadVU0Program - _start;
    scePrintf(D_00464358, program >> 10, text >> 10, 0x157);
    lumpMemoryReport();
    memListNonLumpAllocations();
    int allocated = memTotalAllocations();
    scePrintf(D_00464380, (program + allocated) >> 10);
    int left = 0x1F00000 - allocated - program;
    scePrintf(D_00464390, left >> 10);
    scePrintf(D_004643A0, soundGetFreeRam() >> 10);
    scePrintf(D_004643C0, sceSifQueryMaxFreeMemSize() >> 10);
    return left;
}
#endif

extern volatile int draw[];             // the draw state: [0] a frame is being drawn, [1] full frame mode, [2] field, [3] started,
                                        // [4] and [5] the previous frame's mode and field (0 when none was drawn)
extern int fullFrameMode;
extern int drawFrameNm;
extern unsigned long long *gstart;      // start and fill pointer of the frame's display list
extern unsigned long long *glistp;
extern char packetBuffer[];             // two display lists of 0x445C0 bytes, drawn alternately
void lightVU0StoppedProcessing(void);
void frameStartPacket(unsigned int a, bool b, int field);
void drawStart(void);

#ifdef NONMATCHING
// Draft. Starts a frame: the VU0 is told to stop, the frame's packet is built, and the display list of this frame (one of two
// buffers) is made current; the field to draw is the vblank's unless the full frame mode is on.
void engineFrameStart(unsigned int a, bool b)
{
    lightVU0StoppedProcessing();
    frameStartPacket(a, b, draw[2]);
    FlushCache(0);
    drawStart();
    draw[3] = 1;
    if (draw[0]) {
        draw[5] = draw[2];
        draw[4] = draw[1];
    } else {
        draw[5] = 0;
        draw[4] = 0;
    }
    int field = 0;
    draw[0] = 0;
    gstart = glistp = (unsigned long long *)((unsigned)(packetBuffer + (drawFrameNm & 1) * 0x445C0) | 0x30000000);
    draw[0] = 1;
    if (!fullFrameMode)
        field = (char)vblankField;
    draw[2] = field;
    draw[1] = fullFrameMode;
}
#endif

void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h);

// The same with an 8-bit format string.
void usprintf(unsigned short *dst, char *fmt, float a, float b, float c, float d, float e, float f, float g, float h)
{
    unsigned short wide[0x100];
    unsigned short *w = wide;
    char *p = fmt;
    while (*p)
        *w++ = (unsigned char)*p++;
    *w = 0;
    usprintf(dst, wide, a, b, c, d, e, f, g, h);
}

#ifdef NONMATCHING
// 14/46 aligned, 0xac vs retail's 0xb0: retail zero-fills each channel's result register up front and overwrites it with movz
// (`slti` against 0, then against 256, 255 held in one register for the three channels); ours turns both clamps into movn
// on the value itself. Spellings tried: ternaries, if-assignments, an inline taking lo/hi as variables.
inline int clampByte(int value)
{
    int least = value < 0 ? 0 : value;
    return least < 256 ? least : 255;
}

// Scales the red, green and blue bytes of a packed colour by f, clamping each to 0..255; the alpha byte stays.
unsigned int colorScale(unsigned int color, float f)
{
    int r = clampByte((int)((float)(int)(color & 0xFF) * f));
    int g = clampByte((int)((float)(int)((color >> 8) & 0xFF) * f));
    int b = clampByte((int)((float)(int)((color >> 16) & 0xFF) * f));
    return (color >> 24 << 24) | (b << 16) | (g << 8) | r;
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
