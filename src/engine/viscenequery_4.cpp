// srs/VISceneQuery.

template <class T> class VIVector {
public:
    int Clear();
    char unknown0[0xC];
};

template <class K, class V> class VIMultiMap {
public:
    int Clear();
};

class VISceneQuery {
public:
    int Clear();
    int unknown0;
    VIVector<int> items;
    VIMultiMap<float, int> sorted;
};

int VISceneQuery::Clear()
{
    if (items.Clear() < 0)
        return -1;
    return sorted.Clear() < 0 ? -1 : 0;
}
