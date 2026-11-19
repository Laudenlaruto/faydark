// The cutscene player (unit main/findCutDialog).
#ifndef FINDCUTDIALOG_H
#define FINDCUTDIALOG_H
#include "creature.h"

// A cutscene animation file loaded for the scene (two of them): its memory block and size.
struct CutAnim {
    void *data;                 // 0x00
    int size;                   // 0x04
};

extern CutAnim anim_00790F60[2];
extern signed char cutMode;
extern char cutSkipMode;
extern char animationLoading;
extern char thereIsACutPlayer;
extern int engineScissory1;
extern int engineScissory2;
extern const float D_004801C8;

void cutRunFrameTask(void);
void cutDrawFrame(void);
void engineRemoveTask(void (*task)(void));
void worldSetFarClip(float far);
void worldSetFrustum(float a, float b, float c, float d);
void lightGlobalCharLightScale(float scale);
void cutClear(void);

// A cutscene description, as far as the code decompiled so far reads it.
struct _cutscene {
    unsigned int flags;         // 0x00: bit 1 = the scene brings no loading screen
};

extern _cutscene *cutCurrentScene;
extern char cutInit;
extern char cutPlayMode;
extern char hudNoDraw;
extern float cutTime;
extern Creature *dialogActor;       // the actor whose animation follows the dialog's sound
extern int displayActionPos;
extern int displayCutPos;
extern int displayFrame;
extern int musicSize;
extern int frontEndRunning;
extern int netWeSentReady;
extern int netNmReady;
extern int gameControlPaused;
extern const float D_004801D4;
extern const char D_00463FB0[];     // the name of the run task
extern const char D_00463FC0[];     // the name of the draw task
extern char cutSceneName[];
void coreStartLoading(void);
void gameNetKick(int a);
void engineAddTask(void (*task)(void), int priority, char *name, int flags);
void cutStartScene(_cutscene *scene, char *name);

// One step of a scene's action list (0x14 bytes).
struct Action {
    float time;                 // 0x00: when it runs
    int type;                   // 0x04: 0x3FF9D = wait for the other players
    int args[3];                // 0x08
};

// A scene actor (0x2C bytes).
struct CutActor {
    GameObject *object;         // 0x00
    int pad[10];
};

extern CutActor *actor;
extern Action *action;
extern int nmActors;
extern int nmActions;
extern int cutMsgHandler;
void executeAction(Action *a);
float advanceFrame(float time);

#endif
