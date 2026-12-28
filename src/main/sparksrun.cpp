// Sparks::msg_run (main/Container), on its own.
#define SPARKS_RUN              // its declaration in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "insphere.h"
#include "light.h"
#include "vec.h"

void soundPan2D(int id, Point3 *at, float volume);
void makeExplosion(Point3 at, float size);
void objectRadialDamage(GameObject *from, Point3 at, int damage, float radius, float push, int kind, int damage2, int a);
extern ParticleDef trailParticle asm("trailParticle_007D7540");
extern ParticleDef fireSmokeParticle, fireSmoke, fireHitParticle;

// Flies along f58 until the frame f54 (0 once it has hit something), with sparks and smoke behind it and its light; then it bursts, and with fB0 it hurts
// what is near, in the name of the one who threw it.
void Sparks::msg_run()
{
    float speed = 9.6f;
    ParticleDef *trail = &trailParticle;
    if (frameNm < f54) {
        if (move(f58) == 1)
            f54 = 0;
        soundPan2D(fA4, &pos, 1.0f);
        for (int i = 0; i < 3; i++) {
            Point3 v;
            inSphere(this, &v);
            v *= speed;
            P_AddParticle(trail, &pos, &v, 0.0f);
        }
        for (int i = 0; i < 5; i++) {
            Point3 v;
            inSphere(this, &v);
            v *= speed;
            inSphere(this, &v);
            v *= speed;
            P_AddParticle(&fireSmokeParticle, &pos, &v, 0.0f);
        }
        if ((unsigned short)(eRand() & 1)) {
            Point3 v;
            Point3 at = pos - f58 * (1.0f / 60.0f) * 5.0f;
            inSphere(this, &v);
            v *= 10.0f;
            P_AddParticle(&fireSmoke, &at, &v, 0.0f);
        }
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    } else {
        float burst = 57.6f;
        for (int i = 0; i < 50; i++) {
            Point3 v;
            inSphere(this, &v);
            v *= burst;
            P_AddParticle(&fireHitParticle, &pos, &v, 0.0f);
        }
        if (fB0 > 0) {
            GameObject *from = this;
            if (f4C.first)
                from = (GameObject *)f4C.first->object;
            makeExplosion(pos, 2.0f);
            objectRadialDamage(from, pos, fB0, 40.0f, fB4, 0x40820, fB0, 0);
        }
        delete this;
    }
}
