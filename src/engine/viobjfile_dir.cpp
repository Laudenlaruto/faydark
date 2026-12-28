// VIObjFile: the start of a directory in an object file. The class is partial.

class VIObjFile {
public:
    int WriteBegin(unsigned short type, unsigned short version, unsigned long &position);
    int WriteDirBegin(unsigned short type, unsigned short version, unsigned long &position);

    char pad0[224];
    unsigned long directory;    // 0x0E0
    char padE8[588 - 232];
    int inDirectory;            // 0x24C
};

int VIObjFile::WriteDirBegin(unsigned short type, unsigned short version, unsigned long &position)
{
    if (WriteBegin(type, version, position) >= 0) {
        inDirectory = 1;
        directory = position;
        return 0;
    }
    return -1;
}
