// VISetup: one frame of the setup, and checking the disc with DNAS before the patcher. The classes are partial.
#include "vimath.h"

extern "C" {
int printf(const char *format, ...);
void *memset(void *to, int value, unsigned int size);
void *memcpy(void *to, const void *from, unsigned int size);
int memcmp(const void *a, const void *b, unsigned int size);
int GetThreadId(void);
int SetAlarm(unsigned short time, void (*callback)(int, unsigned short, void *), void *argument);
int ReleaseAlarm(int id);
int SleepThread(void);
}

struct sceDNAS2Status {
    int code;                   // 0x00
    int subCode;                // 0x04
    int progress;               // 0x08
    int unknown;
};

int VIDnasInit();
int VIDnasAuthInstall();
int VIDnasGetStatus(sceDNAS2Status *status);
int VIDnasShutdown();
void sAlarmCallback(int id, unsigned short time, void *argument);
extern long sLastTickTime;

class VITimer {
public:
    static long GetTime();
};

class VIRaster {
public:
    int BeginScene();
    int EndScene();

    char unknown0[0x4E90];
};

class VICamera {
public:
    int Init(VIRaster &raster, const VIVect3 &position, const VIVect3 &target, float fov, float aspect, float nearPlane,
             float farPlane);
    int operator()(VIVect3 &position, VIVect3 &direction);

    char unknown0[0x5098 - 0x4E90];
};

class VISoundDevice {
public:
    int Process();

    char unknown0[0x6220 - 0x5098];
};

class VIScene {
public:
    void SetTime(long time);
    int Render(VICamera &camera);

    char unknown0[0xAE38 - 0x6220];
};

class VIFader {
public:
    void Begin(float target, float time);
    int Update();
    float Value() { return value; }

    int unknown0[2];
    float value;                // 0x08
    int unknownC[5];
};

struct VIConsolePad {
    int unknown[21];
};

class VIPad {
public:
    int Read(VIConsolePad &pad);

    char unknown0[0xAEB8 - 0xAE58];
};

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool on);

    int unknown0[9];
};

class VIWindowManager : public VIWnd {
public:
    int Update();
    void SetRoot(VIWnd *wnd);

    char unknown24[0xAFE8 - 0xAF64 - 0x24];
};

class VIWndConnect : public VIWnd {
public:
    int State() { return state; }
    int Quit() { return quit; }

    char unknown24[0x198 - 0x24];
    int state;                  // 0x0198
    char unknown19C[0x25C0 - 0x19C];
    int quit;                   // 0x25C0
    char unknown25C4[0x12060 - 0xAFE8 - 0x25C4];
};

class VIWndPatcher : public VIWnd {
public:
    void SetStatus(sceDNAS2Status newStatus) { status = newStatus; }

    char unknown24[0x480 - 0x24];
    sceDNAS2Status status;      // 0x480
    char unknown490[0x153C0 - 0x12060 - 0x490];
};

class VISetup : public VIRaster {
public:
    int Process();
    int RunPatcher();
    int MainLoopBegin();
    int MainLoopEnd();
    void StartAmbientSoundtrack();
    int MainLoop()
    {
        int result = MainLoopBegin();
        if (MainLoopEnd() < 0)
            return -1;
        return result;
    }

    VICamera camera;            // 0x04E90
    VISoundDevice sound;        // 0x05098
    VIScene scene;              // 0x06220
    VIFader fader;              // 0x0AE38
    VIPad pad;                  // 0x0AE58
    VIConsolePad consolePad;    // 0x0AEB8
    VIConsolePad lastPad;       // 0x0AF0C
    int unknownAF60;
    VIWindowManager windows;    // 0x0AF64
    VIWndConnect connect;       // 0x0AFE8
    VIWndPatcher patcher;       // 0x12060
    int f153C0;
    int unknown153C4;
    int restart;                // 0x153C8
    int step;                   // 0x153CC
    int f153D0;
    int f153D4;
    int f153D8;
    int f153DC;
};

int VISetup::Process()
{
    int result = 0;
    VIVect3 direction(0.0f, 0.0f, 10.0f);
    VIVect3 position;

    direction = position;
    direction *= -1.0f;
    camera.Init(*this, position, direction, 55.0f, 1.4285714f, 0.1f, 1000.0f);
    BeginScene();
    scene.SetTime(VITimer::GetTime());
    direction = VIVect3(0.0f, 0.0f, 1.0f);
    position = VIVect3(0.0f, 0.0f, -1.0f);
    camera(direction, position);
    lastPad = consolePad;
    pad.Read(consolePad);
    sound.Process();
    scene.Render(camera);
    int busy;
    if (connect.quit == 1) {
        windows.SetFocus(0, true);
        busy = 0;
        result = 4;
    } else {
        busy = windows.Update();
    }
    fader.Update();
    EndScene();
    long start = VITimer::GetTime();
    while (VITimer::GetTime() - start < 18)
        ;
    if (!busy) {
        if (step == 0)
            step = 2;
        switch (step) {
        case 0:
            break;
        case 2:
            step = 3;
            fader.Begin(1.0f, 0.0f);
            windows.SetRoot(&connect);
            windows.SetFocus(&connect, true);
            fader.Begin(0.0f, 0.5f);
            StartAmbientSoundtrack();
            break;
        default:
            switch (connect.State()) {
            case 0:
                result = 3;
                break;
            case 1:
                if (restart == 1) {
                    restart = 0;
                    fader.Begin(1.0f, 0.5f);
                } else if (connect.Quit() == 1) {
                    result = 4;
                } else if (fader.value == 1.0f) {
                    result = 2;
                }
                break;
            }
            break;
        }
    }
    return result;
}

int VISetup::RunPatcher()
{
    sceDNAS2Status status;
    int retry;
    bool error;
    int i;

    sLastTickTime = 0;
    f153D8 = 0;
    f153DC = 0;
    f153C0 = 0;
    f153D0 = 0;
    f153D4 = 0;
    do {
        retry = 0;
        memset(&status, 0, sizeof(status));
        error = false;
        windows.SetRoot(&patcher);
        windows.SetFocus(&patcher, true);
        patcher.SetStatus(status);
        for (i = 0; i < 20; i++)
            MainLoop();
        VIDnasInit();
        while (true) {
            if (VIDnasGetStatus(&status) == 0)
                break;
            patcher.SetStatus(status);
            if (MainLoop() < 0) {
                VIDnasShutdown();
                return 4;
            }
        }
        VIDnasAuthInstall();
        sceDNAS2Status last;
        memset(&last, 0, sizeof(last));
        long start = VITimer::GetTime();
        while (true) {
            if (VIDnasGetStatus(&status) != 0) {
                error = true;
                printf("error getting status!\n");
                break;
            }
            int alarm = SetAlarm(250, sAlarmCallback, (void *)GetThreadId());
            SleepThread();
            ReleaseAlarm(alarm);
            MainLoop();
            if (memcmp(&last, &status, sizeof(status)) != 0) {
                memcpy(&last, &status, sizeof(status));
                start = VITimer::GetTime();
                if (status.code == 6 && (status.subCode == -105 || status.subCode == -101)) {
                    error = true;
                    patcher.SetStatus(status);
                    MainLoop();
                    MainLoop();
                    printf("server timeout\n");
                    break;
                }
                patcher.SetStatus(status);
                MainLoop();
                MainLoop();
                if (status.code == 5 || status.code == 8) {
                    printf("finished successfully\n");
                    break;
                }
                if (status.code == 6 || status.code == 7) {
                    error = true;
                    printf("error during process\n");
                    break;
                }
                printf("------------------\n");
                printf("code     : %d\n", status.code);
                printf("sub-code : %d\n", status.subCode);
                printf("progress : %d\n", status.progress);
            }
            if ((int)(VITimer::GetTime() - start) > 60000) {
                retry = 1;
                error = false;
                printf("FORCED TIMEOUT!\n");
                break;
            }
        }
        VIDnasShutdown();
    } while (retry);
    if (error) {
        int result;
        while ((result = MainLoop()) != 0) {
            if (result < 0)
                return 4;
        }
        return 4;
    }
    for (i = 0; i < 60; i++)
        MainLoop();
    fader.Begin(1.0f, 0.5f);
    while (fader.Value() != 1.0f) {
        if (MainLoop() < 0)
            return 4;
    }
    return 3;
}
