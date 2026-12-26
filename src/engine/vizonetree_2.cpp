// srs/VIZoneTree.

class VIZoneNode;
class VIZoneLeaf;

template <class T> class VIArray {
public:
    int Clear();
    int size;
    T *data;
};

class VIZoneTree {
public:
    int Clear();
    VIArray<VIZoneNode> first;
    VIArray<VIZoneLeaf> second;
};

int VIZoneTree::Clear()
{
    if (first.Clear() < 0)
        return -1;
    return second.Clear() < 0 ? -1 : 0;
}
