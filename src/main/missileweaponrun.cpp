// MissileWeapon::msg_run (main/GameObject), on its own.
#define MISSILEWEAPON_RUN       // its declaration and the types of two fields in gameobject.h
#include "gameobject.h"
#include "creature.h"
#include "light.h"
#include "particle.h"
#include "player.h"
#include "vec.h"

void *blockAlloc(int size);
extern "C" int sprintf(char *buf, const char *fmt, ...);
int objectActiveProcessing(GameObject *o, int wasActive, int range);
int soundPlaySound(_vagHeader *snd, Point3 *at, float volume, float pitch, float pan);
void makeExplosion(Point3 at, float size);
void objectRadialDamage(GameObject *source, Point3 pos, int maxDamage, float inner, float outer, int kind, int minDamage, int from);
void P_ExtendTrail(int id, Point3 at);
int playerGetFeatRank(int p, long long featId);
struct fxBallLightningState;
void fxRunBallLightning(fxBallLightningState *state, GameObject *from, GameObject *to, Point3 at, float size, int a, int b);
extern int levelFlags;
extern ParticleDef trailParticleFire, trailParticleSmoke;
extern ParticleDef ballSparkParticle asm("ballSparkParticle_00600BE0");
extern ParticleDef snowParticle1 asm("snowParticle1_00600C30");
extern char D_00483B70[];       // "fx.lmp"
extern char D_004620F8[];       // "spel_hit_explarrow.anm"
extern char D_00462110[];       // "spel_cold_afteraffct.anm"
extern char D_00462130[];       // "spel_elctric_afteraffct.anm"
extern const char D_00462150[]; // "impct_mtl_ice%d.anm"
extern const char D_00462168[]; // "impct_mtl_stone%d.anm"

// (the unit defines it before this function, so it is inlined here)
inline unsigned int GameObject::eRand()
{
    seed = seed * 0x19660D + 0x3C6EF35F;
    return seed >> 16;
}

// From 0 to 1, and from -1 to 1.
inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }
inline float randSigned(GameObject *o) { return randf(o) * 2.0f - 1.0f; }

// A random point in the unit sphere.
inline void inSphere(GameObject *o, Point3 *p)
{
    do {
        p->x = randSigned(o);
        p->y = randSigned(o);
        p->z = randSigned(o);
    } while (p->x * p->x + p->y * p->y + p->z * p->z > 1.0f);
}

// A missile flies on. fD0 is its kind: 0 and 3 plain, 1 fire, 2 explosive, 5 ice, 6 lightning; that says what is heard and seen where it hits
// (move: 1 the floor or a wall, 2 somebody) and what it trails behind. One that hangs on something (f124) only goes when that is dead.
void MissileWeapon::msg_run()
{
    if (!f124.first && fCC) {
        delete this;
        return;
    }
    if (f124.first) {
        fCD = objectActiveProcessing(this, fCD, 480);
        GameObject *on = (GameObject *)f124.first->object;
        if ((on->flags & 0x20) && (((Creature *)on)->flags64 & 0x20000000000LL))
            objectAddToDeleteList(this);
        return;
    }
    if (fFA)
        fFC += fFA;
    int hit = move(f1AC) & ~2;
    if (fCC)
        hit |= 2;
    if (hit) {
        if (fD0 == 1 || fD0 == 2)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_004620F8), this, 1.0f);
        else if (fD0 == 5)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462110), this, 1.0f);
        else if (fD0 == 6)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, D_00462130), this, 1.0f);
        fEC = 0;
        if (hit == 2 && fCC) {
            if (fD0 == 0 || fD0 == 3) {
                if (fCC == 2) {
                    if (levelFlags & 0x100)
                        addEffect(17, pos);
                    else
                        addEffect(2, pos);
                } else if (fCC == 3) {
                    fEC = frameNm;
                } else {
                    fEC = frameNm + 1;
                }
            }
        } else if (hit == 1) {
            if (fD0 == 1) {
                addEffect(5, pos);
            } else if (fD0 == 0 || fD0 == 3) {
                char name[0x40];
                if (levelFlags & 0x40000) {
                    sprintf(name, D_00462150, (eRand() & 3) + 1);
                    addEffect(8, pos);
                } else {
                    sprintf(name, D_00462168, (eRand() & 3) + 1);
                    if (levelFlags & 0x100)
                        addEffect(17, pos);
                    else
                        addEffect(2, pos);
                }
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00483B70, name), this, 1.0f);
            }
            if (f1B8)
                soundPlaySound(f1B8, &pos, 1.0f, 1.0f, 0.0f);
        }
        if (fD0 == 1) {
            int pieces = (eRand() & 3) + 3;
            for (int i = 0; i < pieces; i++)
                new (blockAlloc(sizeof(ParticleProp))) ParticleProp(pos, 8);
            new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 255.0f, 155.0f, 0.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 216.0f, 120.0f, 1.0f, 1.0f);
        } else if (fD0 == 5) {
            addEffect(10, pos);
            new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 0.0f, 155.0f, 255.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 216.0f, 120.0f, 1.0f, 1.0f);
        } else if (fD0 == 6) {
            for (int i = 0; i < 100; i++) {
                Point3 v;
                inSphere(this, &v);
                v *= 21.6f;
                v.z += 1.633f;
                P_AddParticle(&ballSparkParticle, &pos, &v, 0.0f);
            }
            new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 0.0f, 155.0f, 255.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 216.0f, 120.0f, 1.0f, 1.0f);
        } else if (fD0 == 2) {
            makeExplosion(pos, 2.0f);
            new (blockAlloc(sizeof(LightEffect))) LightEffect(pos, 255.0f, 155.0f, 0.0f, -32.0f, 0.0f, 0.0f, 0.0f, 0.0f, 216.0f, 120.0f, 1.0f, 1.0f);
            objectRadialDamage(this, pos, fD8, 24.0f, 72.0f, 0, 0, 0);
        }
    }
    if (fD0 == 1) {
        Point3 next(pos.x + f1AC.x * 0.06f, pos.y + f1AC.y * 0.06f, pos.z + f1AC.z * 0.06f);
        for (int i = 0; i < 24; i++) {
            Point3 at, spread, v;
            inSphere(this, &spread);
            at.x = next.x + ((int)(eRand() % 40) - 20) * 0.1f + f1AC.x * 0.01f * spread.x;
            at.y = next.y + ((int)(eRand() % 40) - 20) * 0.1f + f1AC.y * 0.01f * spread.y;
            at.z = next.z + ((int)(eRand() % 40) - 20) * 0.1f + f1AC.z * 0.01f * spread.z;
            inSphere(this, &v);
            v *= 4.0f;
            P_AddParticle(&trailParticleFire, &at, &v, 0.0f);
            at.x -= f1AC.x * 0.06f;
            at.y -= f1AC.y * 0.06f;
            at.z -= f1AC.z * 0.06f;
            P_AddParticle(&trailParticleSmoke, &at, &v, 0.0f);
        }
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    } else if (fD0 == 2) {
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    } else if (fD0 == 5) {
        for (int i = 0; i < 32; i++) {
            Point3 v, at;
            inSphere(this, &at);
            at *= 10.0f;
            at += pos + Point3(f1AC.x * 0.08f, f1AC.y * 0.08f, f1AC.z * 0.08f);
            inSphere(this, &v);
            v *= 12.129f;
            P_AddParticle(&snowParticle1, &at, &v, 0.0f);
        }
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    } else if (fD0 == 6) {
        GameObject *owner = 0;
        if (f4C.first)
            owner = (GameObject *)f4C.first->object;
        int rank = 0;
        if (owner && (owner->flags & 0x40))
            rank = playerGetFeatRank(((Player *)owner)->slot, 0x1000);
        if (rank >= 2) {
            Point3 at = pos + Point3(f1AC.x * 0.08f, f1AC.y * 0.08f, f1AC.z * 0.08f);
                fxRunBallLightning((fxBallLightningState *)&hitSet, this, f4C.first ? (GameObject *)f4C.first->object : 0, at, 1.0f, 0, 3);
        }
        *(Point3 *)&light.x = pos;
        lightUpdatePosition(&light);
    } else if (fD0 == 0 && (levelFlags & 0x100) && eRand() % 3 == 0) {
        Point3 at = pos;
        at.z += (float)(int)eRand() * 0.0000152587890625f * 18.0f;
        addEffect(17, at);
    } else if (trail) {
        P_ExtendTrail(trail, pos);
    }
    if (frameNm >= fEC)
        delete this;
}
