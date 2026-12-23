// Small accessors of srs/VIPickSegment. The classes are partial: only the members these functions touch.

class VIPickSegment {
public:
    float GetHitTime();
    int GetHitMaterial();
    char *GetHitColor();

    char pad0[0x38 - 0x0];
    float f38;
    int f3C;
    char pad40[0x4C - 0x40];
    char f4C;
};

float VIPickSegment::GetHitTime()
{
    return f38;
}

int VIPickSegment::GetHitMaterial()
{
    return f3C;
}

char *VIPickSegment::GetHitColor()
{
    return &f4C;
}
