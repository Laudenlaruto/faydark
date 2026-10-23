// More small functions: string-copy thunks, handler registration, base-class forwarders, resource getters.
extern "C" char *strcpy(char *dst, const char *src);

extern char postAction[];
extern int scriptFrame;
extern int nmDeferedCalls;
extern int nextNmDeferedCalls;
extern char *mtcStart;
extern char *pmlistptrs[256];
extern int pmlistptrsused;
extern int invMsgHandle;
extern int dialogMsgHandle;
extern int shopMsgHandle;
extern int cutMsgHandler;

int netRegisterMessageHandler(void (*cb)(unsigned char *, int));
void invMsgCallback(unsigned char *buf, int n);
void dialogMsgCallback(unsigned char *buf, int n);
void shopMsgCallback(unsigned char *buf, int n);
void cutMsgHandlerFunction(unsigned char *buf, int n);

void mtcChoosestart(char *s) { strcpy(s, mtcStart); }
void addpmlistptrs(char *s) { pmlistptrs[pmlistptrsused++] = s; }

void inventoryInitNet() { invMsgHandle = netRegisterMessageHandler(invMsgCallback); }
void DLG_InitNet() { dialogMsgHandle = netRegisterMessageHandler(dialogMsgCallback); }
void shopInitNet() { shopMsgHandle = netRegisterMessageHandler(shopMsgCallback); }
void cutInitNet() { cutMsgHandler = netRegisterMessageHandler(cutMsgHandlerFunction); }

class GameObject;

class Creature {
public:
    void msg_hurt(float dmg, GameObject *src, int flags);
};

class Orc : public Creature {
public:
    void msg_hurt(float dmg, GameObject *src, int flags);
};
void Orc::msg_hurt(float dmg, GameObject *src, int flags) { Creature::msg_hurt(dmg, src, flags); }

struct Point3 {
    float x, y, z;
};

class WoodElfSoldier : public Creature {
public:
    char pad000[0xC];
    Point3 edgePos;             // 0x10 (the empty Creature stand-in takes 4 bytes)

    void msg_hurt(float dmg, GameObject *src, int flags);
    Point3 FindEdgePos();
};
Point3 WoodElfSoldier::FindEdgePos() { return edgePos; }
void WoodElfSoldier::msg_hurt(float dmg, GameObject *src, int flags) { Creature::msg_hurt(dmg, src, flags); }

class AutoProp {
public:
    void msg_run();
};

class HateHole : public AutoProp {
public:
    void msg_run();
};
void HateHole::msg_run() { AutoProp::msg_run(); }

struct CreatureRes {
    char pad000[0xC];
    void *f0C;
    char pad010[0x14 - 0x10];
    void *f14;
    char pad018[0x1C - 0x18];
    void *f1C;
    char pad020[0x24 - 0x20];
    void *f24;
};

class LavaMonster {
public:
    char pad000[0x24];
    CreatureRes *res;           // 0x24
    char pad028[0x418 - 0x28];
    int cooled;                 // 0x418

    void *getModel();
    void *getTexture();
};
void *LavaMonster::getModel()
{
    CreatureRes *r = res;
    if (!cooled)
        return r->f0C;
    return r->f1C;
}

void *LavaMonster::getTexture()
{
    CreatureRes *r = res;
    if (!cooled)
        return r->f14;
    return r->f24;
}

class Soul {
public:
    char pad000[0x24];
    CreatureRes *res;           // 0x24
    char pad028[0x3C0 - 0x28];
    int flag;                   // 0x3C0

    void *getModel();
};
void *Soul::getModel()
{
    CreatureRes *r = res;
    if (flag)
        return r->f1C;
    return r->f0C;
}
