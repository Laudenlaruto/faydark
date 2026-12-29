// VICSprite::ProcessWeaponTrails: the trail that a weapon leaves behind in an attack. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VICamera {
public:
    int unknown0[44];
    VIMatrix44 view;            // 0xB0
};

enum VISpriteType { VISPRITE_POINT = 2, VISPRITE_GROUP = 11 };

class VISprite {
public:
    int unknown0[16];
};

class VIPointSprite : public VISprite {
public:
    int kind;                   // 0x40: 0 and 1 the ends of a trail
};

class VIGroupSprite : public VISprite {
public:
    int CalcMemberTransform(int member, VIMatrix44 &transform);

    struct Member {
        int sprite;             // 0x00
        int unknown4[7];
    };

    int count;                  // 0x40
    Member members[1];          // 0x44
};

class VIScene {
public:
    long GetTime();
    VISpriteType GetSpriteType(int sprite);
    VISprite *Sprite(int index);
};

class VITrailFx {
public:
    int AddSegment(const VIVect3 &from, const VIVect3 &to, const VIColor32F &color, const VIColor32F &last);
};

VITrailFx *VITrailFxBegin(long time, int steps, float seconds);
void VITrailFxEnd(VITrailFx *trail);

struct VIHSpriteNode {
    int unknown0[12];
    VIMatrix44 transform;       // 0x30
    int unknown70[36];
};

template <class T> class VIVector {
public:
    T &operator[](int i) { return data[i]; }

    int size;                   // 0x00
    int capacity;               // 0x04
    T *data;                    // 0x08
};

class VIHSprite : public VISprite {
public:
    int GetAttachSprite(int attach) const;
    int CalcTransAboutCenter(const VIMatrix44 &transform, VIScene &scene, VIMatrix44 &out);

    VIVector<VIHSpriteNode> nodes;      // 0x40
};

class VICSprite : public VIHSprite {
public:
    int ProcessWeaponTrails(VICamera &camera, VIScene &scene, VIMatrix44 &matrix);

    struct Item {
        int node;               // 0x00
        int unknown4[2];
    };

    int unknown4C[1072];
    Item items[3];              // 0x110C
    int attached[6];            // 0x1130
    int unknown1148[17];
    int animation;              // 0x118C
    int unknown1190[12];
    int trailOn;                // 0x11C0
    VIColor32F trailColor;      // 0x11C4
    long trailTime;             // 0x11D8
    VITrailFx *trail;           // 0x11E0
    int trailAction;            // 0x11E4
    int action;                 // 0x11E8
};

int VICSprite::ProcessWeaponTrails(VICamera &camera, VIScene &scene, VIMatrix44 &matrix)
{
    VIVect3 from;
    VIVect3 to;
    VIMatrix44 unused;          // retail runs its constructor and destructor
    VIMatrix44 center;
    VIMatrix44 place;
    VIMatrix44 transform;
    if (!trailOn)
        return 0;
    if (scene.GetTime() - trailTime < 50)
        return 0;
    if (trail && trailAction != -1 && trailAction != action) {
        VITrailFxEnd(trail);
        trail = 0;
    }
    int slot;
    switch (animation) {
    case 23:
    case 25:
    case 26:
    case 28:
    case 29:
    case 41:
    case 42:
    case 44:
        slot = 0;
        break;
    case 22:
    case 24:
    case 27:
    case 40:
        slot = 1;
        break;
    case 30:
        slot = 2;
        break;
    default:
        return 0;
    }
    if (action != trailAction || action == -1) {
        trail = VITrailFxBegin(scene.GetTime(), 25, 0.4f);
        if (!trail)
            return -1;
        trailAction = action;
    }
    place.Mul(matrix, camera.view);
    CalcTransAboutCenter(place, scene, center);
    int found = 0;
    if (attached[slot] != -1) {
        int sprite = GetAttachSprite(attached[slot]);
        if (scene.GetSpriteType(sprite) == VISPRITE_GROUP) {
            VIGroupSprite *group = (VIGroupSprite *)scene.Sprite(sprite);
            for (int i = 0; i < group->count; i++) {
                int member = group->members[i].sprite;
                if (scene.GetSpriteType(member) == VISPRITE_POINT) {
                    VIPointSprite *point = (VIPointSprite *)scene.Sprite(member);
                    group->CalcMemberTransform(i, transform);
                    place.Mul(transform, nodes[items[slot].node].transform);
                    transform.Mul(place, center);
                    if (point->kind == 0) {
                        from.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
                        found++;
                    } else if (point->kind == 1) {
                        to.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
                        found++;
                    }
                    if (found == 2) {
                        trail->AddSegment(from, to, trailColor, VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
                        break;
                    }
                }
            }
        }
    }
    return 0;
}
