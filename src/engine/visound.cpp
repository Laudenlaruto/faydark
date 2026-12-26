// Small accessors of srs/VISound. The classes are partial: only the members these functions touch.

class VISound {
public:
    VISound *AsWave();
    VISound *AsXm();
    int Type() const;

    char pad0[0x8 - 0x0];
    int f8;
};

int VISound::Type() const
{
    return f8;
}

VISound *VISound::AsWave()
{
    if (f8)
        return 0;
    return this;
}

VISound *VISound::AsXm()
{
    if (f8 != 1)
        return 0;
    return this;
}
