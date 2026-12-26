// Small accessors of srs/VICollBuffer. The classes are partial: only the members these functions touch.

struct VICollPrimGroup {
    int f0;
    int f4;
    char pad8[0x20 - 8];
};

class VICollBuffer {
public:
    ~VICollBuffer();
    void Clear();
    int Allocate();
    int VertexGroup(signed char a0);
    int FloraType(signed char a0);
    int EndPrimGroup();
    int Lock();
    int Unlock();
    int BeginPrimGroup();

    char pad0[0xC - 0x0];
    int fC;
    char pad10[0x2C - 0x10];
    int f2C;
    char pad30[0x44 - 0x30];
    VICollPrimGroup *f44;
    char pad48[0x50 - 0x48];
    signed char f50;
    signed char f51;
    char pad52[0x54 - 0x52];
    int dataSize;
    char *data;
};

int VICollBuffer::VertexGroup(signed char a0)
{
    f50 = a0;
    return 0;
}

int VICollBuffer::FloraType(signed char a0)
{
    f51 = a0;
    return 0;
}

VICollBuffer::~VICollBuffer()
{
    Clear();
}

int VICollBuffer::EndPrimGroup()
{
    f2C++;
    return 0;
}

int VICollBuffer::Lock()
{
    if (fC) {
    return -1;
    }
    fC = 1;
    return 0;
}

int VICollBuffer::Unlock()
{
    if (!fC) {
    return -1;
    }
    fC = 0;
    return 0;
}

int VICollBuffer::BeginPrimGroup()
{
    f44[f2C].f0 = 0;
    f44[f2C].f4 = 0;
    return 0;
}

int VICollBuffer::Allocate()
{
    if (dataSize) {
        data = new char[dataSize];
        if (!data)
            return -1;
    }
    return 0;
}
