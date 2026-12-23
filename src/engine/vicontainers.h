// Snowblind container templates. Only the members whose code does not depend on more than these layouts
// are defined here; each unit instantiates the ones retail emitted in it.
#ifndef VICONTAINERS_H
#define VICONTAINERS_H

template <class T> class VIPool {
public:
    VIPool();
    ~VIPool();
    int Size() const;
    int Begin() const;
    int End() const;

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

    T *data;         // 0x00
    int size;        // 0x04
};

template <class T> VIArray<T>::VIArray()
{
    data = 0;
    size = 0;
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
