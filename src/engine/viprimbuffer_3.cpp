// srs/VIPrimBuffer.

class VIPrimBuffer {
public:
    int Allocate();
    char unknown0[0x64];
    int size;
    char *data;
};

int VIPrimBuffer::Allocate()
{
    if (size) {
        data = new char[size];
        if (!data)
            return -1;
    }
    return 0;
}
