// srs/VIMaterial: layer magnification filter.
#include "vimath.h"
#include "vicontainers.h"
#include "vielements.h"


int VIMaterial::SetLayerMagFilter(int layer, int filter)
{
    VIMaterialLayer *l = &layers[layer];
    if (filter)
        l->flags &= ~8;
    else
        l->flags |= 8;
    dirty = 1;
    return 0;
}
