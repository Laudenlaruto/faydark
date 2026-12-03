#ifndef VISTRING_H
#define VISTRING_H

// Heap-backed string: length excludes the terminator, capacity includes it.
class VIString {
public:
    int len;    // 0x0
    int cap;    // 0x4
    char *buf;  // 0x8

    VIString();
    VIString(const VIString &s);
    VIString(const char *s);
    ~VIString();
    int Init(int n);
    int Init(const char *s);
    int Init(const char *s, int n);
    int Init(const VIString &s);
    int Clear();
    int Allocate();
    int Deallocate();
};

#endif
