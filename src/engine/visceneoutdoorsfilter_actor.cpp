// VISceneOutdoorsFilter: actors without the indoor flag pass.
#define VISCENEFILTER_TABLE
#include "viscenefilter.h"

struct VISceneFilterActor {
    char pad0[0x40];
    int flags;      // 0x40
};

class VISceneOutdoorsFilter : public VISceneFilter {
public:
    virtual int FilterActor(VIScene &scene, int actor);
};

int VISceneOutdoorsFilter::FilterActor(VIScene &scene, int actor)
{
    if (((((VISceneFilterActor *)actor)->flags >> 3) & 1) == 0)
        return 1;
    return 0;
}
