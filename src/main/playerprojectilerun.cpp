// playerProjectile::msg_run (main/Player), on its own.
#define PLAYERPROJECTILE_RUN    // its declaration and the types of its fields in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "particle.h"
#include "vec.h"

void *blockAlloc(int size);
int iatan2(float y, float x);
extern "C" int sprintf(char *buf, const char *fmt, ...);
float worldFindHeight(_worldHeader *w, Point3 at, float maxDelta);
int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);
void floorAdd(Point3 pos, short heading, float size, int a, int b);
void makeExplosion(Point3 at, float size);
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage, int from);
extern _worldHeader *world;
extern ParticleDef fuseParticle asm("fuseParticle_007CB640");
extern ParticleDef smokeParticle asm("smokeParticle_007CB690");
extern char D_004845F8[];       // "fx.lmp"
extern const char D_00466258[]; // "impct_mtl_stone%d.anm"
extern char D_00466270[];       // "spel_we_firearrow_hit.anm"
extern char D_00466290[];       // "spel_cas_zomgas.anm"
extern char D_004662A8[];       // "spel_we_explarrow_hit.anm"

inline double fabs(double x) { return __builtin_fabs(x); }

// From 0 to 1, and from -1 to 1.
inline float syncRandf() { return (float)syncRand() * 0.0000152587890625f; }
inline float syncRandSigned() { return syncRandf() * 2.0f - 1.0f; }

// A random point in the unit sphere, from the synchronised state.
inline void inSphere(Point3 *p)
{
    do {
        p->x = syncRandSigned();
        p->y = syncRandSigned();
        p->z = syncRandSigned();
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

// What a player threw flies on, turning over. f1CA is what it holds: 0 nothing, 1 fire (with a burning fuse), 2 gas, 3 an explosive; that is let
// loose where it hits.
void playerProjectile::msg_run()
{
    if (f1CA == 1) {
        Point3 v;
        for (int i = 0; i < 2; i++) {
            inSphere(&v);
            if (v.z < 0.0f)
                v.z = -v.z;
            v *= 5.0f;
            v.z *= 5.0f;
            P_AddParticle(&fuseParticle, &pos, &v, 0.0f);
        }
        inSphere(&v);
        if (v.z < 0.0f)
            v.z = -v.z;
        v *= 1.28f;
        v.z *= 24.72f;
        P_AddParticle(&smokeParticle, &pos, &v, 0.0f);
    }
    if (f1CA == 0) {
        if (f1C8 < 5000)
            f1C8 += 200;
    } else {
        if (f1C8 > -5000)
            f1C8 -= 200;
    }
    f1AC.z -= 8.9999991f;
    int hit = move(f1AC);
    if (hit) {
        fEC = 0;
        if (hit == 2) {
            if (!fCC && !f1CA)
                addEffect(2, pos);
            if (f1B8)
                soundPlaySound(f1B8, &pos, 1.0f, 1.0f, 0.0f);
        } else if (hit == 1) {
            Point3 at = pos;
            at.z = worldFindHeight(world, pos, radius) + 5.0f;
            if (!f1CA)
                addEffect(2, at);
            char name[0x40];
            sprintf(name, D_00466258, (syncRand() & 3) + 1);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, name), this, 1.0f);
            if (f1B8)
                soundPlaySound(f1B8, &pos, 1.0f, 1.0f, 0.0f);
        }
    }
    if (frameNm >= fEC) {
        if (f1CA == 1) {
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, D_00466270), this, 1.0f);
            for (int i = 0; i < 5; i++) {
                Point3 at;
                inSphere(&at);
                at *= 20.0f;
                at += pos;
                at.z = worldFindHeight(world, pos, 6.0f) + 1.0f;
                new (blockAlloc(sizeof(LooseFire))) LooseFire(at, (GameObject *)f1C4.first->object);
                floorAdd(Point3(at.x, at.y, at.z + 1.0f), syncRand(), 36.0f, 9, 0);
            }
        } else if (f1CA == 2) {
            poisonGasSpell *gas;
            if (f1C4.first)
                gas = new (blockAlloc(sizeof(poisonGasSpell))) poisonGasSpell(pos, 300, 20, 0, (GameObject *)f1C4.first->object, 5);
            else
                gas = new (blockAlloc(sizeof(poisonGasSpell))) poisonGasSpell(pos, 300, 20, 0, 0, 5);
            if (gas)
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, D_00466290), gas, 1.0f);
        } else if (f1CA == 3) {
            Point3 at(pos.x, pos.y, pos.z + 14.7f);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_004845F8, D_004662A8), this, 1.0f);
            makeExplosion(at, 2.0f);
            objectRadialDamage(this, pos, 50, 40.0f, 180.0f, 0x40800, 0, 0x40);
            Point3 mark(pos.x, pos.y, pos.z + 1.0f);
            if (fabs(worldFindHeight(world, pos, 6.0f) - pos.z) < 4.0)
                floorAdd(mark, syncRand(), 48.0f, 9, 0);
            new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 128.0f, 100.0f, 78.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 168.0f, 60.0f, 1.0f, 0.35f);
        }
        delete this;
    }
}
