// srs/VISceneQuery: initialisation.

template <class T> class VIVector {
public:
    int Init(int n);
    char unknown0[0xC];
};

template <class K, class V> class VIMultiMap {
public:
    int Init(int n);
};

class VISceneQuery {
public:
    int Init(int n);
    int size;
    VIVector<int> items;
    VIMultiMap<float, int> sorted;
};

int VISceneQuery::Init(int n)
{
    size = n;
    if (items.Init(n) < 0)
        return -1;
    return sorted.Init(size + 1) < 0 ? -1 : 0;
}
