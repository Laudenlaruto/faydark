// srs/VIWalkCameraFilter.

#include "viscene.h"
#include "viscenefilter.h"

int VIWalkCameraFilter::FilterActor(VIScene &scene, int id)
{
    if (scene.GetActorSpriteType(id) == 5 || id == mask)
        return 1;
    return 0;
}
