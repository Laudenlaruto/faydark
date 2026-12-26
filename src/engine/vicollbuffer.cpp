// Small accessors of srs/VICollBuffer. The classes are partial: only the members these functions touch.

class VICollBuffer {
public:
    ~VICollBuffer();
    void Clear();
    int VertexGroup(signed char a0);
    int FloraType(signed char a0);

    char pad0[0x50 - 0x0];
    signed char f50;
    signed char f51;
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
