// Small accessors of srs/VISpellEffectSystem. The classes are partial: only the members these functions touch.
class VICameraEffect;

class VISpellEffectSystem {
public:
    void SetCameraEffect(VICameraEffect * a0);
    void SetPlayerActor(int a0);
    void SetVibrateCallback(void (*a0)(unsigned char, unsigned char, int, void *), void *a1);
    int FirstPlayback();

    char pad0[0x64 - 0x0];
    int f64;
    char pad68[0x448 - 0x68];
    void *f448;
    void *f44C;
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

void VISpellEffectSystem::SetVibrateCallback(void (*a0)(unsigned char, unsigned char, int, void *), void *a1)
{
    f448 = (void *)a0;
    f44C = a1;
}

int VISpellEffectSystem::FirstPlayback()
{
    return *(int *)f64 ? f64 : 0;
}
