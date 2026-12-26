// srs/VISurface.

class VISurface {
public:
    int Allocate();
    char unknown0[0x134];
    int size;
    char *data;
};

int VISurface::Allocate()
{
    if (size) {
        data = new char[size];
        if (!data)
            return -1;
    }
    return 0;
}
