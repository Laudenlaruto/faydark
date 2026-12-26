// VIWave constructor.
class VIWaveBase {
public:
    int f0, f4, f8;
    virtual ~VIWaveBase();
};

class VIWave : public VIWaveBase {
public:
    VIWave();
    virtual ~VIWave();
    char pad10[0x34 - 0x10];
    int f34;
};

VIWave::VIWave()
{
    f4 = 0;
    f0 = 0;
    f34 = 0;
    f8 = 0;
}
