// VIColorBuffer: destructor.
class VIColorBuffer {
public:
    ~VIColorBuffer();
    void Clear();
    int Allocate();

    char pad0[0x30];
    int dataSize;
    char *data;
};

VIColorBuffer::~VIColorBuffer()
{
    Clear();
}

int VIColorBuffer::Allocate()
{
    if (dataSize) {
        data = new char[dataSize];
        if (!data)
            return -1;
    }
    return 0;
}
