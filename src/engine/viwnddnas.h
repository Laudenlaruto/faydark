// VIWndDnas: the window that shows how the disc is checked (libdnas2).
#ifndef VIWNDDNAS_H
#define VIWNDDNAS_H

#pragma interface

#include "viwndmessage.h"

class VIScene;

struct sceDNAS2Status {
    int code;                   // 0x00
    int subCode;                // 0x04
    int progress;               // 0x08
    int unknownC;
};

class VIWndDnas : public VIWnd {
public:
    VIWndDnas();
    virtual ~VIWndDnas();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int a, int b);

    int Init(VIScene *scene);
    void Free();
    void DrawFakeSplashInterface();
    const unsigned short *DnasErrorString(sceDNAS2Status *status);
    sceDNAS2Status Status() { return status; }
    void SetStatus(sceDNAS2Status newStatus) { status = newStatus; }

    VIUIWindow bar;             // 0x028: as on the title screen
    VIUIWindow box;             // 0x198: the errors
    VIScene *scene;             // 0x308
    int logo;                   // 0x30C
    VIUIWindow window;          // 0x310
    sceDNAS2Status status;      // 0x480
    int failed;                 // 0x490
    VIWndMessage message;       // 0x498
    unsigned short errorText[512];  // 0x908
};

#endif
