// srs/VIUITextScroll: Init. The classes are partial.

class VIUI;
enum VIScrollStyle { VIScrollStyle0 };

class VIVect2I {
public:
    int x, y;

    VIVect2I() { x = 0; y = 0; }
};

class VIUIWindow {
public:
    int Init(VIUI *ui, const VIVect2I &pos, const VIVect2I &size, int a, int b, int c);

    char pad[0x170];
};

class VIUITextScroll : public VIUIWindow {
public:
    int Init(VIUI *ui, const VIVect2I &size, int a, int b, VIScrollStyle newStyle);

    VIScrollStyle style;            // 0x170
    char pad174[0x180 - 0x174];
    int f180;
};

int VIUITextScroll::Init(VIUI *ui, const VIVect2I &size, int a, int b, VIScrollStyle newStyle)
{
    style = newStyle;
    f180 = a;
    return VIUIWindow::Init(ui, VIVect2I(), size, a, 1, b);
}
