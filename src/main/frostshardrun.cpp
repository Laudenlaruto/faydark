// FrostShard::msg_run (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "list.h"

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

#ifdef NONMATCHING
// NONMATCHING: first draft, 148/419 aligned, size 0x610 vs 0x68c: retail uses more saved float registers (frame 336) and loops differently. The PhProp texture and flag arguments are guesses.
// Flies on, throwing ice sparks; when it stops it plays a shatter sound and sprays ice chunks.
void FrostShard::msg_run()
{
    for (int i = 0; i < 30; i++) {
        Point3 p, v;
        do {
            p.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            p.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            p.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (p.x * p.x + p.y * p.y + p.z * p.z > 1.0f);
        p.x *= 9.036941528f;
        p.y *= 9.036941528f;
        p.z *= 9.036941528f;
        p.x += pos.x;
        p.y += pos.y;
        p.z += pos.z;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        v.x *= 31.19820595f;
        v.y *= 31.19820595f;
        v.z *= 31.19820595f;
        P_AddParticle(&shockoffrostParticle1, &p, &v, 0.0f);
    }
    for (int i = 0; i < 20; i++) {
        Point3 p, v;
        do {
            p.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            p.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            p.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (p.x * p.x + p.y * p.y + p.z * p.z > 1.0f);
        p.x *= 6.999896526f;
        p.y *= 6.999896526f;
        p.z *= 6.999896526f;
        p.x += pos.x;
        p.y += pos.y;
        p.z += pos.z;
        do {
            v.x = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.y = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
            v.z = 2.0f * ((float)(int)eRand() * 0.0000152587890625f) - 1.0f;
        } while (v.x * v.x + v.y * v.y + v.z * v.z > 1.0f);
        v.x *= 16.00000572f;
        v.y *= 16.00000572f;
        v.z *= 16.00000572f;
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
        char name[80];
        sprintf(name, D_00479888, eRand() % 3 + 1);
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486520, name), pos, 1.0f);
        addEffect(10, pos);
        for (int n = 0; n < (int)((float)(int)eRand() * 0.0000152587890625f * 4.0f); n++) {
            PhProp *c = (PhProp *)blockAlloc(0x248);
            if (c) {
                new (c) PhProp(pos, D_00486520, D_00479868, D_00479878, 0, 0, 0, 1.0f);
                if (c) {
                    *(float *)((char *)c + 0xFC) = *(float *)((char *)c + 0xFC) * 0.2999999821f + vel.x * 0.2999999821f * 1.715999961f;
                    *(float *)((char *)c + 0x30) *= 0.5999999642f;
                    *(float *)((char *)c + 0x100) = *(float *)((char *)c + 0x100) * 0.2999999821f + vel.y * 0.2999999821f * 1.715999961f;
                    c->initStuff(0x112);
                }
            }
        }
        delete this;
    }
}
#endif
