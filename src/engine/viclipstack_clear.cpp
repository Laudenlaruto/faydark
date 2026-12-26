// VIClipStack::Clear.

class VIClipEntry;
class VIVect3;
class VIPlane;

template <class T>
class VIArray {
public:
    int Clear();

    char pad[8];
};

class VIClipStack {
public:
    int Clear();

    int f0;
    VIArray<VIClipEntry> mEntries;
    int fC;
    VIArray<VIVect3> mVertices;
    int f18;
    VIArray<VIPlane> mPlanes;
    VIArray<VIVect3> mVects2;
    VIArray<VIVect3> mVects3;
};

int VIClipStack::Clear()
{
    if (mEntries.Clear() < 0 || mVertices.Clear() < 0 || mPlanes.Clear() < 0 || mVects2.Clear() < 0)
        return -1;
    return mVects3.Clear() < 0 ? -1 : 0;
}
