// VIObjFile: the object that begins at a place in the file. The classes are partial.

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    int Seek(long at, SeekOrigin origin);

    char pad0[232];
};

class VIObjFile : public VIFile {
public:
    int ReadBegin(unsigned short &type, unsigned short &version, unsigned long &size, unsigned int &count);
    int ReadBegin(unsigned long at, unsigned short &type, unsigned short &version);

    int position;               // 0x0E8
    char padEC[568 - 236];
    int f238;                   // 0x238
    int writing;                // 0x23C
    int f240;                   // 0x240
};

int VIObjFile::ReadBegin(unsigned long at, unsigned short &type, unsigned short &version)
{
    unsigned long size;
    unsigned int count;
    if (f238 && !writing && !f240) {
        position = -1;
        Seek(at, SEEK_BEGIN);
        if (ReadBegin(type, version, size, count) >= 0)
            return 0;
    }
    return -1;
}
