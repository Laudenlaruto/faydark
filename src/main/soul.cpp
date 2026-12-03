// Unit main/Soul.
#include "soul.h"
#include "demon.h"
#include "math3d.h"

extern char levelName[];
extern const char D_00485240[];     // "airhub"
extern "C" int strcasecmp(const char *a, const char *b);

// Whether a Demon that is not flagged 8 stands within 300 units.
int Soul::demonNear()
{
    GameObject *list[128];
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float lx = pos.x - 300.0f;
    float ly = pos.y - 300.0f;
    float lz = pos.z - 300.0f;
    plo->x = lx;
    lo.y = ly;
    lo.z = lz;
    float hx = pos.x + 300.0f;
    float hy = pos.y + 300.0f;
    float hz = pos.z + 300.0f;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++) {
        if (typeid(*list[i]) == typeid(Demon) && !(list[i]->flags & 8))
            return 1;
    }
    return 0;
}

_drawRecord *modelGetAttachmentMatrix(_modelHeader *m, AnimationState *a, int index, Matrix34 *out, float scale);
void matRot(Matrix34 *m, int axis, short angle);
#ifdef NONMATCHING
// FAKEMATCH: Minion::getSoulAttachMatrix(Matrix34 *) is declared as a plain function with an asm label, because a
// Minion member in creature.h shifts the data layout (launchPeers moves by 0x40) and breaks the link check.
void getSoulAttachMatrix(Minion *m, Matrix34 *out) asm("getSoulAttachMatrix__6MinionP8Matrix34");

// Carried by a minion it is drawn on the minion's attachment point; in state 0x11 it is drawn turned over.
void Soul::msg_draw()
{
    if (owner) {
        Matrix34 m1, m2;
        getSoulAttachMatrix(owner->minion, &m1);
        modelGetAttachmentMatrix((_modelHeader *)resources[3].anim, &animation, 0, &m2, 1.0f);
        matInvert(&m2, &m2);
        matMul(&m1, &m2, &m1);
        Point3 at;
        Point3 *pat = &at;
        pat->x = pos.x;
        at.y = pos.y;
        at.z = pos.z + height * 0.5f;
        _drawRecord *rec = modelDrawShadow((_modelHeader *)resources[3].anim, 1, &m1, &animation, 0);
        modelDraw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 1, at, &m1, &animation,
                  activeChunks, rec, 0);
    } else if (state == 0x11) {
        Point3 at;
        Matrix34 m3;
        Point3 *pat = &at;
        pat->x = pos.x;
        at.y = pos.y;
        at.z = pos.z + height * 0.5f;
        matMakeTransYawScale(&m3, pos, (short)(heading + 0x5F40), speedScale);
        matRot(&m3, 0, 0x4FA0);
        _drawRecord *rec = modelDrawShadow((_modelHeader *)resources[3].anim, 1, &m3, &animation, 0);
        modelDraw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 1, at, &m3, &animation,
                  activeChunks, rec, 0);
    } else {
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    }
}
#endif

extern ParticleDef soulParticle;

// Only a Demon hurts it; every hit sprays up to 6 particles from random points of its model.
// NONMATCHING: 48/166 identical, same size. Retail keeps vel.z as a store/load/multiply and only uses $f20-$f22;
// ours folds the zero into a constant register ($f22/$f23) and shifts the register allocation.
#ifdef NONMATCHING
void Soul::msg_hurt(float damage, GameObject *from, int kind)
{
    if (typeid(*from) == typeid(Demon)) {
        Creature::msg_hurt(damage, from, kind);
        int count = modelGetNmShadowPoints(getModel());
        for (int i = 0; count && i < 6; i++) {
            Point3 p;
            float f;
            modelGetShadowPos(getModel(), &animation, pos, heading - 0x4000, (int)eRand() % count, &p, &f, 0,
                              speedScale);
            Point3 vel;
            Point3 r;
            do {
                r.x = (float)(int)eRand() / 65536.0f * 2.0f - 1.0f;
                r.y = (float)(int)eRand() / 65536.0f * 2.0f - 1.0f;
                r.z = (float)(int)eRand() / 65536.0f * 2.0f - 1.0f;
            } while (r.x * r.x + r.y * r.y + r.z * r.z > 1.0f);
            vel = r;
            vel.z = 0.0f;
            vel.x = vel.x * 15.0f;
            vel.y = vel.y * 15.0f;
            vel.z = vel.z * 15.0f;
            P_AddParticle(&soulParticle, &p, &vel, 0.0f);
        }
    }
}
#endif

// On trigger 0 it goes to state 10 with its processing flag cleared for the change.
void Soul::msg_trigger(int id)
{
    if (id != 0)
        return;
    char saved = processing;
    processing = 0;
    setState(10);
    processing = saved;
}

// Nothing is saved (or loaded, below) in the "airhub" level; returns the number of bytes used.
int Soul::msg_save(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_save(buf);
    return buf - start;
}

int Soul::msg_load(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_load(buf);
    return buf - start;
}
