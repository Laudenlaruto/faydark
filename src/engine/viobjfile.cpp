// Small accessors of srs/VIObjFile. The classes are partial: only the members these functions touch.

class VIObjFile {
public:
    int NumObjects();
    int FileType();
    int FileType(unsigned int a0);
    int ResetState();

    char pad0[0xCC - 0x0];
    int fCC;
    int fD0;
    char padD4[0xE8 - 0xD4];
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
