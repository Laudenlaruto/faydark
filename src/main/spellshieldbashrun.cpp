// SpellShieldBash::run (unit main/SkillShieldBash), on its own: SpellShieldBash is declared here from what the function reads.
#include "player.h"
#include "gameobject.h"

extern unsigned int syncRandState;

class SpellShieldBash : public Spell {
public:
    int f18;                    // 0x18: the hit has landed
    int f1C;                    // 0x1C: the animation has reached its strike
    Creature *target;           // 0x24 (0x20 is unused)
    int f20;
    void run(Point3 p, short heading);
    void doEffect();
};

// The skill as far as run reads it: getRange is slot 0x48, getRankValue slot 0x58.
struct BashSkillPad { char pad[0x60]; };
struct BashSkill : BashSkillPad {
    virtual void s08();
    virtual void s10();
    virtual void s18();
    virtual void s20();
    virtual void s28();
    virtual void s30();
    virtual void s38();
    virtual void s40();
    virtual void getRange(float scale, int index, int rank, int flag, int *lo, int *hi);
    virtual void s50();
    virtual int getRankValue(int index, int rank);
};

struct PadSlot { char b[0x58]; };
extern PadSlot pad[];
extern char netForceLocalUpdate;
void playerMove(Player *p, int mode, PadSlot *pd, Point3 *to);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos,
                               Point3 *dir, float scale);
void objectGetSortedCreatureList(Point3 at, short heading, float range, float cone, ListHead *out, Creature *except);
void objectGetListInRadius(Point3 at, short heading, float radius, ListHead *out);
int netPlayerIsLocal(int player);

#ifdef NONMATCHING
// NONMATCHING: 139/400 aligned, size 0x634 vs 0x640 (playerMove is a Player member in retail, declared free here; the
// attack flags, the stun slot and the LightEffect arguments are guesses; the stack layout differs): the bash
// swings with the animation; when it lands it hits up to getRankValue(3) creatures in front, stunning or shoving
// them, and lights the spot; when the animation ends the spell removes itself.
void SpellShieldBash::run(Point3 p, short heading)
{
    ListHead found;
    Player *pl = (Player *)caster;
    Point3 at = p;
    found.first = 0;
    int ev = pl->playerAdvanceAnimation(1.0f);
    playerMove(pl, 3, &pad[pl->slot], 0);
    if (target) {
        Point3 aim = target->pos;
        pl->turnToFace(0, aim);
    }
    if (ev & 2)
        f1C = 1;
    if (f18 == 0) {
        if (f1C != 0) {
            BashSkill *sk = *(BashSkill **)((char *)this + 8);
            signed char rank = *(signed char *)this;
            int lo, hi;
            int flags = 0x80000;
            int maxHits = sk->getRankValue(3, rank);
            int chance = sk->getRankValue(1, rank);
            int dur = sk->getRankValue(2, rank) * 60;
            if (rank < 6)
                flags = 0x40000;
            if (rank >= 16)
                flags = 0x200000;
            Point3 *pp = &pl->pos;
            Point3 origin = *pp;
            Point3 attach;
            modelGetCharAttachmentPos(pl->modelHeader, origin, pl->heading, &pl->animation, 0, &attach, 0, 1.0f);
            objectGetSortedCreatureList(at, pl->heading, 41.0f, -1.0f, &found, 0);
            int hits = 0;
            ListNode *n = found.first;
            if (n && maxHits > 0) {
                do {
                    Creature *o = (Creature *)n->object;
                    if (!(o->flags & 0x01000000)) {
                        sk->getRange(0.0f, 0, rank, 0, &lo, &hi);
                        gameAttackResolver(o, pl, (float)lo, (float)hi, 100000, 0, 0, flags, 0, false);
                        if (!(o->hitPoints > 0.0f)) {
                            o->glow.r2 = o->glow.r = 100;
                            o->glow.g2 = o->glow.g = 100;
                            o->glow.b2 = o->glow.b = 0x40;
                            o->glow.a = 0x40;
                        } else {
                            syncRandState = syncRandState * 0x19660D + 0x3C6EF35F;
                            if (chance < (syncRandState >> 16) % 100 + 1) {
                                o->glow.r2 = o->glow.r = 100;
                                o->glow.g2 = o->glow.g = 100;
                                o->glow.b2 = o->glow.b = 0x40;
                                o->glow.a = 0x40;
                            } else {
                                o->stun(dur);
                                o->glow.r2 = o->glow.r = 0x3A;
                                o->glow.g2 = o->glow.g = 0x9B;
                                o->glow.b2 = o->glow.b = 0x9A;
                                o->glow.a = 0x48;
                            }
                        }
                        if (f18 == 0) {
                            void *mem = blockAlloc(0xBC);
                            if (mem) {
                                Point3 where;
                                where.x = o->pos.x + 0.0f;
                                where.y = o->pos.y;
                                where.z = o->pos.z + 64.0f;
                                new (mem) LightEffect(where, 0.0f, 0.0f, 161.0f, 138.0f, 64.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                                      180.0f, 60.0f);
                            }
                        }
                        hits++;
                        f18 = 1;
                    }
                    n = n->next;
                } while (n && hits < maxHits);
            }
            if (f18 == 0) {
                Point3 where = *pp;
                objectGetListInRadius(where, pl->heading, 41.0f, &found);
                for (n = found.first; n; n = n->next) {
                    Creature *o = (Creature *)n->object;
                    if (!(o->flags & 0x01000000) && !(o->flags & 0x01000060)) {
                        sk->getRange(0.0f, 0, rank, 0, &lo, &hi);
                        gameAttackResolver(o, pl, (float)lo, (float)hi, 100000, 0, 0, flags, 0, false);
                        f18 = 1;
                        break;
                    }
                }
            }
            f18 = 1;
        } else {
            doEffect();
        }
    }
    if (!(pl->glowType & 0x10) || pl->stunEnd != 0) {
        pl->f578 = 2;
        delete this;
        listDestroy(&found);
        return;
    }
    if (netPlayerIsLocal(pl->slot))
        netForceLocalUpdate = 0x3C;
    listDestroy(&found);
}
#endif
