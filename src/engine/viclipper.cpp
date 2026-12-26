// srs/VIClipper.

class VIVect3;

template <class T> class VIArray {
public:
    int Clear();
    int size;
    T *data;
};

class VIClipper {
public:
    int Clear();
    VIArray<VIVect3> first;
    VIArray<VIVect3> second;
};

int VIClipper::Clear()
{
    if (first.Clear() < 0)
        return -1;
    return second.Clear() < 0 ? -1 : 0;
}
