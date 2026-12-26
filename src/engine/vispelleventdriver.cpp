// Small accessors of srs/VISpellEventDriver. The classes are partial: only the members these functions touch.
class VICameraEffect;

class VISpellEffectDriver {
public:
    void SetCameraEffect(VICameraEffect * a0);
    void SetPlayerActor(int a0);
    int SetCaster(int a0);
    int SetTarget(int a0);
    void SetVibrateCallback(void (*a0)(unsigned char, unsigned char, int, void *), void *a1);

    char pad0[0x8 - 0x0];
    int f8;
    int fC;
    char pad10[0x54 - 0x10];
    void *f54;
    void *f58;
    VICameraEffect *f5C;
    int f60;
};

void VISpellEffectDriver::SetCameraEffect(VICameraEffect * a0)
{
    f5C = a0;
}

void VISpellEffectDriver::SetPlayerActor(int a0)
{
    f60 = a0;
}

int VISpellEffectDriver::SetCaster(int a0)
{
    f8 = a0;
    return 0;
}

int VISpellEffectDriver::SetTarget(int a0)
{
    fC = a0;
    return 0;
}

void VISpellEffectDriver::SetVibrateCallback(void (*a0)(unsigned char, unsigned char, int, void *), void *a1)
{
    f54 = (void *)a0;
    f58 = a1;
}
