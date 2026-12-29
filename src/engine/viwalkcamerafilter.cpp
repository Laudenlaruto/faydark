// srs/VIWalkCameraFilter.

#define VISCENEFILTER_TABLE
#include "viscenefilter.h"

class VIScene {
public:
    int GetActorSpriteType(int actor) const;
};

class VIWalkCameraFilter : public VISceneFilter {
public:
    virtual int FilterActor(VIScene &scene, int actor);
};

int VIWalkCameraFilter::FilterActor(VIScene &scene, int id)
{
    if (scene.GetActorSpriteType(id) == 5 || id == only)
        return 1;
    return 0;
}
