// Unit main/deprerotate.
#include "light.h"
#include "swap.h"

// Puts the corners of the polyset's bounding box in order again (min below max on x and y) after a rotation.
void fixboundbox(PolysetHeader *ps)
{
    if (ps->box.min.x > ps->box.max.x)
        swap(ps->box.min.x, ps->box.max.x);
    if (ps->box.min.y > ps->box.max.y)
        swap(ps->box.min.y, ps->box.max.y);
}
