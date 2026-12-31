// srs/VIScene: the first actor of the actor list.
#include "viscene.h"

class VIActor;

int VIScene::GetFirstActor() const
{
    int i = actors.Begin();
    if (i != actors.End())
        return actors.Begin();
    return -1;
}
