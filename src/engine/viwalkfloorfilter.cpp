// Small members of srs/VIWalkFloorFilter. The classes are partial: only the members these functions touch.

#define VISCENEFILTER_TABLE
#include "viscenefilter.h"

class VIScene {
public:
    int GetActorSpriteType(int a0) const;
};

class VIWalkFloorFilter : public VISceneFilter {
public:
    virtual int FilterActor(VIScene &a0, int a1);
};

int VIWalkFloorFilter::FilterActor(VIScene &a0, int a1)
{
    return a0.GetActorSpriteType(a1) == 5;
}
