// GroundPoundEffect::msg_run (main/SkillGroundPound), on its own.
#define GROUNDPOUNDEFFECT_RUN   // its declaration in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "item.h"
#include "light.h"
#include "particle.h"
#include "vec.h"

float icos(int a);
float isin(int a);
void *blockAlloc(int size);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void gameSetCameraShake(float amount, bool quiet);
void objectFindInBox(Point3 lo, Point3 hi, GameObject **out, int max);
void objectAddToDeleteList(GameObject *o);
extern unsigned int asyncRandState;
extern ParticleDef dustParticle, groundpoundParticle0, groundpoundParticle1, groundpoundParticle2;
extern ParticleDef splashParticle asm("splashParticle_008D65A0");   // static in the unit, like the two below
extern ParticleDef sparkParticle asm("sparkParticle_008D6500");
extern ParticleDef smokeParticle asm("smokeParticle_008D6550");

// The skill as far as msg_run reads it: getRampDamage is slot 0x48, getRankValue slot 0x58.
struct PoundSkill {
    char pad00[0x60];
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void getRampDamage(int index, int rank, float scale, int flag, int *lo, int *hi);
    virtual void vfn9();
    virtual int getRankValue(int index, int rank);
};

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

inline int asyncRand()
{
    asyncRandState = asyncRandState * 0x19660D + 0x3C6EF35F;
    return asyncRandState >> 16;
}

inline float asyncRandf() { return asyncRand() * 0.0000152587890625f; }

inline Point3 asyncRandomPoint()
{
    Point3 p;
    do {
        p.x = asyncRandf() * 2.0f - 1.0f;
        p.y = asyncRandf() * 2.0f - 1.0f;
        p.z = asyncRandf() * 2.0f - 1.0f;
    } while (p.x * p.x + p.y * p.y + p.z * p.z > 1.0f);
    return p;
}

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// f4C counts the frames, f4F tells whether the pound hit water and f50 whether it only is a small one. The first frame throws up a ring
// of dust, a flash and debris, shakes the camera and hurts the enemies in reach, some of which are stunned and glow; the light fades
// until the effect is deleted after 30 frames.
void GroundPoundEffect::msg_run()
{
    Point3 at, v;
    if (f4C == 0) {
        float reach = ((PoundSkill *)f58)->getRankValue(1, f4D) * 12;
        if (f50)
            reach = 24.0f;
        for (int a = 0; a < 0x10000; a += 400) {
            at.x = pos.x + icos(a) * reach;
            at.y = pos.y + isin(a) * reach;
            at.z = pos.z + 12.0f;
            v.x = (randf(this) - 0.5f) * 12.0f * 0.21577943f;
            v.y = (randf(this) - 0.5f) * 12.0f * 0.21577943f;
            v.z = randf(this) * 12.0f * 2.4941104f;
            P_AddParticle(&dustParticle, &at, &v, 0.0f);
        }
        Point3 front(icos(heading) * 24.0f, isin(heading) * 24.0f, 0.0f);
        front += pos;
        new (blockAlloc(0xBC)) LightEffect(front, 193.0f, 117.0f, 57.0f, -32.0f, 193.0f, 117.0f, 57.0f, -32.0f, 9.0f, 0.0f, 0.8f, 0.3f);
        short a = 0;
        for (int i = 0; i < 60; i++) {
            Point3 dir(icos(a) * 100.0f, isin(a) * 100.0f, asyncRandf() * 20.0f);
            if (reach < 152.0f)
                P_AddParticle(&groundpoundParticle0, &front, &dir, 0.1f);
            else if (reach < 232.0f)
                P_AddParticle(&groundpoundParticle1, &front, &dir, 0.1f);
            else
                P_AddParticle(&groundpoundParticle2, &front, &dir, 0.1f);
            a += 0x444;
        }
        if (!f50) {
            int count = 23;
            if (f4F)
                count = 46;
            for (int i = 0; i < count; i++) {
                v.x = (asyncRandf() - 0.5f) * 12.0f * 1.2333333f;
                v.y = (asyncRandf() - 0.5f) * 12.0f * 1.2333333f;
                v.z = asyncRandf() * 12.0f * 3.7999998f;
                if (f4F)
                    P_AddParticle(&splashParticle, &pos, &v, 0.0f);
                else
                    P_AddParticle(&sparkParticle, &pos, &v, 0.0f);
            }
        }
        if (f4F)
            worldPerturbWater(world, pos, 3573.0f, 36.0f);
        else if (!f50)
            floorAdd(pos, asyncRand(), 12.0f, 9, 0);
        if (!f50)
            gameSetCameraShake(f4D * 0.714993f + 5.0f, false);
        GameObject *found[512];
        Point3 lo(pos.x - reach, pos.y - reach, pos.z - reach);
        Point3 hi(pos.x + reach, pos.y + reach, pos.z + reach);
        objectFindInBox(lo, hi, found, 512);
        for (int i = 0; found[i]; i++) {
            if (f98.first && ((Creature *)f98.first->object)->isEnemy(found[i]) && dist2D(&pos, &found[i]->pos) < reach + found[i]->radius) {
                int least, most;
                ((PoundSkill *)f58)->getRampDamage(0, f4D, 0.2f, 0, &least, &most);
                gameAttackResolver(found[i], (GameObject *)f98.first->object, least, most, 100000, 0, 0, 0x80100, 0, false);
                Creature *c = (Creature *)found[i];
                if ((c->flags & 0x20) && c->hitPoints >= 0.0f) {
                    if ((int)(eRand() % 100 + 1) > 100 - ((PoundSkill *)f58)->getRankValue(2, f4D)) {
                        c->stun(((PoundSkill *)f58)->getRankValue(3, f4D) * 60);
                        c->glow.r = c->glow.r2 = 90;
                        c->glow.g = c->glow.g2 = 150;
                        c->glow.b = c->glow.b2 = 150;
                        c->glow.a = 100;
                    }
                }
            }
        }
    } else if (f4C == 30) {
        objectAddToDeleteList(this);
    }
    if (!f4F && !f50 && f4C < 4) {
        v = asyncRandomPoint() * 3.0f;
        P_AddParticle(&smokeParticle, &pos, &v, 0.0f);
    }
    if (f4F) {
        at.x = pos.x + (asyncRandf() - 0.5f) * 50.0f;
        at.y = pos.y + (asyncRandf() - 0.5f) * 50.0f;
        at.z = pos.z - 36.0f;
        worldPerturbWater(world, at, 3516.0f, 5.0f);
    }
    lightSetRadius(&light, f54);
    f54 -= 3.8957685f;
    if (f54 < 0.0f)
        f54 = 0.0f;
    f4C++;
}
