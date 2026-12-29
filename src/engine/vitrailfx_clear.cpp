// Small members of srs/VITrailFx. The classes are partial: only the members these functions touch.

#define VILIST_INLINE
#include "vilist.h"

class VITrailFx {
public:
    int Clear();

    char pad0[0x1C];
    VILList active;             // 0x1C
    VILList unused;             // 0x28
    char *points;               // 0x34
};

int VITrailFx::Clear()
{
    if (points) {
        delete[] points;
        points = 0;
    }
    active.Init();
    unused.Init();
    return 0;
}
