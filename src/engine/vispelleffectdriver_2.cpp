// srs/VISpellEffectDriver.

class VISpellEventDriver {
public:
    int ParticleCount() const;
    VISpellEventDriver *next;
};

class VISpellEffectDriver {
public:
    int ParticleCount() const;
    char unknown0[0x48];
    VISpellEventDriver *events;
};

int VISpellEffectDriver::ParticleCount() const
{
    int count = 0;
    for (VISpellEventDriver *e = events; e->next; e = e->next)
        count += e->ParticleCount();
    return count;
}
