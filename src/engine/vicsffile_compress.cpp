// VICSFFile::Compress: a file cut into chunks of 256 KB that zlib packs one by one. The classes are partial.

extern "C" int compress2(unsigned char *to, unsigned int *toSize, const unsigned char *from, unsigned int size, int level);

extern const int VIEndian;
void VIBufferSwap(int size, unsigned char *data);

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Close();
    int Seek(long at, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);
    int Write(const void *from, int size);

    long unknown[24];
};

struct VICSFHeader {
    unsigned int magic;         // 0x00: CESF
    int numChunks;              // 0x04
    unsigned long packedSize;   // 0x08
    unsigned long size;         // 0x10
    unsigned long offset;       // 0x18: of the table of the chunks
    int largest;                // 0x20: packed chunk

    void Swap()
    {
        VIBufferSwap(4, (unsigned char *)&magic);
        VIBufferSwap(4, (unsigned char *)&numChunks);
        VIBufferSwap(8, (unsigned char *)&packedSize);
        VIBufferSwap(8, (unsigned char *)&size);
        VIBufferSwap(8, (unsigned char *)&offset);
        VIBufferSwap(4, (unsigned char *)&largest);
    }
};

struct VICSFChunk {
    int packedSize;             // 0x00
    int size;                   // 0x04

    void Swap()
    {
        VIBufferSwap(4, (unsigned char *)&packedSize);
        VIBufferSwap(4, (unsigned char *)&size);
    }
};

class VICSFFile {
public:
    int Compress(const char *fromName, const char *toName);
};

int VICSFFile::Compress(const char *fromName, const char *toName)
{
    VIFile from;
    VIFile to;
    VICSFHeader header;
    unsigned int packed;
    int i;

    if (from.Open(fromName, 0x21) < 0)
        return -1;
    if (from.Seek(0, VIFile::SEEK_END) < 0)
        return -1;
    unsigned int size = from.Tell();
    unsigned char *data = new unsigned char[size];
    if (!data)
        return -1;
    if (from.Seek(0, VIFile::SEEK_BEGIN) < 0)
        return -1;
    if (from.Read(data, size) < 0)
        return -1;
    if (from.Close() < 0)
        return -1;
    header.numChunks = size / 0x40000;
    if (size % 0x40000)
        header.numChunks++;
    VICSFChunk *chunks = new VICSFChunk[header.numChunks];
    if (!chunks)
        return -1;
    unsigned char **buffers = new unsigned char *[header.numChunks];
    if (!buffers)
        return -1;
    long left = size;
    header.packedSize = 0;
    header.size = left;
    header.largest = 0;
    unsigned char *next = data;
    for (i = 0; i < header.numChunks; i++) {
        int count = left > 0x40000 ? 0x40000 : left;
        left -= count;
        packed = count + (count >> 1);
        buffers[i] = new unsigned char[packed];
        if (!buffers[i])
            return -1;
        if (compress2(buffers[i], &packed, next, count, 9) != 0)
            return -1;
        next += count;
        chunks[i].size = count;
        chunks[i].packedSize = packed;
        header.packedSize += packed;
        header.largest = header.largest < (int)packed ? packed : header.largest;
    }
    if (data)
        delete[] data;
    if (from.Close() < 0)
        return -1;
    header.magic = 0x46534543;
    header.offset = sizeof(VICSFHeader);
    if (to.Open(toName, 0x2A) < 0)
        return -1;
    if (VIEndian != 1)
        header.Swap();
    if (to.Write(&header, sizeof(VICSFHeader)) < 0)
        return -1;
    if (VIEndian != 1)
        header.Swap();
    for (i = 0; i < header.numChunks; i++) {
        if (VIEndian != 1)
            chunks[i].Swap();
        if (to.Write(&chunks[i], sizeof(VICSFChunk)) < 0)
            return -1;
        if (to.Write(buffers[i], chunks[i].packedSize) < 0)
            return -1;
        if (VIEndian != 1)
            chunks[i].Swap();
    }
    for (i = 0; i < header.numChunks; i++) {
        if (buffers[i])
            delete[] buffers[i];
    }
    if (chunks)
        delete[] chunks;
    if (buffers)
        delete[] buffers;
    if (to.Close() < 0)
        return -1;
    return 0;
}
