// VIClipStack::GetTop.

struct VIVect3 {
    float x, y, z;
};

struct VIPlane {
    float a, b, c, d;
};

struct VIClipStackEntry {
    int mPlaneCount;
    int mFirstPlane;
    int mVertCount;
    int mFirstVert;
};

class VIClipStack {
public:
    int GetTop(int &vertCount, VIVect3 **verts, int &planeCount, VIPlane **planes);

    int mDepth;
    int f4;
    VIClipStackEntry *mEntries;
    int fC;
    int f10;
    VIVect3 *mVerts;
    int f18;
    int f1C;
    VIPlane *mPlanes;
};

#ifdef NONMATCHING
// not yet matching: load order differs
int VIClipStack::GetTop(int &vertCount, VIVect3 **verts, int &planeCount, VIPlane **planes)
{
    const VIClipStackEntry &top = mEntries[mDepth - 1];
    vertCount = top.mVertCount;
    planeCount = top.mPlaneCount;
    *verts = mVerts + top.mFirstVert;
    *planes = mPlanes + top.mFirstPlane;
    return 0;
}
#endif
