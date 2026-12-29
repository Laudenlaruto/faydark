// VIObjFile::Append: the objects of another file written behind the own ones. The classes are partial.
// Retail expands the small functions before it, except Close in Open: that one is defined later, which is the order
// of the original file. They are second copies (viobjfile.cpp, viobjfile_open.cpp, viobjfile_blocks.cpp, viobjfile_5.cpp,
// viclear_dtors.cpp have the listed ones).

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

    VIObjFile();
    ~VIObjFile();
    int ResetState();
    int Open(const char *name, FileMode newMode);
    int Close();
    int Flush();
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

VIObjFile::VIObjFile()
{
    ResetState();
}

VIObjFile::~VIObjFile()
{
    if (open)
        Close();
}

int VIObjFile::ResetState()
{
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

int VIObjFile::Open(const char *name, FileMode newMode)
{
    if (open)
        Close();
    int flags;
    if (newMode == READ)
        flags = 0x21;
    else if (newMode == WRITE)
        flags = 0x32;
    else
        flags = 0x2A;
    if (file.Open(name, flags) < 0)
        return -1;
    mode = newMode;
    open = 1;
    return PostOpen();
}

int VIObjFile::Close()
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

int VIObjFile::Flush()
{
    if (!open)
        return -1;
    if (!writing) {
        if (inDirectory)
            WriteFileHeader(0);
        file.Flush();
        return 0;
    }
    return -1;
}

int VIObjFile::Append(const char *name)
{
    VIObjFile other;
    unsigned long at;
    unsigned int size;

    if (!open || mode == READ)
        return -1;
    if (other.Open(name, READ) < 0)
        return -1;
    for (int i = 0; i < other.NumObjects(); i++) {
        if (Copy(other, at, size) < 0)
            return -1;
    }
    if (other.Close() < 0)
        return -1;
    return 0;
}
