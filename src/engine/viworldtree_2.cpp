// srs/VIWorldTree.

class VIWorldNode;
class VIWorldLeaf;

template <class T> class VIArray {
public:
    int Clear();
    int size;
    T *data;
};

class VIWorldTree {
public:
    int Clear();
    VIArray<VIWorldNode> first;
    VIArray<VIWorldLeaf> second;
};

int VIWorldTree::Clear()
{
    if (first.Clear() < 0)
        return -1;
    return second.Clear() < 0 ? -1 : 0;
}
