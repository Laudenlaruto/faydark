// VISetup: closing everything, the end of a frame, and the loops outside the game. The classes are partial.
#include "vimath.h"

extern "C" int printf(const char *format, ...);
extern "C" int ezNetCtlGetStatus(int *status);
void VISplashFxFree();
int McErrSyncIdle(class VIPad *pad);
void McErrSyncSet(const VIVect2I &at, int screen);
extern int net_status[4];
extern long sLastTickTime;
extern int last_tick __asm__("last_tick.2238");    // OnTick()'s own

class VITimer {
public:
    static long GetTime();
};

class VIWnd {
public:
    void SetFocus(VIWnd *wnd, bool focus);

    int unknown0;
};

class VIRaster {
public:
    void BeginScene();
    void EndScene();
    void Close();

    int unknown0[4888];
};

class VICollide {
public:
    void Close();

    int unknown0[140];
};

class VICamera {
public:
    int Init(VIRaster &raster, const VIVect3 &from, const VIVect3 &to, float fov, float aspect, float nearClip, float farClip);
    void operator()(VIVect3 &direction, VIVect3 &at);

    int unknown0[124];
};

class VIDictionary {
public:
    void Clear();

    int unknown0[6];
};

class VISoundDevice {
public:
    void Process();
    void Close();

    int unknown0[1122];
};

class VIScene {
public:
    void SetTime(long time);
    int Render(VICamera &camera);
    void Clear();

    int unknown0[4848];
};

class VIUI {
public:
    void Close();

    int unknown0[22];
};

class VIFader {
public:
    void Free();
    void Update();

    int unknown0[8];
};

struct VIConsolePad {
    int unknown0[21];
};

class VIPad {
public:
    void Close();
    int Read(VIConsolePad &pad);

    int unknown0[24];
    VIConsolePad now;           // 0x60
    VIConsolePad before;        // 0xB4
    int unknown108;
};

class VIWindowManager : public VIWnd {
public:
    void SetRoot(VIWnd *wnd);
    void Update();

    int unknown4[32];
};

class VIWndSplash : public VIWnd {
public:
    void Free();
    void RestartConnect();
    void CableOut() { cableOut = 1; cableIn = 0; }
    void CableIn() { cableIn = 1; cableOut = 0; }

    int unknown4[2411];
    int cableOut;           // 0x25B0
    int cableIn;            // 0x25B4
    int unknown25B8[4];
};

class VIWndPatcher : public VIWnd {
public:
    void SetProgress(float progress);
    int Init();
    void Free();

    int unknown4[286];
    int state;              // 0x47C
    int unknown480[4492];
};

class VIWndDnas : public VIWnd {
public:
    void Free();

    int unknown4[833];
};

class VIWndEula : public VIWnd {
public:
    void Free();

    int unknown4[2441];
};

class VIWndLegal : public VIWnd {
public:
    void Free();

    int unknown4[15];
    float progress;         // 0x40: of the files of the start
    float moreProgress;     // 0x44
    int done;               // 0x48
    int unknown4C[5];
};

class VISetup {
public:
    void Free();
    int MainLoopBegin();
    int MainLoopEnd();
    void RestartConnect();
    int OnFile(const char *name);
    int OnTick(int percent);
    int HandleMemCardAbnormal();
    void StopAmbientSoundtrack();

    VIRaster raster;            // 0x00000
    VICollide collide;          // 0x04C60
    VICamera camera;            // 0x04E90
    VIDictionary dictionary;    // 0x05080
    VISoundDevice sound;        // 0x05098
    VIScene scene;              // 0x06220
    VIUI ui;                    // 0x0ADE0
    VIFader fader;              // 0x0AE38
    VIPad pad;                  // 0x0AE58
    VIWindowManager windows;    // 0x0AF64
    VIWndSplash splash;         // 0x0AFE8
    VIWndPatcher patcher;       // 0x0D5B0
    VIWndDnas dnas;             // 0x12060
    VIWndEula eula;             // 0x12D68
    VIWndLegal legal;           // 0x15390
};

void VISetup::Free()
{
    StopAmbientSoundtrack();
    fader.Free();
    eula.Free();
    legal.Free();
    dnas.Free();
    patcher.Free();
    splash.Free();
    VISplashFxFree();
    ui.Close();
    scene.Clear();
    sound.Close();
    dictionary.Clear();
    collide.Close();
    raster.Close();
    pad.Close();
}

void VISetup::RestartConnect()
{
    windows.SetRoot(&splash);
    windows.SetFocus(&splash, true);
    patcher.Free();
    patcher.Init();
    splash.RestartConnect();
}

int VISetup::OnFile(const char *name)
{
    printf("On File: %s\n", name);
    if (!legal.done) {
        patcher.state = 3;
        for (int i = 0; i < 4; i++) {
            MainLoopBegin();
            MainLoopEnd();
        }
    }
    return 1;
}

// How far the start has come, on the screen of the patcher; at least every 60 milliseconds a frame.
int VISetup::OnTick(int percent)
{
    float progress = legal.progress * 0.2f;
    if (percent)
        progress += percent * 0.01f * 0.6f;
    if (percent == 100)
        progress += legal.moreProgress * 0.2f;
    progress = progress >? 0.0f;
    progress = progress <? 1.0f;
    percent = (int)(progress * 100.0f);
    patcher.SetProgress(progress);
    int passed = VITimer::GetTime() - sLastTickTime;
    if (percent != last_tick || passed > 60) {
        MainLoopBegin();
        MainLoopEnd();
        MainLoopBegin();
        MainLoopEnd();
        last_tick = percent;
        sLastTickTime = VITimer::GetTime();
    }
    return 1;
}

int VISetup::HandleMemCardAbnormal()
{
    McErrSyncSet(VIVect2I(320, 224), 4);
    int result;
    do {
        MainLoopBegin();
        result = McErrSyncIdle(&pad);
        MainLoopEnd();
    } while (!result);
    if (result == 3)
        return -1;
    for (int i = 0; i < 4; i++) {
        MainLoopBegin();
        MainLoopEnd();
    }
    return 0;
}

// -1 when the cable was pulled out or put in.
int VISetup::MainLoopBegin()
{
    VIVect3 from(0.0f, 0.0f, 10.0f);
    VIVect3 to(0.0f, 0.0f, 0.0f);
    from = to;
    from *= -1.0f;
    camera.Init(raster, to, from, 55.0f, 1.0f / 0.7f, 0.1f, 1000.0f);
    raster.BeginScene();
    scene.SetTime(VITimer::GetTime());
    from = VIVect3(0.0f, 0.0f, 1.0f);
    to = VIVect3(0.0f, 0.0f, -1.0f);
    camera(from, to);
    pad.before = pad.now;
    pad.Read(pad.now);
    sound.Process();
    scene.Render(camera);
    windows.Update();
}

int VISetup::MainLoopEnd()
{
    fader.Update();
    raster.EndScene();
    long start = VITimer::GetTime();
    while (VITimer::GetTime() - start < 18)
        ;
    ezNetCtlGetStatus(net_status);
    switch (net_status[3]) {
    case 0:
        splash.CableOut();
        return -1;
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    case 5:
        splash.CableIn();
        return -1;
    }
    return 0;
}
