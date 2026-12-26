// Small accessors of srs/VIUITextScroll. The classes are partial: only the members these functions touch.

class VIUITextScroll {
public:
    void SetOn(int a0);
    int Reset();

    char pad0[0x174 - 0x0];
    int f174;
    int f178;
    int f17C;
    char pad180[0x184 - 0x180];
    int f184;
};

void VIUITextScroll::SetOn(int a0)
{
    f184 = a0;
}

int VIUITextScroll::Reset()
{
    f178 = 1;
    f17C = 0x1E;
    f174 = 0;
    return 0;
}
