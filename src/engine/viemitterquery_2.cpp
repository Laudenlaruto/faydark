// srs/VIEmitterQuery: clearing.

struct VIEmitterEntry;

template <class K, class V> class VIMultiMap {
public:
    int Clear();
};

class VIEmitterQuery {
public:
    int Clear();
    int type;
    int size;
    int f8;
    int fC;
    VIMultiMap<float, VIEmitterEntry> entries;
};

int VIEmitterQuery::Clear()
{
    f8 = -1;
    fC = -1;
    return entries.Clear() < 0 ? -1 : 0;
}
