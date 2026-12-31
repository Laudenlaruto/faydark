// VIStreamAudioSprite::Init.

#include "vistreamaudiosprite.h"

int VIStreamAudioSprite::Init(const VIBBox &box)
{
    bounds = box;
    sphere.Init(bounds);
    return 0;
}
