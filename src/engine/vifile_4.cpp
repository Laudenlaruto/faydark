// srs/VIFile.

class VIFile {
public:
    int BufferClear();
    char unknown0[0x88];
    long f88;
    long f90;
    long f98;
    long fA0;
    int fA8;
    long fB0;
};

int VIFile::BufferClear()
{
    fB0 = 0;
    fA8 = 0;
    f90 = 0;
    f98 = 0;
    fA0 = 0;
    f88 = 0;
    return 0;
}
