// srs/VIScene.

#include "vimath.h"

struct VIActor {
    char unknown0[0x40];
    int flags;
    VIVect3 location;
    VIVect3 hpr;
};

class VIScene {
public:
    int SetActorLocation(int actor, const VIVect3 &location);
    int SetActorHPR(int actor, const VIVect3 &hpr);
    int UpdateActor(int actor);
};

int VIScene::SetActorLocation(int actor, const VIVect3 &location)
{
    ((VIActor *)actor)->location = location;
    return UpdateActor(actor) < 0 ? -1 : 0;
}

int VIScene::SetActorHPR(int actor, const VIVect3 &hpr)
{
    ((VIActor *)actor)->hpr = hpr;
    return UpdateActor(actor) < 0 ? -1 : 0;
}
