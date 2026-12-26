// Small accessors of srs/VICollide. The classes are partial: only the members these functions touch.

struct VICollBuffer {
    int f0;
    int refCount;
};
struct VICollBufferEntry {
    VICollBuffer *buffer;
    int f4;
    int f8;
};

struct VICollBufferPool {
    int f0;
    int f4;
    VICollBufferEntry *data;
    VICollBuffer *&operator[](int i) { return data[i].buffer; }
};
class VICollide {
public:
    const char *GetWorld() const;
    int Close();
    int Clear();
    VICollBuffer *CollBuffer(int a0);
    int ShareCollBuffer(int a0);

    char pad0[0x10 - 0x0];
    char f10;
    char pad11[0x210 - 0x11];
    VICollBufferPool f210;
};

const char *VICollide::GetWorld() const
{
    return &f10;
}

int VICollide::Close()
{
    return Clear() < 0 ? -1 : 0;
}

VICollBuffer *VICollide::CollBuffer(int a0)
{
    return f210[a0];
}

int VICollide::ShareCollBuffer(int a0)
{
    f210[a0]->refCount++;
    return 0;
}
