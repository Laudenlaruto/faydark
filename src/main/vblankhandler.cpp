// Unit main/vblankHandler: the engine's frame loop support (vertical blank, display lists, task list, IOP reboot).
//
// The NONMATCHING drafts, with the reason: vblankHandler (`ei` and `sync` in the interrupt handler), engineRestore and
// engineLoadEnvTex (`sync` between the register write and the DMA), initVIF (`ctc2` to a VU0 control register), engineInit
// (`mfc0`, the same `sync`), the packet builders makeSamplePacket, initSupersample,
// frameStartPacket, doSuperSample, and engineFrameEnd (large hardware setup over the `draw` block; see the
// engineFrameStart draft), and initSif (needs -finline-functions for the file).
#include "resource.h"
#include "texture.h"

extern "C" int scePadEnd(void);
extern "C" int WaitSema(int sema);

void UnpreparePowerOff(void);
void soundSleep(void);
void soundRestore(bool restart);
void initSif(void);
void padInit(void);
void cdInit(void);

extern volatile int vblankCount;        // counts the vertical blanks (written by the vblank handler)
extern int vblankSemaphore2;            // signalled by the vblank handler
extern volatile unsigned char vblankField; // the field the last blank ended
extern int trippleBufferMode;
extern char nextFrameDrop;
extern int lastFrameVBlankCount_00486A38;

// Waits for the next vertical blank. Returns the field it belongs to.
int engineSyncVBlank(void)
{
    int count = vblankCount;
    while (vblankCount == count)
        WaitSema(vblankSemaphore2);
    return (signed char)vblankField;
}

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

// Runs the tasks that take part in this kind of run (`mask` lists the flags that exclude one). `which` picks the tasks whose
// flags share a bit with it, -1 for all of them.
void engineRunTasks(int mask, int which)
{
    for (currentTask = 0; currentTask < nmTasks; currentTask++) {
        if (!(taskList[currentTask].flags & mask) && (which == -1 || (taskList[currentTask].flags & which)))
            taskList[currentTask].func();
    }
}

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

extern char D_00464030[];         // "sio2man.irx"
extern char D_00464040[];         // "mtapman.irx"
extern char D_00464050[];         // "mcman.irx"
extern char D_00464060[];         // "mcserv.irx"
extern char D_00464070[];         // "padman.irx"
extern char D_00464080[];         // "cdvdstm.irx"
extern char D_00464090[];         // "libsd.irx"
extern char D_004640A0[];         // "sdrdrv.irx"
extern char D_004640B0[];         // "hello.irx"
extern char D_004640C0[];         // "usbd.irx"
extern char D_00464100[];         // "lgkbm.irx"
extern char D_00464110[];         // "lgaud.irx"
extern char D_00464120[];         // "dev9.irx"
extern char D_00464130[];         // "netcnf.irx"
extern char D_004641A0[];         // "inet.irx"
extern char D_004641B0[];         // "inetctl.irx"
extern char D_004641D8[];         // "msifrpc.irx"
extern char D_004641E8[];         // "libnet.irx"
extern char D_004641F8[];         // "eznetctl.irx"
extern char D_00464208[];         // "eznetcnf.irx"
extern const char D_00464000[];         // "cdrom0:\\BG\\0MOD\\DNAS280.IMG;1"
extern const char D_00464020[];         // "maxstream=%d"
extern const char D_004640D0[];         // "hub=1\0dev=11\0ed=32\0gtd=64\0itd=64\0ioreq=128"
extern const char D_00464140[];         // "icon=cdrom0:\\CONF\\NETICON\\JAPANESE\\SYS_NET.ICO\0iconsys=...\\ICON.SYS"
extern const char D_004641C0[];         // "-no_auto\0-no_decode"
extern const char D_00464218[];         // "Can't load iop modules!\n"
extern "C" void sceSifInitRpc(int mode);
extern "C" int sceSifRebootIop(const char *image);
extern "C" int sceSifSyncIop(void);
extern "C" void sceSifLoadFileReset(void);
extern "C" int sceSifLoadModule(const char *path, int args, const char *argp);
extern "C" void sceSifInitIopHeap(void);
extern "C" void sceFsReset(void);
extern "C" void exit(int code);
extern "C" int sceCdInit(int mode);
extern "C" int sceCdMmode(int media);
void PreparePowerOff(void);
void textSystemInit(void);
void commSystemInit(void);

#ifdef NONMATCHING
// Exact (669/669) with -finline-functions: retail inlines engineGetIOPModuleName here, and this file's flags don't.
// Reboots the IOP with the disc's image and loads the modules the game needs; gives up when one can't be loaded.
void initSif(void)
{
    char maxStreams[0x20];

    sceSifInitRpc(0);
    sceCdInit(0);
    while (!sceSifRebootIop(D_00464000))
        ;
    while (!sceSifSyncIop())
        ;
    sceSifInitRpc(0);
    sceSifLoadFileReset();
    sceFsReset();
    sceCdInit(0);
    sceCdMmode(2);
    sprintf(maxStreams, D_00464020, 0x500);
    if (sceSifLoadModule(engineGetIOPModuleName(D_00464030), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464040), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464050), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464060), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464070), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464080), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464090), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004640A0), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004640B0), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004640C0), 0x2B, D_004640D0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464100), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464110), strlen(maxStreams) + 1, maxStreams) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464120), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464130), 0x5E, D_00464140) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004641A0), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004641B0), 0x14, D_004641C0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004641D8), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004641E8), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_004641F8), 0, 0) < 0 ||
        sceSifLoadModule(engineGetIOPModuleName(D_00464208), 0, 0) < 0) {
        scePrintf(D_00464218);
        exit(0);
    }
    PreparePowerOff();
    textSystemInit();
    commSystemInit();
    sceSifInitIopHeap();
}
#endif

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
int lumpMemoryReport(void);
void memListNonLumpAllocations(void);
int memTotalAllocations(void);
int soundGetFreeRam(void);
extern "C" unsigned int sceSifQueryMaxFreeMemSize(void);

// Prints how the 32 MB are used (program, lumps, other allocations, sound and IOP memory); returns the main memory left.
int engineMemReport(void)
{
    scePrintf(D_00464340);
    int program = D_8EC91C - _start + 0x55C00;
    scePrintf(D_00464358, program >> 10, (loadVU0Program - _start) >> 10, 0x157);
    lumpMemoryReport();
    memListNonLumpAllocations();
    int allocated = memTotalAllocations();
    scePrintf(D_00464380, (program + allocated) >> 10);
    int left = (0x1F00000 - allocated) - program;
    scePrintf(D_00464390, left >> 10);
    scePrintf(D_004643A0, soundGetFreeRam() >> 10);
    scePrintf(D_004643C0, sceSifQueryMaxFreeMemSize() >> 10);
    return left;
}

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
// Draft, 50/63 aligned, right size: the field test is a branch like retail's; what remains is that
// retail writes draw[2] through one copy of the draw pointer (s1) and draw[1] through another (a3).
// Starts a frame: the VU0 is told to stop, the frame's packet is built, and the display list of this frame (one of two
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

extern const char D_00484480[];         // "%d"
extern const char D_00484488[];         // "%s"
extern const char D_00484490[];         // "%.2f"

#ifdef NONMATCHING
// Draft. A printf for UTF-16 strings whose arguments are all floats: %d takes the float as an integer, %c as a character, %s
// as the address of an 8-bit string and %u as the address of a 16-bit one, %f prints it with two decimals; %% is a percent.
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f, float g, float h)
{
    float args[8] = { a, b, c, d, e, f, g, h };
    float *arg = args;
    char number[0x50];
    char text[0x100];
    char real[0x50];
    char *p;
    do {
        if (*fmt == '%') {
            if (fmt[1] == '%')
                *dst++ = '%';
            if (fmt[1] == 'd') {
                sprintf(number, D_00484480, (int)*arg++);
                p = number;
                while (*p)
                    *dst++ = *p++;
            }
            if (fmt[1] == 'c')
                *dst++ = (int)*arg++;
            if (fmt[1] == 's') {
                sprintf(text, D_00484488, (int)*arg++);
                p = text;
                while (*p)
                    *dst++ = *p++;
            }
            if (fmt[1] == 'u') {
                unsigned short *s = (unsigned short *)(int)*arg++;
                while (*s)
                    *dst++ = *s++;
            }
            if (fmt[1] == 'f') {
                sprintf(real, D_00484490, (double)*arg++);
                p = real;
                while (*p)
                    *dst++ = *p++;
            }
            fmt += 2;
        } else {
            *dst++ = *fmt++;
        }
    } while (*fmt);
    *dst = 0;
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
// on the value itself. Spellings tried: ternaries, if-assignments, an inline taking lo/hi as variables, results declared
// `= 0` up front with `if (v >= 0) r = v;` and the channels evaluated in retail's order g, b, r (GCC still merges the result
// with the value: 12/44, 0xa4 bytes).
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

extern int engineDisplayDisable;
extern char powerOffMode;
extern char coreLoadingScreenRunning;
extern int vblankSemaphore;
extern const char D_00464268[];         // "engine.cc"
extern "C" int PollSema(int sema);
extern "C" int DIntr(void);
extern "C" int EIntr(int state);
extern "C" int sceGsSyncPath(int mode, int timeout);
void drawWaitFinished(void);
void texturePackDown(void);
void engineSetVideoMode(bool full);
void doSuperSample(int field, int full, bool b);

// The frame's bookkeeping in the draw block: two entries from 0x18 on, 0x10 bytes each: [0] drawn, [1] full-frame mode,
// [2] field, [3] the frame number.
#define DRAW_ENTRY(n, field) draw[6 + 4 * (n) + (field)]

#ifdef NONMATCHING
// Draft. Ends a frame: waits for the GS, counts the frame, switches the video mode between half and full frame when the frame
// time stays short or long, publishes this frame's entry for the vblank handler and hands the finished frame to doSuperSample
// (with the power off, waits on the vblank forever).
void engineFrameEnd(bool b)
{
    static int switchToHalfCounter;
    static int switchTo30Counter;
    if (!coreLoadingScreenRunning) {
        // retail has _engineCheckStack(__FILE__, __LINE__) expanded here
        unsigned char *stack = D_1FC0000;
        for (int i = 0; i < 0x1400; i++) {
            if (stack[i] != 0xA5) {
                scePrintf(D_00464328, D_00464268, 0x4DD);
                *(int *)0 = 0;
            }
        }
    }
    drawWaitFinished();
    sceGsSyncPath(0, 0);
    drawFrameNm++;
    texturePackDown();
    int timer;
    if (fullFrameMode && (timer = *(volatile int *)0x10000000) < 0x2627) {
        switchToHalfCounter += 0x2626 - timer;
        if (switchToHalfCounter >= 0x7273)
            engineSetVideoMode(false);
    } else {
        switchToHalfCounter = 0;
    }
    if (DRAW_ENTRY(draw[15], 1))
        WaitSema(vblankSemaphore);
    while (PollSema(vblankSemaphore) == vblankSemaphore)
        ;
    DIntr();
    int slot = 0;
    int waited;
    if (draw[4] || DRAW_ENTRY(0, 1)) {
        waited = 1;
    } else {
        slot = draw[13] < draw[9];
        waited = DRAW_ENTRY(slot, 3) == draw[14];
    }
    DRAW_ENTRY(slot, 0) = 1;
    DRAW_ENTRY(slot, 1) = draw[4];
    DRAW_ENTRY(slot, 2) = draw[5];
    DRAW_ENTRY(slot, 3) = drawFrameNm;
    if (DRAW_ENTRY(slot, 1))
        DRAW_ENTRY(slot ? 0 : 1, 3) = 0;
    draw[3] = 0;
    int full = draw[4];
    EIntr(0);
    if (waited) {
        WaitSema(vblankSemaphore);
        switchTo30Counter = 0;
    } else if (switchTo30Counter++ >= 0x1F) {
        engineSetVideoMode(true);
        switchTo30Counter = 0;
    }
    if (engineDisplayDisable > 0)
        engineDisplayDisable--;
    int ticks = *(volatile int *)0x10000000;
    *(volatile int *)0x10000000 = 0;
    lastFrameVBlankCount_00486A38 = (unsigned)(ticks + 0x1314) / 0x2626;
    doSuperSample(slot, full, b);
    if (powerOffMode) {
        engineDisplayDisable = 0x3E8;
        for (;;)
            engineSyncVBlank();
    }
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

extern int vblankHID;                   // the handler id of the vertical blank interrupt
extern const char D_004643E8[];         // "cdrom0:\\SLUS_205.65;1"
extern "C" int DisableIntc(int cause);
extern "C" int RemoveIntcHandler(int cause, int id);
extern "C" void sceSifExitCmd(void);
extern "C" int LoadExecPS2(const char *file, int argc, char **argv);
void soundQuiet(void);
void netFree(bool downInterface);
void drawRemoveInterrupts(void);
void texTerminateThread(void);

// Shuts the engine down and starts the game's executable again from the disc; never returns (the nops before the final
// jump-to-self are the alignment of that empty loop).
void engineReboot(void)
{
    soundQuiet();
    netFree(true);
    DisableIntc(2);
    RemoveIntcHandler(2, vblankHID);
    drawRemoveInterrupts();
    texTerminateThread();
    scePadEnd();
    UnpreparePowerOff();
    sceSifExitCmd();
    LoadExecPS2(D_004643E8, 0, 0);
    for (;;) {
    }
}

extern "C" int sceDmaSend(int channel, void *packet);
extern int dmaGif_00486A3C;
extern char frameStatePacket[];
extern int engineDrawBufferStartAddress;
extern int engineYOffset;
extern int engineScreenSlide;
extern int engineScissory1;
extern int engineScissory2;

// The GIF packet being built: write cursor, start, and the tag whose loop count is patched at the end.
struct GifPacket {
    unsigned long long *cur;
    unsigned long long *base;
    unsigned long long *tag;
};

static inline void gifAD(GifPacket &pk, unsigned long long reg, unsigned long long data)
{
    pk.cur[1] = reg;
    pk.cur[0] = data;
    pk.cur += 2;
}

#ifdef NONMATCHING
// Draft. Builds the GIF packet that opens a frame (frame buffer, scissor, offsets, optional clear sprites) and sends it.
void frameStartPacket(unsigned int a, bool noSlide, int field)
{
    GifPacket pk;
    pk.base = (unsigned long long *)((unsigned)frameStatePacket | 0x30000000);
    pk.cur = pk.base;
    pk.cur[1] = 0;
    pk.cur += 2;
    pk.tag = pk.cur;
    pk.cur[0] = (0x10000000ULL << 32) | 0x8000;
    pk.cur[1] = 0xE;
    pk.cur += 2;
    int fb = engineDrawBufferStartAddress >> 13;
    gifAD(pk, 0x4C, fb | 0x02140000);
    gifAD(pk, 0x4E, (fb + 0x8C) | 0x02000000);
    unsigned long long scissor = ((0x01BF0000ULL << 16 | 0x4FF) << 16);
    gifAD(pk, 0x40, scissor);
    gifAD(pk, 0x41, scissor);
    int yoff = field ? 0x7208 : 0x7200;
    unsigned long long xyoffset = ((unsigned long long)engineYOffset << 32) | 0x5800;
    gifAD(pk, 0x18, xyoffset);
    gifAD(pk, 0x19, xyoffset);
    if (noSlide)
        engineYOffset = yoff;
    else
        engineYOffset = yoff + engineScreenSlide * 16;
    gifAD(pk, 0x45, 1);
    gifAD(pk, 0x49, 0);
    gifAD(pk, 0x46, 1);
    gifAD(pk, 0x1A, 1);
    if (a) {
        gifAD(pk, 1, a);
        gifAD(pk, 0x47, 0x387F4);
        gifAD(pk, 0, 6);
        unsigned long long x = 0x5800, y = 0x5C00;
        for (int i = 0x4C0; i >= 0; i -= 0x40) {
            gifAD(pk, 5, x | 0x72000000);
            gifAD(pk, 5, y | ((unsigned long long)((engineScreenSlide + 0x8E0) * 16) << 16));
            x += 0x400;
            y += 0x400;
        }
    }
    if (!noSlide) {
        unsigned long long s = ((unsigned long long)engineScissory2 << 0x30) | ((unsigned long long)engineScissory1 << 0x20) | 0x04FF0000;
        gifAD(pk, 0x40, s);
        gifAD(pk, 0x41, s);
    }
    unsigned long long head = ((((char *)pk.cur - (char *)pk.base) >> 3) - 2 >> 1) | 0x10000000;
    *pk.tag |= (((char *)pk.cur - (char *)pk.tag) >> 3) - 2 >> 1;
    *pk.base = head;
    if (((head >> 0x1C) & 7) == 1) {
        *pk.base = (head & 0x8FFFFFFF) | 0x60000000;
    } else {
        pk.cur[0] = 0x60000000;
        pk.cur[1] = 0;
        pk.cur += 2;
        pk.base = 0;
    }
    sceDmaSend(dmaGif_00486A3C, frameStatePacket);
    sceGsSyncPath(0, 0);
}
#endif

extern int dispEnv[];
extern unsigned long long zwritesOn;
extern unsigned long long zwritesOff;
extern int engineEnvTexAddress;
extern "C" int FlushCache(int mode);
void makeSamplePacket(bool b);
extern unsigned long long copyScreen[]; // the packet that copies the screen back for the supersampling
extern unsigned long long *copyScreenFrame;
extern unsigned long long *copyScreenColor;
extern void *copyScreenAlpha;

// One pass of sprites over the 640x448 screen in 64x64 tiles: a texture coordinate pair and a vertex per corner. In full mode
// the vertical position runs at 16 per pixel, else at 8.
static inline void sampleSprites(GifPacket &pk, bool full, int xbase)
{
    for (int y = 0; y < 0x1C0; y += 0x40) {
        for (int x = 0; x < 0x280; x += 0x40) {
            unsigned long long uv0 = ((x * 16 + 0x10) | ((y * 16 + 0x10) << 16));
            unsigned long long uv1 = (((x + 0x40) * 16 + 0x10) | (((y + 0x40) * 16 + 0x10) << 16));
            if (full) {
                gifAD(pk, 3, uv0);
                gifAD(pk, 5, (xbase + x * 8) | ((y * 16 + 0x7900) << 16) | 0xA0000000ULL);
                gifAD(pk, 3, uv1);
                gifAD(pk, 5, (xbase + (x + 0x40) * 8) | (((y + 0x40) * 16 + 0x7900) << 16) | 0xA0000000ULL);
            } else {
                gifAD(pk, 3, uv0);
                gifAD(pk, 5, (xbase + x * 8) | ((y * 8 + 0x7900) << 16) | 0xA0000000ULL);
                gifAD(pk, 3, uv1);
                gifAD(pk, 5, (xbase + (x + 0x40) * 8) | (((y + 0x40) * 8 + 0x7900) << 16) | 0xA0000000ULL);
            }
        }
    }
}

#ifdef NONMATCHING
// Draft, 46/188 aligned (0x2d8 vs 0x2f0): the entries and values agree with retail, which reaches the entries 0x20-0x40 and 0xA0
// and 0xB0 of the packet through their own `lui/addiu` of packetBuffer + offset (and 0x50-0x80 through registers) where ours
// addresses everything off one base register; the scheduling follows from that.
// Builds the GIF packet that sets the GS up for the supersampling passes (frame buffer, scissor, texture of the previous
// frame, Z-write on/off values) and sends it, then builds the sample packets.
void initSupersample(void)
{
    GifPacket pk;
    unsigned long long *buf = (unsigned long long *)packetBuffer;
    pk.base = buf;
    pk.cur = buf;
    dispEnv[4] &= ~0x1FF;
    pk.cur[1] = 0;
    pk.cur += 2;
    pk.tag = pk.cur;
    pk.cur[1] = 0xE;
    pk.cur += 2;
    int fb = engineDrawBufferStartAddress >> 13;
    gifAD(pk, 0x4D, fb | 0x02140000);
    gifAD(pk, 0x4F, (fb + 0x8C) | 0x02000000);
    unsigned long long scissor = ((0x01BF0000ULL << 16 | 0x4FF) << 16);
    gifAD(pk, 0x40, scissor);
    gifAD(pk, 0x41, scissor);
    gifAD(pk, 0x19, (0x7200ULL << 32) | 0x5800);
    gifAD(pk, 0x43, 0x2A);
    gifAD(pk, 0x48, 0x50013);
    gifAD(pk, 7, (engineEnvTexAddress >> 8) | 0x1C008000 | (0x8000ULL << 46) | (0xE000ULL << 17));
    gifAD(pk, 0x15, 0x61);
    gifAD(pk, 9, 0);
    zwritesOff = ((fb + 0x8C) | 0x02000000) | (0x8000ULL << 17);
    zwritesOn = (fb + 0x8C) | 0x02000000;
    pk.tag[0] = ((0x10000000ULL << 32) | 0x8000) | ((((char *)pk.cur - (char *)pk.tag) >> 3) - 2 >> 1);
    unsigned long long head = ((((char *)pk.cur - (char *)pk.base) >> 3) - 2 >> 1) | 0x10000000;
    *pk.base = head;
    if (((head >> 0x1C) & 7) == 1) {
        *pk.base = (head & 0x8FFFFFFF) | 0x60000000;
    } else {
        pk.cur[0] = 0x60000000;
        pk.cur[1] = 0;
        pk.cur += 2;
        pk.base = 0;
    }
    FlushCache(0);
    sceDmaSend(dmaGif_00486A3C, packetBuffer);
    sceGsSyncPath(0, 0);
    makeSamplePacket(fullFrameMode);
}
#endif

#ifdef NONMATCHING
// Draft, 38/376 aligned (0x5e0 vs 0x5d4, frame 160 vs 96): the values and entries agree with retail, but with the loops written as
// y/x counters GCC strength-reduces the tile arithmetic (spills the per-row values to the stack); retail recomputes `x * 8`,
// `x * 16` from the counters (sll) and keeps `full` in s7. With a ?: for the y part instead of if/else it is 0x5a0, 43/373.
// Builds the GIF packet that copies the screen back: frame, scissor, texture and colour set-up, then a pass of sprites
// per half of the screen (the second one a texture 0x140 pages on), and ends it like the other packets. The addresses of the
// frame, colour and alpha words are published for the supersampling code to patch.
void makeSamplePacket(bool full)
{
    GifPacket pk;
    pk.base = copyScreen;
    pk.cur = copyScreen;
    pk.cur[1] = 0;
    pk.cur += 2;
    pk.tag = pk.cur;
    pk.cur[0] = (0x10000000ULL << 32) | 0x8000;
    pk.cur[1] = 0xE;
    pk.cur += 2;
    gifAD(pk, 0x45, 0);
    copyScreenFrame = pk.cur;
    gifAD(pk, 0x4C, 0x010A0000);
    unsigned long long scissor = full ? ((0x01BF0000ULL << 16 | 0x27F) << 16) : ((0xDF0000ULL << 16 | 0x27F) << 16);
    gifAD(pk, 0x40, scissor);
    gifAD(pk, 0x41, scissor);
    gifAD(pk, 0x18, (0x7900ULL << 32) | 0x6C00);
    gifAD(pk, 0x14, 0x61);
    gifAD(pk, 0x47, 0x31001);
    copyScreenColor = pk.cur;
    gifAD(pk, 1, 0x80808080);
    gifAD(pk, 0, 0x156);
    copyScreenAlpha = (char *)pk.cur + 4;
    gifAD(pk, 0x42, (0x80ULL << 32) | 0x64);
    gifAD(pk, 0x3F, 0);
    gifAD(pk, 6, (engineDrawBufferStartAddress >> 8) | 0x28000000 | 0x250000 | (0x8000ULL << 46) | (0x8000ULL << 21) |
                     (0xA000ULL << 18));
    sampleSprites(pk, full, 0x6C00);
    gifAD(pk, 6, ((engineDrawBufferStartAddress >> 8) + 0x140) | 0x28000000 | 0x250000 | (0x8000ULL << 46) |
                     (0x8000ULL << 21) | (0xA000ULL << 18));
    sampleSprites(pk, full, 0x8000);
    gifAD(pk, 0x45, 1);
    gifAD(pk, 0x44, 0x3131757531317575ULL);
    *pk.tag |= (((char *)pk.cur - (char *)pk.tag) >> 3) - 2 >> 1;
    unsigned long long head = ((((char *)pk.cur - (char *)pk.base) >> 3) - 2 >> 1) | 0x10000000;
    *pk.base = head;
    if (((head >> 0x1C) & 7) == 1) {
        *pk.base = (head & 0x8FFFFFFF) | 0x60000000;
    } else {
        pk.cur[0] = 0x60000000;
        pk.cur[1] = 0;
        pk.cur += 2;
        pk.base = 0;
    }
    FlushCache(0);
}
#endif

extern int compositeAlpha;
extern int compositeR;
extern int compositeG;
extern int compositeB;
extern int displayBuffer1StartAddress;
extern int displayBuffer2StartAddress;
extern float engineBrightnessCorrection;
extern int madePacket_769;

// Moves a composite channel one step of 4 towards 0x80 (and onto it when within 4).
static inline int approach128(int v)
{
    int next;
    if (v < 0x85) {
        if (v >= 0x7C)
            next = 0x80;
        else
            next = v + 4;
    } else {
        next = v - 4;
    }
    return next;
}

#ifdef NONMATCHING
// Draft, 125/248 aligned (0x3d4 vs 0x3e0): the packet's values agree and the stack struct has retail's layout; retail keeps
// 0x80 in t3 across the whole tail (used by the alpha clamp and the G/B stores, `beqzl` branch-likely arms) and clamps the
// three channels with 255 preset in registers (movn), where ours merges the `?:` into movz; the composite G/B updates only
// become branches like retail's when written out in the body, not through the inline helper.
// Hands a finished frame to the GS for the supersampling: rebuilds the sample packet when the mode changed, blends the
// previous frame in with the composite alpha (a flat-colour packet when triple buffering and the alpha is below 0x80), writes
// the alpha, the colour (the composite channels scaled by the brightness, doubled and clamped to a byte) and the buffer to
// read from into the sample packet, moves the composite values towards 0x80 and sends it.
void doSuperSample(int field, int full, bool plain)
{
    static int madePacket;
    if (full != madePacket) {
        madePacket = full;
        makeSamplePacket(full != 0);
    }
    int alpha = plain ? 0x80 : compositeAlpha;
    int r = plain ? 0x80 : compositeR;
    int g = plain ? 0x80 : compositeG;
    int b = plain ? 0x80 : compositeB;
    if (trippleBufferMode && alpha < 0x80) {
        GifPacket pk;
        pk.base = (unsigned long long *)((unsigned)frameStatePacket | 0x30000000);
        pk.base[1] = 0;
        pk.tag = pk.base + 2;
        pk.cur = pk.base + 4;
        pk.tag[0] = (0x10000000ULL << 32) | 0x8000;
        pk.tag[1] = 0xE;
        gifAD(pk, 0x50, ((field ? displayBuffer1StartAddress : displayBuffer2StartAddress) >> 8) | 0xA0000 |
                            ((unsigned long long)((field ? displayBuffer2StartAddress : displayBuffer1StartAddress) >> 8) << 32) |
                            (0xA000ULL << 36));
        gifAD(pk, 0x51, 0);
        gifAD(pk, 0x52, (0xE0ULL << 32) | 0x280);
        gifAD(pk, 0x53, 2);
        unsigned long long head = ((((char *)pk.cur - (char *)pk.base) >> 3) - 2 >> 1) | 0x10000000;
        *pk.tag |= (((char *)pk.cur - (char *)pk.tag) >> 3) - 2 >> 1;
        *pk.base = head;
        if (((head >> 0x1C) & 7) == 1) {
            *pk.base = (head & 0x8FFFFFFF) | 0x60000000;
        } else {
            pk.cur[0] = 0x60000000;
            pk.cur[1] = 0;
            pk.cur += 2;
            pk.base = 0;
        }
        sceDmaSend(dmaGif_00486A3C, frameStatePacket);
        sceGsSyncPath(0, 0);
    }
    int a = alpha < 0x81 ? alpha : 0x80;
    *(char *)copyScreenAlpha = a < 0 ? 0 : a;
    float bright = engineBrightnessCorrection;
    compositeAlpha += 3;
    if (bright < 0.2f)
        bright = 0.2f;
    float fg = 2.0f * ((float)g * bright);
    float fr = 2.0f * ((float)r * bright);
    float fb = 2.0f * ((float)b * bright);
    int ig = (int)fg, ir = (int)fr, ib = (int)fb;
    ig = ig < 0x100 ? ig : 0xFF;
    ir = ir < 0x100 ? ir : 0xFF;
    ib = ib < 0x100 ? ib : 0xFF;
    ig = ig < 0 ? 0 : ig;
    ir = ir < 0 ? 0 : ir;
    ib = ib < 0 ? 0 : ib;
    *(int *)copyScreenColor = ir | (ig << 8) | (ib << 16);
    if (compositeR >= 0x85)
        compositeR -= 4;
    else if (compositeR >= 0x7C)
        compositeR = 0x80;
    else
        compositeR += 4;
    compositeG = approach128(compositeG);
    compositeB = approach128(compositeB);
    *(int *)copyScreenFrame = ((field ? displayBuffer2StartAddress : displayBuffer1StartAddress) >> 13) | 0xA0000;
    FlushCache(0);
    sceDmaSend(dmaGif_00486A3C, copyScreen);
    sceGsSyncPath(0, 0);
}
#endif

#ifdef NONMATCHING
// Draft, 0x30 bytes short of retail: retail has a `sync` (the store barrier of the EE) between the register write and the
// DMA, which has no C++ spelling without inline asm.
extern "C" struct sceDmaChan *sceDmaGetChan(int ch);
extern "C" int sceDmaSendN(void *chan, void *addr, unsigned short qwc);

// Uploads a texture of the engine's lump into the GS memory at the environment map's address.
void engineLoadEnvTex(_texture *tex)
{
    void *chan = sceDmaGetChan(2);
    char *data = (char *)tex->tableAt;
    *(short *)(((unsigned)data | 0x20000000) + 0x14) = engineEnvTexAddress >> 8;
    sceDmaSendN(chan, data, tex->size6);
    sceGsSyncPath(0, 0);
}

extern "C" int AddIntcHandler(int cause, int (*handler)(int), int next);
extern "C" int EnableIntc(int cause);
extern "C" int GetThreadId(void);
extern "C" int ChangeThreadPriority(int id, int prio);
extern char D_00464238[];               // "engine.lmp"
extern char D_00464248[];               // "shadowblob.tex"
extern int engineShadowTexAddress;
int vblankHandler(int cause);
void drawRestoreInterrupts(void);
void initVIF(void);

// Draft (retail has a `sync` before the DMA, like engineLoadEnvTex): puts the vblank interrupt, the DMA and the GS shadow texture
// back after a module reload.
void engineRestore(void)
{
    vblankHID = AddIntcHandler(2, vblankHandler, 0);
    EnableIntc(2);
    ChangeThreadPriority(GetThreadId(), 10);
    drawRestoreInterrupts();
    *(volatile int *)0x10000010 = 0x82;
    *(volatile int *)0x10000000 = 0;
    *(volatile int *)0x10000810 = 0x9F;
    _texture *tex = (_texture *)lumpFindResource(D_00464238, D_00464248);
    char *data = (char *)tex->tableAt;
    *(short *)(((unsigned)data | 0x20000000) + 0x14) = engineShadowTexAddress >> 8;
    sceDmaSendN((void *)dmaGif_00486A3C, data, tex->size6);
    initSupersample();
    initVIF();
    padInit();
}

extern "C" int iSignalSema(int sema);
extern signed char specialMpegMode;
extern int displayBuffer2StartAddress;

// Draft, not compared: retail ends with `sync; ei` (the interrupt handler's epilogue, no C++ spelling) and the loop and the
// GS register stores are scheduled by the compiler in a way only the whole body shows. The vertical blank handler: turns the
// display on or off, picks the next entry of the draw block by frame number to show, switches the GS to full frame or field
// mode and the display buffer, then counts the blank and wakes the waiters.
int vblankHandler(int cause)
{
    volatile unsigned long long *gs = (volatile unsigned long long *)0x12000000;
    if (engineDisplayDisable)
        gs[0] = 0;
    else
        gs[0] = 2;
    if (!specialMpegMode) {
        int best = -1;
        int bestNm = 0x7FFFFFFF;
        for (int i = 0; i < 2; i++) {
            int nm = draw[9 + 4 * i];
            if (draw[14] < nm && nm < bestNm) {
                bestNm = nm;
                best = i;
            }
        }
        if (best != -1) {
            draw[14] = bestNm;
            draw[15] = best;
            if (draw[7 + 4 * best]) {
                gs[4] = 1;
                unsigned long long frame = (displayBuffer1StartAddress >> 13) | 0x1400;
                gs[0x70 / 8] = frame | (0x8000ULL << 28);
                gs[0x90 / 8] = frame;
                unsigned long long display = (((0x1BE9FFULL << 16) | 0x183) << 16) | 0x227C;
                gs[0x80 / 8] = display;
                gs[0xA0 / 8] = display;
            } else {
                gs[4] = 3;
                int buffer = best == 0 ? displayBuffer1StartAddress : displayBuffer2StartAddress;
                gs[0x90 / 8] = (buffer >> 13) | 0x1400;
            }
        }
    }
    vblankField = (*(volatile unsigned long long *)0x12001000 >> 13) & 1;
    vblankCount++;
    iSignalSema(vblankSemaphore);
    iSignalSema(vblankSemaphore2);
    return 0;
}

extern "C" int CreateSema(void *param);
extern "C" int sceGsResetGraph(int mode, int inter, int omode, int ffmode);
extern "C" int sceGsSetDefDispEnv(void *env, int psm, int w, int h);
extern "C" int sceGsPutDispEnv(void *env);
extern "C" int sceGsResetPath(void);
extern "C" int sceDmaReset(int mode);
extern "C" unsigned int sceSifQueryTotalFreeMemSize(void);
extern "C" void *__wrap_malloc(unsigned int size);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" int sscanf(const char *s, const char *fmt, ...);
extern "C" double strtod(const char *s, char **end);
extern "C" void *memset(void *dst, int c, unsigned int n);
extern char D_00464258[];
extern "C" int sceDmaSync(int channel, int mode, int timeout);
struct Font;
extern Font *defaultFont;
extern _texture *haloTexture1;
extern char D_00464278[];
extern char D_00464290[];
extern char D_004642A8[];
extern char D_004642C0[];
extern char D_004642D8[];
extern char D_004642E8[];
extern char D_004642F8[];
extern char D_00464308[];
extern char D_8EC91C[];
extern int memAllocPtr;
extern int memAllocSize;
extern int textureBufferStartAddress_00486A34;
extern _texture ntsc_legallineTex;
extern _texture ntsc_legallinebottomTex;
extern int engineDrawBufferStartAddress;
void memInit(void *start, int size);
void emathInit(void);
void textureAllocateCacheBuffer(void);
void textureInit(int start, int size);
void drawInit(void);
void blockAllocInit(void);
void listInit(void);
void soundInit(float volume);
void scriptInit(void);
void animInit(void);
void objectInit(void);
void worldInit(void);
void floorInit(void);
void P_Init(void);
void lightInit(void);
void lumpLock(int bytes);

// Draft, not compared (about 480 instructions): the engine's start-up. Retail reads the cop0 count register into eRandState
// (`mfc0`) and has the same `sync` as engineLoadEnvTex after each texture upload and the sprintf/sscanf/strtod calls on
// strings that only exist there; the legal-notice and texture setup details are not reproduced. The stack area size depends
// on the 32 or 128 MB machine (the area filled with 0xA5 for _engineCheckStack).
void engineInit(float volume)
{
    *(volatile unsigned long long *)0x12000000 = 0;
    bool small = (unsigned)D_1FC0000 < 0x2000000;
    int stackEnd = small ? 0x2000000 : 0x8000000;
    scePrintf(D_00464258, stackEnd - (int)D_1FC0000);
    memset((void *)(stackEnd - 0x1400), 0xA5, 0x1400);
    ChangeThreadPriority(GetThreadId(), 10);
    int params[3] = {0, 0x7FFFFC17, 0};
    vblankSemaphore = CreateSema(params);
    vblankSemaphore2 = CreateSema(params);
    displayBuffer2StartAddress = 0x2BC000;
    engineEnvTexAddress = 0x348000;
    engineShadowTexAddress = 0x358000;
    displayBuffer1StartAddress = 0x230000;
    textureBufferStartAddress_00486A34 = 0x359000;
    engineDrawBufferStartAddress = 0;
    sceGsResetGraph(0, 1, 2, 1);
    vblankHID = AddIntcHandler(2, vblankHandler, 0);
    EnableIntc(2);
    engineSyncVBlank();
    *(volatile unsigned long long *)0x12000000 = 0;
    engineSyncVBlank();
    int heap = (small ? 0x2000000 : 0x5A00000) - (int)D_8EC91C + 0xFFFB1000;
    memAllocPtr = (int)__wrap_malloc(heap - 0x1000);
    memAllocSize = heap - 0x1400;
    memset((void *)(memAllocPtr + memAllocSize), 0xA5, 0x400);
    memInit((void *)memAllocPtr, memAllocSize);
    _engineCheckStack(D_00464268, 0x433);
    FlushCache(0);
    initSif();
    padInit();
    scePrintf(D_00464278, sceSifQueryMaxFreeMemSize() >> 10, sceSifQueryTotalFreeMemSize() >> 10);
    cdInit();
    scePrintf(D_00464290, sceSifQueryMaxFreeMemSize() >> 10, sceSifQueryTotalFreeMemSize() >> 10);
    sceGsResetPath();
    sceDmaReset(1);
    textureAllocateCacheBuffer();
    textureInit(textureBufferStartAddress_00486A34, 0x400000 - textureBufferStartAddress_00486A34);
    drawInit();
    blockAllocInit();
    listInit();
    scePrintf(D_004642A8, sceSifQueryMaxFreeMemSize() >> 10, sceSifQueryTotalFreeMemSize() >> 10);
    soundInit(volume);
    scePrintf(D_004642C0, sceSifQueryMaxFreeMemSize() >> 10, sceSifQueryTotalFreeMemSize() >> 10);
    scriptInit();
    animInit();
    objectInit();
    worldInit();
    floorInit();
    initSupersample();
    lumpLoad(D_00464238);
    lumpLoad(D_004642D8);
    defaultFont = (Font *)lumpFindResource(D_004642D8, D_004642E8);
    lumpLock(100000);
    haloTexture1 = (_texture *)lumpFindResource(D_00464238, D_004642F8);
    P_Init();
    lightInit();
    engineCurrentLevelName[0] = 0;
    engineSyncVBlank();
    sceDmaSync(dmaGif_00486A3C, 0, 0);
    FlushCache(0);
    scePrintf(D_00464308, sceSifQueryMaxFreeMemSize() >> 10, sceSifQueryTotalFreeMemSize() >> 10);
}

extern "C" int sceDmaSync(int channel, int mode, int timeout);
extern "C" int sceGsSyncV(int mode);
extern int dmaVif0_00486A40;
extern int dmaVif1_00486A44;
extern char loadVU1Program[];

// Draft (retail starts with `ctc2.ni $v0,$vi28`, writing 0x400 to a VU0 control register, which has no C++ spelling): loads
// the two VU programs, resets the GS's two DMA tags and sets up the VU1 memory's first words.
void initVIF(void)
{
    sceDmaSend(dmaVif1_00486A44, loadVU1Program);
    sceDmaSync(dmaVif1_00486A44, 0, 0);
    sceDmaSend(dmaVif0_00486A40, loadVU0Program);
    sceDmaSync(dmaVif0_00486A40, 0, 0);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    *(volatile int *)0x10003820 = 2;
    *(volatile int *)0x10003C20 = 2;
    sceGsSyncV(0);
    sceGsSyncV(0);
    *(volatile int *)0x1100FFB4 = 0x30AE4000;
    *(volatile int *)0x1100FFB8 = 0x30BE4000;
    *(volatile int *)0x1100FF60 = 0x8000;
    *(volatile int *)0x1100FF64 = 0;
    *(volatile int *)0x1100FF68 = 0;
    *(volatile int *)0x1100FF6C = 0;
}
#endif
