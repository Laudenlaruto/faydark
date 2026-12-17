// SkillCyclone::canCast (main/SkillCyclone).
#include "player.h"

extern const char D_00477F28[];

unsigned short *textGetString(char *name);
void hudSetInfoMessage(unsigned short *text, int time, int a, char b);

struct CyclonePlayerSlot {
    char pad0000[0x5C1E];
    signed char f5C1E;          // 0x5C1E: what the cyclone needs to be 4
    char pad5C1F[0x5DB0 - 0x5C1F];
};
extern CyclonePlayerSlot player[];

class SkillCyclone {
public:
    int canCast(Creature *c);
};

// A player can cast it only when that state is not 4; else the warning shows.
int SkillCyclone::canCast(Creature *c)
{
    int ok = 1;
    if (c->flags & 0x40) {
        if (player[((Player *)c)->slot].f5C1E == 4) {
            ok = 0;
            hudSetInfoMessage(textGetString((char *)D_00477F28), 0xB4, ((Player *)c)->slot, 0);
        }
    }
    return ok;
}
