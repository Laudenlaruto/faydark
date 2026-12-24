// SpellHornOmenEffect::run (unit main/SpellHornOmenEffect). Like spellclericrootrun.cpp it includes creature.h, which owns
// Spell, so the effect is declared here by what it uses.
#include "creature.h"
#include "vec.h"

struct Matrix33;
extern int frameNm;
extern ParticleDef hornomenParticle1;
void P_OpenParticleSystem(int id);
void P_CloseParticleSystem(int id);
void P_SetParticleSystemMatrix(int id, Matrix34 *m);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void modelGetShadowPos(_modelHeader *m, AnimationState *anim, Point3 at, short heading, int index, Point3 *out, float *outF,
                       Matrix33 *outM, float scale);

class SpellHornOmenEffect : public Spell {
public:
    int endFrame;               // 0x18
    int particles;              // 0x1C: the particle system id
    void run(Point3 p, short heading);
    Point3 inSphere()
    {
        Point3 v;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        return v;
    }
};

#ifdef NONMATCHING
// NONMATCHING: 481/513 aligned (474 identical), size 0x804 as retail. What differs is the order in which the eight glow
// halves are stored in both branches, and the caster's register there (v0 in retail, t0 in ours).
// Marks the caster with the omen for ten seconds: its glow comes up over the first 140 frames while sparks, thinning out
// towards the start, gather on the points of its model; after that it glows steadily with 150 sparks a frame.
void SpellHornOmenEffect::run(Point3 p, short heading)
{
    if (frameNm < endFrame) {
        float age = frameNm - endFrame + 0x258;
        Creature *c = (Creature *)caster;
        if (age < 140.0f) {
            float t = age * 0.007142856717f;
            int r = t * 225.0f;
            int g = t * 20.0f;
            int a = t * 100.0f;
            c->glow.a = c->glow.pad = a;
            c->glow.r2 = r;
            c->glow.g2 = g;
            c->glow.r = r;
            c->glow.g = g;
            c->glow.b = c->glow.b2 = 0;
            Matrix34 m;
            matMakeTransYaw(&m, c->pos, c->heading);
            P_SetParticleSystemMatrix(particles, &m);
            P_OpenParticleSystem(particles);
            int n = modelGetNmShadowPoints(((Creature *)caster)->getModel());
            if (n) {
                Point3 at;
                Point3 vel;
                Point3 zero(0.0f, 0.0f, 0.0f);
                for (int i = 0; i < t * 150.0f; i++) {
                    modelGetShadowPos(((Creature *)caster)->getModel(), &((Creature *)caster)->animation, zero, 0,
                                      (int)eRand() % n, &at, 0, 0, 1.0f);
                    at += inSphere() * 3.000786781f;
                    vel = inSphere() * 30.00029182f;
                    P_AddParticle(&hornomenParticle1, &at, &vel, 0.0f);
                }
            }
        } else {
            c->glow.a = c->glow.pad = 100;
            c->glow.r = c->glow.r2 = 225;
            c->glow.g = c->glow.g2 = 20;
            c->glow.b = c->glow.b2 = 0;
            Matrix34 m;
            matMakeTransYaw(&m, c->pos, c->heading);
            P_SetParticleSystemMatrix(particles, &m);
            P_OpenParticleSystem(particles);
            int n = modelGetNmShadowPoints(((Creature *)caster)->getModel());
            if (n) {
                Point3 at;
                Point3 vel;
                Point3 zero(0.0f, 0.0f, 0.0f);
                for (int i = 0; i < 150; i++) {
                    modelGetShadowPos(((Creature *)caster)->getModel(), &((Creature *)caster)->animation, zero, 0,
                                      (int)eRand() % n, &at, 0, 0, 1.0f);
                    at += inSphere() * 3.000786781f;
                    vel = inSphere() * 30.00029182f;
                    P_AddParticle(&hornomenParticle1, &at, &vel, 0.0f);
                }
            }
        }
        P_CloseParticleSystem(particles);
    } else {
        delete this;
    }
}
#endif
