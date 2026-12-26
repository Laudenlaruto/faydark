// srs/VIUITextScroll.

class VIUIWindow {
public:
    VIUIWindow();
    char unknown0[0x170];
};

class VIUITextScroll : public VIUIWindow {
public:
    VIUITextScroll();
    int f170;
    int f174;
    int f178;
    int f17C;
    int f180;
    int f184;
};

VIUITextScroll::VIUITextScroll()
{
    f170 = 1;
    f174 = 0;
    f178 = 1;
    f17C = 30;
    f180 = 0;
    f184 = 1;
}
