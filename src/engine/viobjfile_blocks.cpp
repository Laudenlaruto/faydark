// srs/VIObjFile: the forms of its block functions that leave out what the caller does not need. The classes are partial.

class VIFile {
public:
    void Flush();

    char pad[0xC8];
};

class VIObjFile : public VIFile {
public:
    int Flush();
    int WriteFileHeader(int a);
    int WriteBegin(unsigned short type, unsigned short version);
    int WriteBegin(unsigned short type, unsigned short version, unsigned long &position);
    int WriteEnd();
    int WriteEnd(unsigned int &size);
    int ReadBegin(unsigned short &type, unsigned short &version);
    int ReadBegin(unsigned short &type, unsigned short &version, unsigned long &position, unsigned int &size);
    int ReadString(char *text, unsigned short size);
    int ReadStringLength(unsigned short &length);
    int ReadStringBody(char *text, unsigned short length, unsigned short size);

    char padC8[0x230 - 0xC8];
    int open;                   // 0x230
    char pad234[0x23C - 0x234];
    int inBlock;                // 0x23C
    char pad240[0x24C - 0x240];
    int changed;                // 0x24C
};

int VIObjFile::Flush()
{
    if (!open)
        return -1;
    if (!inBlock) {
        if (changed)
            WriteFileHeader(0);
        VIFile::Flush();
        return 0;
    }
    return -1;
}

int VIObjFile::WriteBegin(unsigned short type, unsigned short version)
{
    unsigned long position;
    return WriteBegin(type, version, position) < 0 ? -1 : 0;
}

int VIObjFile::WriteEnd()
{
    unsigned int size;
    return WriteEnd(size);
}

int VIObjFile::ReadBegin(unsigned short &type, unsigned short &version)
{
    unsigned long position;
    unsigned int size;
    return ReadBegin(type, version, position, size);
}

int VIObjFile::ReadString(char *text, unsigned short size)
{
    unsigned short length;
    if (ReadStringLength(length) < 0)
        return -1;
    return ReadStringBody(text, length, size) < 0 ? -1 : 0;
}
