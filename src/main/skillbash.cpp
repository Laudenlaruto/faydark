// SkillBash (main/SkillBash).
#include "player.h"

extern const char D_00478708[];  // "bash_warn"

unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

struct PlayerSlot {
    char pad0000[0x5594];
    GameObject *f5594;          // 0x5594: what bash needs the player to hold
    char pad5598[0x5DB0 - 0x5598];
};
extern PlayerSlot player[];

class SkillBash {
public:
    int canCast(Creature *c);
};

// A player can bash only with something to bash with; else the warning shows.
int SkillBash::canCast(Creature *c)
{
    int ok = 1;
    if (c->flags & 0x40) {
        if (!player[((Player *)c)->slot].f5594) {
            hudSetInfoMessage(textGetString((char *)D_00478708), 0xB4, ((Player *)c)->slot, 0);
            ok = 0;
        }
    }
    return ok;
}
