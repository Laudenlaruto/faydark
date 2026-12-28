// srs/VIClipStack: Init and Pop. The classes are partial.

class VIVect3;
class VIPlane;

struct VIClipEntry {
    int planes;                 // 0x00
    int f4;
    int points;                 // 0x08
    int fC;
};

template <class T> class VIArray {
public:
    int Init(int n);
    T &operator[](int i) const { return data[i]; }

    int size;
    T *data;
};

class VIClipStack {
public:
    int Init();
    void Reset();
    int Pop();

    int depth;                          // 0x00
    VIArray<VIClipEntry> entries;       // 0x04
    int pointCount;                     // 0x0C
    VIArray<VIVect3> points;            // 0x10
    int planeCount;                     // 0x18
    VIArray<VIPlane> planes;            // 0x1C
    VIArray<VIVect3> f24;
    VIArray<VIVect3> f2C;
};

int VIClipStack::Init()
{
    if (entries.Init(500) < 0)
        return -1;
    if (points.Init(2000) < 0)
        return -1;
    if (planes.Init(2000) < 0)
        return -1;
    if (f24.Init(32) < 0)
        return -1;
    if (f2C.Init(32) < 0)
        return -1;
    Reset();
    return 0;
}

int VIClipStack::Pop()
{
    int last = depth - 1;
    VIClipEntry &entry = entries[last];
    pointCount -= entry.points;
    planeCount -= entry.planes;
    depth = last;
    return 0;
}
