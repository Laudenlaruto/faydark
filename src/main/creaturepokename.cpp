// Creature::msg_getPokeName (main/Creature), on its own with the few declarations it needs: in creature.cpp its code
// changed with new names in creature.h and monsters.h, which kept members out of those headers.

class type_info {
public:
    const char *name;                                   // 0x00: the vptr sits behind it in this ABI
    virtual ~type_info();
    bool operator==(const type_info &) const;
    bool operator!=(const type_info &other) const { return !(*this == other); }
};

struct Point3 {
    float x, y, z;
};

class GameObject {
public:
    char pad00[0xC];
    int flags;                  // 0xC
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    char pad3A[0x48 - 0x3A];
    virtual GameObject *clone();    // the vtable pointer is at 0x48
    char *findTagString(char *key, int index);
    int findTagInt(char *key, int def);
    float findTagFloat(char *key, int def);
};

class Creature : public GameObject {
public:
    char pad4C[0xA0 - 0x4C];
    long long flags64;          // 0xA0
    char padA8[0x318 - 0xA8];
    short charmTimer;           // 0x318
    char pad31A[0x37C - 0x31A];
    int hasDialog;              // 0x37C
    GameObject *clone();
    int msg_getPokeName(unsigned short *buf, int who);
};

class MummyKing : public Creature {
public:
    GameObject *clone();
};

struct PlayerSlot {             // one entry of player[] (0x5DB0 bytes)
    char pad0000[0x5570];
    GameObject *object;         // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

extern const char D_00483810[];  // "shop"
extern const char D_00460860[];  // "talkCone"
extern const char D_00460870[];  // "UpToShop"
extern const char D_00460880[];  // "CannotTalk"
extern const char D_00483818[];  // "TalkTo"
extern const char D_00483820[];  // " "

int gameSomeoneInShop();
float icos(int a);
float isin(int a);
inline float sqrtf(float x) { return __builtin_sqrtf(x); }
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
unsigned short *textGetString(char *name);
void usprintf(unsigned short *dst, unsigned short *fmt, float a, float b, float c, float d, float e, float f,
              float g, float h);
void ustrcpy(unsigned short *dst, unsigned short *src);
void ustrcat(unsigned short *dst, unsigned short *src);
void ustrcat(unsigned short *dst, char *src);

// The text shown when poking an NPC: "TalkTo <name>", or "CannotTalk" while a living enemy is near.
int Creature::msg_getPokeName(unsigned short *buf, int who)
{
    if (!hasDialog)
        return 0;
    if (!player[who].object)
        return 0;
    if (flags64 & 0xC00000)
        return 0;
    if (flags & 8) {
        if (typeid(*this) == typeid(MummyKing))
            return 0;
    }
    Point3 d;
    Point3 *me = &pos;
    Point3 *pp = &player[who].object->pos;
    float dx = pp->x - me->x;
    float dy = pp->y - me->y;
    float dz = pp->z - me->z;
    float inv = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
    d.x = dx * inv;
    d.y = dy * inv;
    d.z = dz * inv;
    float cone = 0.5f;
    if (findTagString((char *)D_00460860, 0))
        cone = findTagFloat((char *)D_00460860, 0);
    if (findTagInt((char *)D_00483810, 0) && gameSomeoneInShop()) {
        usprintf(buf, textGetString((char *)D_00460870), 0, 0, 0, 0, 0, 0, 0, 0);
        return 1;
    }
    Point3 face;
    Point3 *pf = &face;
    float c = icos(heading);
    float s = isin(heading);
    pf->x = c;
    face.y = s;
    face.z = 0;
    int facing = cone < d.x * pf->x + d.y * face.y;
    if (facing) {
        int found = 0;
        Point3 lo, hi;
        Point3 *plo = &lo;
        Point3 *phi = &hi;
        plo->x = pos.x - 180.0f;
        lo.y = pos.y - 180.0f;
        lo.z = pos.z;
        phi->x = pos.x + 180.0f;
        hi.y = pos.y + 180.0f;
        hi.z = pos.z + 180.0f;
        GameObject *list[64];
        objectFindInBox(lo, hi, list, 64);
        for (int i = 0; list[i]; i++) {
            Creature *o = (Creature *)list[i];
            int f = o->flags;
            if (f & 8)
                continue;
            if (f & 0x40)
                continue;
            if (f & 0x1000000)
                continue;
            if (!(f & 0x20))
                continue;
            if (o->charmTimer == 0 && !(o->flags64 & 0x4000000)) {
                found = 1;
                break;
            }
        }
        if (found) {
            ustrcpy(buf, textGetString((char *)D_00460880));
            return 0;
        }
        unsigned short text[200];
        usprintf(text, textGetString((char *)D_00483818), 0, 0, 0, 0, 0, 0, 0, 0);
        ustrcpy(buf, text);
        ustrcat(buf, (char *)D_00483820);
        ustrcat(buf, textGetString((char *)hasDialog));
        return 1;
    }
    *buf = 0;
    return 0;
}
