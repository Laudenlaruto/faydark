// Small accessors of srs/VISpellEffectSystem. The classes are partial: only the members these functions touch.
class VICameraEffect;
typedef void (*VIVibrateCallback)(unsigned char, unsigned char, int, void *);

struct VISpellEffect {
    int f0;
    int refCount;
};
struct VISpellEffectEntry {
    VISpellEffect *effect;
    int f4;
    int f8;
};
class VISpellEffectDriver;
struct VISpellPlayback {
    char pad0[0x20];
    VISpellEffectDriver *driver;
};

struct VISpellEffectPool {
    int f0;
    int f4;
    VISpellEffectEntry *data;
    VISpellEffect *&operator[](int i) { return data[i].effect; }
};
class VISpellEffectSystem {
public:
    void SetCameraEffect(VICameraEffect * a0);
    void SetPlayerActor(int a0);
    VIVibrateCallback SetVibrateCallback(VIVibrateCallback a0, void *a1);
    int FirstPlayback();
    VISpellPlayback *Playback(int a0);
    VISpellEffect *SpellEffect(int a0);
    int ShareSpellEffect(int a0);
    int IsPlaying(int a0);
    VISpellEffectDriver *SpellEffectDriver(int a0);

    char pad0[0x64 - 0x0];
    int f64;
    char pad68[0x448 - 0x68];
    VIVibrateCallback f448;
    void *f44C;
    VICameraEffect *f450;
    int f454;
    char pad458[0x458 - 0x458];
    VISpellEffectPool f458;
};

void VISpellEffectSystem::SetCameraEffect(VICameraEffect * a0)
{
    f450 = a0;
}

void VISpellEffectSystem::SetPlayerActor(int a0)
{
    f454 = a0;
}

VIVibrateCallback VISpellEffectSystem::SetVibrateCallback(VIVibrateCallback a0, void *a1)
{
    VIVibrateCallback old = f448;
    f448 = a0;
    f44C = a1;
    return old;
}

int VISpellEffectSystem::FirstPlayback()
{
    return *(int *)f64 ? f64 : 0;
}

VISpellEffect *VISpellEffectSystem::SpellEffect(int a0)
{
    return f458[a0];
}

int VISpellEffectSystem::ShareSpellEffect(int a0)
{
    f458[a0]->refCount++;
    return 0;
}

int VISpellEffectSystem::IsPlaying(int a0)
{
    return Playback(a0) != 0;
}

VISpellEffectDriver *VISpellEffectSystem::SpellEffectDriver(int a0)
{
    VISpellPlayback *p = Playback(a0);
    if (p) {
    return p->driver;
    }
    return 0;
}
