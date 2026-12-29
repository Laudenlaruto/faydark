// srs/VITrailFx.
#include "vilist.h"

struct VITrailFx : public VILNode {
};

extern VILList sInactiveTrailFx;

void VITrailFxEnd(VITrailFx *fx)
{
    fx->Remove();
    sInactiveTrailFx.AddTail(fx);
}
