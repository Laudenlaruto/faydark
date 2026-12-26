// srs/VIWnd.

class VIWnd;

template <class K> class VISet {
public:
    int Find(const K &key) const;
    int Erase(int index);
    char unknown0[0x14];
};

class VIWnd {
public:
    void RemoveChild(VIWnd *child);
    VISet<VIWnd *> children;
    VIWnd *parent;
};

void VIWnd::RemoveChild(VIWnd *child)
{
    children.Erase(children.Find(child));
    child->parent = 0;
}
