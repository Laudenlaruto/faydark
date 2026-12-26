#ifndef FAYDARK_VIMAP_H
#define FAYDARK_VIMAP_H

#include "vicontainers.h" // placement new

// Red-black tree in a growable node pool. Index 0 is the black nil node.
template <class K, class V> class VIMap {
public:
    VIMap();
    ~VIMap();
    int Init(int n);
    int Clear();
    int Allocate();
    int LinkFreeChain(int first);
    int AddNode(int parent, int goLeft);
    int Insert(const K &key, const V &value);
    int Find(const K &key) const;
    int LeftRotate(int x);
    int RightRotate(int x);
    int Begin() const;
    int End() const;
    int Next(int i) const;
    int DestroyPool();

    struct Node {
        int color;  // 0x00, 1 = red
#ifdef NONMATCHING
        // FAKEMATCH: one-member unions give stores alias set 0, so `nodes` is reloaded after them as
        // in retail (as for VIPool::Slot). LinkFreeChain and the rotates are then exact.
        union { int parent; };
        union { int left; };
#else
        int parent; // 0x04, also the free-list link
        int left;   // 0x08, -2 while free
#endif
        int right;  // 0x0C
        K key;      // 0x10
        V value;
    };

    int count;    // 0x00
    int capacity; // 0x04
    Node *nodes;  // 0x08
    int root;     // 0x0C
    int freeHead; // 0x10
};

template <class K, class V> VIMap<K, V>::VIMap()
{
    capacity = 0;
    freeHead = -1;
    nodes = 0;
    root = 0;
    count = 0;
}

template <class K, class V> VIMap<K, V>::~VIMap()
{
    if (nodes) {
        DestroyPool();
        if (nodes)
            delete[] (char *)nodes;
    }
}

template <class K, class V> int VIMap<K, V>::Init(int n)
{
    if (Clear() < 0)
        return -1;
    capacity = n + 1;
    return Allocate() < 0 ? -1 : 0;
}

template <class K, class V> int VIMap<K, V>::Clear()
{
    if (nodes) {
        if (DestroyPool() < 0)
            return -1;
        if (nodes)
            delete[] (char *)nodes;
    }
    capacity = 0;
    nodes = 0;
    root = 0;
    freeHead = -1;
    count = 0;
    return 0;
}

#ifdef NONMATCHING
template <class K, class V> int VIMap<K, V>::Allocate()
{
    if (capacity) {
        if (!nodes) {
            nodes = (Node *)new char[capacity * sizeof(Node)];
            if (!nodes)
                return -1;
            count++;
        } else {
            Node *grown = (Node *)new char[capacity * sizeof(Node)];
            if (!grown)
                return -1;
            for (int i = 1; i < count; i++)
                new (&grown[i]) Node(nodes[i]);
            if (DestroyPool() < 0)
                return -1;
            if (nodes)
                delete[] (char *)nodes;
            nodes = grown;
        }
        nodes[0].left = 0;
        nodes[0].color = 0;
        nodes[0].parent = 0;
        nodes[0].right = 0;
        if (LinkFreeChain(count > 0 ? count : 1) < 0)
            return -1;
    }
    return 0;
}
#endif

#ifdef NONMATCHING
template <class K, class V> int VIMap<K, V>::LinkFreeChain(int first)
{
    freeHead = first;
    if (first >= capacity) {
        freeHead = -1;
    } else {
        int i;
        for (i = first; i < capacity - 1; i++) {
            nodes[i].parent = i + 1;
            nodes[i].left = -2;
        }
        nodes[i].parent = -1;
        nodes[i].left = -2;
    }
    return 0;
}

template <class K, class V> int VIMap<K, V>::AddNode(int parent, int goLeft)
{
    if (freeHead == -1) {
        if (!capacity)
            capacity = 2;
        else
            capacity *= 2;
        if (Allocate() < 0)
            return -1;
    }
    int n = freeHead;
    freeHead = nodes[n].parent;
    nodes[n].left = 0;
    nodes[n].color = 1;
    nodes[n].parent = parent;
    nodes[n].right = 0;
    if (parent) {
        if (goLeft)
            nodes[parent].left = n;
        else
            nodes[parent].right = n;
    } else {
        root = n;
    }
    count++;
    return n;
}

template <class K, class V> int VIMap<K, V>::Insert(const K &key, const V &value)
{
    int parent = 0;
    int goLeft = 0;
    for (int i = root; i;) {
        parent = i;
        if (key < nodes[i].key) {
            goLeft = 1;
            i = nodes[i].left;
        } else if (nodes[i].key < key) {
            goLeft = 0;
            i = nodes[i].right;
        } else {
            return i;
        }
    }
    int n = AddNode(parent, goLeft);
    if (n < 0)
        return -1;
    new (&nodes[n].key) K(key);
    new (&nodes[n].value) V(value);
    int x = n;
    while (x != root && nodes[nodes[x].parent].color) {
        if (nodes[x].parent == nodes[nodes[nodes[x].parent].parent].left) {
            int uncle = nodes[nodes[nodes[x].parent].parent].right;
            if (nodes[uncle].color) {
                nodes[nodes[x].parent].color = 0;
                nodes[uncle].color = 0;
                nodes[nodes[nodes[x].parent].parent].color = 1;
                x = nodes[nodes[x].parent].parent;
            } else {
                if (x == nodes[nodes[x].parent].right) {
                    x = nodes[x].parent;
                    LeftRotate(x);
                }
                nodes[nodes[x].parent].color = 0;
                nodes[nodes[nodes[x].parent].parent].color = 1;
                RightRotate(nodes[nodes[x].parent].parent);
            }
        } else {
            int uncle = nodes[nodes[nodes[x].parent].parent].left;
            if (nodes[uncle].color) {
                nodes[nodes[x].parent].color = 0;
                nodes[uncle].color = 0;
                nodes[nodes[nodes[x].parent].parent].color = 1;
                x = nodes[nodes[x].parent].parent;
            } else {
                if (x == nodes[nodes[x].parent].left) {
                    x = nodes[x].parent;
                    RightRotate(x);
                }
                nodes[nodes[x].parent].color = 0;
                nodes[nodes[nodes[x].parent].parent].color = 1;
                LeftRotate(nodes[nodes[x].parent].parent);
            }
        }
    }
    nodes[root].color = 0;
    return n;
}
#endif

template <class K, class V> int VIMap<K, V>::Find(const K &key) const
{
    for (int i = root; i;) {
        if (key < nodes[i].key)
            i = nodes[i].left;
        else if (nodes[i].key < key)
            i = nodes[i].right;
        else
            return i;
    }
    return End();
}

#ifdef NONMATCHING
template <class K, class V> int VIMap<K, V>::LeftRotate(int x)
{
    int y = nodes[x].right;
    nodes[x].right = nodes[y].left;
    if (nodes[y].left)
        nodes[nodes[y].left].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (!nodes[x].parent)
        root = y;
    else if (x == nodes[nodes[x].parent].left)
        nodes[nodes[x].parent].left = y;
    else
        nodes[nodes[x].parent].right = y;
    nodes[y].left = x;
    nodes[x].parent = y;
    return 0;
}

template <class K, class V> int VIMap<K, V>::RightRotate(int x)
{
    int y = nodes[x].left;
    nodes[x].left = nodes[y].right;
    if (nodes[y].right)
        nodes[nodes[y].right].parent = x;
    nodes[y].parent = nodes[x].parent;
    if (!nodes[x].parent)
        root = y;
    else if (x == nodes[nodes[x].parent].left)
        nodes[nodes[x].parent].left = y;
    else
        nodes[nodes[x].parent].right = y;
    nodes[y].right = x;
    nodes[x].parent = y;
    return 0;
}
#endif

template <class K, class V> int VIMap<K, V>::Begin() const
{
    int i = root;
    if (i)
        while (nodes[i].left)
            i = nodes[i].left;
    return i;
}

template <class K, class V> int VIMap<K, V>::End() const
{
    return 0;
}

template <class K, class V> int VIMap<K, V>::Next(int i) const
{
    if (nodes[i].right) {
        for (i = nodes[i].right; nodes[i].left; i = nodes[i].left)
            ;
    } else {
        int p;
        while ((p = nodes[i].parent) != 0 && nodes[p].right == i)
            i = p;
        i = p;
    }
    return i;
}

template <class K, class V> int VIMap<K, V>::DestroyPool()
{
    for (int i = Begin(); i != End(); i = Next(i))
        ;
    return 0;
}

// VIMultiMap (duplicate keys) and VISet (keys only) share the tree. Only the members that match
// are defined here; the rest are declared where a definition calls them.
template <class K, class V> class VIMultiMap {
public:
    VIMultiMap();
    ~VIMultiMap();
    int Init(int n);
    int Clear();
    int Allocate();
    int Find(const K &key) const;
    int Begin() const;
    int End() const;
    int Next(int i) const;
    int DestroyPool();

    struct Node {
        int color, parent, left, right;
        K key;
        V value;
    };

    int count;    // 0x00
    int capacity; // 0x04
    Node *nodes;  // 0x08
    int root;     // 0x0C
    int freeHead; // 0x10
};

template <class K, class V> VIMultiMap<K, V>::VIMultiMap()
{
    capacity = 0;
    freeHead = -1;
    nodes = 0;
    root = 0;
    count = 0;
}

template <class K, class V> VIMultiMap<K, V>::~VIMultiMap()
{
    if (nodes) {
        DestroyPool();
        if (nodes)
            delete[] (char *)nodes;
    }
}

template <class K, class V> int VIMultiMap<K, V>::Init(int n)
{
    if (Clear() < 0)
        return -1;
    capacity = n + 1;
    return Allocate() < 0 ? -1 : 0;
}

template <class K, class V> int VIMultiMap<K, V>::Clear()
{
    if (nodes) {
        if (DestroyPool() < 0)
            return -1;
        if (nodes)
            delete[] (char *)nodes;
    }
    capacity = 0;
    nodes = 0;
    root = 0;
    freeHead = -1;
    count = 0;
    return 0;
}

template <class K, class V> int VIMultiMap<K, V>::Find(const K &key) const
{
    for (int i = root; i;) {
        if (key < nodes[i].key)
            i = nodes[i].left;
        else if (nodes[i].key < key)
            i = nodes[i].right;
        else
            return i;
    }
    return End();
}

template <class K, class V> int VIMultiMap<K, V>::Begin() const
{
    int i = root;
    if (i)
        while (nodes[i].left)
            i = nodes[i].left;
    return i;
}

template <class K, class V> int VIMultiMap<K, V>::End() const
{
    return 0;
}

template <class K, class V> int VIMultiMap<K, V>::Next(int i) const
{
    if (nodes[i].right) {
        for (i = nodes[i].right; nodes[i].left; i = nodes[i].left)
            ;
    } else {
        int p;
        while ((p = nodes[i].parent) != 0 && nodes[p].right == i)
            i = p;
        i = p;
    }
    return i;
}

template <class K, class V> int VIMultiMap<K, V>::DestroyPool()
{
    for (int i = Begin(); i != End(); i = Next(i))
        ;
    return 0;
}

template <class K> class VISet {
public:
    VISet();
    ~VISet();
    int Init(int n);
    int Clear();
    int Allocate();
    int Find(const K &key) const;
    int Begin() const;
    int End() const;
    int Next(int i) const;
    int DestroyPool();

    struct Node {
        int color, parent, left, right;
        K key;
    };

    int count;    // 0x00
    int capacity; // 0x04
    Node *nodes;  // 0x08
    int root;     // 0x0C
    int freeHead; // 0x10
};

template <class K> VISet<K>::VISet()
{
    capacity = 0;
    freeHead = -1;
    nodes = 0;
    root = 0;
    count = 0;
}

template <class K> VISet<K>::~VISet()
{
    if (nodes) {
        DestroyPool();
        if (nodes)
            delete[] (char *)nodes;
    }
}

template <class K> int VISet<K>::Init(int n)
{
    if (Clear() < 0)
        return -1;
    capacity = n + 1;
    return Allocate() < 0 ? -1 : 0;
}

template <class K> int VISet<K>::Clear()
{
    if (nodes) {
        if (DestroyPool() < 0)
            return -1;
        if (nodes)
            delete[] (char *)nodes;
    }
    capacity = 0;
    nodes = 0;
    root = 0;
    freeHead = -1;
    count = 0;
    return 0;
}

template <class K> int VISet<K>::Find(const K &key) const
{
    for (int i = root; i;) {
        if (key < nodes[i].key)
            i = nodes[i].left;
        else if (nodes[i].key < key)
            i = nodes[i].right;
        else
            return i;
    }
    return End();
}

template <class K> int VISet<K>::Begin() const
{
    int i = root;
    if (i)
        while (nodes[i].left)
            i = nodes[i].left;
    return i;
}

template <class K> int VISet<K>::End() const
{
    return 0;
}

template <class K> int VISet<K>::Next(int i) const
{
    if (nodes[i].right) {
        for (i = nodes[i].right; nodes[i].left; i = nodes[i].left)
            ;
    } else {
        int p;
        while ((p = nodes[i].parent) != 0 && nodes[p].right == i)
            i = p;
        i = p;
    }
    return i;
}

template <class K> int VISet<K>::DestroyPool()
{
    for (int i = Begin(); i != End(); i = Next(i))
        ;
    return 0;
}



#endif
