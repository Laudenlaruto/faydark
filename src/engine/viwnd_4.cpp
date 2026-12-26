// srs/VIWnd.

template <class K> class VISet {
public:
    int Insert(const K &key);
    char unknown0[0x14];
};

class VIWnd {
public:
    void AddChild(VIWnd *child);
    VISet<VIWnd *> children;
    VIWnd *parent;
};

void VIWnd::AddChild(VIWnd *child)
{
    children.Insert(child);
    child->parent = this;
}
