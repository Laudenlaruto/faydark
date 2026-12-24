// FrostShard::msg_run (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"
#include "vec.h"
#include "insphere.h"

extern int frameNm;
extern char D_00486520[];       // "fx.lmp"
extern char D_00479868[];       // "iceshard.vif"
extern char D_00479878[];       // "iceshard.tex"
extern char D_00479888[];       // the sound name format
extern ParticleDef shockoffrostParticle1;
extern ParticleDef shockoffrostParticle2;
void *blockAlloc(int n);
int soundPlaySequence(struct AnimationHeader *h, Point3 at, float volume);

class FrostShard : public Projectile {
public:
    char pad54[0x5C - 0x54];
    int f5C;
    Point3 vel;                 // 0x60
    int stop;                   // 0x6C
    int f70;
    void msg_run();
};

// Flies on, throwing ice sparks; when it stops it plays a shatter sound and sprays ice chunks.
void FrostShard::msg_run()
{
    Point3 v, p;
    for (int i = 0; i < 30; i++) {
        inSphere(this, &p);
        p *= 9.036942f;
        p += pos;
        inSphere(this, &v);
        v *= 31.198206f;
        P_AddParticle(&shockoffrostParticle1, &p, &v, 0.0f);
    }
    for (int i = 0; i < 20; i++) {
        inSphere(this, &p);
        p *= 6.999897f;
        p += pos;
        inSphere(this, &v);
        v *= 16.000006f;
        P_AddParticle(&shockoffrostParticle2, &p, &v, 0.0f);
    }
    f5C -= 2000;
    int r = move(vel);
    if (r & 2) {
        if (f70)
            stop = 0;
    }
    if (r & 1)
        stop = 0;
    if (frameNm >= stop) {
        char name[64];
        sprintf(name, D_00479888, eRand() % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486520, name), pos, 1.0f);
        addEffect(10, pos);
        for (int n = 0; n < (int)((int)eRand() * 0.0000152587890625f * 4.0f); n++) {
            PhProp *c = new (blockAlloc(0x248)) PhProp(pos, D_00486520, D_00479868, D_00479878, 1 << n, 0x112, 0, 1.0f);
            if (c) {
                *(float *)((char *)c + 0xFC) = *(float *)((char *)c + 0xFC) * 0.3f + vel.x * 0.3f * 1.716f;
                *(float *)((char *)c + 0x100) = *(float *)((char *)c + 0x100) * 0.3f + vel.y * 0.3f * 1.716f;
                *(float *)((char *)c + 0x30) *= 0.6f;
                c->initStuff(0x112);
            }
        }
        delete this;
    }
}
