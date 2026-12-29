// HammerOfWrath::msg_run (unit main/SkillHammerOfWrath), on its own: the HammerOfWrath object is declared only as far as this
// uses it.
#include "gameobject.h"
#include "creature.h"
#include "player.h"
#include "list.h"
#include "vec.h"

float icos(int a);
float isin(int a);
int iatan2(float y, float x);
extern int frameNm;
extern signed char cutMode;
extern char D_00486488[];       // "fx.lmp"
extern char D_00479348[];       // the sound when it charges
extern char D_00479360[];       // the sound when it hits

class HammerSkill {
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
    virtual int getRankValue(int index, int rank);      // vtable slot 0x58
};

class HammerOfWrath : public GameObject {
public:
    ListHead owner;             // 0x4C: who called it
    ListHead target;            // 0x50: whom it fights
    item::description weapon;   // 0x58
    int timer;                  // 0xA0: frames in the state
    int rank;                   // 0xA4
    int lifetime;               // 0xA8
    float yaw;                  // 0xAC
    float pitch;                // 0xB0
    float roll;                 // 0xB4
    float yawSpeed;             // 0xB8
    float pitchSpeed;           // 0xBC
    float rollSpeed;            // 0xC0
    HammerSkill *skill;         // 0xC4
    int state;                  // 0xC8: 0 hovers by its owner, 1 aims, 2 charges, 3 strikes, 4 whirls
    Point3 vel;                 // 0xCC
    Point3 spot;                // 0xD8: where it is drawn to
    void msg_run();
};

inline float randf(GameObject *o) { return (float)(int)o->eRand() * 0.0000152587890625f; }

inline float distanceSq(const Point3 &a, const Point3 &b)
{
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// The hammer hovers near its owner and looks for somebody to fight; it is pulled to its spot by a spring and swings a little.
void HammerOfWrath::msg_run()
{
    int aim = heading;
    float rollGoal = 16384.0f;
    float pitchGoal = -10000.0f;
    float turn = 0.0003f;
    float yawDrag = 0.01f;
    float pull = 0.003f;
    float drag = 0.05f;
    if (owner.first && distanceSq(((GameObject *)owner.first->object)->pos + Point3(0.0f, 0.0f, 60.0f), pos) > 360000.0f)
        state = 0;
    if (cutMode)
        state = 0;
    int idle = 0;
    if (owner.first) {
        GameObject *o = (GameObject *)owner.first->object;
        if ((o->flags & 0x40) && ((Player *)o)->f578 == 8) {
            state = 0;
            idle = 1;
        }
    }
    switch (state) {
    case 0: {
        if (dot(vel, vel) > 1.0f)
            aim = -iatan2(vel.x, vel.y);
        Point3 home = pos;
        if (owner.first) {
            home = ((GameObject *)owner.first->object)->pos + Point3(0.0f, 0.0f, 60.0f);
            float d = sqrtf(distanceSq(spot, home));
            if (d > 60.0f)
                spot += (home - spot) * (1.0f - 60.0f / d);
        }
        GameObject *found[128];
        GameObject *best = 0;
        int near = 0;
        float bestDist = 32400.0f;
        objectFindInBox(home - Point3(180.0f, 180.0f, 1200.0f), home + Point3(180.0f, 180.0f, 1200.0f), found, 0x80);
        if (!cutMode && !idle) {
            for (int i = 0; found[i]; i++) {
                if (worldHitscan(world, pos, found[i]->pos - pos, 1.0f, 0) > 0.0f)
                    continue;
                if (owner.first && ((Creature *)owner.first->object)->isEnemy(found[i])) {
                    float d = distanceSq(home, found[i]->pos);
                    if (d < 14400.0f)
                        near++;
                    if (d < bestDist) {
                        best = found[i];
                        bestDist = d;
                    }
                }
            }
        }
        if (near >= 4) {
            state = 4;
            timer = 0;
        } else if (best) {
            listOnewayLink(&target, (ListHead *)best, best);
            if (!cutMode && randf(this) * 100.0f < skill->getRankValue(2, rank)) {
                state = 4;
                timer = 0;
            } else {
                state = 3;
                timer = 0;
            }
        }
        break;
    }
    case 1: {
        if (!target.first) {
            state = 0;
            break;
        }
        GameObject *enemy = (GameObject *)target.first->object;
        if (enemy->flags & 8) {
            state = 0;
            break;
        }
        aim = -iatan2(enemy->pos.x - pos.x, enemy->pos.y - pos.y);
        yawDrag = 0.1f;
        turn = 0.05f;
        pitchGoal = 0.0f;
        pitchSpeed -= pitchSpeed * yawDrag;
        if (timer++ > 60) {
            state = 2;
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486488, D_00479348), this, 1.0f);
        }
        break;
    }
    case 2: {
        if (!target.first) {
            state = 0;
            break;
        }
        GameObject *enemy = (GameObject *)target.first->object;
        if (enemy->flags & 8) {
            state = 0;
            break;
        }
        aim = -iatan2(enemy->pos.x - pos.x, enemy->pos.y - pos.y);
        turn = 0.05f;
        yawDrag = 0.1f;
        spot = enemy->pos + Point3(0.0f, 0.0f, 48.0f);
        pitchGoal = 0.0f;
        Point3 way = spot - pos;
        way *= 1.0f / sqrtf(dot(way, way));
        vel = way * dot(way, vel);
        if (distanceSq(spot, pos) < 576.0f) {
            gameAttackResolver(enemy, this, skill->getRankValue(0, rank), 40000.0f, 0, 0, 0, 0x104, &weapon, false);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486488, D_00479360), this, 1.0f);
            state = 3;
            timer = 0;
        }
        break;
    }
    case 3: {
        if (!target.first) {
            state = 0;
            break;
        }
        GameObject *enemy = (GameObject *)target.first->object;
        if (enemy->flags & 8) {
            state = 0;
            break;
        }
        aim = -iatan2(enemy->pos.x - pos.x, enemy->pos.y - pos.y);
        turn = 0.1f;
        yawDrag = 0.6f;
        Point3 home = enemy->pos + Point3(0.0f, 0.0f, 60.0f);
        float d = sqrtf(distanceSq(spot, home));
        if (d > 24.0f)
            spot += (home - spot) * (1.0f - 24.0f / d);
        pull = 0.006f;
        drag = 0.15f;
        timer++;
        if (timer > 30)
            pitchGoal = -20000.0f;
        if (timer > 41)
            pitchGoal = 0.0f;
        if (timer == 47) {
            float damage = skill->getRankValue(0, rank);
            gameAttackResolver(enemy, this, damage, damage + damage * randf(this) * 0.2f, 300000, 0, 0, 0x101, &weapon, false);
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486488, D_00479360), this, 1.0f);
        }
        if (timer > 60)
            timer = 0;
        break;
    }
    case 4: {
        if (!owner.first) {
            state = 0;
            break;
        }
        timer++;
        pitchGoal = 0.0f;
        rollGoal = 0.0f;
        yawSpeed = -3500.0f;
        pull = 0.01f;
        drag = 0.2f;
        if (timer > 60 && timer % 20 == 0) {
            GameObject *found[128];
            objectFindInBox(pos - Point3(72.0f, 72.0f, 1200.0f), pos + Point3(72.0f, 72.0f, 1200.0f), found, 0x80);
            GameObject *best = 0;
            float bestDist = 5184.0f;
            for (int i = 0; found[i]; i++) {
                if (!(found[i]->flags & 0x20))
                    continue;
                if (found[i]->flags & 0x48)
                    continue;
                float d = distanceSq(pos, found[i]->pos);
                if (d < bestDist) {
                    bestDist = d;
                    best = found[i];
                }
            }
            if (best) {
                float damage = skill->getRankValue(0, rank);
                gameAttackResolver(best, this, damage, damage + damage * randf(this) * 0.2f, 3000, 0, 0, 0x101, &weapon, false);
                soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486488, D_00479360), this, 1.0f);
            }
        }
        if (target.first) {
            GameObject *enemy = (GameObject *)target.first->object;
            if (enemy->flags & 8) {
                state = 0;
                break;
            }
            aim = -iatan2(enemy->pos.x - pos.x, enemy->pos.y - pos.y);
            turn = 0.1f;
            yawDrag = 0.6f;
            Point3 home = enemy->pos + Point3(0.0f, 0.0f, 60.0f);
            float d = sqrtf(distanceSq(spot, home));
            if (d > 24.0f)
                spot += (home - spot) * (1.0f - 24.0f / d);
        } else {
            Point3 home = ((GameObject *)owner.first->object)->pos + Point3(0.0f, 0.0f, 36.0f);
            spot = home + Point3(icos(timer << 9), isin(timer << 9), 0.0f) * 36.0f;
        }
        if (timer << 9 > 0x10000)
            state = 0;
        break;
    }
    }

    rollSpeed += (rollGoal - roll) * 0.05f;
    pitchSpeed += (pitchGoal - pitch) * 0.05f;
    yawSpeed += (short)(aim - (int)yaw) * turn;
    pitchSpeed -= pitchSpeed * 0.2f;
    rollSpeed -= rollSpeed * 0.2f;
    yawSpeed -= yawSpeed * yawDrag;
    pitch += pitchSpeed;
    roll += rollSpeed;
    yaw += yawSpeed;
    pitchSpeed += isin(frameNm << 10) * 20.0f;
    rollSpeed += isin(frameNm * 800) * 20.0f;
    vel.x += isin(frameNm * 0x193) * 0.01f;
    vel.y += isin(frameNm * 0x166) * 0.01f;
    vel.z += isin(frameNm * 0x14C) * 0.01f;
    vel += (spot - pos) * pull;
    pos += vel;
    vel -= vel * drag;
    objectUpdateInGrid(this);
    if (--lifetime <= 0)
        delete this;
}
