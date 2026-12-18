// SkillGroundPound (main/SkillGroundPound).
#include "player.h"

extern const char D_00477918[];  // "groundpound_warn"

unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

struct PoundTarget {
    char pad00[0x20];
    int f20;                    // 0x20
};

struct PoundHolder {
    PoundTarget *target;
};

struct PlayerSlot {
    char pad0000[0x55C8];
    PoundHolder *held[1];       // 0x55C8: indexed by the byte at 0x5C14
    char pad55CC[0x5C14 - 0x55CC];
    char heldIndex;             // 0x5C14
    char padA[0x5C1E - 0x5C15];
    char mode;                  // 0x5C1E
    char pad5C1F[0x5DB0 - 0x5C1F];
};
extern PlayerSlot player[];

extern const char D_00477930[];  // "dha_quake.anm"
extern const char D_00477940[];  // "spel_bw_pound.anm"
extern const char D_00486140[];  // "fx.lmp"

// The quake animation's camera-shake keys.
struct QuakeAnim {
    char pad00[0x14];
    float f14;                  // 0x14
    char f18;                   // 0x18
    char pad19[3];
    float f1C;                  // 0x1C
    char f20;                   // 0x20
    char pad21[3];
    float f24;                  // 0x24
    char f28;                   // 0x28
    char pad29[3];
    float f2C;                  // 0x2C
    char f30;                   // 0x30
};

class SkillGroundPound {
public:
    int canCast(Creature *c);
    int cast(int rank, Creature *c, Point3 at, short heading);
};

int SkillGroundPound::canCast(Creature *c)
{
    int ok = 1;
    if (c->flags & 0x40) {
        PlayerSlot *p = &player[((Player *)c)->slot];
        PoundHolder *h = p->held[p->heldIndex];
        ok = p->mode == 2;
        if (h) {
            if (h->target->f20 != 1)
                ok = 0;
        }
        if (!ok)
            hudSetInfoMessage(textGetString((char *)D_00477918), 0xB4, ((Player *)c)->slot, 0);
    }
    return ok;
}

// Shakes the camera of a player caster and plays the pound sound on the caster.
int SkillGroundPound::cast(int rank, Creature *c, Point3 at, short heading)
{
    if (c->flags & 0x40) {
        *(int *)((char *)c + 0x578) = 10;
        QuakeAnim *q = (QuakeAnim *)lumpFindResource(*(char **)c->resources, (char *)D_00477930);
        q->f14 = 0.25f;
        q->f18 = 1;
        q->f1C = 0.5f;
        q->f20 = 2;
        q->f24 = 0.75f;
        q->f28 = 4;
        q->f2C = 1.4779720f;
        q->f30 = 8;
        animAddOneShot(&c->animation, (AnimationHeader *)q, 0.1f, 0.1f, 10);
        soundPlaySequence((AnimationHeader *)lumpFindResource((char *)D_00486140, (char *)D_00477940), (GameObject *)c, 1.0f);
    }
    return 0;
}
