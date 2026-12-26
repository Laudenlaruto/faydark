// Constructors of the block allocator and the surface class. The classes are
// partial: only what the constructors touch is declared.

class BlockAllocator {
public:
    BlockAllocator(unsigned int size, unsigned int count);
    void realloc();

    int f0;
    unsigned int count;
    unsigned int size;
    int fC;
};

BlockAllocator::BlockAllocator(unsigned int a, unsigned int b)
{
    f0 = 0;
    count = b;
    size = a;
    fC = 0;
    realloc();
}

struct VISurfaceLevel {
    char pad0[0x10];
    int data;                                   // 0x10
    char pad14[4];
};

class VISurface {
public:
    VISurface();

    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    char pad28[0x38 - 0x28];
    int f38;
    char pad3C[4];
    int f40;
    VISurfaceLevel levels[10];                  // 0x44
    int f134;
    int f138;
};

VISurface::VISurface()
{
    f4 = 0;
    f0 = 0;
    f8 = 0;
    fC = 0;
    f14 = -1;
    f18 = -1;
    f24 = 0;
    f40 = 0;
    f134 = 0;
    f138 = 0;
    f38 = 0;
    f10 = 2;
    f1C = -1;
    f20 = 1;
    for (int i = 9; i >= 0; i--)
        levels[i].data = 0;
}
