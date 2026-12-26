// srs/VIScene: the first actor of the actor list.
#include "vicontainers.h"

class VIActor;

class VIScene {
public:
    int GetFirstActor() const;

    char pad0[0x3CC];
    VIList<VIActor> actors;         // 0x3CC
};

int VIScene::GetFirstActor() const
{
    int i = actors.Begin();
    if (i != actors.End())
        return actors.Begin();
    return -1;
}
