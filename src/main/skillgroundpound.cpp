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

class SkillGroundPound {
public:
    int canCast(Creature *c);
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
