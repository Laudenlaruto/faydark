// srs/VIRFont.

class VIRFont {
public:
    int Allocate();
    char unknown0[0x50];
    int size;
    char *data;
};

int VIRFont::Allocate()
{
    if (size) {
        data = new char[size];
        if (!data)
            return -1;
    }
    return 0;
}
