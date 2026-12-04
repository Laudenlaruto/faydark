// GothTrap (main/GothTrap).
#include "gothtrap.h"

void HateBridge::msg_run()
{
    int wasActive = f118;
    AutoProp::msg_run();
    f118 = objectActiveProcessing(this, f118, 1000) != 0;
    if (wasActive == 0) {
        if (f118)
            objectAlwaysDraw(this);
    } else if (f118 == 0)
        objectCancelAllAlwaysDraw();
}
