// srs/VIScene: actor transform. Actors are addressed by pointer.
#include "vimath.h"

struct VISceneActorTransform {
    char unknown0[0x44];
    VIVect3 rotation;               // 0x44
    VIVect3 position;               // 0x50
    float scale;                    // 0x5C
};

class VIScene {
public:
    int SetActorTransform(int actor, const VIVect3 &position, float scale, const VIVect3 &rotation);
    int UpdateActor(int actor);
};

int VIScene::SetActorTransform(int actor, const VIVect3 &position, float scale, const VIVect3 &rotation)
{
    VISceneActorTransform *a = (VISceneActorTransform *)actor;
    a->rotation = rotation;
    a->position = position;
    a->scale = scale;
    return UpdateActor(actor) < 0 ? -1 : 0;
}
