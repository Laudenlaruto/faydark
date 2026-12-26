// Small members of srs/VIClipStack. The class is partial: only the members these functions touch.

class VIClipStack {
public:
    int Reset();

    int f0;
    char pad4[0xC - 0x4];
    int fC;
    char pad10[0x18 - 0x10];
    int f18;
};

int VIClipStack::Reset()
{
    f0 = 0;
    f18 = 0;
    fC = 0;
    return 0;
}
