// srs/VIWndEula.

class VIWndEula {
public:
    int Init();
    char unknown0[0x60C];
    int f60C;
    int f610;
};

int VIWndEula::Init()
{
    f610 = 0;
    f60C = 1;
    char *buffer = new char[0x10000];
    if (!buffer)
        return -1;
    delete[] buffer;
    return 0;
}
