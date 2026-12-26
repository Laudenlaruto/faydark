// srs/VIWalkCamera: initialisation from a camera.
#include "vimath.h"

class VIScene;

class VICamera {
public:
    int unknown0[2];
    VIVect3 direction;              // 0x08
    char pad14[0x1C - 0x14];
    VIVect3 position;               // 0x1C
};

class VIWalkCamera {
public:
    int Init(VICamera &camera, VIScene &scene);
    int Init(const VIVect3 &position, const VIVect3 &angles, VICamera &camera, VIScene &scene);
};

int VIWalkCamera::Init(VICamera &camera, VIScene &scene)
{
    VIVect3 angles;
    camera.direction.HPR(&angles.x, &angles.y, &angles.z);
    return Init(camera.position, angles, camera, scene);
}
