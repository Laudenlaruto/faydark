// srs/VISpellEffect.

class VISpellEventList {
public:
    void Destroy();
    char unknown0[0xC];
};

class VISpellEffect {
public:
    int Destroy();
    int f0;
    int f4;
    int created;
    VISpellEventList first;
    VISpellEventList second;
    VISpellEventList third;
};

int VISpellEffect::Destroy()
{
    if (!created)
        return -1;
    first.Destroy();
    second.Destroy();
    third.Destroy();
    created = 0;
    return 0;
}
