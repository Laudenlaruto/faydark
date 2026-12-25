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
    int Next(int it) const;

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

template <class T> int VIPool<T>::Next(int it) const
{
    int next = slots[it].next;
    if (next != -1)
        return next;
    return End();
}

template <class T> class VIList {
public:
    struct Node {
        Node(const T &i) : item(i) {}
        T item;
        Node *next, *prev;
    };

    VIList();
    ~VIList();
    int Add(const T &item);
    int Clear();
    int Begin() const;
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

template <class T> VIList<T>::~VIList()
{
    Clear();
}

template <class T> int VIList<T>::Add(const T &item)
{
    Node *n = new Node(item);
    if (!n)
        return -1;
    n->next = 0;
    n->prev = tail;
    if (tail)
        tail->next = n;
    if (!head)
        head = n;
    tail = n;
    count++;
    return (int)tail;
}

template <class T> int VIList<T>::Clear()
{
    while (head) {
        Node *next = head->next;
        delete head;
        head = next;
    }
    tail = 0;
    count = 0;
    head = 0;
    return 0;
}

template <class T> int VIList<T>::Begin() const
{
    if (head)
        return (int)head;
    return End();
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
    int Begin() const { return size ? 0 : End(); }
    int End() const { return 0x7FFFFFFF; }
    int Next(int i) const { return i == size - 1 ? End() : i + 1; }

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

template <class T> int VIArray<T>::Allocate()
{
    if (size) {
        data = new T[size];
        if (!data)
            return -1;
    }
    return 0;
}

template <class T> int VIArray<T>::DestroyPool()
{
    for (int i = Begin(); i != End(); i = Next(i))
        ;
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
