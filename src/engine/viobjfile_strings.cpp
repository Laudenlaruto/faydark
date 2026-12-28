// VIObjFile: its header, objects in memory, strings, and the end of an object. The classes are partial.

extern "C" unsigned int strlen(const char *s);

extern int VIEndian[];
void VIBufferSwap(int size, unsigned char *data);

class VIFile {
public:
    enum SeekOrigin { SEEK_BEGIN, SEEK_SET_1 };

    int Open(const void *data, long size, int mode, long limit);
    int Read(void *data, int size);
    int Write(const void *data, int size);
    long Tell();
    int Seek(long to, SeekOrigin origin);

    char padFile[192];
};

struct VIObjChunk {
    unsigned short type;        // 0x00
    unsigned short version;
    int size;                   // 0x04
    int objects;                // 0x08
    long position;              // 0x10
    int remaining;              // 0x18
    int total;                  // 0x1C
};

struct VIObjHeader {
    unsigned int magic;         // 0x00
    int version;                // 0x04
    int f8;
    int fC;
    long first;                 // 0x10
    long directory;             // 0x18: -1 for none
};

class VIObjFile : public VIFile {
public:
    int WriteFileHeader(int restore);
    int ReadFileHeader(int restore);
    int ReadEnd();
    int OpenObject(const void *data, unsigned int size);
    int Close();
    int WriteString(const char *text);
    int ReadDirBegin(unsigned short &type, unsigned short &version);
    int ReadBegin(unsigned short &type, unsigned short &version, unsigned long &position, unsigned int &size);
    int ReadStringLength(unsigned short &length);
    int ReadStringBody(char *text, unsigned short length);
    int ReadStringBody(char *text, unsigned short length, unsigned short space);

    int mode;                   // 0x0C0
    int f0C4;
    VIObjHeader header;         // 0x0C8
    int current;                // 0x0E8
    int f0EC;
    VIObjChunk chunk[10];       // 0x0F0
    int open;                   // 0x230
    int f234;
    int canRead;                // 0x238
    int f23C;
    int inObject;               // 0x240
    int writing;                // 0x244
    int reading;                // 0x248
    int inDirectory;            // 0x24C
};

static void SwapHeader(VIObjHeader &header, int endian)
{
    if (endian != 1) {
        VIBufferSwap(4, (unsigned char *)&header.magic);
        VIBufferSwap(4, (unsigned char *)&header.version);
        VIBufferSwap(4, (unsigned char *)&header.f8);
        VIBufferSwap(8, (unsigned char *)&header.first);
        VIBufferSwap(8, (unsigned char *)&header.directory);
    }
}

#ifdef NONMATCHING
// 74/77: retail sets the header's address again when it does not swap.
int VIObjFile::WriteFileHeader(int restore)
{
    long position = Tell();
    if (position)
        Seek(0, SEEK_SET_1);
    int endian = VIEndian[0];
    SwapHeader(header, endian);
    Write(&header, sizeof(header));
    SwapHeader(header, endian);
    if (restore)
        Seek(position, SEEK_SET_1);
    return 0;
}
#endif

int VIObjFile::ReadFileHeader(int restore)
{
    long position = Tell();
    if (position)
        Seek(0, SEEK_SET_1);
    Read(&header, sizeof(header));
    SwapHeader(header, VIEndian[0]);
    if (restore)
        Seek(position, SEEK_SET_1);
    return 0;
}

// Skips what is left of the object.
int VIObjFile::ReadEnd()
{
    if (inObject) {
        if (chunk[current].remaining > 0) {
            Seek(chunk[current].remaining, SEEK_BEGIN);
            chunk[current].remaining = 0;
        }
        current--;
        if (current < 0) {
            inObject = 0;
        } else {
            chunk[current].remaining -= chunk[current + 1].size;
            chunk[current].remaining -= 12;
        }
        reading = 0;
        return 0;
    }
    return -1;
}

int VIObjFile::OpenObject(const void *data, unsigned int size)
{
    if (open)
        Close();
    if (VIFile::Open(data, size, 33, size) < 0)
        return -1;
    open = 1;
    mode = 0;
    header.version = 1;
    header.f8 = 0;
    header.fC = 0;
    f234 = 0;
    reading = 0;
    writing = 0;
    header.magic = 0x4F424A46;
    header.first = 32;
    header.directory = -1;
    canRead = 1;
    inDirectory = 0;
    return 0;
}

int VIObjFile::WriteString(const char *text)
{
    if (writing) {
        unsigned short length = strlen(text);
        if (VIEndian[0] != 1)
            VIBufferSwap(2, (unsigned char *)&length);
        VIFile::Write(&length, 2);
        chunk[current].size += 2;
        VIFile::Write(text, length);
        chunk[current].size += length;
        return 0;
    }
    return -1;
}

int VIObjFile::ReadDirBegin(unsigned short &type, unsigned short &version)
{
    if (canRead && !f23C && !inObject && header.directory != -1) {
        unsigned long position;
        unsigned int size;
        current = -1;
        Seek(header.directory, SEEK_SET_1);
        int result = ReadBegin(type, version, position, size) < 0 ? -1 : 0;
        if (result >= 0)
            return 0;
    }
    return -1;
}

int VIObjFile::ReadStringLength(unsigned short &length)
{
    int result;
    if (reading && chunk[current].remaining >= 2) {
        VIFile::Read(&length, 2);
        if (VIEndian[0] != 1)
            VIBufferSwap(2, (unsigned char *)&length);
        chunk[current].remaining -= 2;
        result = 0;
    } else {
        result = -1;
    }
    return result;
}

int VIObjFile::ReadStringBody(char *text, unsigned short length)
{
    if (reading && chunk[current].remaining >= length) {
        VIFile::Read(text, length);
        text[length] = 0;
        chunk[current].remaining -= length;
        return 0;
    }
    return -1;
}

int VIObjFile::ReadStringBody(char *text, unsigned short length, unsigned short space)
{
    if (reading && chunk[current].remaining >= length) {
        if (length > space - 1) {
            VIFile::Read(text, space - 1);
            Seek(length - space + 1, SEEK_BEGIN);
            text[space - 1] = 0;
        } else {
            VIFile::Read(text, length);
            text[length] = 0;
        }
        chunk[current].remaining -= length;
        return 0;
    }
    return -1;
}
