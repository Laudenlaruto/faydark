// VISpellEffect::GetLastImpactTime: when the last thing that the effect throws arrives. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIScene {
public:
    int GetActorTransform(int actor, VIMatrix44 &transform);
};

// The names are guesses.
enum VISpellEventType {
    SPELLEVENT_WAIT = 1,
    SPELLEVENT_CASTANIMATION = 2,
    SPELLEVENT_TARGETEMITTER = 7,
    SPELLEVENT_PROJECTILE = 8,
    SPELLEVENT_TARGETSPRITE = 13,
    SPELLEVENT_ANIMATION = 15
};

enum { WAIT_ANIMATION, WAIT_TIME, WAIT_CAST, WAIT_HIT };
enum { AT_TARGET = 1, AT_TARGETS = 2 };

struct VISpellEvent {
    VISpellEventType type;      // 0x00
    int kind;                   // 0x04
    int time;                   // 0x08
    int unknownC[2];
    float speed;                // 0x14
    int unknown18[5];
};

struct VISpellEventList {
    int unknown0;
    int count;                  // 0x04
    VISpellEvent *events;       // 0x08
};

class VISpellEffect {
public:
    int GetLastImpactTime(VIScene &scene, unsigned int castTime, int caster, int target, int targetCount, int *targets, int *result);

    int unknown0[3];
    VISpellEventList lists[3];  // 0x0C
};

#ifdef NONMATCHING
// 246/249: of the three loads of the caster's place (0x01000390), retail does the first one first. With from.x = .., from.y = .., from.z = ..
// all three stand in retail's order, but $f1 and $f2 are changed over (y must live longer than z in the first scheduling pass).
int VISpellEffect::GetLastImpactTime(VIScene &scene, unsigned int castTime, int caster, int target, int targetCount, int *targets, int *result)
{
    VISpellEventList &list = lists[0];
    int time = 0;
    int last = 0;
    VIMatrix44 transform;
    VIVect3 from;
    VIVect3 to;
    int animates = 0;
    if (scene.GetActorTransform(caster, transform) < 0)
        return -1;
    from.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
    for (int i = 0; i < list.count; i++) {
        VISpellEvent &event = list.events[i];
        switch (event.type) {
        case SPELLEVENT_CASTANIMATION:
        case SPELLEVENT_ANIMATION:
            animates = 1;
            break;
        case SPELLEVENT_WAIT:
            switch (event.kind) {
            case WAIT_ANIMATION:
                if (animates) {
                    animates = 0;
                    time += 1000;
                }
                break;
            case WAIT_TIME:
                time += event.time;
                break;
            case WAIT_CAST:
                time = (int)castTime < time ? time : (int)castTime;
                break;
            case WAIT_HIT:
                if (animates) {
                    animates = 0;
                    time += 500;
                }
                break;
            case 4:
                break;
            }
            break;
        case SPELLEVENT_TARGETEMITTER:
        case SPELLEVENT_TARGETSPRITE:
            if (last < time)
                last = time;
            break;
        case SPELLEVENT_PROJECTILE:
            if (event.kind & AT_TARGET) {
                if (scene.GetActorTransform(target, transform) >= 0) {
                    to.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
                    VIVect3 way = to - from;
                    int arrival = (int)(way.Magnitude() * (1.0f / event.speed) * 1000.0f) + time;
                    if (last < arrival)
                        last = arrival;
                }
            }
            if (event.kind & AT_TARGETS) {
                for (int j = 0; j < targetCount; j++) {
                    if (scene.GetActorTransform(targets[j], transform) >= 0) {
                        to.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
                        VIVect3 way = to - from;
                        int arrival = (int)(way.Magnitude() * (1.0f / event.speed) * 1000.0f) + time;
                        if (last < arrival)
                            last = arrival;
                    }
                }
            }
            break;
        }
    }
    if (!last)
        last = time;
    *result = last;
    return 0;
}
#endif
