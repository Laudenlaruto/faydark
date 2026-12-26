// VIPrimBuffer: destructor.
class VIPrimBuffer {
public:
    ~VIPrimBuffer();
    void Clear();
};

VIPrimBuffer::~VIPrimBuffer()
{
    Clear();
}
