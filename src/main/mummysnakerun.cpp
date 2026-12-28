// MummySnake::msg_run (main/MummyKing), on its own.
#define MUMMYSNAKE_RUN          // its destructor in monsters.h
#include "gameobject.h"
#include "creature.h"
#include "net.h"
#include "player.h"
#include "monsters.h"
#include "attribute.h"
#include "list.h"
#include "vec.h"

int getClosestLivingPlayer(Point3 at, float range);
void addEffect(int kind, Point3 at);
extern ParticleDef SnakeParticle;
extern float worldDifficulty;

inline float distance(const Point3 &a, const Point3 &b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

struct ArrowSkill {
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
    virtual int getPower(int index, int difficulty);    // vtable slot 0x60
};


// The snake winds its way after the nearest player and bites him once; then, or when its time or its master is gone, it falls to dust.
void MummySnake::msg_run()
{
    if (!targets[1].first || (((GameObject *)targets[1].first->object)->flags & 8)) {
        int near = getClosestLivingPlayer(pos, 1000.0f);
        if (near != -1 && player[near].creature)
            listOnewayLink(&targets[1], (ListHead *)player[near].creature, player[near].creature);
    }
    if (!targets[1].first) {
        f54 += 150;
    } else {
        short turn = iatan2(((GameObject *)targets[1].first->object)->pos.y - pos.y, ((GameObject *)targets[1].first->object)->pos.x - pos.x) - f54;
        if (turn > 0)
            f54 += 500;
        else
            f54 -= 500;
        float want = ((GameObject *)targets[1].first->object)->pos.z + ((GameObject *)targets[1].first->object)->height * 0.5f;
        if (pos.z > want)
            pos.z -= 1.0f;
        else if (pos.z < want)
            pos.z += 1.0f;
    }
    f5C += 0xD48;
    bool done = false;
    float speed = 2.1666666f;
    Point3 step(icos(f54) * speed, isin(f54) * speed, 0.0f);
    pos += step;
    Point3 at = pos;
    Point3 v(0.0f, 0.0f, 0.0f);
    at.x += icos(f54 + 0x4000) * (isin(f5C) * 5.0f);
    at.y += isin(f54 + 0x4000) * (isin(f5C) * 5.0f);
    P_AddParticle(&SnakeParticle, &at, &v, 0.0f);
    if (targets[1].first && targets[0].first) {
        Point3 to = ((GameObject *)targets[1].first->object)->pos;
        to.z += ((GameObject *)targets[1].first->object)->height * 0.5f;
        if (distance(to, pos) < ((GameObject *)targets[1].first->object)->radius + 5.0f) {
            item::description d;
            int harm = ((ArrowSkill *)skills[26])->getPower(0, (int)worldDifficulty);
            setAttribute(&d, 23, harm, harm, 0);
            gameAttackResolver(((GameObject *)targets[1].first->object), (GameObject *)targets[0].first->object, 50.0f, 50.0f, 10000, 0, 0, 0x10000, &d, false);
            done = true;
            if (anim)
                soundPlaySequence(anim, this, 1.0f);
        }
    }
    if (!targets[0].first)
        done = true;
    else if (((GameObject *)targets[0].first->object)->flags & 8)
        done = true;
    else if (endFrame < frameNm)
        done = true;
    if (done) {
        Point3 at = pos;
        at.x += icos(f54 + 0x4000) * (isin(f5C) * 5.0f);
        at.y += isin(f54 + 0x4000) * (isin(f5C) * 5.0f);
        addEffect(14, at);
        addEffect(14, at);
        addEffect(14, at);
        addEffect(14, at);
        addEffect(14, at);
        addEffect(14, at);
        addEffect(3, at);
        objectAddToDeleteList(this);
    }
}
