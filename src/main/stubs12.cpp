// Small helpers: byte swap, door triggers, jump gate and dialog queries.
#include "creature.h"

class DoorSwing : public GameObject {
public:
    void msg_trigger(int id);
};

class RollDoor : public GameObject {
public:
    void msg_trigger(int id);
};

class MissileTrap : public GameObject {
public:
    void msg_trigger(int on);
};

class ShopDaemon : public GameObject {
public:
    char pad04C[0x4C - sizeof(GameObject)];
    int lastRestock;            // 0x4C
    void msg_run();
};

struct DlgCreature {
    char pad000[0x10];
    float x;                    // 0x10
    float y;                    // 0x14
};

struct HairTarget {
    char pad000[0x12];
    signed char hair;           // 0x12
    char pad013[0x27C - 0x13];
};

struct DialogEntry {
    char pad000[0x40];
    int start;                  // 0x40
    char pad044[0x90 - 0x44];
    int end;                    // 0x90
};

struct SoundQueue {
    int nmQueued;
    char pad004[0x1C4 - 4];
};

struct SoundEntry {
    int f00;
    int f04;
    int f08;
    int f0C;
};

extern "C" void *memcpy(void *dst, const void *src, unsigned int n);

extern int jumping;
extern char jumpGateDestCount;
extern char jumpGateEntries[];
extern int drawFrameNm;
extern DlgCreature *dialogCreature;
extern signed char hairStyleSetting[];
extern HairTarget targets[];
extern SoundQueue D_007DD450[];
extern SoundEntry D_007D9278[];
extern int effectsBufferSize;
extern int nmSounds;

void objectAddToRunList(GameObject *o);
void objectRemoveFromRunList(GameObject *o);
void engineRemoveTask(void (*fn)());
void jumpGateTaskRun();
void jumpGateTaskDraw();
void shopRestock();
DialogEntry *soundFindDialog(char *name);

char **backtrace(char **p, char **limit)
{
    p--;
    while (p >= limit && *p != 0)
        p--;
    return p + 1;
}

int convertEnd(int v)
{
    unsigned int x = v;
    unsigned int lo = (x & 0xFF00) << 8;
    unsigned int mid = (x >> 8) & 0xFF00;
    unsigned int top = x >> 24;
    unsigned int result = x << 24;
    result |= lo;
    result |= mid;
    result |= top;
    return result;
}

class WaterSpout : public GameObject {
public:
    char pad04C[0x58 - 0x4C];
    signed char listed;         // 0x58
    char drawn;                 // 0x59
    void msg_draw();
};

void WaterSpout::msg_draw()
{
    drawn = 0;
    if (!listed) {
        objectAddToRunList(this);
        listed = 1;
    }
}

class Candle : public GameObject {
public:
    char pad04C[0x8C - 0x4C];
    signed char listed;         // 0x8C
    char drawn;                 // 0x8D
    void msg_draw();
};

void Candle::msg_draw()
{
    drawn = 0;
    if (!listed) {
        objectAddToRunList(this);
        listed = 1;
    }
}

class Candle2 : public GameObject {
public:
    signed char listed;         // 0x4C
    char drawn;                 // 0x4D
    void msg_draw();
};

void Candle2::msg_draw()
{
    drawn = 0;
    if (!listed) {
        objectAddToRunList(this);
        listed = 1;
    }
}

class DoorSecret : public GameObject {
public:
    void msg_trigger(int id);
};

void DoorSecret::msg_trigger(int id)
{
    if (flags & 0x100000)
        msg_poke(0);
}

void MissileTrap::msg_trigger(int on)
{
    if (on)
        objectAddToRunList(this);
    else
        objectRemoveFromRunList(this);
}

void DoorSwing::msg_trigger(int id) { msg_poke(-10); }
void RollDoor::msg_trigger(int id) { msg_poke(0); }

void ShopDaemon::msg_run()
{
    if (drawFrameNm - lastRestock >= 0x79) {
        lastRestock = drawFrameNm;
        shopRestock();
    }
}

int DLG_GetPlayerYaw(Point3 *p) { return iatan2(dialogCreature->y - p->y, dialogCreature->x - p->x); }

int getHairStyle(int i) { return hairStyleSetting[i] + targets[i].hair; }

void jumpGateClear()
{
    if (!jumping) {
        engineRemoveTask(jumpGateTaskRun);
        engineRemoveTask(jumpGateTaskDraw);
    }
}

#ifdef NONMATCHING
// GCC inlines the constant-size memcpy as a block copy; retail calls memcpy (and loads the count with lw)
int jumpGateLoad(char *p)
{
    int n = *(int *)p;
    jumpGateDestCount = n;
    memcpy(jumpGateEntries, p + 4, 0x1E0);
    return 0x1E4;
}
#endif

int soundGetDialogSize(char *name)
{
    DialogEntry *d = soundFindDialog(name);
    if (d)
        return d->end - d->start;
    return (int)d;
}

int soundGetNmQueued(int i) { return D_007DD450[i].nmQueued; }

int soundGetFreeRam()
{
    int r = 0x200000 - effectsBufferSize;
    if (nmSounds)
        r -= D_007D9278[nmSounds].f00;
    return r;
}
