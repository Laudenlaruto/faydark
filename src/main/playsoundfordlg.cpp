// Unit main/playSoundForDlg: dialog state accessors.
#include "net.h"

#include "animationstate.h"

struct DlgOption {              // an answer of the dialog (0x54 bytes)
    char text[0x10];            // 0x00: the key of its text
    char script[0x44];          // 0x10: the name of the script that tells whether it is offered
};

struct DlgPacket {              // a line of the dialog (0x448 bytes)
    char pad00[0x21];
    char text[0x10];            // 0x21: the key of the line's text
    char sound[0x23];           // 0x31: the name of the voice and the animation of the line
    int optionCount;            // 0x54
    DlgOption options[12];      // 0x58
};

extern DlgPacket *curDlg;
extern Creature *dialogCreature;

void *DLG_GetDialogCreature()
{
    if (curDlg != 0) {
        return dialogCreature;
    }
    return 0;
}

struct DlgAnim {                // the two animations of the dialog box (0x10 bytes each)
    void *data;                 // 0x00: allocated while the animation is loaded
    int loading;                // 0x04: 1 while there is an animation file to load
    int size;                   // 0x08: its size
    int soundSize;              // 0x0C: the size of the voice stream
};

struct SoundDialog {            // an entry of the dialog sound table
    char pad00[0x40];
    int start;                  // 0x40: where its animation data starts in the archive
    char pad44[0x90 - 0x44];
    int end;                    // 0x90
};

extern DlgAnim anim_007D0DC8[2];
extern int realDlgPos;
extern char *dialogLumpName;
extern int dialogMutex;
extern int activePlayer;
extern int dlgPos;
extern int optionsShowing;
extern int swooping;
extern int DLG_SwoopMode;
void memFree(void *p);

// Matched by the permuter farm (1 changed lines from the draft).
void DLG_Clear(void) {
    int i;
    for (i = 0; i < 2; i++) {
        if (anim_007D0DC8[i] . data) {
            memFree(anim_007D0DC8[i] . data);
            anim_007D0DC8[i] . data = 0;
        }
    }
    dialogCreature = 0;
    realDlgPos = -1;
    dialogLumpName = 0;
    dialogMutex = 0;
    curDlg = 0;
    activePlayer = 0;
    dlgPos = -1;
    realDlgPos = -1;
    optionsShowing = 0;
    swooping = 0;
    DLG_SwoopMode = 0;
}

extern char animLoadingComplete;
extern char animLoadBuffer;             // the animation slot being loaded
extern char animUseBuffer;              // the slot being played
extern char animStarted;
extern char waitForSound;
extern const char D_00485028[];         // "%s.vag"
extern const char D_00485030[];         // "%s.anm"
extern "C" int sprintf(char *dst, const char *fmt, ...);
void cdProcess(void);
void soundStartDialogStream(int stream, char *name, int volume);
int soundGetDialogSize(char *name);
SoundDialog *soundFindDialog(char *name);
char *soundGetDialogFilename(void);
void cdLoadAsync(char *name, void *dest, char *result, int size, int offset);

// Starts the voice of a dialog line and loads its animation, into the animation slot that is not being played.
void playSoundForDlg(DlgPacket *pkt)
{
    char voice[0x40];
    char animName[0x50];
    while (!animLoadingComplete)
        cdProcess();
    sprintf(voice, D_00485028, pkt->sound);
    soundStartDialogStream(2, voice, 0x2A);
    anim_007D0DC8[animLoadBuffer].soundSize = soundGetDialogSize(voice);
    waitForSound = 1;
    sprintf(animName, D_00485030, pkt->sound);
    SoundDialog *dlg = soundFindDialog(animName);
    if (dlg) {
        int size = dlg->end - dlg->start;
        cdLoadAsync(soundGetDialogFilename(), anim_007D0DC8[animLoadBuffer].data, &animLoadingComplete, size, dlg->start);
        anim_007D0DC8[animLoadBuffer].size = size;
        anim_007D0DC8[animLoadBuffer].loading = 1;
    } else {
        animLoadingComplete = 1;
        anim_007D0DC8[animLoadBuffer].loading = 0;
    }
    animUseBuffer = animLoadBuffer;
    animLoadBuffer = animLoadBuffer == 0;
    animStarted = 0;
}

extern int DLG_StartWithSwoopDone;
extern int dialogMsgHandle;
extern Point3 worldCameraPos;
extern "C" unsigned int strlen(const char *s);
int netPlayerIsLocal(int p);
int netSendMessage(int handle, unsigned char *buf, int len);

// Starts the dialog `name` for the active player: with the network up, the other machines are told which line ("pkt"), who
// talks and where the camera is (position, yaw, pitch), so they can show it too.
void DLG_StartDialog(char *name, DlgPacket *pkt, int extra1, int extra2)
{
    unsigned char buf[0x100];
    gameCam->Update();
    DLG_StartWithSwoopDone = 0;
    if (netPlayerIsLocal(activePlayer) && !curDlg) {
        buf[0] = 0;
        unsigned char *w = buf + 1;
        int len = strlen(name);
        *w++ = len;
        for (int i = 0; name[i]; i++)
            *w++ = name[i];
        while ((int)w & 3)
            *w++ = 0xFF;
        *(DlgPacket **)w = pkt;
        w += 4;
        *w++ = activePlayer;
        *w++ = extra1;
        *w++ = extra2;
        *w++ = 0;
        *(float *)w = worldCameraPos.x;
        w += 4;
        *(float *)w = worldCameraPos.y;
        w += 4;
        *(float *)w = worldCameraPos.z;
        w += 4;
        *(short *)w = gameCam->GetYaw();
        w += 2;
        *(short *)w = gameCam->GetPitch();
        w += 2;
        netSendMessage(dialogMsgHandle, buf, w - buf);
    }
}

extern AnimationHeader *dialogIdleAnimation;
extern const char D_00485050[];         // "talk"
void *objectFindAnimation(GameObject *o, char *name);
void animAddTransitionTo(AnimationState *a, AnimationHeader *h, float t, int mode);
void animAddToEnd(AnimationState *a, AnimationHeader *h, int mode);
#ifdef NONMATCHING
// Exact in tools/match.py with literals (the slot is indexed again for each use, so one base register), but listing it makes the
// full build fail like runAnimation below ("atanhi sits at ... bitoff is 3880 bytes shorter", 0 differing bytes): retail has two
// pool entries for the 0.3 (D_0048069C, D_004806A8) and any float literal of this unit's functions breaks the image. With
// all four pool entries (D_0048069C..A8) as externs the image check passes but the constants are loaded earlier (68/73).
// Retried 2026-12-02: same failure (also with only initAnimation listed).
// Starts the talking animation of the dialog creature: the "talk" animation when the line has no animation file, else the
// animation loaded for it, each followed by the idle one; the playing position is set from the length of the voice.
void initAnimation(void)
{
    if (!dialogCreature)
        return;
    if (!anim_007D0DC8[animUseBuffer].loading) {
        AnimationHeader *talk = (AnimationHeader *)objectFindAnimation(dialogCreature, (char *)D_00485050);
        if (talk) {
            animAddTransitionTo(&dialogCreature->animation, talk, 0.3f, 3);
            if (dialogIdleAnimation) {
                float t = (float)anim_007D0DC8[animUseBuffer].soundSize * 7.29167e-05f * 60.0f;
                animAddTransitionTo(&dialogCreature->animation, dialogIdleAnimation, 0.4f, 3);
                dialogCreature->animation.slots[dialogCreature->animation.count - 1].f18 = -t;
            }
        }
    } else {
        AnimationHeader *loaded = (AnimationHeader *)anim_007D0DC8[animUseBuffer].data;
        animInitAnimation(loaded);
        animAddTransitionTo(&dialogCreature->animation, loaded, 0.3f, 0x26);
        if (dialogIdleAnimation)
            animAddToEnd(&dialogCreature->animation, dialogIdleAnimation, 3);
    }
}
#endif

// runAnimation's function-local `static int lastAmountPlayed` (retail data with no C++ name: a local static here is placed
// wrongly by tools/place_data.py because its gp-relative reference has a named symbol).
extern int lastAmountPlayed asm("lastAmountPlayed.1084");
extern float correction;                // how far the dialog animation is nudged each frame to follow the voice
int animFindComponentWithFlags(AnimationState *a, int flags);
int soundGetStreamAmountPlayed(int stream);
extern "C" float fabsf(float);

#ifdef NONMATCHING
// Exact in tools/match.py (all 76 instructions; `pos` is built in two statements so the allocator gives it a register of its
// own), but listing it makes the full build fail: "loader image differs ... atanhi sits at 0x47caf0 instead of 0x47da18, bitoff
// is 3880 bytes shorter" with 0 differing bytes, whether `lastAmountPlayed` is a local static or the asm-labelled extern below.
// Unexplained (the six float literals are the only data of the object); not listed until that is understood. Retried
// 2026-11-27 with the six pool entries as `extern float D_004806AC..C0`: that no longer matches (71/76 aligned), so literals stay.
// Retried 2026-12-02 with literals: same failure.
// Keeps the dialog creature's talking animation in step with the voice: when the stream's position drifts from the animation's
// by more than a small amount, every playing slot is nudged a little towards it each frame.
void runAnimation(void)
{
    if (!dialogCreature)
        return;
    AnimationState *anim = &dialogCreature->animation;
    if (!anim)
        return;
    int c = animFindComponentWithFlags(anim, 0x20);
    if (c < 0)
        return;
    int played = soundGetStreamAmountPlayed(2);
    if (played != lastAmountPlayed) {
        float sound = (played - 0x400) * 7.29167e-05f;
        float pos = anim->slots[c].f18 * 0.016666666f;
        pos -= 0.07f;
        lastAmountPlayed = played;
        if (fabsf(sound - pos) < 0.02f)
            correction = 0;
        else if (pos < sound)
            correction = 0.1f;
        else
            correction = -0.1f;
    }
    if (correction != 0) {
        for (int i = 0; i < anim->count; i++)
            anim->slots[i].f18 += correction;
    }
}
#endif

struct Font;
extern Font *mediumFont;
extern DlgPacket *dlgArrayPtr;
extern DlgPacket *curDlgStart;
extern float cursorTween;
extern int letterAtATime;
extern int textPageDone;
extern int textBodyChars;
extern int cancelStreamWait;
extern int showOptions;
extern int showMore;
extern int optionIndex;
extern int nextIndex;
extern int scrollY;
extern int scrollTarget;
extern int lastYAnchor;
extern int textBodyLen;
extern int optionCount;
extern int scrollEnd;
extern unsigned short textBody[];
extern int optTbl[];
extern int optionLinePos[];
extern const char D_00485040[];         // ""
extern "C" int strcmp(const char *a, const char *b);
void soundResetStream(int stream);
void animAdd(AnimationState *a, AnimationHeader *h, int mode);
unsigned short *textGetString(char *name);
int scriptStart(char *name);
void fontStart(Font *font, int a, unsigned int color, int b);
void fontEnd(void);
int fontPrintWrapu(int x, int y, unsigned short *text, int w, int a, int b, int c);

#ifdef NONMATCHING
// Draft, 158/180 identical (169 aligned), same size: only the prologue differs (retail holds n in a2, the packet in a1 and -1 in
// v1; ours n in a1, the packet in v1 and -1 in a2, so the first stores come out in another order; rasolve: allocating `n` last
// gives 173/180, no plain code found for it). Starts the line `n` of the dialog: resets the scrolling and text state, puts the dialog creature
// back to its idle animation, copies the text of the line (`^` is a line break) and counts the answers whose script allows
// them; the printed height of the text sets how far the box can scroll.
void startPacket(int n)
{
    cursorTween = 1.0f;
    realDlgPos = -1;
    curDlgStart = &dlgArrayPtr[n];
    letterAtATime = 1;
    textPageDone = 0;
    textBodyChars = 0;
    cancelStreamWait = 0;
    showOptions = 0;
    showMore = 0;
    optionIndex = 0;
    nextIndex = 0;
    scrollY = 0;
    scrollTarget = 0;
    lastYAnchor = 0;
    dlgPos = n;
    curDlg = curDlgStart;
    waitForSound = 0;
    soundResetStream(1);
    if (dialogCreature) {
        if (dialogCreature->animation.count >= 2)
            dialogCreature->animation.count = 1;
        if ((void *)dialogCreature->animation.slots[0].anim != (void *)dialogIdleAnimation) {
            dialogCreature->animation.count = 0;
            animAdd(&dialogCreature->animation, dialogIdleAnimation, 1);
        }
    }
    unsigned short *src = textGetString(curDlg->text);
    textBodyLen = 2;
    textBody[1] = 0x20;
    textBody[0] = 0x20;
    for (; *src; src++) {
        if (*src == 0x5E)
            textBody[textBodyLen++] = 0xA;
        else
            textBody[textBodyLen++] = *src;
    }
    textBody[textBodyLen] = 0;
    playSoundForDlg(curDlgStart);
    optionCount = 0;
    int i;
    for (i = 0; i < curDlg->optionCount; i++) {
        int offered = strcmp(D_00485040, curDlg->options[i].script) ? scriptStart(curDlg->options[i].script) : 1;
        if (offered) {
            optTbl[optionCount] = i;
            optionCount++;
        }
    }
    fontStart(mediumFont, 1, 0x80323C3C, -1);
    int textHeight = fontPrintWrapu(0x38, 0, textBody, 0x20C, 0, 0, 0x12);
    int optionsHeight = 0;
    for (i = 0; i < optionCount; i++) {
        optionLinePos[i] = 0x1A0 - (optionCount - i) * 0x12;
        optionsHeight += 0x12;
    }
    fontEnd();
    int end = textHeight + optionsHeight - 0x5A;
    scrollEnd = end < 0 ? 0 : end;
}
#endif

extern void *boxTex;
extern const char D_0046CDD8[];         // "dlgbox.lmp"
extern const char D_00485048[];         // "box.tex"
extern const char D_0046CDE8[];         // "Dialog Demon Run"
extern const char D_0046CE00[];         // "Dialog Demon Draw"
void *lumpFindResource(char *lump, char *name);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void runDialog(void);
void drawDialog(void);

// Starts the dialog system: loads the box texture and adds the dialog run and draw tasks.
void DLG_Init(void)
{
    boxTex = lumpFindResource((char *)D_0046CDD8, (char *)D_00485048);
    engineAddTask(runDialog, 0x6E, (char *)D_0046CDE8, 0);
    engineAddTask(drawDialog, 0x6E, (char *)D_0046CE00, 1);
    curDlg = 0;
}

extern int flaredIn;
extern int flaredOut;
extern int DLG_ShowDialogText;
extern int nameChars;
extern unsigned short dlgName[];
extern float coreInterfaceFadeUpVal[4];
extern int padAcceptButtonFontChar;
extern const char D_0046CE38[];         // "Affirmation"
extern const char D_0046CE48[];         // "dialogMore"
extern const char D_00485060[];         // "%c"
extern const char D_00485068[];         // "(%s)"
extern "C" int sprintf(char *dst, const char *fmt, ...);
struct _texture;
void coreInterfaceFadeUp(int i);
void fontRestrict(int c);
void fontScissor(int x1, int y1, int x2, int y2);
void fontColor(unsigned int color, int a, int b);
void fontPrint(int x, int y, char *text, int color);
void fontPrintu(int x, int y, unsigned short *text, int color);
void fontPrintCentered(int x, int y, char *text, int color);
void fontPrintCenteredu(int x, int y, unsigned short *text, int color);
void textureDrawColor(_texture *tex, int x, int y, int z, unsigned int color);
void ustrcpy(unsigned short *dst, unsigned short *src);
float evalHermite(float t, float p0, float p1, float m0, float m1);
int lineToY(int line);
int soundGetStreamPlayStatus(int stream);

// Kept out of the build with `#if 0`, not NONMATCHING: it needs `int Camera::AdvanceDialogSwoop(int step, float *progress)`
// declared in the Camera class (net.h), and adding that method changes how playerNewQuickSpellToggle and hudAssignSpellBookSpell
// compile (the build then fails with 140 differing bytes in those two). Declare it once those two are made robust (isolated.cpp),
// then turn this into a plain NONMATCHING draft.
#if 0
#include "pad.h"
extern char levelName[];
extern int scrollEnd;
extern float scrollSpan;
extern int sentEndMsg;
extern int shopRunning;
extern int padAcceptButton;
extern int fontLastPrintedPosition;
extern int lastNmQ asm("lastNmQ.1088");
extern int nmPlayersAlive;
extern int playersAlive[4];
extern float D_004806C4;                // how far the music ducks while a dialog runs
extern float D_004806C8;                // how fast the answer marker slides per frame
extern const char D_0046CE18[];         // "kelethin"
extern const char D_0046CE28[];         // "pauseMenu"
extern char netNetworkMode;
extern struct pad netLocalPad[4];
void worldSetFarClip(float far);
void soundSetMusicDuckAmount(float f);
int engineTaskActive(char *name);
int soundGetStreamPreloadDone(int stream);
int soundGetNmQueued(int stream);
void soundContinueStream(int stream);

// Draft, 343/377 aligned, 0x5d4 vs 0x5e4 (2026-11-27). The swoop-in loop is a `goto` (a for/do-while loop makes GCC hoist the
// constants into saved registers, retail doesn't). Open: retail keeps a separate `li v0,1; b` after the swoop-out call (the
// `done == 1` test is not shared), builds the one-byte end message's length as `(msg + 1) - msg` at run time (ours folds it or
// reuses the pointer), and its scroll block has scrollY / scrollTarget in the other registers (movz with `xori x,0` as in
// commaString). Tried: `waitForSound` read once into a local (worse), loop forms.
// The dialog's per-frame task: the camera swoops in or out, otherwise it reads the buttons of the local player
// (accept, up/down for the answers; each sent as a dialog message), starts the speaker's animation once the voice plays,
// scrolls the text a page at a time and prints it, and slides the answer marker.
void runDialog(void)
{
    optionsShowing = 0;
    if (swooping) {
        int done;
        float t;
        if (swooping == 1) {
        again:
            done = gameCam->AdvanceDialogSwoop(0x2D, &t);
            if (t > 0.75f) {
                if (strcmp(levelName + 0x51, D_0046CE18) != 0 || dlgName[0] != 0x54)
                    worldSetFarClip(720.0f);
            }
            if (DLG_StartWithSwoopDone && !done)
                goto again;
        } else {
            done = 0;
            if (!shopRunning) {
                done = gameCam->AdvanceDialogSwoop(-0x2D, &t);
                if (t > 0.25f)
                    worldSetFarClip(1800.0f);
            }
        }
        if (done == 1) {
            if (swooping == -1) {
                unsigned char msg[0x100];
                msg[0] = 3;
                netSendMessage(dialogMsgHandle, msg, 1);
            }
            swooping = 0;
        }
    } else if (curDlg) {
        int buttons = 0;
        soundSetMusicDuckAmount(D_004806C4);
        realDlgPos = dlgPos;
        if (!engineTaskActive((char *)D_0046CE28)) {
            if (netNetworkMode) {
                for (int i = 0; i < nmPlayersAlive; i++) {
                    if (netPlayerIsLocal(playersAlive[i])) {
                        buttons = netLocalPad[playersAlive[i]].pressed;
                        break;
                    }
                }
            } else {
                Creature *c = player[activePlayer].creature;
                buttons = netLocalPad[activePlayer].pressed;
                if (!c || (c->flags & 8))
                    activePlayer ^= 1;
            }
        }
        if (waitForSound == 1 &&soundGetStreamPreloadDone(2) && animLoadingComplete) {
            waitForSound = 0;
            lastNmQ = soundGetNmQueued(2);
            soundContinueStream(2);
        }
        if (animLoadingComplete && !animStarted && !waitForSound && soundGetNmQueued(2) != lastNmQ &&
            soundGetStreamAmountPlayed(2) > 0) {
            initAnimation();
            correction = 0;
            animStarted = 1;
        }
        if (animStarted)
            runAnimation();
        if (flaredOut && coreInterfaceFadeUpVal[0] == 1.0f) {
            if (!sentEndMsg) {
                unsigned char msg[0x100];
                unsigned char *p = msg;
                sentEndMsg = 1;
                if (DLG_SwoopMode)
                    *p++ = 4;
                else
                    *p++ = 3;
                netSendMessage(dialogMsgHandle, msg, p - msg);
            }
        } else if (DLG_ShowDialogText || (!waitForSound && !soundGetStreamPlayStatus(2)) || cancelStreamWait) {
            if (cursorTween == 1.0f) {
                if (buttons & 0x101000) {
                    unsigned char msg[0x100];
                    msg[0] = 2;
                    msg[1] = -1;
                    netSendMessage(dialogMsgHandle, msg, 2);
                }
                if (buttons & 0x204000) {
                    unsigned char msg[0x100];
                    msg[0] = 2;
                    msg[1] = 1;
                    netSendMessage(dialogMsgHandle, msg, 2);
                }
            }
            if (buttons & padAcceptButton) {
                unsigned char msg[0x100];
                msg[0] = 1;
                netSendMessage(dialogMsgHandle, msg, 1);
            }
        }
        if (scrollY == scrollTarget && !showMore && !showOptions) {
            if (scrollY != scrollEnd) {
                if (!DLG_ShowDialogText) {
                    int next = scrollY + 0x48;
                    scrollTarget = next < scrollEnd ? next : scrollEnd;
                    scrollSpan = scrollTarget - scrollY;
                } else
                    showMore = 1;
            } else {
                showMore = 0;
                showOptions = 1;
            }
        } else {
            int next = scrollY + 5;
            scrollY = scrollTarget < next ? scrollTarget : next;
        }
        fontStart(mediumFont, 6, 0x80808080, -1);
        if (letterAtATime)
            fontRestrict(textBodyChars);
        int top = lineToY(1) + 6;
        fontScissor(0, top, 0, lineToY(6));
        fontPrintWrapu(0x38, lineToY(1) - scrollY, textBody, 0x20C, 0x127, DLG_ShowDialogText ? 0x181 : 0x127, 0x12);
        fontEnd();
        if (letterAtATime && !textPageDone) {
            if (fontLastPrintedPosition < textBodyChars)
                textPageDone = 1;
            else
                textBodyChars++;
        }
        float next = cursorTween + D_004806C8;
        if (next > 1.0f) {
            cursorTween = 1.0f;
            if (nextIndex != optionIndex)
                optionIndex = nextIndex;
        } else
            cursorTween = next;
    }
}
#endif

#ifdef NONMATCHING
// Draft, 294/362 identical (359 aligned), 0x5a4 vs 0x5a8: the permuter farm's change (the fade goes through the `int i` instead of
// a float `fade`) fixed the register numbering of the colours; what is left is the `max(1, d)` of the name fade, which compiles
// to `slti` here where retail compares against a register holding 1 (also tried: `d > 0 ? d : 1`, `int step = 1; if (d >= step)`).
// Draws the dialog box: the text of the line, then, once all of it is shown, the answers (the chosen
// one highlighted, the marker sliding between the lines) or the "Affirmation" prompt, or the "more" prompt, the box texture and
// the name of the speaker, which fades out letter by letter at the end (and `(player)` on a remote machine).
void drawDialog(void)
{
    char buf[0x100];
    unsigned short name[0x80];
    if (!curDlg)
        return;
    if (swooping)
        return;
    if (!flaredIn) {
        flaredIn = 1;
        coreInterfaceFadeUp(0);
    }
    int i;
    if (flaredOut)
        i = (1.0f - coreInterfaceFadeUpVal[0]) * 128.0f;
    else
        i = coreInterfaceFadeUpVal[0] * 128.0f;
    unsigned int alpha = i << 24;
    unsigned int textColor = alpha | 0x3A5262;
    unsigned int nameColor = alpha | 0x806464;
    unsigned int promptColor = alpha | 0x606060;
    unsigned int chosenColor = alpha | 0x36775A;
    unsigned int optionColor = alpha | 0x404040;
    fontStart(mediumFont, 6, textColor, -1);
    if (letterAtATime)
        fontRestrict(textBodyChars);
    int top = lineToY(1) + 6;
    fontScissor(0, top, 0x280, lineToY(6));
    fontPrintWrapu(0x38, lineToY(1) - scrollY, textBody, 0x20C, 0x127, DLG_ShowDialogText ? 0x181 : 0x127, 0x12);
    fontRestrict(-1);
    fontScissor(0, 0, 0x280, 0x1C0);
    if (textPageDone) {
        if (showOptions) {
            if (DLG_ShowDialogText || !(waitForSound || soundGetStreamPlayStatus(2)) || cancelStreamWait) {
                if (optionCount) {
                    for (int i = 0; i < optionCount; i++) {
                        if (i == optionIndex)
                            fontColor(chosenColor, -1, 0);
                        else
                            fontColor(optionColor, -1, 0);
                        fontPrintWrapu(0x56, optionLinePos[i], textGetString(curDlg->options[optTbl[i]].text), 0x20C, -0x64,
                                       0x244, 0x12);
                    }
                } else {
                    fontColor(chosenColor, -1, 0);
                    int y = lineToY(6);
                    fontPrintu(0x56, y, textGetString((char *)D_0046CE38), 1000000);
                }
                fontColor(chosenColor, -1, 0);
                int y;
                if (curDlg->optionCount) {
                    float t = evalHermite(cursorTween, 0.0f, 1.0f, -1.0f, -1.0f);
                    int from = optionLinePos[optionIndex];
                    int to = optionLinePos[nextIndex];
                    y = (int)((float)(int)(from + (to - from) * t) + 0.5f);
                } else
                    y = 0x18E;
                fontColor(promptColor, -1, 0);
                sprintf(buf, D_00485060, padAcceptButtonFontChar);
                fontPrint(0x38, y, buf, 100000);
                optionsShowing = 1;
            }
        }
    }
    if (textPageDone && showMore) {
        fontColor(promptColor, -1, 0);
        sprintf(buf, D_00485060, padAcceptButtonFontChar);
        fontPrint(0x33, 0x18E, buf, 100000);
        fontColor(chosenColor, -1, 0);
        fontPrintu(0x51, 0x18E, textGetString((char *)D_0046CE48), 1000000);
    }
    fontEnd();
    textureDrawColor((_texture *)boxTex, 0x23, 0x118, 5, alpha | 0x808080);
    if (DLG_ShowDialogText) {
        ustrcpy(name, dlgName);
        name[nameChars] = 0;
        if (flaredOut) {
            if (nameChars) {
                int d = (int)(nameChars * 0.6f);
                nameChars -= d < 1 ? 1 : d;
            }
            if (nameChars < 0)
                nameChars = 0;
        }
        fontStart(mediumFont, 6, nameColor, -1);
        fontPrintCenteredu(0xAE, 0x11D, name, 1000000);
        fontEnd();
        if (!netPlayerIsLocal(activePlayer)) {
            fontStart(mediumFont, 6, nameColor, -1);
            sprintf(buf, D_00485068, player[activePlayer].name);
            fontPrintCentered(0xB0, 0x100, buf, 10000);
            fontEnd();
        }
    }
}
#endif
