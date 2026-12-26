// VIDictionary::Remove.

struct VIResource {
    unsigned int id;
};

template <class K, class V> class VIMap {
public:
    int Find(const K &key) const;
    int End() const;
    int Erase(int it);
};

class VIDictionary {
public:
    class VIDictEntry;

    int Remove(VIResource &resource);

    VIMap<unsigned int, VIDictEntry> mMap;
};

int VIDictionary::Remove(VIResource &resource)
{
    int it = mMap.Find(resource.id);

    if (it == mMap.End()) {
        return -1;
    }
    return mMap.Erase(it) < 0 ? -1 : 0;
}
