// Unit main/hudMsgCallback: the HUD (messages, gold, quick-spell menus, compass, bust, fades).
#include "pad.h"
#include "netlobby.h"
#include "inventory.h"
#include "mcconfig.h"
#include "hud.h"
#include "texture.h"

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

extern int frameNm;

extern _texture *crystalTex[4];         // the coloured gem of each player
extern float bustAlpha;
extern char hudBustCovered;
extern char hudNetWaiting;
extern const char D_00484B80[];         // "HUD Run"
extern const char D_0046A7F0[];         // "HUD Draw"
extern const char D_00484B30[];         // "hud.lmp"
extern const char D_0046A800[];         // "playerred.tex"
extern const char D_0046A810[];         // "playergreen.tex"
extern const char D_0046A820[];         // "playeryellow.tex"
extern const char D_0046A838[];         // "playerblue.tex"
void engineAddTask(void (*task)(), int priority, char *name, int flags);

// Starts the HUD: its run and draw tasks, and the gem textures of the four players.
void HUDInit(void)
{
    engineAddTask(HUDRunFrame, 0x32, (char *)D_00484B80, 0);
    engineAddTask(HUDDrawFrame, 0x33, (char *)D_0046A7F0, 1);
    crystalTex[0] = (_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A800);
    crystalTex[1] = (_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A810);
    crystalTex[2] = (_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A820);
    crystalTex[3] = (_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A838);
    bustAlpha = 1.0f;
    hudBustCovered = 0;
    hudNetWaiting = 0;
}

// Pays the gold numbers that are still flying and everything still counting up, at once, and clears the gold effects.
void hudFinishGold(void)
{
    for (int i = 0; i < 8; i++) {
        if (goldNumber[i].amount) {
            int amount = goldNumber[i].amount;
            goldNumber[i].amount = 0;
            player[(int)goldNumber[i].player].gold += amount;
        }
    }
    for (int p = 0; p < 4; p++) {
        if (countUp[p] > 0) {
            int amount = countUp[p];
            countUp[p] = 0;
            player[p].gold += amount;
        }
    }
    for (int p = 0; p < 4; p++) {
        playerGettinIt[p] = 0;
        goldAlpha[p] = 0;
    }
}

extern int controlPaused;               // frames the pad is dead for after a message opens
extern unsigned short *title;           // the help window's texts
extern unsigned short *body;
extern int nmPlayersAlive;
extern int playersAlive[4];
extern const char D_00484B38[];         // "fx.lmp"
extern const char D_0046A628[];         // "butn_message.anm"
int soundMakeSequenceUnpausable(int seq);

// Opens the help window with a title and a body text for player `p` (everyone when -1): in a network game only when a local
// player is alive to answer, and that player is told to stay busy. A sound plays.
void hudAddHelpMessage(int p, unsigned short *titleText, unsigned short *bodyText)
{
    int show = 0;
    if (p == -1 || netPlayerIsLocal(p)) {
        if (netNetworkMode) {
            for (int i = 0; i < nmPlayersAlive; i++) {
                if (netPlayerIsLocal(playersAlive[i])) {
                    msgHudSetPlayerBusy(playersAlive[i], 1);
                    show = 1;
                    break;
                }
            }
        } else {
            show = 1;
        }
        if (show) {
            soundMakeSequenceUnpausable(
                soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A628), 0, 1.0f));
            coreInterfaceFlare(0);
            helpMessageOn = 1;
            title = titleText;
            body = bodyText;
            controlPaused = 0x5A;
        }
    }
}

// Moves the gold: a number that has flown for 43 frames is added to its player's counter-up, and every counter-up pays an
// eighth of what is left into the player's gold each frame.
void runGold(void)
{
    for (int i = 0; i < 8; i++) {
        if (goldNumber[i].amount && (frameNm - goldNumber[i].frame) * 3 >= 0x80) {
            countUp[(int)goldNumber[i].player] += goldNumber[i].amount;
            goldNumber[i].amount = 0;
        }
    }
    for (int p = 0; p < 4; p++) {
        if (countUp[p] > 0) {
            int step = (countUp[p] + 7) >> 3;
            player[p].gold += step;
            countUp[p] -= step;
        }
    }
}

extern int fadeTimer[4][7];             // per player: the countdowns of the fading HUD icons
extern const char D_0046A948[];         // "menu_spell_assign.anm"

// How many fading icons of player `p` are showing besides icon `which` (icons 4-6 are not counted while the one they stand
// beside, 1-3, is showing).
int hudGetFadeIconPos(int p, int which)
{
    int count = 0;
    for (int i = 0; i < 7; i++) {
        if (fadeTimer[p][i] == 0)
            continue;
        if (i == 5 && fadeTimer[p][2])
            continue;
        if (i == 4 && fadeTimer[p][1])
            continue;
        if (i == 6 && fadeTimer[p][3])
            continue;
        if (which != i)
            count++;
    }
    return count;
}

// Tells the other machines that the local player is leaving: the number of the first local player.
void msgHudPlayerExit(void)
{
    unsigned char buf[0x190];
    if (netNetworkMode && nmPlayers >= 2) {
        unsigned char *w = buf;
        int p = 0;
        while (p < nmPlayers && !netPlayerIsLocal(p))
            p++;
        *w++ = 5;
        *w++ = p;
        netSendMessage(hudMsgHandle, buf, w - buf);
    }
}

// Binds the quick-spell button `slot` (0 or 1) of player `p` to `spell`; when the other button already holds that spell the
// two swap.
void hudAssignQuickSpell(int p, int slot, int spell)
{
    PlayerGold *g = &player[p];
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A948), 0, 1.0f);
    if (slot == 0) {
        if (g->f5C1D == spell)
            g->f5C1D = g->f5C1C;
        g->f5C1C = spell;
    } else {
        if (g->f5C1C == spell)
            g->f5C1C = g->f5C1D;
        g->f5C1D = spell;
    }
}

extern struct pad netLocalPad[4];
extern int padAcceptButton;
extern short gameDeathTimerSingle[4];   // frames until a dead player's respawn
extern char cutMode;
extern const char D_0046AA80[];         // "netCamToggle"
int DLG_Active(void);
int playerGetMarkerColor(int p, int alpha);

// While every local player is dead, the camera follows another player: draws that player's name and, when there is a choice,
// a hint for the accept button that picks the next one.
void doNetCamToggle(void)
{
    unsigned short text[0x80];
    if (netNetworkMode) {
        int p = 0;
        while (p < nmPlayers && !netPlayerIsLocal(p))
            p++;
        if (player[p].hp == 0.0f && (!player[p].creature || gameDeathTimerSingle[p] == 0)) {
            if (nmPlayersAlive) {
                gameCam->ChangeNetCam(0);
                if (!DLG_Active() && !cutMode) {
                    if (netLocalPad[p].pressed & padAcceptButton)
                        gameCam->ChangeNetCam(1);
                    fontStart(defaultFont, 6, playerGetMarkerColor(gameCam->GetTargetNum(), 0x80), -1);
                    fontPrintCentered(0x140, 0x160, player[gameCam->GetTargetNum()].name, 10000);
                    if (nmPlayersAlive >= 2) {
                        fontColor(0x804D4D4D, -1, 0);
                        usprintf(text, textGetString((char *)D_0046AA80), (float)padAcceptButtonFontChar, 0, 0, 0, 0, 0, 0, 0);
                        fontPrintCenteredu(0x140, 0x174, text, 1000000);
                    }
                    fontEnd();
                }
            }
        }
    }
}

extern int netTrouble;                  // frames the connection has been bad for
extern char netKickedOut;
extern int coreLoading;
extern int drawFrameNm;
extern int gameBailFromGameLoop;
extern const char D_0046A790[];         // "noconnect.tex"
extern const char D_0046A7A0[];         // "netMessageLostConnection"
extern const char D_0046A7C0[];         // "netMessageKickedOut"
extern const char D_0046A7D8[];         // "netMessageHostGone"
void gameNetKick(int p);
int netPlayerIsConnected(int p);
void drawGold(void);
void runHUD(int p);
void helpfulMessagesDraw(void);
void drawBust(void);
void drawCompass(void);
void hudRunNoControllers(int p);

// Shows `key`'s text as the information message for 300 frames, over any screen.
inline void showNetMessage(const char *key)
{
    ustrcpy(infoMessage, textGetString((char *)key));
    infoMessageTimer = 300;
    infoMessageAlways = 1;
}

#ifdef NONMATCHING
// Draft, 127/128 aligned, same size: the one difference is the second branch of the `!coreLoading && !cutMode` test, a
// branch-likely in ours (retail's plain `bnez` carries the copy of the `netNetworkMode` load in its delay slot); `!(a || b)`
// compiles the same.
// The HUD of the frame: gold, every player's HUD, the help windows, the bust and compass, the camera hint of dead
// players and the "no controller" message; and, in a network game with trouble, the lost-connection icon and the messages that
// end the game when the connection is gone for good.
void HUDDrawFrame(void)
{
    drawGold();
    for (int i = 0; i < nmPlayers; i++)
        runHUD(i);
    helpfulMessagesDraw();
    drawBust();
    drawCompass();
    doNetCamToggle();
    if (!coreLoading && !cutMode)
        hudRunNoControllers(nmPlayers);
    if (netNetworkMode && netTrouble) {
        if (drawFrameNm & 0x20) {
            _texture *tex = (_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A790);
            textureDrawColor(tex, 0x140 - tex->width / 2, 0xE0 - tex->height / 2, 7, 0x80808080);
        }
        if (netTrouble > 0x4B0)
            showNetMessage(D_0046A7A0);
        if (netKickedOut)
            showNetMessage(D_0046A7C0);
        if (!netPlayerIsConnected(0))
            showNetMessage(D_0046A7D8);
        if (netTrouble > 0x708 || (netTrouble > 0x258 && (netKickedOut || !netPlayerIsConnected(0)))) {
            gameNetKick(0);
            gameBailFromGameLoop = 1;
        }
    }
}
#endif

extern "C" float powf(float, float);

// Draws a filled rectangle with rounded sides: one row at a time, each row pulled in from both sides by a power of how far it
// is from the middle (0 at the middle, 12.35 at the top and bottom).
void hudSmoothRectangle(int x1, int y1, int x2, int y2, int color, int flags)
{
    int width = x2 - x1;
    int height = y2 - y1;
    int half = height / 2;
    for (int i = 0; i < height; i++) {
        float t = (float)(i - half) / (float)half;
        if (t < -1.0f)
            t = -1.0f;
        if (t > 1.0f)
            t = 1.0f;
        int d = (int)(powf(fabsf(t), 3.358858824f) * 12.34985352f);
        int inner = width - d * 2;
        rectangleDraw(x1 + d, y1 + i, x1 + d + inner, y1 + i + 1, color, flags);
    }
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

extern char drawBustOn;
extern char drawBustTexName[];
extern unsigned short drawBustTitle[];
extern int drawBustCur;
extern int drawBustMax;
extern "C" char *strcpy(char *dst, const char *src);

#ifdef NONMATCHING
// Draft, 39/43 aligned, same size: the same camera-mode `xori` difference as hudShowCompass (`!(f34 ^ 1)` is folded back into
// `== 1` by the compiler, so retail's form is something else).
// Puts a character's bust on screen for a few frames: its picture, its name and a counter (`cur` of `max`).
void hudShowBust(char *tex, unsigned short *name, int cur, int max)
{
    if (!hudNoDraw && !interfaceOn && gameCam->f34 == 1 && !coreLoadingScreenRunning && !gameNoDraw) {
        drawBustOn = 5;
        strcpy(drawBustTexName, tex);
        ustrcpy(drawBustTitle, name);
        drawBustCur = cur;
        drawBustMax = max;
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

#ifdef NONMATCHING
// Draft, 38/112 aligned, 0x1c0 vs 0x19c: the corner arithmetic is retail's (`x + 10` and `knob + 10` as named sums, the
// `x + 1 + k + 4` left unfolded), but retail has more values live across the four calls and spills h, the colour and the result
// pointer to the stack, which ours keeps in registers. Draws a slider at (x, y) of width w and height h, its knob a fraction of
// the way along, and reads the pad `p` (-1 for none): left (0x408000) sets *change to -1, right (0x802000) to 1 (right wins); returns *change.
int hudRunSlider(int x, int y, int w, int h, int layer, unsigned int color, float frac, int *change, int p)
{
    int knob = (int)((w - 20) * frac);
    int half = h / 2;
    int mid = y + half;
    int left = x + 10;
    int k = knob + 10;
    int kx = left + knob;
    rectangleDraw(kx - 4, mid - 12, x + 4 + k, mid + 12, layer, 0x80606060);
    rectangleDraw(kx - 3, mid - 11, x + 1 + k + 4, y + (half + 12) + 1, layer, 0x40000000);
    rectangleDraw(left, mid - 1, x + w - 10, mid + 1, layer, (color >> 24) << 24);
    rectangleDraw(x, y, x + w, y + h, layer, color);
    *change = 0;
    // netlobby.h declares the four pads as one PadInfo
    if (p != -1) {
        if (((struct pad *)&pad)[p].repeat & 0x408000)
            *change = -1;
        if (((struct pad *)&pad)[p].repeat & 0x802000)
            *change = 1;
    }
    return *change;
}
#endif

extern char powerOffMode;
extern char playerSelectCount;
extern int frontEndRunning;
extern char hudNoController;
extern const char D_00484B78[];         // "kelsel2"
extern const char D_0046A750[];         // "controllerOutMsg"
extern const char D_0046A700[];         // "frontend.lmp"
extern const char D_0046A710[];         // "gamefontsmall.fnt"
extern "C" int strcmp(const char *a, const char *b);

// Tells the player(s) a controller was pulled out: the first n pads (only pad 0 on the network, and the character-select
// count on "kelsel2") are checked and the last silent one is named in a message box.
void hudRunNoControllers(int n)
{
    if (powerOffMode)
        return;
    if (!strcmp(&levelName[0x51], D_00484B78))
        n = playerSelectCount;
    // netlobby.h declares the four pads as one PadInfo
    int out = -1;
    if (netNetworkMode) {
        if (((struct pad *)&pad)[0].timeout == 0)
            out = 0;
    } else {
        for (int i = 0; i < n; i++) {
            if (((struct pad *)&pad)[i].timeout == 0)
                out = i;
        }
    }
    if (out >= 0) {
        unsigned short text[0x190];
        usprintf(text, textGetString((char *)D_0046A750), (float)(int)((struct pad *)&pad)[out].name, 0, 0, 0, 0, 0, 0, 0);
        Font *font = frontEndRunning ? (Font *)lumpFindResource((char *)D_0046A700, (char *)D_0046A710) : mediumFont;
        fontStart(font, 7, 0x801E6464, -1);
        int lines = fontPrintWrapCenteredu(0x140, 0xC8, text, 0x190, -0x64, 0x244, 0x15);
        fontEnd();
        textureDrawBorder(0x70, 0xC0, 0x1A0, lines + 0x15, 7, 0x80808080, frontEndRunning ? (char *)D_0046A700 : 0, 0, 0);
        hudNoController = 1;
    } else
        hudNoController = 0;
}

extern Font *smallFont;

#ifdef NONMATCHING
// Draft, 43/177 identical (107 aligned), same size: the logic is retail's but the allocation is not: retail keeps the title height in
// s3 and reuses s0 (the dead alpha parameter) for the body height, ours spills the title height to the stack and the parameters
// land in other saved registers. Shows a message box in the middle of the screen: a title, a body text (centred under it, or
// in the middle of a box of fixed height) and a footer, the box sized to the texts (the texts are first printed outside the
// clip to measure them) and drawn with the border texture; `alpha` fades the whole box.
void hudShowMsg(unsigned short *title, unsigned short *body, unsigned short *footer, int alpha, int width, int fixedHeight)
{
    int w = width ? width : 0x208;
    Font *font = frontEndRunning ? (Font *)lumpFindResource((char *)D_0046A700, (char *)D_0046A710) : smallFont;
    unsigned int a = alpha << 24;
    fontStart(font, 6, a | 0x323C3C, -1);
    int titleH = 0;
    if (title && !fixedHeight)
        titleH = fontPrintWrapCenteredu(0x140, 0xD4, title, w - 0x32, 0x64, 0x64, 0x11);
    int bodyH = 0;
    if (body)
        bodyH = fontPrintWrapCenteredu(0x140, 0xD4, body, w - 0x32, 0x64, 0x64, 0x11);
    int textH = fixedHeight;
    if (body && !fixedHeight)
        textH = bodyH;
    int total = titleH + textH;
    int h = total + (footer ? 0x55 : 0x44);
    int top = 0xE1 - h / 2;
    if (title) {
        fontColor(a | 0x1E6464, -1, 0);
        fontPrintWrapCenteredu(0x140, top, title, w - 0x32, -0x64, 0x244, 0x11);
    }
    if (body) {
        fontColor(a | 0x323C3C, -1, 0);
        if (!fixedHeight)
            fontPrintWrapCenteredu(0x140, top + titleH + 0x11, body, w - 0x32, -0x64, 0x244, 0x11);
        else
            fontPrintWrapCenteredu(0x140, 0xD4 - bodyH / 2, body, w - 0x32, -0x64, 0x244, 0x11);
    }
    if (footer) {
        fontColor(a | 0x3C4646, -1, 0);
        fontPrintCenteredu(0x140, h / 2 + 0xBB, footer, 1000000);
    }
    fontEnd();
    textureDrawBorder(0x140 - w / 2, 0xDC - h / 2, w, h, 6, a | 0x808080, (char *)D_0046A700, 0, 0);
}
#endif

#include "player.h"
void givePlayerFeat(long long feat, int p, int slot);
int playerGetSkillRank(int p, int skill);

// Puts `spell` into slot `slot` of the spell book of player `p`: a skill (`kind` 1) or a feat. The spell already sitting in
// another slot of the first eight moves to the slot being left (given again as skill or feat). The slot's skill is read as
// `unsigned short` (retail's lhu + sll/sra test), and `old` is declared before `other`: that order gives retail's allocation
// (rasolve had said it was allocation only).
void hudAssignSpellBookSpell(int p, int slot, int kind, long spell)
{
    PlayerGold::SkillSlot *dst = &player[p].skillSlots[slot];
    int found = -1;
    for (int i = 0; i < 8; i++) {
        if (kind == 1) {
            if (player[p].skillSlots[i].skill == spell)
                found = i;
        } else {
            if (player[p].skillSlots[i].feat == spell)
                found = i;
        }
    }
    if (found != -1) {
        unsigned short old = dst->skill;
        PlayerGold::SkillSlot *other = &player[p].skillSlots[found];
        other->feat = -1;
        other->skill = old;
        if ((short)old != -1) {
            if (strstr(dst->name, "newstyle")) {
                strcpy(other->name, "newstyle");
                other->kind = skills[dst->skill]->f08;
                other->active = playerGetSkillRank(p, dst->skill);
            } else
                givePlayerFeat(0x20000, p, found);
        }
    }
    if (kind == 1) {
        strcpy(dst->name, "newstyle");
        for (int i = 0; i < 8; i++) {
            if (player[p].timers()[i].id == spell)
                player[p].timers()[i].id = 0;
        }
        dst->skill = spell;
        dst->kind = skills[(int)spell]->f08;
        dst->active = playerGetSkillRank(p, spell);
    } else
        givePlayerFeat(spell, p, slot);
    if (netPlayerIsLocal(p))
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A948), 0, 1.0f);
}

#include "gameobject.h"
extern const char D_0046A590[];         // "MSG RECV:  Set player %d to busy=%d, countdown=%d\n"
extern const char D_0046A5C8[];         // "netMessagePlayerExit"
extern char recallOn;
extern int gameControlPaused;
extern int gamePause;
extern char particlesPaused;
void netBlankControllerButtons(int p, int a, int b);
void debugRecall(int n);
void debugClearStartMenu(void);
int soundGetStreamPlayStatus(int stream);
void soundFadeStream(int stream);
void netDisconnectPlayer(int p);

// Reads a value of type T from the message and steps over it.
#define MSG_READ(T) (*(T *)(p += sizeof(T), p - sizeof(T)))

void hudAssignSpellBookSpell(int p, int slot, int kind, long spell);

// The HUD messages: 0 quick spell, 1 spell book spell, 2 a player is busy in a menu (its controls are blanked for a moment
// when it stops being), 3 recall, 4 a savepoint is activated, 5 a player leaves, 6 a new level name.
void hudMsgCallback(unsigned char *p, int n)
{
    switch (MSG_READ(signed char)) {
    case 0: {
        int a = MSG_READ(signed char);
        int b = MSG_READ(signed char);
        int c = MSG_READ(signed char);
        hudAssignQuickSpell(a, b, c);
        break;
    }
    case 1: {
        int pl = MSG_READ(signed char);
        int slot = MSG_READ(signed char);
        p++;
        int kind = MSG_READ(int);
        long spell = MSG_READ(long);
        hudAssignSpellBookSpell(pl, slot, kind, spell);
        break;
    }
    case 2: {
        int pl = MSG_READ(signed char);
        int busy = *(signed char *)p;
        scePrintf(D_0046A590, pl, busy, player[pl].f5DA0);
        Creature *c = player[pl].creature;
        if (c) {
            if (busy) {
                c->flags |= 0x400000;
                player[pl].f5DA0 = 0;
                if (busy >= 2)
                    player[pl].creature->flags |= 0x800000;
            } else {
                netBlankControllerButtons(pl, 0x3C, 0xF0);
                player[pl].f5DA0 = 10;
                player[pl].creature->flags &= ~0x800000;
            }
        }
        break;
    }
    case 3:
        if (!DLG_Active()) {
            debugRecall(*(signed char *)p);
            if (recallOn)
                gameNetKick(0);
        }
        break;
    case 4:
        ((Savepoint *)*(int *)(p + 3))->saveActivate();
        break;
    case 5: {
        int pl = *(signed char *)p;
        if (!netPlayerIsLocal(pl)) {
            Creature *c = player[pl].creature;
            if (c) {
                c->flags &= ~0x400000;
                if (player[pl].hp > 0.0f) {
                    c->msg_hurt(100000000.0f, 0, 0x20000040);
                    ((Player *)player[pl].creature)->playerDamageHandler();
                }
            }
            unsigned short text[0x100];
            ustrcpy(text, (char *)&player[pl]);
            ustrcat(text, textGetString((char *)D_0046A5C8));
            hudSetInfoMessage(text, 300, -1, 0);
            netDisconnectPlayer(pl);
        }
        break;
    }
    case 6:
        strcpy(levelName, (char *)p);
        levelName[0x50] = -1;
        debugClearStartMenu();
        gameControlPaused = 0x3C;
        gamePause = 0;
        particlesPaused = 0;
        if (soundGetStreamPlayStatus(0) & 0x40)
            soundFadeStream(0);
        break;
    }
}

extern const char D_0046A768[];         // "jumpgate"
extern const char D_0046A778[];         // "*inventoryOnNotify"
extern int levelUpFade[4];
void inventoryStart(int p, int levelUp);
void givePlayerExperience(int p, int amount);
int jumpGateJumping(void);
int engineTaskActive(char *name);
int scriptStart(char *name);
extern char drawCompassOn;
extern char drawBustOn;
extern char MC_Debug;

#ifdef NONMATCHING
// Draft, 180/191 identical, same size: retail tests the camera mode with `xori` + `bnezl` (as in hudShowCompass) and its `continue`
// branches of the checks before the first call land on the loop's increment with `addiu s3,s3,1` in the delay slot, where ours
// jump to the block that reloads nmPlayers. Runs the HUD once a frame: the gold, the countdown of the information message (and the bust
// hidden when four players share the screen), and for each player whose button 0x100 was pressed (and the game is in a state
// that allows it) opens the inventory (at the level-up page when points are to be spent) and tells the script; with MC_Debug
// a pad shortcut hands out gold and experience; and the bust and compass countdowns.
void HUDRunFrame(void)
{
    runGold();
    if (!hudNoDraw && !coreLoading && infoMessageTimer > 0) {
        infoMessageTimer--;
        if (nmPlayers == 4 && !netNetworkMode)
            hudBustCovered = 1;
    }
    struct pad *pads = (struct pad *)&pad;      // netlobby.h declares the four pads as one PadInfo
    for (int p = 0; p < nmPlayers; p++) {
        if (!(netLocalPad[p].pressed & 0x100))
            continue;
        if (netLocalPad[p].buttons & 0x80)
            continue;
        if (interfaceOn)
            continue;
        if (gameIsPaused())
            continue;
        if (gameCam->f34 != 1)
            continue;
        if (cutMode)
            continue;
        if (hudNetWaiting)
            continue;
        Creature *c = player[p].creature;
        if (c && ((Player *)c)->f530)
            continue;
        if (jumpGateJumping())
            continue;
        if (engineTaskActive((char *)D_0046A768))
            continue;
        if (recallOn)
            continue;
        c = player[p].creature;
        if (!c)
            continue;
        if (c->flags & 0x400000)
            continue;
        if (!(c->flags & 8) && player[p].hp > 0.0f) {
            if (player[p].level > player[p].f058) {
                inventoryStart(p, 1);
                levelUpFade[p] = 0;
            } else
                inventoryStart(p, 0);
        }
        for (int q = 0; q < nmPlayers; q++) {
            if (player[q].pages[0].used > 0)
                scriptStart((char *)D_0046A778);
        }
    }
    if (MC_Debug && (pads[0].pressed & 0x4000)) {
        if (pads[0].buttons & 8) {
            player[0].gold = 0x16E360;
            for (int i = 0; i < nmPlayers; i++)
                givePlayerExperience(i, 0x4E20);
        }
    }
    if (drawBustOn)
        drawBustOn--;
    if (drawCompassOn)
        drawCompassOn--;
}
#endif

#include "math3d.h"
#include "world.h"
extern int validLocalPlayer;
extern const char D_0046A9F8[];         // "compass.lmp"
extern const char D_0046AA08[];         // "compass.vif"
extern const char D_0046AA18[];         // "compass.tex"
void matRot(Matrix34 *m, int axis, short angle);
void matIdent(Matrix34 *m);
void modelSetNoZRead(void);
void modelResetOptionalParams(void);

#ifdef NONMATCHING
// Draft, 1/213 identical (152 aligned), 0x344 vs 0x354: the calls and their arguments are retail's; the frame is 16 bytes smaller
// (retail gives each by-value Point3 argument of modelDraw its own temporary and keeps the address of the offset in a register),
// and the saved registers hold the lump names in another order. Draws the compass arrow in front of the camera, turned towards the point the compass shows (twice,
// the second time without the local lights), and its label under it; only for a local player with a body and no dialog open.
void drawCompass(void)
{
    Matrix44 view;
    Matrix34 m;
    Point3 ofs;
    Point3 at;
    ofs.x = -0.114f;
    ofs.y = 0.157f;
    ofs.z = -5.75479f;
    if (!localNmPlayersAlive || validLocalPlayer == -1 || !player[validLocalPlayer].creature || DLG_Active() || !drawCompassOn)
        return;
    view = worldViewMatrix;
    matTrans(&view, 0.0f, 0.0f, 0.0f);
    matUntransform(&at, &view, &ofs);
    at.x += worldCameraPos.x;
    at.y += worldCameraPos.y;
    at.z += worldCameraPos.z;
    matIdent(&m);
    matTrans(&m, at.x, at.y, at.z);
    Creature *c = player[validLocalPlayer].creature;
    matRot(&m, 2, (short)(iatan2(c->pos.y - drawCompassPoint.y, c->pos.x - drawCompassPoint.x) - 0x8000));
    modelSetNoZRead();
    _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_0046A9F8, (char *)D_0046AA08);
    _texture *tex = (_texture *)lumpFindResource((char *)D_0046A9F8, (char *)D_0046AA18);
    Point3 scale1(0.0f, 0.0f, 1.0f);
    modelDraw(model, tex, 5, scale1, &m, 0, -1, 0, 0);
    modelResetOptionalParams();
    lightDisableVolumetricLighting();
    lightDisableLocalLights();
    model = (_modelHeader *)lumpFindResource((char *)D_0046A9F8, (char *)D_0046AA08);
    tex = (_texture *)lumpFindResource((char *)D_0046A9F8, (char *)D_0046AA18);
    Point3 scale2(0.0f, 0.0f, 1.0f);
    modelDraw(model, tex, 5, scale2, &m, 0, -1, 0, 0);
    modelResetOptionalParams();
    lightResetOptionalParams();
    fontStart(smallFont, 5, 0x632F6159, -1);
    fontPrintWrapCenteredu(0x41, 0x18A, drawCompassTitle, 0x83, -0x64, 0x1F4, 0x12);
    fontEnd();
}
#endif

extern int bossMeterCurrent;            // the boss's health, bossMeterMax its largest value so far
extern int bossMeterMax;
extern int bossMeterAlpha;
extern char bossMeterName[];            // the text key of the boss's name
extern const char D_00484B30[];         // "hud.lmp"
extern const char D_0046A600[];         // "bossmeter.tex"
extern const char D_0046A610[];         // "bossmeter_pal.tex"
extern const float D_00480610;
void textureSmoothBorder(int x, int y, int w, int h, int a, unsigned int color, int b, int c, int d);
int fontStringSizeu(Font *f, unsigned short *text, int arg);

#ifdef NONMATCHING
// Draft, 145/240 aligned (0x3bc vs 0x3c8: retail holds 6 and 7 in saved registers for the two message-style uses, and the
// `infoMessageAlways` test is made before the timer test's frame). Draws the HUD's information message (fading in and out with its timer) and, while a boss is
// fighting, its name and health meter: a bar whose width is the health's share (fading out after the death), under the meter
// texture (the Japanese one has its own, wider texture).
void helpfulMessagesDraw(void)
{
    static int messageAlpha;
    static char bossInitFlag;
    static short lastBossHealth;
    if (infoMessageTimer > 0 && (!hudNoDraw || infoMessageAlways)) {
        int a = infoMessageTimer < 0x20 ? infoMessageTimer * 4 : messageAlpha + 3;
        messageAlpha = a;
        if (a > 0x80) {
            messageAlpha = 0x80;
            a = 0x80;
        }
        fontStart(defaultFont, infoMessageAlways ? 7 : 6, (a << 24) | 0x1E6464, -1);
        fontPrintCenteredu(0x140, 0x4E, infoMessage, 1000000);
        fontEnd();
        int w = fontStringSizeu(defaultFont, infoMessage, 1000000);
        if (w > 300)
            w = 300;
        textureSmoothBorder(300 - w / 2, 0x4C, w + 0x28, 0x20, infoMessageAlways ? 7 : 6, (messageAlpha / 2) << 24, 0, 0, 0);
    }
    if (hudNoDraw || interfaceOn || gameCam->f34 != 1)
        return;
    int cur = bossMeterCurrent;
    bossMeterMax = bossMeterMax < cur ? cur : bossMeterMax;
    int alpha = bossMeterAlpha;
    if (!(cur > 0 && bossMeterMax > 0) && alpha <= 0) {
        bossInitFlag = 0;
        return;
    }
    if (cur <= 0) {
        alpha -= 3;
        bossMeterCurrent = 0;
        bossMeterAlpha = alpha;
    }
    fontStart(smallFont, 5, (alpha << 24) | 0x464646, -1);
    fontPrintCenteredu(0x140, 0x198, textGetString(bossMeterName), 1000000);
    fontEnd();
    float share = (float)cur / (float)bossMeterMax;
    int bar = (int)(share * 203.0f);
    int left = 0xDA;
    if (language == 3 || language == 4) {
        left = 0xA2;
        bar = (int)(share * D_00480610);
    }
    if (bossInitFlag) {
        unsigned int color = cur < lastBossHealth ? 0x808080 : 0x181850;
        rectangleDraw(left, 0x19E, left + bar, 0x1AD, 5, (bossMeterAlpha << 24) | color);
    } else {
        bossMeterAlpha = 0x4E;
        rectangleDraw(left, 0x19E, left + bar, 0x1AD, 5, 0x4E181850);
    }
    static ResourceMap bossMeterTex((char *)D_00484B30, (char *)D_0046A600);
    static ResourceMap bossMeterTexPal((char *)D_00484B30, (char *)D_0046A610);
    if (language == 3 || language == 4)
        textureDrawColor((_texture *)bossMeterTexPal.get(), 0x9E, 0x199, 6, 0x80808080);
    else
        textureDrawColor((_texture *)bossMeterTex.get(), 0xD1, 0x199, 6, 0x80808080);
    bossInitFlag = 1;
    lastBossHealth = (unsigned short)bossMeterCurrent;
}
#endif

extern float coreInterfaceBrightness[4];
extern const char D_00484B68[];         // "yes"
extern const char D_00484B70[];         // "no"
extern const char D_0046A728[];         // "button.tex"
extern const char D_0046A738[];         // "game_butn_browse.anm"
unsigned int colorScale(unsigned int color, float scale);
int fontPrintWrapCenteredu(int x, int y, unsigned short *text, int w, int a, int b, int c);

#ifdef NONMATCHING
// Draft, 288/337 aligned, same size (stack slots agree; retail keeps the font in s1, the brightness address in s2 and the
// yesNoPos address in s0, ours has them in s0/s1/s2 and shares `buttonY - 0x20` in a register, retail recomputes it). Asks `text` with a yes and a no button in a box under it (the title lines print the box's
// height: `y` is the box's top offset, `x` its centre offset, `width` how much wider than 400 it is); player `who` (-1: any local
// player) moves between the two with left/right and answers with the accept button. Returns 0 while open, 1 for yes, 2 for no.
int hudRunYesNo(unsigned short *text, int width, int who, int x, int y)
{
    int yesX = x + 0xD7;
    int noX = x + 0x151;
    int p = who < 0 ? 0 : who;
    int boxW = width + 0x190;
    int top = y + 0x96;
    Font *font = frontEndRunning ? (Font *)lumpFindResource((char *)D_0046A700, (char *)D_0046A710) : mediumFont;
    fontStart(font, 7, colorScale(0x801E6464, coreInterfaceBrightness[p]), -1);
    int lines = fontPrintWrapCenteredu(x + 0x140, top, text, boxW, -100, 0x244, 0x15) + 0x30;
    if (yesNoPos[p] == 1)
        fontColor(colorScale(0x801E6464, coreInterfaceBrightness[p] * 1.4f), -1, 0);
    int buttonY = top + lines;
    fontPrintCenteredu(yesX + 0x28, buttonY - 0x20, textGetString((char *)D_00484B68), 1000000);
    if (yesNoPos[p] == 0)
        fontColor(colorScale(0x801E6464, coreInterfaceBrightness[p] * 1.4f), -1, 0);
    else
        fontColor(colorScale(0x801E6464, coreInterfaceBrightness[p]), -1, 0);
    fontPrintCenteredu(noX + 0x28, buttonY - 0x20, textGetString((char *)D_00484B70), 1000000);
    fontEnd();
    int c = yesNoPos[p] != 1 ? 0x80 : 0xC8;
    char *lump = frontEndRunning ? (char *)D_0046A700 : (char *)D_00484B30;
    textureDrawColor((_texture *)lumpFindResource(lump, (char *)D_0046A728), yesX, buttonY - 0x25, 7,
                     colorScale((c << 16) | (c << 8) | c | 0x80000000, coreInterfaceBrightness[p]));
    c = yesNoPos[p] != 0 ? 0x80 : 0xC8;
    lump = frontEndRunning ? (char *)D_0046A700 : (char *)D_00484B30;
    textureDrawColor((_texture *)lumpFindResource(lump, (char *)D_0046A728), noX, buttonY - 0x25, 7,
                     colorScale((c << 16) | (c << 8) | c | 0x80000000, coreInterfaceBrightness[p]));
    textureDrawBorder(x - boxW / 2 + 0x138, top - 8, boxW + 0x10, lines + 0x10, 7,
                      colorScale(0x80808080, coreInterfaceBrightness[p]), frontEndRunning ? (char *)D_0046A700 : 0, 0, 0);
    if (activeDelay[p] > 0) {
        activeDelay[p]--;
        return 0;
    }
    int pressed;
    if (who == -1) {
        pressed = 0;
        for (int i = 0; i < nmPlayers; i++) {
            if (netPlayerIsLocal(i))
                pressed |= ((struct pad *)&pad)[i].pressed;
        }
    } else
        pressed = ((struct pad *)&pad)[who].pressed;
    if (pressed & 0x802000) {
        if (yesNoPos[p] == 1) {
            yesNoPos[p] = 0;
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A738), 0, 1.0f);
        }
    }
    if (pressed & 0x408000) {
        if (yesNoPos[p] == 0) {
            yesNoPos[p] = 1;
            soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A738), 0, 1.0f);
        }
    }
    if (pressed & (padAcceptButton | 0x80)) {
        int answer = yesNoPos[p] + 1;
        yesNoPos[p] = 0;
        activeDelay[p] = 3;
        coreInterfaceFlare(p);
        return answer;
    }
    return 0;
}
#endif

extern "C" int sprintf(char *dst, const char *fmt, ...);
extern const char D_00484B88[];         // "%c"
void fontPrint(int x, int y, char *text, int color);
void fontPrintu(int x, int y, unsigned short *text, int color);
int MC_Busy(void);
extern InventoryState quickSpellMenu[4];    // the quick spell menu of each player (as a screen)
extern int spellButtonUp[4];            // the pad button each player scrolls the quick spells up with, and down
extern int spellButtonDown[4];
extern const char D_00484B48[];         // "%s"
extern const char D_00484B90[];         // "_name"
extern const char D_00484B98[];         // "?"
extern const char D_0046A8E8[];         // "EmptySpellSlot"
extern const char D_0046A980[];         // "butn_spell_scroll.anm"
extern const char D_0046A998[];         // "RangedTag"
extern const char D_0046A9A8[];         // "MeleeTag"
extern const char D_0046A9B8[];         // "%c%c%c%c"
extern "C" char *strcat(char *dst, const char *src);
void updateCursor(int p, int rows, int cols, int cellH, int cellW, screenStruct *s, int sound);
int hudGetButtonIcon(int button);

#ifdef NONMATCHING
// Draft, 262/459 aligned (0x720 vs 0x72c; `menuAlpha` is retail's static `a` of the function, the x tables are two const arrays
// copied to the stack, retail's string buffer is 0x20 bytes). Draws player p's quick spell
// menu: the three rows (the melee/ranged tag, then the two quick spells, with the buttons that cast them) under a highlight
// whose alpha fades in while the menu is being used, scrolls the selected spell with the quick-spell step and draws a "?" while
// the menu is not set up.
void drawNewQuickSpellMenu(int p)
{
    static int menuAlpha[4];
    const int x1[4] = {0, 0x237, 0x8F, 0x135};
    const int x2[4] = {0, 0x13C, -1, 0xA2};
    InventoryState *s = &quickSpellMenu[p];
    PlayerGold *g = &player[p];
    struct pad *pd = &((struct pad *)&pad)[p];
    int baseX = x1[p];
    int row = s->f18 - 1;
    if (row < 0)
        row = 0;
    int moved = s->f14 == 0;
    signed char *selected = (signed char *)&g->f5C1C;
    if (!gameControlPaused && !DLG_Active() && gameCam->f34 == 1 && !gamePause && !engineTaskActive((char *)D_0046A768) &&
        !MC_Busy()) {
        if (s->f18 == 0)
            ((Player *)g->creature)->playerNewQuickToggle(pd);
        else
            ((Player *)g->creature)->playerNewQuickSpellToggle(pd);
        updateCursor(p, 0, 3, 0, 0x14, (screenStruct *)s, 0);
    }
    if (s->f14)
        moved++;
    if (moved == 2)
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00484B38, (char *)D_0046A980), 0, 1.0f);
    if (menuAlpha[p] > 0) {
        int dx = p == 1 ? -0x5E : 0;
        rectangleDraw(baseX + dx + 0x13, s->f24 + 0x4A, baseX + dx + 0x8C, s->f24 + 0x5C, 1, ((menuAlpha[p] / 2) << 24) | 0x808080);
    }
    int y0 = 0x46, y1 = 0x46, y2 = 0x46;
    for (int i = 0; i < 3; i++) {
        char text[0x20];
        fontStart(smallFont, 3, (menuAlpha[p] << 24) | 0x323C3C, -1);
        int slot = selected[row];
        PlayerGold::SkillSlot *sk = &g->skillSlots[slot];
        bool filled = sk->skill != -1;
        char *key;
        if (i > 0) {
            if (!filled) {
                key = (char *)D_0046A8E8;
            } else {
                sprintf(text, D_00484B48, sk->name);
                strcat(text, D_00484B90);
                key = text;
            }
        } else
            key = (char *)(g->weaponSet ? D_0046A998 : D_0046A9A8);
        unsigned short *label = textGetString(key);
        if (p) {
            int w = fontStringSizeu(defaultFont, textGetString(text), 1000000);
            fontPrintu(x2[p] - w + 0xFC, y2, label, 1000000);
        } else {
            int w = fontStringSizeu(smallFont, textGetString(text), 1000000);
            fontPrintu(0x32, y1, label, 1000000);
            if (i > 0 && filled) {
                PlayerGold::SkillSlot *k = &g->skillSlots[selected[row]];
                if (k->kind == 4)
                    sprintf(text, D_0046A9B8, hudGetButtonIcon(k->f50[0]), hudGetButtonIcon(k->f50[1]),
                            hudGetButtonIcon(k->f50[2]), hudGetButtonIcon(k->f50[3]));
                else
                    sprintf(text, D_00484B88, 0x7B);
                fontPrint(w + 0x34, y0, text, 100000);
            }
        }
        fontEnd();
        y0 += 0x15;
        y1 += 0x15;
        y2 += 0x15;
    }
    if (!gameControlPaused && !DLG_Active() && gameCam->f34 == 1 && !gamePause) {
        int pressed = pd->pressed;
        if ((pressed & spellButtonUp[p]) || (pressed & spellButtonDown[p]) || (pressed & 0x5000)) {
            if (((float *)g->f5C00)[3] == 0.0f)
                menuAlpha[p] = 0;
            g->f5C00[4] = 4;
            ((float *)g->f5C00)[3] = 300.0f;
        }
    }
    int step = g->quickSpellStep;
    if (step == -1 || step == 1) {
        if (menuAlpha[p] == 0x80) {
            if (step == -1) {
                if (--selected[row] < 0)
                    selected[row] = 0xE;
            } else if (++selected[row] >= 0xF)
                selected[row] = 0;
            g->quickSpellStep = 0;
            g->f5C00[2] += step;
        }
    } else
        g->quickSpellStep = 0;
    if (((float *)g->f5C00)[3] == 0.0f)
        g->f5C00[4] = -1;
    float t = ((float *)g->f5C00)[3];
    menuAlpha[p] += g->f5C00[4] * 4;
    ((float *)g->f5C00)[3] = t - 1.0f;
    if (menuAlpha[p] > 0x80)
        menuAlpha[p] = 0x80;
    else if (menuAlpha[p] < 0)
        menuAlpha[p] = 0;
    if (g->f5C16 == 0) {
        fontStart(smallFont, 6, (menuAlpha[p] << 24) | 0x404040, -1);
        fontPrint(baseX + 0x14, 0x5B, (char *)D_00484B98, 100000);
        fontEnd();
    }
}
#endif

extern const char D_0046AA28[];         // "bust.lmp"
extern const char D_0046AA38[];         // "frame.tex"
extern const char D_0046AA48[];         // "fieldmeter.tex"
extern const char D_0046AA58[];         // "bar_yellow0%d.tex"
extern const char D_0046AA70[];         // "fieldnumber.tex"
void fontPrintCentered(int x, int y, char *text, int color);
extern const char D_00484B58[];         // "%d"
void textureDrawSuperColor(_texture *t, int x, int y, int a, unsigned int color, int x1, int y1, int x2, int y2, char flipU,
                           char flipV);

#ifdef NONMATCHING
// Draft, 323/351 aligned (0x578 vs 0x584: the fade's clamp compiles to a copy and a nop before the branch where retail has
// the copy in the branch's delay slot; the clamp as a ternary or an if/else store gives 0x568/0x570). Draws the portrait of a speaker (or a boss's or a player's bust) at the corner for the number of
// players: the picture in a frame with a title above, then either a meter of how much of `drawBustMax` is `drawBustCur`
// (its bar animated by the frame number) or just the number; the whole thing fades in while uncovered and out while covered.
void drawBust(void)
{
    char text[0x100];
    if (!drawBustOn)
        return;
    float a = bustAlpha;
    if (hudBustCovered)
        a -= 0.0844495f;
    else
        a += 0.0844495f;
    bustAlpha = a;
    if (a > 1.0f) {
        a = 1.0f;
        bustAlpha = a;
    }
    if (a < 0.0f) {
        a = 0.0f;
        bustAlpha = a;
    }
    if (drawBustCur < 0)
        drawBustCur = 0;
    hudBustCovered = 0;
    int x, y;
    if (nmPlayers == 3) {
        x = 0x15D;
        y = 0x16;
    } else if (nmPlayers < 3) {
        x = 0x10B;
        y = 0x17;
    } else {
        x = 0x10B;
        y = 0x4B;
    }
    fontStart(smallFont, 6, ((unsigned int)(bustAlpha * 110.0f) << 24) | 0x395F6B, -1);
    if (drawBustMax == -1) {
        fontPrintu(x + 0x18, y + 0x18, drawBustTitle, 1000000);
        fontColor(((unsigned int)(bustAlpha * 128.0f) << 24) | 0x395F6B, -1, 0);
        sprintf(text, D_00484B58, drawBustCur);
        fontPrintCentered(x + 0x2B, y + 2, text, 10000);
    } else {
        fontPrintu(x + 0x1C, y + 0x14, drawBustTitle, 1000000);
    }
    fontEnd();
    _texture *frame = (_texture *)lumpFindResource((char *)D_0046AA28, (char *)D_0046AA38);
    _texture *pic = (_texture *)lumpFindResource((char *)D_0046AA28, drawBustTexName);
    if (drawBustMax != -1) {
        _texture *meter = (_texture *)lumpFindResource((char *)D_0046AA28, (char *)D_0046AA48);
        int mx = x + 0xC;
        sprintf(text, D_0046AA58, frameNm / 2 % 10);
        int my = y + 2;
        _texture *bar = (_texture *)lumpFindResource((char *)D_0046AA28, text);
        float fill = (float)drawBustCur / (float)drawBustMax * (float)bar->width;
        int w = (int)(fill >= 0.0f ? fill + 0.5f : fill - 0.5f);
        textureDrawSuperColor(bar, mx + 10, my + 6, 6, ((unsigned int)(bustAlpha * 128.0f) << 24) | 0x808080, mx + 10, my + 6,
                              mx + 10 + w - 2, my + 6 + bar->height, 0, 0);
        textureDrawColor(meter, mx, my, 6, ((unsigned int)(bustAlpha * 128.0f) << 24) | 0x808080);
    } else {
        _texture *number = (_texture *)lumpFindResource((char *)D_0046AA28, (char *)D_0046AA70);
        textureDrawColor(number, x + 0xB, y + 1, 6, ((unsigned int)(bustAlpha * 128.0f) << 24) | 0x808080);
    }
    textureDrawColor(pic, x - pic->width / 2, y + frame->height - pic->height - 3, 6,
                     ((unsigned int)(bustAlpha * 128.0f) << 24) | 0x808080);
    textureDrawColor(frame, x - frame->width / 2, y, 6, ((unsigned int)(bustAlpha * 128.0f) << 24) | 0x808080);
}
#endif

extern unsigned *glistp;
extern int GLISTSIZE;
extern unsigned long long *gstart;
extern char particlesPaused;
extern int gamePause;
extern int gameControlPaused;
extern const char D_0046A858[];         // "Affirmation"
int fontPrintWrapu(int x, int y, unsigned short *text, int w, int a, int b, int c);
void scriptActivatePostAction(void);
void msgHudSetPlayerBusy(char p, char busy);

#ifdef NONMATCHING
// Draft, 314/344 aligned, same size: what is left is the first block (retail stores the 1 of `particlesPaused = 1; gamePause = 1`
// from one register, ours loads two) and the register numbers after it. Runs the help windows: the one for everybody (`helpMessageOn`, which pauses the game on a local
// game and is closed by the accept button of any pad once the window has been up for a moment) drawn in the middle with its
// title, its body and a hint to press the accept button that fades in, or the per-player ones (`multiHelpMessageOn`) drawn on the
// side of the screen of their player, closed by a new press of the accept button of that player.
void helpMessageFrame(void)
{
    if (controlPaused > 0)
        controlPaused--;
    if (helpMessageOn) {
        if (!netNetworkMode)
            gamePause = particlesPaused = 1;
        if (GLISTSIZE - ((unsigned long long *)glistp - gstart) >= 0xBB8) {
            fontStart(mediumFont, 6, colorScale(0x8028444E, coreInterfaceBrightness[0]), -1);
            if (title)
                fontPrintCenteredu(0x144, 0x64, title, 1000000);
            fontColor(colorScale(0x80464646, coreInterfaceBrightness[0]), -1, 0);
            int lines = 0;
            if (body)
                lines = fontPrintWrapu(0x84, 0x82, body, 0x194, 0, 0x1C0, 0x15);
            char text[0x10];
            sprintf(text, D_00484B88, padAcceptButtonFontChar);
            unsigned short *ok = textGetString((char *)D_0046A858);
            int w = fontStringSizeu(mediumFont, ok, 1000000);
            int x = 0x144;
            int alpha = 0x80 - controlPaused * 10;
            if (alpha < 0)
                alpha = 0;
            if (alpha > 0x80)
                alpha = 0x80;
            fontColor(colorScale((alpha << 24) | 0x464646, coreInterfaceBrightness[0]), -1, 0);
            x -= w / 2;
            fontPrint(x - 0x19, lines + 0x8B, text, 100000);
            fontPrintu(x, lines + 0x8B, textGetString((char *)D_0046A858), 1000000);
            fontEnd();
            textureDrawBorder(0x74, 0x5E, 0x1A0, lines + 0x4C, 6, colorScale(0x80808080, coreInterfaceBrightness[0]), 0, 0, 0);
            rectangleDraw(0x7C, 0x66, 0x21C, lines + 0xB9, 6, 0x3F000000);
        }
        if (controlPaused)
            return;
        for (int i = 0; i < nmPlayers; i++) {
            if (netLocalPad[i].pressed & padAcceptButton) {
                helpMessageOn = 0;
                gameControlPaused = 0x3C;
                if (!netNetworkMode)
                    scriptActivatePostAction();
                gamePause = interfaceOn ? gamePause : 0;
                controlPaused = 0x3C;
                particlesPaused = 0;
                for (int j = 0; j < nmPlayersAlive; j++) {
                    if (netPlayerIsLocal(playersAlive[j]))
                        msgHudSetPlayerBusy(playersAlive[j], 0);
                }
            }
        }
        return;
    }
    for (int i = 0; i < nmPlayers; i++) {
        if (!multiHelpMessageOn[i])
            continue;
        int x = multiSide[i] * 320;
        char text[0x10];
        fontStart(mediumFont, 6, colorScale(0x8028444E, coreInterfaceBrightness[i]), -1);
        fontPrintCenteredu(x + 0xA0, 0x64, multiTitle[i], 1000000);
        fontColor(colorScale(0x80464646, coreInterfaceBrightness[i]), -1, 0);
        int lines = fontPrintWrapu(x + 0x24, 0x82, multiBody[i], 0x100, 0, 0x1C0, 0x15);
        sprintf(text, D_00484B88, padAcceptButtonFontChar);
        fontPrint(x + 0x87, lines + 0x87, text, 100000);
        fontPrintu(x + 0xA0, lines + 0x87, textGetString((char *)D_0046A858), 1000000);
        fontEnd();
        textureDrawBorder(x + 0x1A, 0x5E, 0x10C, lines + 0x4C, 6, colorScale(0x80808080, coreInterfaceBrightness[i]), 0, 0, 0);
        rectangleDraw(x + 0x22, 0x66, x + 0x12E, lines + 0xB2, 6, 0x3F000000);
        if (!(((struct pad *)&pad)[i].buttons & padAcceptButton))
            multiRelease[i] = 1;
        if (multiRelease[i] && (((struct pad *)&pad)[i].pressed & padAcceptButton)) {
            gameControlPaused = 0x3C;
            scriptActivatePostAction();
            multiHelpMessageOn[i] = 0;
        }
    }
}
#endif

extern int playerGoldx[4];              // where each player's gold counter is on the screen
extern int playerGoldy[4];
extern int playerGoldIconx[4];          // where each player's gold icon is
extern const char D_00484B58[];         // "%d"
extern const char D_0046A848[];         // "gold03.tex"
void commaString(char *s);
void fontColor(unsigned int color, int a, int b);
int fontStringSize(Font *f, char *text, int arg);

#ifdef NONMATCHING
// Draft, 150/287 aligned (0x47c vs 0x41c: retail keeps the flight's vectors as Point3 temporaries in a 0x140-byte frame, as
// hudGivePlayerGold does; its first loop counts down with a rising pointer). Draws the gold of the screen: every gold number in flight (a flying number is pulled toward its
// player's counter with a drag on its speed and fades after 43 frames), then each local player's gold, with commas, at its
// counter (right-aligned for the right-hand players) while it is showing, and the coin icon under it.
void drawGold(void)
{
    if (gameNoDraw || hudNoDraw)
        return;
    fontStart(defaultFont, 6, 0x804080E4, -1);
    for (int i = 0; i < 8; i++) {
        GoldNumber *g = &goldNumber[i];
        float *pos = (float *)g;
        float *vel = (float *)g + 3;
        if (netPlayerIsLocal(g->player) && g->amount) {
            char text[0x30];
            sprintf(text, D_00484B58, g->amount);
            playerGettinIt[(int)g->player] = 0x3C;
            pos[0] += vel[0];
            pos[1] += vel[1];
            pos[2] += vel[2];
            float dx = (float)playerGoldx[(int)g->player] - pos[0];
            float dy = (float)playerGoldy[(int)g->player] - pos[1];
            float dz = -pos[2];
            vel[0] += dx * 0.006366f;
            vel[1] += dy * 0.006366f;
            vel[2] += dz * 0.006366f;
            vel[0] -= vel[0] * 0.0877659f;
            vel[1] -= vel[1] * 0.0877659f;
            vel[2] -= vel[2] * 0.0877659f;
            int alpha = 0x80 - (frameNm - g->frame) * 3;
            if (alpha > 0x80)
                alpha = 0x80;
            if (alpha < 0)
                alpha = 0;
            fontColor((alpha << 24) | 0x4080E4, -1, 0);
            fontPrint((int)pos[0], (int)pos[1], text, 100000);
        }
    }
    for (int p = 0; p < 4; p++) {
        if (!netPlayerIsLocal(p))
            continue;
        if (playerGettinIt[p]) {
            playerGettinIt[p]--;
            if (goldAlpha[p] < 0x80)
                goldAlpha[p] += 4;
        } else if (goldAlpha[p] > 0) {
            goldAlpha[p] -= 4;
        }
        if (goldAlpha[p] <= 0)
            continue;
        char text[0x30];
        fontColor((goldAlpha[p] << 24) | 0x4080E4, -1, 0);
        sprintf(text, D_00484B58, player[p].gold);
        commaString(text);
        if (p == 1 || p == 3)
            fontPrint(playerGoldx[p] - fontStringSize(defaultFont, text, 100000), playerGoldy[p], text, 100000);
        else
            fontPrint(playerGoldx[p], playerGoldy[p], text, 100000);
    }
    fontEnd();
    for (int p = 0; p < 4; p++) {
        if (goldAlpha[p] > 0)
            textureDrawColor((_texture *)lumpFindResource((char *)D_00484B30, (char *)D_0046A848), playerGoldIconx[p],
                             playerGoldy[p] - 10, 6, (goldAlpha[p] << 24) | 0x808080);
    }
}
#endif

extern "C" float sqrtf(float);

#ifdef NONMATCHING
// Draft, 45/210 aligned, 0x29c vs 0x364: retail builds the screen position, the goal and the direction as Point3 temporaries
// (sp20, sp30, sp40, sp50) through inline Point3 operations, which this version folds away. Gives player `p` gold dropped at `at`: in the first free slot of goldNumber a number starts
// at the drop's place on the screen and flies to the player's counter (a sideways kick of random strength gives it a curve);
// with no free slot, or a drop off the screen, the gold is added at once (the flag marks the off-screen drop). The slot is
// read through its first 0x18 bytes as a position (0x00) and a velocity (0x0C), which hud.h still has as padding.
void hudGivePlayerGold(int p, Point3 at, int amount)
{
    int i = 0;
    while (i < 8 && goldNumber[i].amount)
        i++;
    if (i == 8) {
        player[p].gold += amount;
        return;
    }
    GoldNumber *g = &goldNumber[i];
    float *pos = (float *)g;
    float *vel = (float *)g + 3;
    g->amount = amount;
    g->frame = frameNm;
    g->player = p;
    g->flag21 = 0;
    Point3 screen;
    float w = matTransform(&screen, &worldViewMatrix, &at);
    if (w < 20.0f || fabsf(screen.x) > w * 700.0f || fabsf(screen.y) > w * 300.0f)
        g->flag21 = 1;
    float inv = 1.0f / w;
    screen.x = screen.x * inv * 0.5f;
    screen.y = screen.y * inv;
    screen.z = screen.z * inv;
    pos[0] = screen.x + 320.0f;
    pos[1] = screen.y + 240.0f;
    pos[2] = screen.z;
    pos[2] = 0.0f;
    float dx = (float)playerGoldx[p] - pos[0];
    float dy = (float)playerGoldy[p] - pos[1];
    float dz = -pos[2];
    float len = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
    eRandState = eRandState * 0x19660D + 0x3C6EF35F;
    float kick = ((float)(eRandState >> 16) * (1.0f / 65536.0f) - 0.5f) * 9.0f;
    dx *= len;
    dy *= len;
    vel[0] = dy * kick;
    vel[1] = -dx * kick;
    vel[2] = 0.0f;
}
#endif
