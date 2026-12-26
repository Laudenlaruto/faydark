// VIClipper::Init.

class VIVect3;

template <class T> class VIArray {
public:
    int Init(int n);
    int data[2];
};

class VIClipper {
public:
    int Init(int n);

    VIArray<VIVect3> mIn;
    VIArray<VIVect3> mOut;
};

int VIClipper::Init(int n)
{
    if (mIn.Init(n) < 0)
        return -1;
    return mOut.Init(n) < 0 ? -1 : 0;
}
