// srs/VITrailFx.

class VILNode {
public:
    void Remove();
    char unknown0[0x10];
};

class VILList {
public:
    void AddTail(VILNode *node);
    char unknown0[0x10];
};

struct VITrailFx : public VILNode {
};

extern VILList sInactiveTrailFx;

void VITrailFxEnd(VITrailFx *fx)
{
    fx->Remove();
    sInactiveTrailFx.AddTail(fx);
}
