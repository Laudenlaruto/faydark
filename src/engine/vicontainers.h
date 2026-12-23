// Snowblind container templates. Only the members whose code does not depend on more than these layouts
// are defined here; each unit instantiates the ones retail emitted in it.
#ifndef VICONTAINERS_H
#define VICONTAINERS_H

template <class T> class VIPool {
public:
    VIPool();
    ~VIPool();
    T &operator[](int i) const { return slots[i].item; }
    int Size() const;
    int Begin() const;
    int End() const;
    int Init(int n);
    int Clear();
    int Allocate();
    int DestroyPool();

    struct Slot { T item; int next, prev; };

    int count;       // 0x00
    int capacity;    // 0x04
    Slot *slots;     // 0x08
    int freeHead;    // 0x0C
    int head;        // 0x10
    int tail;        // 0x14
};

template <class T> VIPool<T>::VIPool()
{
    count = 0;
    capacity = 0;
    slots = 0;
    freeHead = -1;
    head = -1;
    tail = -1;
}

template <class T> VIPool<T>::~VIPool()
{
    if (slots) {
        DestroyPool();
        if (slots)
            delete[] slots;
    }
}

template <class T> int VIPool<T>::Init(int n)
{
    if (Clear() < 0)
        return -1;
    capacity = n;
    return Allocate() < 0 ? -1 : 0;
}

template <class T> int VIPool<T>::Clear()
{
    if (slots) {
        DestroyPool();
        if (slots)
            delete[] slots;
    }
    count = 0;
    capacity = 0;
    slots = 0;
    freeHead = -1;
    head = -1;
    tail = -1;
    return 0;
}

template <class T> int VIPool<T>::DestroyPool()
{
    int i = head != -1 ? head : 0x7FFFFFFF;
    while (i != 0x7FFFFFFF) {
        int next = slots[i].next;
        i = next != -1 ? next : 0x7FFFFFFF;
    }
    return 0;
}

template <class T> int VIPool<T>::Size() const
{
    return count;
}

template <class T> int VIPool<T>::Begin() const
{
    if (head != -1)
        return head;
    return End();
}

template <class T> int VIPool<T>::End() const
{
    return 0x7FFFFFFF;
}

template <class T> class VIList {
public:
    struct Node { T item; Node *next; };

    VIList();
    int Size() const;
    int Next(int it) const;
    int End() const;

    int count;       // 0x00
    Node *head;      // 0x04
    Node *tail;      // 0x08
};

template <class T> VIList<T>::VIList()
{
    count = 0;
    head = 0;
    tail = 0;
}

template <class T> int VIList<T>::Size() const
{
    return count;
}

template <class T> int VIList<T>::Next(int it) const
{
    Node *next = ((Node *)it)->next;
    return next ? (int)next : 0x7FFFFFFF;
}

template <class T> int VIList<T>::End() const
{
    return 0x7FFFFFFF;
}

template <class T> class VIArray {
public:
    VIArray();
    ~VIArray();
    int Init(int n);
    int Clear();
    int Allocate();
    int DestroyPool();

    int size;        // 0x00
    T *data;         // 0x04
};

template <class T> VIArray<T>::VIArray()
{
    size = 0;
    data = 0;
}

template <class T> VIArray<T>::~VIArray()
{
    if (data) {
        DestroyPool();
        if (data)
            delete[] data;
    }
}

template <class T> int VIArray<T>::Init(int n)
{
    if (Clear() < 0)
        return -1;
    size = n;
    return Allocate() < 0 ? -1 : 0;
}

template <class T> int VIArray<T>::Clear()
{
    if (data) {
        DestroyPool();
        if (data)
            delete[] data;
    }
    size = 0;
    data = 0;
    return 0;
}

template <class T> int VIArray<T>::DestroyPool()
{
    int i = size ? 0 : 0x7FFFFFFF;
    while (i != 0x7FFFFFFF)
        i = i == size - 1 ? 0x7FFFFFFF : i + 1;
    return 0;
}

template <class K, class V> class VIMultiMap {
public:
    int End() const;
};

template <class K, class V> int VIMultiMap<K, V>::End() const
{
    return 0;
}

#endif
