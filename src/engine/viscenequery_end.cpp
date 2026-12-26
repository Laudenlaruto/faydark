// srs/VISceneQuery: collecting the query's results, ordered by distance.

template <class T> class VIVector {
public:
    int Add(const T &item);

    int count, capacity;
    T *data;
};

template <class K, class V> class VIMultiMap {
public:
    struct Node {
        char pad0[0x14];
        V value;
    };
    V &operator[](int i) const { return nodes[i].value; }
    int Begin() const;
    int Next(int i) const;
    int End() const;

    int count, capacity;
    Node *nodes;                    // 0x08
};

class VISceneQuery {
public:
    int EndQuery();

    int unknown0;
    VIVector<int> results;          // 0x04
    VIMultiMap<float, int> sorted;  // 0x10
};

int VISceneQuery::EndQuery()
{
    for (int i = sorted.Begin(); i != sorted.End(); i = sorted.Next(i))
        results.Add(sorted[i]);
    return 0;
}
