// VIXm constructor.

class VIXm {
public:
    VIXm();

    int f0;
    int f4;
    int f8;
    virtual void Update();

    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
};

#ifdef NONMATCHING
// store order differs
VIXm::VIXm()
{
    f8 = 1;
    f34 = 0;
    f4 = 0;
    f0 = 0;
    f24 = 0;
    f2C = 0;
    f14 = 0;
    f18 = 0;
}
#endif
