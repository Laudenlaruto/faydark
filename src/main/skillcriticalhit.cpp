// SkillCriticalHit::getCriticalChance (unit main/SkillCriticalHit). Like skillcancast.cpp it includes creature.h, which
// owns Spell, so the skill and the spell are declared here by what is used (the vptr sits at 0x60, see skill.h).
#include "net.h"
#include "item.h"
#include "player.h"

class SpellCriticalHit : public Spell {
};

class SkillCriticalHit {
public:
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void getRange(float scale, int index, int rank, int flag, int *lo, int *hi);
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
    virtual int vfn11(int index, int rank);
    virtual void vfn12();
    virtual void vfn13();
    virtual int getRank(int level, int flag);           // vtable slot 0x78
    float getCriticalChance(Player *p, int level);
};

extern int nmPlayersAlive;
extern int playersAlive[];              // the numbers of the players that are alive
int playerGetSkillRank(int who, int skill);

// The chance of a critical hit for p: the skill rank of p, or of the nearest other player in range who has the spell
// running and a rank of its own (the aura helps its neighbours).
float SkillCriticalHit::getCriticalChance(Player *p, int level)
{
    if (level == 0 || !p->checkIfSpellIsRunning(typeid(SpellCriticalHit))) {
        level = 0;
        for (int i = 0; i < nmPlayersAlive; i++) {
            int n = playersAlive[i];
            if (n == p->slot)
                continue;
            Point3 *mine = &p->pos;
            Point3 *at = &player[n].creature->pos;
            float dx = at->x - mine->x;
            float dy = at->y - mine->y;
            float dz = at->z - mine->z;
            if (dx * dx + dy * dy + dz * dz < 1000000.0f) {
                if (player[playersAlive[i]].creature->checkIfSpellIsRunning(typeid(SpellCriticalHit))) {
                    int rank = playerGetSkillRank(playersAlive[i], 0x35);
                    if (rank) {
                        float reach = (float)(getRankValue(1, rank) * 12);
                        Point3 *o = &player[playersAlive[i]].creature->pos;
                        float ex = o->x - mine->x;
                        float ey = o->y - mine->y;
                        float ez = o->z - mine->z;
                        if (ex * ex + ey * ey + ez * ez < reach * reach) {
                            if (rank > 0)
                                level = rank;
                            break;
                        }
                    }
                }
            }
        }
    }
    int rank = getRank(level, 20);
    if (rank == 0)
        return 0.0f;
    return (float)getRankValue(0, rank) * 0.01f;
}

// The particles of the unit.
#include "particle.h"
extern ParticleDef aura asm("aura_008D76D0");
ParticleDef aura(107, 210, 209, 140, 198, 199, 244, 147, 2.0f, 1.0f, -2.0f, 2, 1, 5, 0);
