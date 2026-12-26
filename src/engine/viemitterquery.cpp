// srs/VIEmitterQuery.

struct VIEmitterEntry;
enum VISpriteType { VISpriteNone };

template <class K, class V> class VIMultiMap {
public:
    int Init(int size);
};

class VIEmitterQuery {
public:
    int Init(int size, VISpriteType type);
    VISpriteType type;
    int size;
    int f8;
    int fC;
    VIMultiMap<float, VIEmitterEntry> entries;
};

int VIEmitterQuery::Init(int count, VISpriteType spriteType)
{
    type = spriteType;
    size = count;
    f8 = -1;
    fC = -1;
    return entries.Init(count) < 0 ? -1 : 0;
}
