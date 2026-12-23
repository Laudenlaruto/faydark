// Small accessors of srs/VISpellEffectSystem. The classes are partial: only the members these functions touch.
class VICameraEffect;

class VISpellEffectSystem {
public:
    void SetCameraEffect(VICameraEffect * a0);
    void SetPlayerActor(int a0);

    char pad0[0x450 - 0x0];
    VICameraEffect *f450;
    int f454;
};

void VISpellEffectSystem::SetCameraEffect(VICameraEffect * a0)
{
    f450 = a0;
}

void VISpellEffectSystem::SetPlayerActor(int a0)
{
    f454 = a0;
}
