// Unit main/playSoundForDlg: dialog state accessors.
#ifdef NONMATCHING
#define CAMERA_METHODS
#include "gameobject.h"
#endif
#include "net.h"

#include "animationstate.h"

struct DlgOption {              // an answer of the dialog (0x54 bytes)
    char text[0x10];            // 0x00: the key of its text
    char script[0x20];          // 0x10: the name of the script that tells whether it is offered
    char action[0x20];          // 0x30: the script run when it is picked
    int next;                   // 0x50: the line it leads to, -1 = the dialog ends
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
                float t = (float)anim_007D0DC8[animUseBuffer].soundSize * 7.29167005e-05f * 60.0f;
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

// runAnimation's function-local `static int lastAmountPlayed` (retail data with no C++ name: a local static here is placed
// wrongly by tools/place_data.py because its gp-relative reference has a named symbol).
extern int lastAmountPlayed asm("lastAmountPlayed.1084");
extern float correction;                // how far the dialog animation is nudged each frame to follow the voice
int animFindComponentWithFlags(AnimationState *a, int flags);
int soundGetStreamAmountPlayed(int stream);
extern "C" float fabsf(float);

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
        float sound = (played - 0x400) * 7.29167005e-05f;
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

// Draft, 158/180 identical (169 aligned), same size: only the prologue differs (retail holds n in a2, the packet in a1 and -1 in
// v1; ours n in a1, the packet in v1 and -1 in a2, so the first stores come out in another order; rasolve: allocating `n` last
// gives 173/180, no plain code found for it). Starts the line `n` of the dialog: resets the scrolling and text state, puts the dialog creature
// back to its idle animation, copies the text of the line (`^` is a line break) and counts the answers whose script allows
// them; the printed height of the text sets how far the box can scroll.
void startPacket(int n)
{
    letterAtATime = 1;
    cursorTween = 1.0f;
    lastYAnchor = scrollTarget = scrollY = nextIndex = optionIndex = showMore = showOptions = cancelStreamWait = textBodyChars = textPageDone = 0;
    realDlgPos = -1;
    dlgPos = n;
    curDlgStart = curDlg = &dlgArrayPtr[n];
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

extern void *boxTex;
extern const char D_0046CDD8[];         // "dlgbox.lmp"
extern const char D_00485048[];         // "box.tex"
extern const char D_0046CDE8[];         // "Dialog Demon Run"
extern const char D_0046CE00[];         // "Dialog Demon Draw"
void *lumpFindResource(char *lump, char *name);
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void runDialog(void);
#ifndef NONMATCHING                      // the draft at the end brings in light.h, which has it
inline int maxInt(int a, int b) { return a > b ? a : b; }     // as in mem.h
#endif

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

// `int Camera::AdvanceDialogSwoop(int step, float *progress)` is not declared in the Camera class (net.h): adding that method
// changes how playerNewQuickSpellToggle and hudAssignSpellBookSpell compile (140 differing bytes in those two). It is called
// through a free function bound to the same symbol instead (`this` is the first argument either way).
#ifdef NONMATCHING
#include "pad.h"
extern int camAdvanceDialogSwoop(Camera *cam, int step, float *progress) asm("AdvanceDialogSwoop__6CameraiPf");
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
            done = camAdvanceDialogSwoop(gameCam, 0x2D, &t);
            if (t > 0.75f) {
                if (strcmp(levelName + 0x51, D_0046CE18) != 0 || dlgName[0] != 0x54)
                    worldSetFarClip(720.0f);
            }
            if (DLG_StartWithSwoopDone && !done)
                goto again;
        } else {
            done = 0;
            if (!shopRunning) {
                done = camAdvanceDialogSwoop(gameCam, -0x2D, &t);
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

static inline int atLeast(int v, int lo) { return v < lo ? lo : v; }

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
                nameChars -= atLeast((int)(nameChars * 0.6f), 1);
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

#ifdef NONMATCHING
void gameNetKick(int a);
void coreStartSwitchScene(int a);
void coreInterfaceFadeUp(int a);
void resetTextBody(void);
void startPacket(int n);
void scriptActivatePostAction(void);
void shopStart(int player, int a, int b);
void setExtraParams(Creature *c, char *name);
void ustrcpy(unsigned short *dst, unsigned short *src);
int ustrlen(unsigned short *s);
void *memAlloc(int size, char *name);
GameObject *objectFindObject(char *name);
void objectFindObject(char *name, GameObject **list, int max);
extern "C" char *strcpy(char *dst, const char *src);
extern AnimationHeader *dialogIdleAnimation;
extern DlgPacket *dlgArrayPtr;
extern char DLG_NewWorld[];
extern char recallOn;
extern char DLG_FireUpShopOnExit;
extern char hudNoDraw;
extern int flaredIn;
extern int flaredOut;
extern int checkBlock;
extern const char D_00485038[];         // "stand"
extern const char D_0046CDA0[];         // "dialog_idle"
extern const char D_0046CDB0[];         // "name"

static inline float dialogDistSquared(const Point3 &a, const Point3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// NONMATCHING: 424/568 aligned, 0x8cc vs 0x8f4: retail keeps a second copy of the player index and so spills `line`
// (frame 0x2D0 against ours 0x2C0), which shifts the registers of case 0; cases 1-4 differ only slightly.
// The handler of the dialog message: 0 starts a dialog on this machine (who talks, to whom, where the camera looks),
// 1 presses the advance button, 2 moves the answer marker, 3 ends the swoop, 4 closes the dialog.
void dialogMsgCallback(unsigned char *buf, int n)
{
    static char sceneTransitionOK;
    char name[0x80];
    Point3 camPos;
    GameObject *list[100];
    char sound[0x50];
    int line;
    int i;
    char *p = (char *)buf;
    switch ((signed char)*p++) {
    case 0: {
        if (recallOn)
            break;
        gameNetKick(0);
        char *start = p - 1;
        int len = *p++;
        for (i = 0; i < len; i++)
            name[i] = *p++;
        name[i] = 0;
        while ((p - start) & 3)
            p++;
        DlgPacket *dlg = *(DlgPacket **)p;
        p += 4;
        int who = *p++;
        int swoopMode = *p++;
        int block = *p++;
        p++;
        gameCam->Push();
        camPos.x = *(float *)p;
        p += 4;
        camPos.y = *(float *)p;
        p += 4;
        camPos.z = *(float *)p;
        p += 4;
        gameCam->SetYaw(*(short *)p);
        p += 2;
        gameCam->SetPitch(*(short *)p);
        gameCam->BuildMatrix(camPos.x, camPos.y, camPos.z, 0);
        line = 0;
        for (i = 0; i < *(signed char *)dlg; i++) {
            if (dlg[i].pad00[1] && scriptStart(&dlg[i].pad00[1])) {
                line = i;
                break;
            }
        }
        GameObject *obj = 0;
        if (who >= 0 && who < nmPlayers && player[who].creature) {
            objectFindObject(name, list, 100);
            float best = -1.0f;
            for (GameObject **o = list; *o; o++) {
                float d = sqrtf(dialogDistSquared((*o)->pos, player[who].creature->pos));
                if (best == -1.0f || d < best) {
                    best = d;
                    obj = *o;
                }
            }
        } else {
            obj = objectFindObject(name);
        }
        if (obj->flags & 0x20) {
            if (typeid(*obj) == typeid(NPC))
                setExtraParams((Creature *)obj, ((NPC *)obj)->lumpName);
            else
                setExtraParams((Creature *)obj, *(char **)((Creature *)obj)->resources);
        }
        dialogIdleAnimation = (AnimationHeader *)objectFindAnimation(dialogCreature, (char *)D_0046CDA0);
        if (!dialogIdleAnimation)
            dialogIdleAnimation = (AnimationHeader *)objectFindAnimation(dialogCreature, (char *)D_00485038);
        ustrcpy(dlgName, textGetString(obj->findTagString((char *)D_0046CDB0, 0)));
        creature::sleepMonsters();
        resetTextBody();
        dlgArrayPtr = dlg;
        nameChars = ustrlen(dlgName);
        flaredIn = 0;
        hudNoDraw = 1;
        DLG_NewWorld[0] = D_00485040[0];
        DLG_FireUpShopOnExit = 0;
        DLG_SwoopMode = swoopMode;
        letterAtATime = 1;
        flaredOut = 0;
        checkBlock = block;
        sentEndMsg = 0;
        int size = 0;
        for (i = 0; i < *(signed char *)dlg; i++) {
            sprintf(sound, D_00485030, dlg[i].sound);
            int s = soundGetDialogSize(sound);
            size = s < size ? size : s;
        }
        size = (size + 0x7FF) & ~0x7FF;
        for (i = 0; i < 2; i++)
            anim_007D0DC8[i].data = memAlloc(size, (char *)D_00485040);
        startPacket(line);
        sceneTransitionOK = 0;
        if (!netPlayerIsLocal(activePlayer))
            sceneTransitionOK = 1;
        if (sceneTransitionOK)
            coreStartSwitchScene(0x14);
        if (DLG_SwoopMode) {
            gameCam->StartDialogSwoop(dialogCreature, block);
            swooping = 1;
        }
        break;
    }
    case 1:
        if (!curDlg)
            break;
        if (letterAtATime && !textPageDone) {
            letterAtATime = 0;
            textPageDone = 1;
            break;
        }
        if (showOptions && cursorTween == 1.0f) {
            soundResetStream(2);
            if (optionCount) {
                if (strcmp(D_00485040, curDlg->options[optTbl[optionIndex]].action))
                    scriptStart(curDlg->options[optTbl[optionIndex]].action);
            }
            if (optionCount && curDlg->options[optTbl[optionIndex]].next != -1) {
                resetTextBody();
                startPacket(curDlg->options[optTbl[optionIndex]].next);
            } else if (!flaredOut) {
                coreInterfaceFadeUp(0);
                flaredOut = 1;
            }
        } else if (showMore) {
            if (scrollY == scrollTarget) {
                showMore = 0;
                textPageDone = !letterAtATime;
                int to = scrollY + 0x48;
                scrollTarget = to < scrollEnd ? to : scrollEnd;
                scrollSpan = scrollTarget - scrollY;
            }
        }
        break;
    case 2:
        if (optionCount >= 2 && !showMore && showOptions) {
            int next = optionIndex + *p;
            if (next >= 0 && next < optionCount) {
                nextIndex = next;
                if (netNetworkMode) {
                    cursorTween = 1.0f;
                    optionIndex = next;
                } else {
                    cursorTween = 0;
                }
            }
        }
        break;
    case 3:
        swooping = -1;
        break;
    case 4:
        if (!curDlg)
            break;
        while (!animLoadingComplete)
            cdProcess();
        for (i = 0; i < 2; i++) {
            if (anim_007D0DC8[i].data) {
                memFree(anim_007D0DC8[i].data);
                anim_007D0DC8[i].data = 0;
            }
        }
        hudNoDraw = 0;
        curDlg = 0;
        gameCam->SetMode(1);
        dialogMutex = 0;
        soundResetStream(2);
        waitForSound = 0;
        if (dialogCreature) {
            if (dialogCreature->animation.count >= 2)
                dialogCreature->animation.count = 1;
            if ((void *)dialogCreature->animation.slots[0].anim != (void *)dialogIdleAnimation) {
                dialogCreature->animation.count = 0;
                animAdd(&dialogCreature->animation, dialogIdleAnimation, 1);
            }
            dialogCreature = 0;
        }
        creature::wakeMonsters();
        worldSetFarClip(1800.0f);
        if (strcmp(D_00485040, DLG_NewWorld)) {
            strcpy(levelName, DLG_NewWorld);
            levelName[0x50] = -1;
        }
        scriptActivatePostAction();
        if (DLG_FireUpShopOnExit) {
            if (netNetworkMode) {
                gameNetKick(0);
                for (i = 0; i < nmPlayers; i++) {
                    if (netPlayerIsLocal(i)) {
                        shopStart(i, 0, 1);
                        break;
                    }
                }
            } else {
                shopStart(activePlayer, 0, 1);
            }
        }
        if (sceneTransitionOK)
            coreStartSwitchScene(0x14);
        break;
    }
}
#endif
