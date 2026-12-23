// Small accessors of srs/VIObjFile. The classes are partial: only the members these functions touch.

class VIObjFile {
public:
    int NumObjects();
    int FileType();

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
