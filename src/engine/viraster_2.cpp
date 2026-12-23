// Small accessors of srs/VIRaster_2. The classes are partial: only the members these functions touch.
class VIBBox;
class VIColor32F;

class VIRaster {
public:
    const char *GetClearColor() const;
    int BeginLines();
    int EndLines();
    int DrawBBox(VIBBox const & a0, VIColor32F const & a1);
    long long GetTime();
    int MaxDirLights();
    int MaxPointLights();
    void EnableTessellation(int a0);
    int SPRBuffer();
    void SetClipAndLight(int a0);

    int f0;
    char pad4[0x3C - 0x4];
    int f3C;
    char pad40[0x457C - 0x40];
    char f457C;
    char pad457D[0x45C8 - 0x457D];
    int f45C8;
    char pad45CC[0x45D0 - 0x45CC];
    long long f45D0;
};

const char *VIRaster::GetClearColor() const
{
    return &f457C;
}

int VIRaster::BeginLines()
{
    return -1;
}

int VIRaster::EndLines()
{
    return -1;
}

int VIRaster::DrawBBox(VIBBox const & a0, VIColor32F const & a1)
{
    return -1;
}

long long VIRaster::GetTime()
{
    return f45D0;
}

int VIRaster::MaxDirLights()
{
    return 0;
}

int VIRaster::MaxPointLights()
{
    return 1;
}

void VIRaster::EnableTessellation(int a0)
{
    f3C = a0;
}

int VIRaster::SPRBuffer()
{
    return f0;
}

void VIRaster::SetClipAndLight(int a0)
{
    f45C8 = a0;
}
