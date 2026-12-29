// srs/VISceneFilter.

#define VISCENEFILTER_TABLE
#include "viscenefilter.h"

int VISceneFilter::FilterActor(VIScene &scene, int actor)
{
    return actor == only;
}

int VISceneFilter::Init()
{
    only = -1;
    f4 = -1;
    f8 = -1;
    fC = -1;
    return 0;
}

int VISceneFilter::Init(int a)
{
    only = a;
    f4 = -1;
    f8 = -1;
    fC = -1;
    return 0;
}
