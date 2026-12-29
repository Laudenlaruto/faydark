// VICSFFile: taking a packed file apart in the memory, and the objects in it. The classes are partial.

extern "C" int uncompress(void *to, unsigned int *size, const void *from, unsigned int packedSize);
void VIBufferSwap(int size, unsigned char *data);
extern const int VIEndian;
void *operator new(unsigned int size) throw();

class VIScene;
class VIObjFile;

class VIESFParse {
public:
    int Parse(VIObjFile &file, VIScene &scene);
};

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };
    struct MemSegm {
        long size;              // 0x00
        char *data;             // 0x08
    };

    int Seek(long at, SeekOrigin origin);
    int Read(void *to, int size);
};

class VIObjFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    VIObjFile();
    ~VIObjFile();
    int Open(int count, VIFile::MemSegm *segments, long size, FileMode mode);

    long unknown[74];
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
    int Parse(VIFile &file, VIESFParse &parse, VIScene &scene);
    int Decompress(VIFile &file, int &count, VIFile::MemSegm **segments);
    void Progress()
    {
        if (callback)
            callback(context);
    }

    void (*callback)(void *);   // 0x00
    void *context;              // 0x04
};

int VICSFFile::Parse(VIFile &file, VIESFParse &parse, VIScene &scene)
{
    int count;
    VIFile::MemSegm *segments = 0;
    VIObjFile object;
    if (Decompress(file, count, &segments) < 0)
        return -1;
    Progress();
    long size = 0;
    int i;
    for (i = 0; i < count; i++)
        size += segments[i].size;
    if (object.Open(count, segments, size, VIObjFile::READ) < 0)
        return -1;
    if (parse.Parse(object, scene) < 0)
        return -1;
    for (i = 0; i < count; i++)
        delete segments[i].data;
    if (segments)
        delete[] segments;
    segments = 0;
    return 0;
}

int VICSFFile::Decompress(VIFile &file, int &count, VIFile::MemSegm **segments)
{
    VICSFHeader header;
    if (file.Read(&header, sizeof(header)) < 0)
        return -1;
    if (VIEndian != 1)
        header.Swap();
    if (header.magic != 0x46534543)
        return -1;
    Progress();
    count = header.numChunks;
    *segments = new VIFile::MemSegm[count];
    if (!*segments)
        return -1;
    char *packed = new char[header.largest];
    if (!packed)
        return -1;
    if (file.Seek(header.offset, VIFile::SEEK_BEGIN) < 0)
        return -1;
    for (int i = 0; i < count; i++) {
        VICSFChunk chunk;
        if (file.Read(&chunk, sizeof(chunk)) < 0)
            return -1;
        if (VIEndian != 1)
            chunk.Swap();
        if (file.Read(packed, chunk.packedSize) < 0)
            return -1;
        Progress();
        (*segments)[i].size = chunk.size;
        (*segments)[i].data = new char[(*segments)[i].size];
        if (!(*segments)[i].data)
            return -1;
        unsigned int size = chunk.size;
        if (uncompress((*segments)[i].data, &size, packed, chunk.packedSize) != 0)
            return -1;
        if (size != chunk.size)
            return -1;
        Progress();
    }
    if (packed)
        delete[] packed;
    return 0;
}
