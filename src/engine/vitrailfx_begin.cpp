// VITrailFxBegin.

class VILNode {
public:
    VILNode *mNext;
    VILNode *mPrev;
};

class VILList {
public:
    VILNode *RemHead();
    void AddTail(VILNode *node);

    char pad[0xC];
};

class VITrailFx : public VILNode {
public:
    void Init(long a, int b, float c);
};

extern VILList sFreeTrailFx[];
extern VILList sActiveTrailFx[];

VITrailFx *VITrailFxBegin(long a, int b, float c)
{
    VITrailFx *fx = (VITrailFx *)sFreeTrailFx->RemHead();
    if (fx) {
        fx->Init(a, b, c);
        sActiveTrailFx->AddTail(fx);
    }
    return fx;
}
