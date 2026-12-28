// srs/VICollBuffer: emptying it and beginning a strip; adding one to the collision world. The classes are partial.

struct VICollStrip {
    short material;             // 0x00
    short count;                // 0x02
    char pad4[0x1C - 4];
};

class VICollBuffer {
public:
    VICollBuffer();
    int Clear();
    int Begin(int material);

    int f0;
    int users;                  // 0x04
    int type;                   // 0x08
    int fC;
    int f10;
    char pad14[0x2C - 0x14];
    int f2C, f30;
    int strip;                  // 0x34
    int f38, f3C, f40, f44;
    VICollStrip *strips;        // 0x48
    int f4C;
    char f50;
    char f51;
    int f54;
    char *data;                 // 0x58
};

int VICollBuffer::Clear()
{
    if (data)
        delete[] data;
    type = 0;
    fC = 0;
    f10 = 0;
    f50 = 0;
    f51 = -1;
    f2C = 0;
    f30 = 0;
    strip = 0;
    f38 = 0;
    f3C = 0;
    f40 = 0;
    f44 = 0;
    strips = 0;
    f4C = 0;
    f54 = 0;
    data = 0;
    return 0;
}

int VICollBuffer::Begin(int material)
{
    switch (type) {
    case 1:
        strips[strip].material = material;
        strips[strip].count = 0;
        break;
    case 0:
        strips[strip].material = material;
        strips[strip].count = 0;
        break;
    case 3:
        strips[strip].material = material;
        strips[strip].count = 0;
        break;
    default:
        return -1;
    }
    return 0;
}

void *operator new(unsigned int) throw();

template <class T> class VIPool {
public:
    int Add(const T &item);

    char pad[0x18];
};

class VICollide {
public:
    int CreateCollBuffer(int share);

    char pad0[0x210];
    VIPool<VICollBuffer *> buffers;     // 0x210
};

int VICollide::CreateCollBuffer(int share)
{
    VICollBuffer *buffer = new VICollBuffer;
    if (!buffer)
        return -1;
    int it = buffers.Add(buffer);
    if (it < 0)
        return -1;
    if (share)
        buffer->users++;
    return it;
}
