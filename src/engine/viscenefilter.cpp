// srs/VISceneFilter.

#include "viscenefilter.h"

int VISceneFilter::FilterActor(VIScene &scene, int actor)
{
    return actor == only;
}
