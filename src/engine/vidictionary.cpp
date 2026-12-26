// srs/VIDictionary.

template <class K, class V> class VIMap {
public:
    VIMap();
    int Init(int size);
    int Clear();
    int Size() const;
};

class VIDictionary {
public:
    struct VIDictEntry;
    VIDictionary();
    int Init(int size);
    int Clear();
    int Size();
    VIMap<unsigned int, VIDictEntry> map;
};

VIDictionary::VIDictionary()
{
}

int VIDictionary::Init(int size)
{
    return map.Init(size) < 0 ? -1 : 0;
}

int VIDictionary::Clear()
{
    return map.Clear();
}

int VIDictionary::Size()
{
    return map.Size();
}
