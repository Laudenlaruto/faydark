// srs/VITrailFx.
#include "vilist.h"

class VITrailFx : public VILNode {
public:
    VITrailFx();
    char unknown10[0x1C - 0x10];
    VILList list1C;
    VILList list28;
    int f34;
};

VITrailFx::VITrailFx()
{
    f34 = 0;
}
