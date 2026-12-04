// SkillShieldBash (main/SkillShieldBash).
#include "player.h"

extern const char D_00479C00[];  // "shieldbash_warn"

unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

struct PlayerSlot {
    char pad0000[0x5594];
    GameObject *f5594;          // 0x5594: what the bash needs the player to hold
    char pad5598[0x5DB0 - 0x5598];
};
extern PlayerSlot player[];

class SkillShieldBash {
public:
    int canCast(Creature *c);
};

// Like the bash: a player needs something in hand, else the warning shows.
int SkillShieldBash::canCast(Creature *c)
{
    int ok = 1;
    if (c->flags & 0x40) {
        if (!player[((Player *)c)->slot].f5594) {
            hudSetInfoMessage(textGetString((char *)D_00479C00), 0xB4, ((Player *)c)->slot, 0);
            ok = 0;
        }
    }
    return ok;
}
