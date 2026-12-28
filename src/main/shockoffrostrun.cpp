// ShockOfFrost::msg_run (unit main/SkillShockOfFrost), on its own.
#include "gameobject.h"
#include "creature.h"
#include "insphere.h"
#include "list.h"
#include "light.h"
#include "math3d.h"
#include "vec.h"

float icos(int a);
float isin(int a);
void objectAddToRunList(GameObject *o);
void *blockAlloc(int n);
void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
extern int frameNm;
extern char D_00486520[];       // "fx.lmp"
extern char D_00479868[];       // "iceshard.vif"
extern char D_00479878[];       // "iceshard.tex"
extern char D_004798B0[];       // the sound of the end
extern ParticleDef shockoffrostParticle1;
extern ParticleDef shockoffrostParticle2;
extern ParticleDef shockoffrostParticle3;

#include "shockoffrost.h"

class FrostShard : public Projectile {
public:
    ListHead f54;               // 0x54: the owner's link
    short f58;
    char pad5A[0x60 - 0x5A];
    Point3 vel;                 // 0x60
    int stop;                   // 0x6C: frame it expires
    int f70;
    Skill *skill;               // 0x74
    GameObject *target;         // 0x78

    // A shard that flies along its heading at 350 a second for a second.
    FrostShard(Point3 at, short h, int rank, GameObject *caster, Skill *sk, GameObject *tg) : Projectile(at, caster, 0)
    {
        if (caster)
            listOnewayLink(&f54, (ListHead *)caster, caster);
        f58 = rank;
        heading = h;
        vel = Point3(icos(heading) * 350.0f, isin(heading) * 350.0f, 0.0f);
        stop = frameNm + 60;
        skill = sk;
        target = tg;
        f70 = 0;
        objectAddToRunList(this);
    }
    void msg_run();
    void msg_collision(GameObject *other);
    void msg_draw();
};

class FrostBoltSkill {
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
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual int getEffectValue(int index, int rank, void *caster);    // vtable slot 0x70
};

// Flies on with ice sparks around it. When it hits the ground, has hurt something and flies into something else, or its time is
// over, it breaks into chunks of ice and as many shards as the skill's rank gives, which fly off where there is room.
void ShockOfFrost::msg_run()
{
    Point3 v, p;
    Matrix34 m;
    *(Point3 *)&light.x = pos;
    lightUpdatePosition(&light);
    matMakeTransYaw(&m, pos, heading - 0x7FFF);
    spark1.x = 0.0f;
    spark1.y = icos(frameNm * 4000) * 6.0f;
    spark1.z = isin(frameNm * 4000) * 6.0f;
    spark2.x = 0.0f;
    spark2.y = -icos(frameNm * 4000) * 6.0f;
    spark2.z = -isin(frameNm * 4000) * 6.0f;
    matTransform(&spark1, &m, &spark1);
    matTransform(&spark2, &m, &spark2);
    for (int i = 0; i < 30; i++) {
        inSphere(this, &p);
        p *= 9.036942f;
        p.x += icos(heading) * 12.0f;
        p.y += isin(heading) * 12.0f;
        p += pos;
        inSphere(this, &v);
        v *= 31.198206f;
        P_AddParticle(&shockoffrostParticle1, &p, &v, 0.0f);
    }
    for (int i = 0; i < 20; i++) {
        inSphere(this, &p);
        p *= 6.999897f;
        p.x += icos(heading) * 12.0f;
        p.y += isin(heading) * 12.0f;
        p += pos;
        inSphere(this, &v);
        v *= 16.000006f;
        P_AddParticle(&shockoffrostParticle2, &p, &v, 0.0f);
    }
    for (int i = 0; i < 7; i++) {
        inSphere(this, &p);
        p *= 2.999996f;
        p += spark1;
        inSphere(this, &v);
        v *= 5.0f;
        P_AddParticle(&shockoffrostParticle3, &p, &v, 0.0f);
        inSphere(this, &p);
        p *= 2.999996f;
        p += spark2;
        inSphere(this, &v);
        v *= 5.0f;
        P_AddParticle(&shockoffrostParticle3, &p, &v, 0.0f);
    }
    tilt -= 2000;
    int r = move(vel);
    if (r & 2) {
        if (fC4)
            stop = 0;
    }
    if (r & 1)
        stop = 0;
    if (frameNm >= stop) {
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486520, D_004798B0), this, 1.0f);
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
        int shards = ((FrostBoltSkill *)skill)->getEffectValue(1, rank, &f54);
        for (int i = 0; i < shards; i++) {
            short way = heading + (int)(eRand() % 32767) - 0x4000;
            for (int k = 0; k < 10; k++) {
                short a = eRand();
                Point3 to(pos.x + icos(a) * 24.0f, pos.y + isin(a) * 24.0f, pos.z);
                if (worldHitscan(world, pos, to - pos, 2.0f, 0) > 0.0f)
                    continue;
                way = a;
            }
            new (blockAlloc(0x7C)) FrostShard(pos, way, rank, (GameObject *)f54.first->object, skill, (GameObject *)fCC);
        }
        delete this;
    }
}
