// VIStation: the online part from its start to its end: the engine's objects, the pages (VIWndGenericRenderer) and the licence.
#ifndef VISTATION_H
#define VISTATION_H

#include "viwndgenericrenderer.h"
#include "viwndeula.h"
#include "viwindowmanager.h"
#include "vikeyboard.h"
#include "visounddevice.h"
#include "vidictionary.h"
#include "vifader.h"

class VIRaster;
class VICollide;
class VICamera;
class VIScene;

class VIStation {
public:
    VIStation();
    ~VIStation();
    int Init(int newMode, const char *newHost, char *newUser, char *newPassword, const char *a, const char *b, int c);
    void Free();
    int Process();
    void DoEula();
    void StopEula();
    void ReceiveEula(int error, const unsigned short *text, int length);
    void EulaComplete(unsigned char accepted);
    void End();
    int RepeatSound(const char *name, float volume);
    int CheckSound(int handle);
    void ConsolePrint(const char *text);
    void ConsolePrint(const unsigned short *text);

    // The renderer's four objects, which are bytes below. Ours: when the members are the objects themselves, only these four change.
    VIRaster &Raster() { return *(VIRaster *)raster; }
    VICollide &Collide() { return *(VICollide *)collide; }
    VICamera &Camera() { return *(VICamera *)camera; }
    VIScene &Scene() { return *(VIScene *)scene; }

    int mode;                   // 0x00000
    char host[1024];            // 0x00004
    char user[256];             // 0x00404
    char password[256];         // 0x00504
    int unknown604[3];
    // The renderer's four classes are not complete in their headers yet: bytes until they are, then the objects themselves (with the
    // sizes of the PS2, so only there the right ones).
    char raster[0x4C60];        // 0x00610: VIRaster
    char collide[0x230];        // 0x05270: VICollide
    char camera[0x1F0];         // 0x054A0: VICamera
    VIDictionary dictionary;    // 0x05690
    VISoundDevice sound;        // 0x056A8
    char scene[0x4BB0] __attribute__((aligned(16)));        // 0x06830: VIScene
    VIFont font;                // 0x0B3E0
    VIUI ui;                    // 0x0B3F0
    VIFader fader;              // 0x0B448
    int running;                // 0x0B468: 0 while the screen goes dark at the end
    VIPad pad;                  // 0x0B470
    VIKeyboard keyboard;        // 0x0B4D0
    VIConsolePad buttons;       // 0x0B6E8
    VIConsolePad lastButtons;   // 0x0B73C
    int unknownB790;
    int unknownB794;            // set to 0 by Init
    VIWindowManager windows;    // 0x0B798
    VIWnd *current;             // 0x0B81C: the window in front
    VIWndGenericRenderer renderer;  // 0x0B820
    VIWndEula eula;             // 0x15408
    int eulaDone;               // 0x17A30
    char playerName[64];        // 0x17A34
    char playerClass[64];       // 0x17A74
    int playerLevel;            // 0x17AB4
};

#endif
