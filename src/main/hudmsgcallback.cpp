// Unit main/hudMsgCallback: the HUD (messages, gold, quick-spell menus, compass, bust, fades).
#include "netlobby.h"
#include "inventory.h"

int netSendMessage(int handle, unsigned char *buf, int len);
int netPlayerIsLocal(int p);

extern int hudMsgHandle;
extern int netWaitMsgHandler;
extern char netNetworkMode;
extern int engineScreenSlide;
extern int fadeDownVal;
extern unsigned short infoMessage[];
extern short infoMessageTimer;
extern char infoMessageAlways;
extern char interfaceOn;
extern char helpMessageOn;
extern char multiHelpMessageOn[4];
extern char multiRelease[4];
extern int yesNoPos[4];
extern int activeDelay[4];
extern const char D_0046A920[];         // "MSG SEND:  Set player %d to busy=%d\n"

// Tells the other machines that player `p` is (or is no longer) busy in a menu.
void msgHudSetPlayerBusy(char p, char busy)
{
    unsigned char buf[0x190];
    if (netNetworkMode) {
        unsigned char *w = buf;
        *w++ = 2;
        *w++ = p;
        *w++ = busy;
        scePrintf(D_0046A920, p, busy);
        netSendMessage(hudMsgHandle, buf, w - buf);
    }
}

// Tells the others that this machine is ready (the number of the first local player).
void hudNetWaitMsgReady(void)
{
    unsigned char buf[0x100];
    unsigned char *w = buf;
    int p = 0;
    while (p < nmPlayers && !netPlayerIsLocal(p))
        p++;
    *w++ = 1;
    *w++ = p;
    netSendMessage(netWaitMsgHandler, buf, w - buf);
}

// Draws the black bars of the cutscene letter box, top and bottom.
void hudLetterBox(void)
{
    rectangleDraw(0, 0, 0x280, 0x3A, 7, 0x80000000);
    rectangleDraw(0, 0x186, 0x280, engineScreenSlide * 2 + 0x1C0, 7, 0x80000000);
}

// Moves the fade value (0-128) by `delta` and darkens the whole screen by it; returns the new value. (The clamped value is
// stored in both arms: with one store after the `if`, GCC turns the clamp into a conditional move.)
int hudFadeScreen(int delta)
{
    int v = fadeDownVal;
    v += delta;
    if (v < 0) {
        fadeDownVal = 0;
        v = 0;
    } else {
        if (v > 0x80) {
            v = 0x80;
            fadeDownVal = v;
        } else {
            fadeDownVal = v;
        }
    }
    rectangleDraw(0, 0, 0x280, 0x1C0, 6, v << 24);
    return fadeDownVal;
}

// Closes the help and yes/no windows of every player (a kicked player).
void hudKick(void)
{
    for (int i = 0; i < nmPlayers; i++) {
        multiHelpMessageOn[i] = 0;
        multiRelease[i] = 1;
        yesNoPos[i] = 0;
        activeDelay[i] = 3;
    }
    helpMessageOn = 0;
}

// Shows `text` at the bottom of the screen for `frames` frames, to player `p` (everyone when -1); `always` shows it even while
// an interface screen is open.
void hudSetInfoMessage(unsigned short *text, int frames, int p, char always)
{
    if (p == -1 || netPlayerIsLocal(p)) {
        if (always || !interfaceOn) {
            ustrcpy(infoMessage, text);
            infoMessageTimer = frames;
            infoMessageAlways = always;
        }
    }
}
