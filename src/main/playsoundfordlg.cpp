// Unit main/playSoundForDlg: dialog state accessors.
#include "net.h"

#include "animationstate.h"

extern void *curDlg;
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

struct DlgPacket {
    char pad00[0x31];
    char sound[1];              // 0x31: the name of the voice and the animation of the line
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

#ifdef NONMATCHING
// Draft, 31/32 aligned, same size: only the order of the stores differs (retail writes dlgPos after activePlayer, ours hoists
// it next to realDlgPos whichever way the statements are ordered).
// Frees the two dialog animations and resets the state of the dialog system (no dialog, nobody talking).
void DLG_Clear(void)
{
    for (int i = 0; i < 2; i++) {
        if (anim_007D0DC8[i].data) {
            memFree(anim_007D0DC8[i].data);
            anim_007D0DC8[i].data = 0;
        }
    }
    dialogCreature = 0;
    realDlgPos = -1;
    dialogLumpName = 0;
    dialogMutex = 0;
    curDlg = 0;
    activePlayer = 0;
    dlgPos = -1;
    optionsShowing = 0;
    swooping = 0;
    DLG_SwoopMode = 0;
}
#endif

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
// Draft, 58/73 aligned, 0x124 vs 0x118: retail keeps the address of anim_007D0DC8 in s1 and the slot pointer in s0 (it indexes
// the table again for the voice size), and uses two separate pool entries for the two 0.3 constants (D_0048069C in the "talk"
// branch, D_004806A8 in the loaded one) where ours shares one.
// Starts the talking animation of the dialog creature: the "talk" animation when the line has no animation file, else the
// animation loaded for it, each followed by the idle one; the playing position is set from the length of the voice.
void initAnimation(void)
{
    if (!dialogCreature)
        return;
    DlgAnim *slot = &anim_007D0DC8[animUseBuffer];
    if (!slot->loading) {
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
        AnimationHeader *loaded = (AnimationHeader *)slot->data;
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
// Unexplained (the six float literals are the only data of the object); not listed until that is understood.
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
