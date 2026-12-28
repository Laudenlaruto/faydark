// LavaBomb::msg_run (main/LavaMonster), on its own.
#define LAVABOMB_RUN            // its declaration in lavamonster.h
#include "gameobject.h"
#include "creature.h"
#include "lavamonster.h"
#include "insphere.h"
#include "vec.h"

void *blockAlloc(int size);
void addEffect(int kind, Point3 at);
float worldFindPointHeight(_worldHeader *w, Point3 at);
extern _worldHeader *world;
extern ParticleDef lavamonsterParticle1, lavamonsterParticle2;
extern char D_0046D5B0[];       // "lavabst.lmp"
extern char D_0046D760[];       // "lavarock.vif"
extern char D_0046D770[];       // "lavarock.tex"

// The bomb falls and tumbles and sheds sparks; where it hits it bursts into sparks and six pieces of lava, which keep some of its way.
void LavaBomb::msg_run()
{
    int i;
    Point3 at, v;
    f1C4 -= 2000;
    f1AC.z -= 8.9999991f;
    for (i = 0; i < 7; i++) {
        at = randomPoint(this);
        at *= radius;
        at += pos;
        inSphere(this, &v);
        v *= 10.0f;
        v.z *= 10.0f;
        P_AddParticle(&lavamonsterParticle1, &at, &v, 0.0f);
    }
    for (i = 0; i < 1; i++) {
        at = randomPoint(this);
        at *= radius;
        at += pos;
        inSphere(this, &v);
        v *= 10.0f;
        v.z *= 10.0f;
        P_AddParticle(&lavamonsterParticle2, &at, &v, 0.0f);
    }
    int hit = move(f1AC);
    if (hit) {
        fEC = 0;
        if (f1C8)
            soundPlaySequence(f1C8, this, 1.0f);
        for (i = 0; i < 250; i++) {
            at = randomPoint(this);
            at *= radius;
            at += pos;
            inSphere(this, &v);
            v *= 30.0f;
            P_AddParticle(&lavamonsterParticle1, &at, &v, 0.0f);
        }
        if (hit == 2) {
            if (fCC)
                addEffect(2, pos);
            else
                addEffect(2, pos);
        } else if (hit == 1) {
            Point3 ground = pos;
            ground.z = worldFindPointHeight(world, pos) + 5.0f;
            addEffect(2, ground);
        }
        for (int i = 1; i < 7; i++) {
            char *lump = D_0046D5B0;
            PhProp *p = new (blockAlloc(sizeof(PhProp))) PhProp(pos, lump, D_0046D760, D_0046D770, 1 << i, 0x112, 0, 1.0f);
            if (p) {
                p->fFC.x = p->fFC.x * 0.3f + f1AC.x * 0.3f;
                p->fFC.y = p->fFC.y * 0.3f + f1AC.y * 0.3f;
                p->f30 *= 0.6f;
                p->initStuff(0x112);
            }
        }
    }
    if (frameNm >= fEC)
        delete this;
}
