// Unit main/JumpGate.
#include "gameobject.h"

// Writes the two state bytes; returns the number of bytes written.
int JumpGate::msg_save(char *buf)
{
    unsigned char *start = (unsigned char *)buf;
    *(unsigned char *)buf++ = f4D;
    *(unsigned char *)buf++ = f4E;
    return (unsigned char *)buf - start;
}

extern signed char jumpGateDestCount;

// jumpGateLoad is in jumpgateload.cpp: it needs a memcpy prototype this file's headers conflict with.

struct JumpGateEntry {
    char name[0x20];
};
extern JumpGateEntry jumpGateEntries[];
void gameGetFullLevelName(char *buf);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);

// Remembers the current level as a destination, once.
void jumpGateAddDestination(void)
{
    char buf[0x40];
    int i;
    gameGetFullLevelName(buf);
    for (i = 0; i < jumpGateDestCount; i++) {
        if (strcmp(jumpGateEntries[i].name, buf) == 0)
            return;
    }
    strcpy(jumpGateEntries[jumpGateDestCount++].name, buf);
}

void objectAddToRunList(GameObject *obj);

// Reads the two state bytes back; a gate that was open starts its idle animation again.
int JumpGate::msg_load(char *buf)
{
    signed char *p = (signed char *)buf;
    int a, b;
    buf++;
    a = ((signed char *)buf)[-1];
    buf++;
    ((signed char *)this)[0x4D] = a;
    b = ((signed char *)buf)[-1];
    ((signed char *)this)[0x4E] = b;
    if (b != 0) {
        lightActivate(&light);
        animAdd(&anim, (AnimationHeader *)lumpFindResource((char *)f90, "jumpgate_idle.anm"), 3);
    }
    objectAddToRunList(this);
    return (signed char *)buf - p;
}

extern Point3 jumpGatePos;
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);

// Draws the gate and its shadow; an open gate gets a halo sprite.
void JumpGate::msg_draw()
{
    fD0 = 1;
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading);
    _drawRecord *rec = modelDrawShadow((_modelHeader *)f15C, 0, &mat, f4D ? &anim : 0, 0);
    modelDraw((_modelHeader *)f15C, (_texture *)f160, 0, pos, &mat, f4D ? &anim : 0, -1, rec, 0);
    if (f4E)
        P_FaceSprite(jumpGatePos, 20.0f, 19000.0f, 0x64, 0x64, 0xBC, 0x40, haloTexture2, 0, 2);
}

int DLG_CheckMutex(void);
extern char netNetworkMode;
void jumpGateInit(int who, char *dest, char hidden);

// Opens the jump menu, unless a dialog is up (a network game opens it anyway).
void JumpGate::msg_poke(int who)
{
    if (DLG_CheckMutex() == 0 || netNetworkMode != 0)
        jumpGateInit(who, 0, 0);
}

extern char MC_SavingOrLoading;
extern char *hubNames[];

// Resets the destinations to the hub `hub`, unless a save is going on.
void jumpGateHubReset(int hub)
{
    if (MC_SavingOrLoading == 0) {
        jumpGateDestCount = 1;
        strcpy(jumpGateEntries[0].name, hubNames[hub]);
    }
}
