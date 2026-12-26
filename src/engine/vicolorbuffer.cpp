// VIColorBuffer: destructor.
class VIColorBuffer {
public:
    ~VIColorBuffer();
    void Clear();
};

VIColorBuffer::~VIColorBuffer()
{
    Clear();
}
