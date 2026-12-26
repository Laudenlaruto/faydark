// Array set-up and tear-down of srs/VIWorld and its trees. The classes are partial: only the
// members these functions touch.

template <class T> class VIArray {
public:
    int Init(int);
    int Clear();

    int size;
    T *data;
};

struct VIWorldNode;
struct VIWorldLeaf;
struct VIZoneNode;
struct VIZoneLeaf;
class VIZone;
struct VIWorldRegion;

class VIWorldTree {
public:
    int Init(int, int);
    int Clear();

    VIArray<VIWorldNode> nodes;
    VIArray<VIWorldLeaf> leaves;
};

class VIZoneTree {
public:
    int Init(int, int);

    VIArray<VIZoneNode> nodes;
    VIArray<VIZoneLeaf> leaves;
};

class VIWorld {
public:
    int Clear();

    char pad0[0x34];
    VIWorldTree tree;
    char pad44[0x48 - 0x44];
    VIArray<VIZone> zones;
    VIArray<VIWorldRegion> regions;
};

int VIWorldTree::Init(int numNodes, int numLeaves)
{
    if (nodes.Init(numNodes) < 0)
        return -1;
    return leaves.Init(numLeaves) < 0 ? -1 : 0;
}

int VIZoneTree::Init(int numNodes, int numLeaves)
{
    if (nodes.Init(numNodes) < 0)
        return -1;
    return leaves.Init(numLeaves) < 0 ? -1 : 0;
}

int VIWorld::Clear()
{
    if (zones.Clear() < 0 || tree.Clear() < 0)
        return -1;
    return regions.Clear() < 0 ? -1 : 0;
}
