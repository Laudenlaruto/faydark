// Small accessors of srs/VIObjFile. The classes are partial: only the members these functions touch.

class VIFile {
public:
    int Close();
};

class VIObjFile {
public:
    int NumObjects();
    int FileType();
    int FileType(unsigned int a0);
    int ResetState();
    int AbortOpen();

    char pad0[0xC8];
    int fC8;
    int fCC;
    int fD0;
    char padD4[0xD8 - 0xD4];
    long fD8;
    long fE0;
    int fE8;
    char padEC[0x230 - 0xEC];
    int f230;
    int f234;
    int f238;
    int f23C;
    int f240;
    int f244;
    int f248;
    int f24C;
};

int VIObjFile::NumObjects()
{
    return fCC;
}

int VIObjFile::FileType()
{
    return fD0;
}

int VIObjFile::FileType(unsigned int a0)
{
    fD0 = a0;
    return 0;
}

int VIObjFile::ResetState()
{
    fE8 = -1;
    f234 = 0;
    f238 = 0;
    f23C = 0;
    f240 = 0;
    f244 = 0;
    f248 = 0;
    f24C = 0;
    f230 = 0;
    return 0;
}

int VIObjFile::AbortOpen()
{
    f230 = 0;
    fC8 = 0;
    fCC = 0;
    fD0 = 0;
    fD8 = 0;
    fE0 = -1;
    ((VIFile *)this)->Close();
    return 0;
}
