// The cutscene player (unit main/findCutDialog).
#ifndef FINDCUTDIALOG_H
#define FINDCUTDIALOG_H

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

#endif
