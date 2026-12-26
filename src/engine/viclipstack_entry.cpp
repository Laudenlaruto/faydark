// VIClipStack::GetEntry.

// Element sizes as retail indexes them.
struct VIVect3 {
    char pad[6];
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

#ifdef NONMATCHING
// load order differs
int VIClipStack::GetEntry(int index, int &numVerts, VIVect3 **verts, int &numPlanes, VIPlane **planes)
{
    VIClipEntry *e = &mEntries[index];

    numVerts = e->mNumVerts;
    numPlanes = e->mNumPlanes;
    *verts = &mVerts[e->mFirstVert];
    *planes = &mPlanes[e->mFirstPlane];
    return 0;
}
#endif
