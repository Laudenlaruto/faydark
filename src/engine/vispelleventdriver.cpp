// Small accessors of srs/VISpellEventDriver. The classes are partial: only the members these functions touch.
class VICameraEffect;

class VISpellEffectDriver {
public:
    void SetCameraEffect(VICameraEffect * a0);
    void SetPlayerActor(int a0);

    char pad0[0x5C - 0x0];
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
