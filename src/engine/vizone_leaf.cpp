// VIZone loading and per-leaf traversal.

class VILoader {
public:
    int Load(int a, unsigned int b, unsigned long c, unsigned int d, int e);
};

class VISceneVisQueryVars {
public:
    int mFrame;
    char pad4[0x38 - 4];
    int mForce;
};

class VISceneRendVars {
public:
    int mFrame;
    char pad4[0x2C - 4];
    int mForce;
};

struct VIZoneLeaf {
    int mRoom;
    int f4;
};

struct VIZoneRoom {
    int mFlags;
    char pad4[0x20 - 4];
    int mFrame;
    char pad24[0x78 - 0x24];
};

class VIZone {
public:
    int Load(unsigned int id, int a, VILoader &loader, int b);
    int Find(unsigned int id, unsigned long &offset, unsigned int &size);
    int QueryVisibleLeaf(int leaf, VISceneVisQueryVars &vars);
    int QueryVisibleRoom(int room, VISceneVisQueryVars &vars);
    int RenderLeaf(int leaf, VISceneRendVars &vars);
    int RenderRoom(int room, VISceneRendVars &vars);

    char pad0[0x50];
    VIZoneLeaf *mLeaves;
    char pad54[0x60 - 0x54];
    VIZoneRoom *mRooms;
};

int VIZone::Load(unsigned int id, int a, VILoader &loader, int b)
{
    unsigned long offset;
    unsigned int size;

    if (Find(id, offset, size))
        return loader.Load(b, id, offset, size, a);
    return -1;
}
