// srs/VISpellEffectDriver.
#include "vispelleffect.h"

int VISpellEffectDriver::AddSecondaryTarget(int target)
{
    if (numTargets == 8)
        return -1;
    targets[numTargets++] = target;
    return 0;
}
