// Small accessors of srs/VIObjFile. The classes are partial: only the members these functions touch.

class VIObjFile {
public:
    int NumObjects();
    int FileType();
    int FileType(unsigned int a0);

    char pad0[0xCC - 0x0];
    int fCC;
    int fD0;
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
