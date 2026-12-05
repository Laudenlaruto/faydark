// Creature::msg_poke (main/Creature), on its own with the few declarations it needs: in creature.cpp its code
// changed with almost every new name in creature.h (8 bytes longer), which kept members out of that header.

struct Point3 {
    float x, y, z;
};

class GameObject {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    char pad3A[0x3C - 0x3A];
    char *findTagString(char *key, int index);
    int findTagInt(char *key, int def);
};

class Creature : public GameObject {
public:
    char pad3C[0x37C - 0x3C];
    int hasDialog;              // 0x37C
    void msg_poke(int who);
};

struct PlayerSlot {             // one entry of player[] (0x5DB0 bytes)
    char pad0000[0x5570];
    GameObject *object;         // 0x5570
    char pad5574[0x5DB0 - 0x5574];
};
extern PlayerSlot player[];

extern const char D_00483810[];  // "shop"
extern const char D_00460850[];  // "dialogScript"
extern int activePlayer;
int gameSomeoneInShop();
int netPlayerIsLocal(int player);
void shopStart(int player, int a, int b);
float icos(int a);
float isin(int a);
int DLG_SetMutex();
int scriptStart(char *name);

// A player pokes it: the shop opens when it has the "shop" tag (and someone is in the shop already), else its dialog
// script runs when the player stands in front of it.
void Creature::msg_poke(int who)
{
    if (!hasDialog)
        return;
    if (!player[who].object)
        return;
    if (findTagInt((char *)D_00483810, 0) && gameSomeoneInShop()) {
        if (netPlayerIsLocal(who))
            shopStart(who, 0, 1);
        return;
    }
    Point3 d;
    Point3 face;
    Point3 *pf = &face;
    Point3 &pp = player[who].object->pos;
    Point3 *me = &pos;
    float dx = pp.x - me->x;
    float dy = pp.y - me->y;
    float dz = pp.z - me->z;
    d.z = dz;
    d.x = dx;
    d.y = dy;
    float c = icos(heading);
    float s = isin(heading);
    float zero = 0;
    pf->x = c;
    face.y = s;
    face.z = zero;
    if (zero < d.x * pf->x + d.y * face.y) {
        if (!DLG_SetMutex()) {
            activePlayer = who;
            scriptStart(findTagString((char *)D_00460850, 0));
        }
    }
}
