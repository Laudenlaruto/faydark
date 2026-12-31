// VICSprite: running into it, and how loud and from which side it is heard. The classes are partial.
#include "vimath.h"
#include "vicollide.h"
#include "vicamera.h"

class VIScene;
class VISceneFilter;

class VICSprite {
public:
    int CalcVolumeAndPan(VICamera &camera, const VIVect3 &at, float &volume, float &pan);
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);

    int unknown0[1106];
    VICapsule capsule;          // 0x1148
    int dead;                   // 0x1168
};

int VICSprite::CalcVolumeAndPan(VICamera &camera, const VIVect3 &at, float &volume, float &pan)
{
    VIVect3 away;
    VIVect3 right;
    const VIVect3 &ear = camera.location;
    float loud = 1.0f - ear.Distance(at) * 0.02f;
    loud = loud > 0.0f ? loud : 0.0f;
    loud = loud < 1.0f ? loud : 1.0f;
    volume = loud;
    if (loud > 0.0f) {
        const VIVect3 &direction = camera.direction;
        away.x = ear.x - at.x;
        away.y = 0.0f;
        away.z = ear.z - at.z;
        right.x = direction.z;
        right.y = 0.0f;
        right.z = -direction.x;
        away.Normalize();
        right.Normalize();
        pan = away.x * right.x + away.z * right.z;
    } else {
        pan = 0.0f;
    }
    return 0;
}

int VICSprite::Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    if (dead)
        return 0;
    return collide.CollideObj(sphere, capsule);
}
