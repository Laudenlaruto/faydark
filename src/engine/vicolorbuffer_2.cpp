// srs/VIColorBuffer.

class VIColorBuffer {
public:
    VIColorBuffer();
    int Clear();
    int f0;
    int f4;
    char unknown8[0x34 - 8];
    int f34;
};

VIColorBuffer::VIColorBuffer()
{
    f4 = 0;
    f0 = 0;
    f34 = 0;
    Clear();
}
