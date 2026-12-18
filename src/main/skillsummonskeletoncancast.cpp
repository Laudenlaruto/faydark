// SkillSummonSkeleton::canCast (unit main/SkillSummonSkeleton), on its own: the skill's class and the creature's layout are
// declared by what is used (same arrangement as skillcancast.cpp).
void *objectFindObject(char *name);
extern char *skelightName[4];   // the name of the light each player's skeleton spell leaves in the world

class Creature {
public:
    char pad00[0xC];
    int flags;                  // 0x0C: bit 6 = a player
    char pad10[0x3C0 - 0x10];
    unsigned int slot;          // 0x3C0
};

class SkillSummonSkeleton {
public:
    int canCast(Creature *c);
};

// Only a player can summon, and only while their skeleton's light is not in the world yet.
int SkillSummonSkeleton::canCast(Creature *c)
{
    if ((c->flags & 0x40) && c->slot < 4) {
        if (!objectFindObject(skelightName[c->slot]))
            return 1;
    }
    return 0;
}
