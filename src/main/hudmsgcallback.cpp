// Unit main/hudMsgCallback: the HUD (messages, gold, quick-spell menus, compass, bust, fades).
#include "netlobby.h"
#include "inventory.h"
#include "mcconfig.h"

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

extern int multiSide[4];                // which side of the screen player p's help window is on
extern unsigned short *multiTitle[4];
extern unsigned short *multiBody[4];
void coreInterfaceFlare(int p);

// Opens the help window of player `p` with a title and a body text, on `side` of the screen (only on the machine that owns
// the player).
void multiHudAddHelpMessage(int p, unsigned short *title, unsigned short *body, int side)
{
    if (netPlayerIsLocal(p)) {
        coreInterfaceFlare(p);
        multiHelpMessageOn[p] = 1;
        multiTitle[p] = title;
        multiBody[p] = body;
        multiSide[p] = side;
        multiRelease[p] = 0;
    }
}

// The icon (0x7B + index) of the pad button player `p` has bound to the action `slot` of the button set (0 when it is not one
// of the twelve pad buttons).
int hudGetRemappedButtonIcon(int p, int slot)
{
    int buttons[12] = {0x20, 0x10, 0x80, 0x40, 0x8000, 0x2000, 0x1000, 0x4000, 4, 1, 8, 2};
    int bound = ((int *)&MC_GameConfig.buttons[p])[slot];       // the button sets by slot number, in the order of ButtonSet
    for (int i = 0; i < 12; i++) {
        if (buttons[i] == bound)
            return i + 0x7B;
    }
    return 0;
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

extern char hudNoDraw;
extern char coreLoadingScreenRunning;
extern int gameNoDraw;
extern char drawCompassOn;
extern unsigned short drawCompassTitle[];
extern Point3 drawCompassPoint;

#ifdef NONMATCHING
// Draft, 36/40 aligned, same size: retail tests the camera mode with `xori v0,v0,1` + `bnezl` where `== 1` gives `li a0,1` +
// `bnel` (the same difference as debugrecall's guard, which needs `f34 ^ 1`).
// Puts the compass on screen for a few frames, pointing at `where` and labelled `title` (not while a screen, a cutscene or a
// loading screen covers the game).
void hudShowCompass(Point3 where, unsigned short *title)
{
    if (!hudNoDraw && !interfaceOn && gameCam->f34 == 1 && !coreLoadingScreenRunning && !gameNoDraw) {
        drawCompassOn = 5;
        ustrcpy(drawCompassTitle, title);
        drawCompassPoint = where;
    }
}
#endif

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
