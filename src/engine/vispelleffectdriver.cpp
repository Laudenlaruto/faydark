// srs/VISpellEffectDriver.

class VISpellEffectDriver {
public:
    int AddSecondaryTarget(int target);
    char unknown0[0x10];
    int numTargets;
    int targets[8];
};

int VISpellEffectDriver::AddSecondaryTarget(int target)
{
    if (numTargets == 8)
        return -1;
    targets[numTargets++] = target;
    return 0;
}
