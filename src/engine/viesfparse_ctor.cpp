// VIESFParse constructor.

struct VIESFColor {
    VIESFColor() : r(0), g(0), b(0), a(-1) {}
    char r, g, b, a;
};

class VIESFParse {
public:
    VIESFParse();

    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    VIESFColor mColors[256];
};

#ifdef NONMATCHING
// not yet matching: retail's colour loop is shaped differently
VIESFParse::VIESFParse() : f0(1), f4(0), f8(0), fC(0), f14(0), f18(0), f1C(0), f20(0), f24(0)
{
}
#endif
