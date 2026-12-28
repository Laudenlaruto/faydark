// Small accessors of srs/VIGameOptions. The classes are partial: only the members these functions touch.

extern "C" void *memset(void *, int, unsigned int);

extern "C" char *strncpy(char *, const char *, unsigned int);

class VIString {
public:
    static void strcpy16(unsigned short *, unsigned int, const unsigned short *);
};

int VIMemCardWriteFile(const char *name, const void *data, int size);

class VIGameOptions {
public:
    int Save();
    VIGameOptions();
    const char *Username() const;
    const char *Password() const;
    const char *HomeShardName() const;
    void SetDefaults();
    void SetUsername(const char *a0);
    void SetPassword(const char *a0);
    void SetHomeShardName(const unsigned short *a0);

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

static VIGameOptions sGameOptions;

VIGameOptions *VIGetGameOptions()
{
    return &sGameOptions;
}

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

void VIGameOptions::SetUsername(const char *a0)
{
    strncpy(&f10, a0, 0x3F);
    ((char *)this)[0x4F] = 0;
}

void VIGameOptions::SetPassword(const char *a0)
{
    strncpy(&f50, a0, 0x3F);
    ((char *)this)[0x8F] = 0;
}

void VIGameOptions::SetHomeShardName(const unsigned short *a0)
{
    VIString::strcpy16((unsigned short *)&f98, 0x40, a0);
}

VIGameOptions::VIGameOptions()
{
    SetDefaults();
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

int VIGameOptions::Save()
{
    return VIMemCardWriteFile("game.opt", this, 0x400);
}
