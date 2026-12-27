// VIClipStack::GetEntry.

// Element sizes as retail indexes them.
struct VIVect3 {
    float x, y, z;
};

struct VIPlane {
    char pad[0x10];
};

struct VIClipEntry {
    int mNumPlanes;
    int mFirstPlane;
    int mNumVerts;
    int mFirstVert;
};

class VIClipStack {
public:
    int GetEntry(int index, int &numVerts, VIVect3 **verts, int &numPlanes, VIPlane **planes);

    char pad0[8];
    VIClipEntry *mEntries;
    char padC[8];
    VIVect3 *mVerts;
    char pad18[8];
    VIPlane *mPlanes;
};

int VIClipStack::GetEntry(int index, int &numVerts, VIVect3 **verts, int &numPlanes, VIPlane **planes)
{
    VIClipEntry *e = &mEntries[index];
    numVerts = e->mNumVerts;
    *verts = &mVerts[e->mFirstVert];
    numPlanes = e->mNumPlanes;
    *planes = &mPlanes[e->mFirstPlane];
    return 0;
}
