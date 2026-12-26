// Small accessors of srs/VIGameOptions. The classes are partial: only the members these functions touch.

extern "C" void *memset(void *, int, unsigned int);

class VIGameOptions {
public:
    const char *Username() const;
    const char *Password() const;
    const char *HomeShardName() const;
    void SetDefaults();

    int f0;
    char f4;
    char f5;
    char f6;
    char f7;
    float f8;
    float fC;
    char f10;
    char pad11[0x50 - 0x11];
    char f50;
    char pad51[0x97 - 0x51];
    char f97;
    char f98;
    char pad99[0x3FC - 0x99];
    int f3FC;
};

const char *VIGameOptions::Username() const
{
    return &f10;
}

const char *VIGameOptions::Password() const
{
    return &f50;
}

const char *VIGameOptions::HomeShardName() const
{
    return &f98;
}

void VIGameOptions::SetDefaults()
{
    memset(this, 0, 0x400);
    f0 = 0;
    f4 = 0;
    f5 = 1;
    f8 = 1.0f;
    f6 = 0;
    f7 = 0;
    fC = 1.0f;
    f97 = 1;
    f3FC = 0x1234567;
}
