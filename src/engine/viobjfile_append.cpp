// VIObjFile::Append: the objects of another file written behind the own ones. The classes are partial.
// The small functions are expanded in retail too.

class VIFile {
public:
    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Close();
    int Flush();

    int unknown[48];
};

class VIObjFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    VIObjFile() { ResetState(); }
    ~VIObjFile() { if (open) Close(); }
    int ResetState()
    {
        depth = -1;
        open = 0;
        f234 = 0;
        f238 = 0;
        writing = 0;
        f240 = 0;
        f244 = 0;
        f248 = 0;
        inDirectory = 0;
        return 0;
    }
    int OpenRead(const char *name)
    {
        if (file.Open(name, 0x21) < 0)
            return -1;
        mode = READ;
        open = 1;
        return PostOpen();
    }
    int Flush()
    {
        if (!open || writing)
            return -1;
        if (inDirectory)
            WriteFileHeader(0);
        return file.Flush();
    }
    int Close()
    {
        if (!open)
            return -1;
        if (writing) {
            while (depth != -1)
                WriteEnd();
        }
        Flush();
        file.Close();
        open = 0;
        f234 = 0;
        f238 = 0;
        writing = 0;
        f240 = 0;
        f244 = 0;
        f248 = 0;
        inDirectory = 0;
        depth = -1;
        return 0;
    }
    int NumObjects() { return numObjects; }
    int PostOpen();
    int WriteEnd();
    int WriteFileHeader(int full);
    int Append(const char *name);
    int Copy(VIObjFile &from, unsigned long &at, unsigned int &size);

    VIFile file;                // 0x000
    FileMode mode;              // 0x0C0
    int f0C4;
    unsigned int magic;         // 0x0C8
    int numObjects;             // 0x0CC
    int fileType;               // 0x0D0
    int f0D4;                   // 0x0D4
    unsigned long header;       // 0x0D8
    unsigned long directory;    // 0x0E0
    int depth;                  // 0x0E8
    char pad0EC[560 - 236];
    int open;                   // 0x230
    int f234;                   // 0x234
    int f238;                   // 0x238
    int writing;                // 0x23C
    int f240;                   // 0x240
    int f244;                   // 0x244
    int f248;                   // 0x248
    int inDirectory;            // 0x24C
};

int VIObjFile::Append(const char *name)
{
    VIObjFile other;
    unsigned long at;
    unsigned int size;

    if (!open || mode == READ)
        return -1;
    if (other.OpenRead(name) < 0)
        return -1;
    for (int i = 0; i < other.NumObjects(); i++) {
        if (Copy(other, at, size) < 0)
            return -1;
    }
    if (other.Close() < 0)
        return -1;
    return 0;
}
