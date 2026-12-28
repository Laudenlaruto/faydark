// SpellCyclone::run and runEffect (unit main/SkillCyclone), on their own: the constructor's file declares the player by hand.
#include "player.h"
#include "light.h"
#include "pad.h"
#include "particle.h"
#include "vec.h"

struct AnimClip {
    char pad00[4];
    int frames;                 // 0x04: its length in frames
    char pad08[0x14 - 0x08];
    float at14;                 // 0x14: key frames, in seconds, with what happens there
    char f18;                   // 0x18
    char pad19[0x24 - 0x19];
    float at24;                 // 0x24
    char f28;                   // 0x28
};

// The skill, as far as run reads it: the vptr sits at 0x60.
struct CycloneSkill {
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
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};

class SpellCyclone : public Spell {
public:
    ListHead victims;           // 0x18
    Light light;                // 0x1C
    int lightFrame;             // 0x58: when the light was lit
    int ending;                 // 0x5C: the last swing of the animation has begun
    int over;                   // 0x60: nothing more to do
    short angle;                // 0x64: where the curve starts
    short topAngle;             // 0x66: where it ends
    float left;                 // 0x68: seconds left
    Point3 base;                // 0x6C: the foot of the cyclone
    AnimClip *anim;             // 0x78
    virtual ~SpellCyclone();
    virtual void run(Point3 p, short heading);
    void runEffect(Point3 at);
};

float icos(int a);
float isin(int a);
void evalHermite3D(float t, Point3 *p0, Point3 *p1, Point3 *m0, Point3 *m1, Point3 *out);
void modelGetCharAttachmentPos(_modelHeader *m, Point3 at, short heading, AnimationState *anim, int n, Point3 *pos, Point3 *dir, float scale);
Player *netGetLocalObject(Creature *c);
int netGetCameraYaw(int player);
int netPlayerIsLocal(int player);
extern char netNetworkMode;
extern signed char netForceLocalUpdate;
extern struct pad pad[];
extern ParticleDef swirlParticle, spark;
extern char D_00477F78[];       // the last swing of the animation

inline void vecScale(Point3 *r, const Point3 *a, float s)
{
    r->x = a->x * s;
    r->y = a->y * s;
    r->z = a->z * s;
}

inline void vecSub(Point3 *r, const Point3 *a, const Point3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

inline float randf(Spell *s) { return (float)(int)s->eRand() * 0.0000152587890625f; }

// To the nearest short.
inline short roundToShort(float v)
{
    if (v >= 0.0f)
        return (short)(int)(v + 0.5f);
    return (short)(int)(v - 0.5f);
}

inline void lightSetRadius(Light *l, float radius)
{
    l->radius = radius;
    l->worldRadius = radius;
    float falloff = 1.0f / (radius * radius);
    l->intensity = falloff;
    l->worldDirZ = falloff;
}

// The caster spins with his weapon: until the spell has run out he is steered from the pad, then the last swing comes. Whoever the point of
// the weapon passes is hit.
void SpellCyclone::run(Point3 p, short heading)
{
    Player *player = (Player *)caster;
    Player *remote = netNetworkMode ? netGetLocalObject(player) : 0;
    int adv = player->playerAdvanceAnimation(1.0f);
    if (adv & 1) {
        left -= 0.05f;
        float length = anim->frames * 0.016666666f;
        anim->at14 += 0.05f;
        if (anim->at14 > length)
            anim->at14 -= length;
    }
    if (adv & 4)
        over = 1;
    float interval = 4.475755f;
    if (levelFlags & 0x100)
        interval = 5.370905f;
    int hits = frameNm % (int)interval == 0;
    if (!(player->animation.status & 0x30)) {
        player->f578 = PLAYER_IDLE;
        delete this;
        return;
    }
    if (ending) {
        lightSetRadius(&light, light.radius * 0.916f);
    } else {
        if (left <= 0.071992f) {
            player->animation.slots[player->animation.count - 1].f10 = 1.0f;
            player->animation.slots[player->animation.count - 1].f14 = -0.8333333f;
            anim = (AnimClip *)lumpFindResource(*(char **)player->resources, D_00477F78);
            anim->at24 = 0.166995f;
            anim->f28 = 4;
            animAddOneShot(&player->animation, (AnimationHeader *)anim, 0.0f, 0.225999f, 0x32);
            if (remote)
                animAddOneShot(&remote->animation, (AnimationHeader *)anim, 0.0f, 0.225999f, 0x32);
            ending = 1;
        }
        float speed = ((CycloneSkill *)skill)->getRankValue(2, rank) * 143.12282f;
        speed *= 0.01f;
        int yaw = -netGetCameraYaw(player->slot);
        Point3 along, move, facing;
        Point3 side(-icos(yaw - 0x4000), -isin(yaw - 0x4000), 0.0f);
        Point3 ahead(-icos(yaw - 0x8000), -isin(yaw - 0x8000), 0.0f);
        vecScale(&move, &side, -speed * pad[player->slot].leftY);
        vecScale(&along, &ahead, speed * pad[player->slot].leftX);
        move += along;
        facing.x = icos(player->heading);
        facing.y = icos(player->heading);
        Point3 before = player->pos;
        player->playerMove(5, &pad[player->slot], &move);
        base.x += (player->pos.x - before.x) * 0.962995f;
        base.y += (player->pos.y - before.y) * 0.962995f;
        base.z += (player->pos.z - before.z) * 0.962995f;
    }
    if (!ending || !over) {
        runEffect(p);
        Point3 tip;
        modelGetCharAttachmentPos(player->modelHeader, p, heading, &player->animation, 0, &tip, 0, 1.0f);
        Point3 dir;
        dir.x = tip.x - p.x;
        dir.y = tip.y - p.y;
        dir.z = 0.0f;
        dir *= 1.0f / sqrtf(dot(dir, dir));
        dir *= 28.584467f;
        tip = p + dir;
        if (hits) {
            float damage = ((CycloneSkill *)skill)->getRankValue(0, rank) * 0.01f;
            for (ListNode *n = victims.first; n; n = n->next) {
                GameObject *o = (GameObject *)n->object;
                if (o && !(o->flags & 0x1000008) && dist2D(&o->pos, &tip) < o->radius + 23.0f)
                    player->playerAttackEnemy(o, 0, damage, 0x40000000);
            }
        }
    }
    if (netPlayerIsLocal(player->slot))
        netForceLocalUpdate = 120;
}

// A light that pulses with the frames, and particles along a curve that rises from the foot of the cyclone and turns; from rank 9 on
// there are sparks too.
void SpellCyclone::runEffect(Point3 at)
{
    Point3 from, to, out, dir;
    Point3 up(0.0f, 0.0f, 1.0f);
    Point3 cur, off, vel, last;
    *(Point3 *)&light.x = at;
    light.z += 17.0f;
    lightUpdatePosition(&light);
    lightSetRadius(&light, icos(frameNm % 0x10000) * 90.0f + 36.0f);
    angle += 0x6F5;
    dir.x = icos(angle);
    dir.y = isin(angle);
    from.x = dir.x * 3.0f;
    from.y = dir.y * 3.0f;
    from.z = 0.0f;
    from += base;
    topAngle += 0x2E7;
    out.x = icos(topAngle);
    out.y = isin(topAngle);
    out.z = 0.0f;
    to.x = out.x * 31.0f;
    to.y = out.y * 31.0f;
    to.z = 90.0f;
    to += base;
    up *= 168.0f;
    out *= 168.0f;
    off.z = 0.0f;
    last = from;
    for (float t = 0.0f; t <= 1.0f; t += 0.014f) {
        float r = t * 28.0f + 3.0f;
        short turn = roundToShort(t * 14873.0f * 1000.0f);
        off.x = icos(angle + turn) * r;
        off.y = isin(angle + turn) * r;
        evalHermite3D(t, &from, &to, &up, &out, &cur);
        cur += off;
        vecSub(&vel, &last, &cur);
        vel *= -0.524878f;
        P_AddParticle(&swirlParticle, &cur, &vel, 0.0f);
        last = cur;
    }
    if (rank >= 9 && frameNm % 3 == 0) {
        cur = base;
        cur.z += 66.0f;
        vel.x = (randf(this) - 0.5f) * 30.0f;
        vel.y = (randf(this) - 0.5f) * 30.0f;
        vel.z = randf(this) * 39.0f;
        P_AddParticle(&spark, &cur, &vel, 0.0f);
    }
}
