// VIDictionary destructor.

template <class K, class V> class VIMap {
public:
    ~VIMap();
    int data[4];
};

class VIDictionary {
public:
    struct VIDictEntry;
    ~VIDictionary();
    void Clear();

    VIMap<unsigned int, VIDictEntry> mMap;
};

VIDictionary::~VIDictionary()
{
    Clear();
}
