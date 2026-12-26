// srs/VITrailFx.

class VILNode {
public:
    VILNode();
    void Remove();
    char unknown0[0x10];
};

class VILList {
public:
    VILList();
    void AddTail(VILNode *node);
    char unknown0[0xC];
};

class VITrailFx : public VILNode {
public:
    VITrailFx();
    char unknown10[0x1C - 0x10];
    VILList list1C;
    VILList list28;
    int f34;
};

VITrailFx::VITrailFx()
{
    f34 = 0;
}
