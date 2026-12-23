// Small accessors of srs/VIUITextScroll. The classes are partial: only the members these functions touch.

class VIUITextScroll {
public:
    void SetOn(int a0);

    char pad0[0x184 - 0x0];
    int f184;
};

void VIUITextScroll::SetOn(int a0)
{
    f184 = a0;
}
