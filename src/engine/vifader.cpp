// VIFader: destructor.
class VIFader {
public:
    ~VIFader();
    void Free();
    VIFader();
    void End();

    char pad0[0x8 - 0x0];
    float f8;
    float fC;
    int f10;
    int f14;
};

VIFader::~VIFader()
{
    Free();
}

VIFader::VIFader()
{
    f14 = -1;
}

void VIFader::End()
{
    f8 = fC;
    f10 = 0;
}
