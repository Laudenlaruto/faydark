// VIXm constructor.

class VISound {
public:
    VISound(int kind) { type = kind; users = 0; id = 0; }

    int id;                     // 0x00
    int users;                  // 0x04
    int type;                   // 0x08
    virtual void Update();
};

class VIXm : public VISound {
public:
    VIXm();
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

VIXm::VIXm()
    : VISound(1)
{
    f24 = 0;
    f2C = 0;
    f14 = 0;
    f18 = 0;
    f34 = 0;
}
