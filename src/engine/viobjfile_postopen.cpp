// VIObjFile: what follows the opening of the file. The classes are partial.

class VIFile {
public:
    enum SeekOrigin { SEEK_BEGIN, SEEK_CURRENT, SEEK_END };

    long Seek(long offset, SeekOrigin origin);
    long Tell();

    int unknown[48];
};

class VIObjFile : public VIFile {
public:
    enum FileMode { READ, WRITE, APPEND };

    int PostOpen();
    int ReadFileHeader(int a);
    int WriteFileHeader(int a);
    int AbortOpen();

    FileMode mode;              // 0x0C0
    int f0C4;
    unsigned int magic;         // 0x0C8: 'OBJF'
    int f0CC;
    int f0D0;
    int f0D4;
    long header;                // 0x0D8
    long directory;             // 0x0E0
    char pad0E8[564 - 232];
    int f234;                   // 0x234
    int f238;                   // 0x238
    int writing;                // 0x23C
    int f240;
    int f244;                   // 0x244
    int f248;                   // 0x248
    int inDirectory;            // 0x24C
};

#ifdef NONMATCHING
// 79/80: "move v0,zero" is two instructions earlier.
int VIObjFile::PostOpen()
{
    if (mode == APPEND) {
        magic = 0x4F424A46;
        header = 32;
        directory = -1;
        f0CC = 0;
        f0D0 = 0;
        f0D4 = 0;
        WriteFileHeader(0);
    } else {
        Seek(0, SEEK_END);
        if (Tell() >= 32) {
            ReadFileHeader(0);
            if (magic == 0x4F424A46) {
                if (mode != WRITE) {
                    if (Tell() != header)
                        Seek(header, SEEK_CURRENT);
                } else {
                    Seek(0, SEEK_END);
                }
            } else {
                AbortOpen();
                return -2;
            }
        } else {
            AbortOpen();
            return -1;
        }
    }
    if (mode == READ) {
        f234 = 0;
        f238 = 1;
    } else {
        f234 = 1;
        f238 = 0;
    }
    f244 = 0;
    inDirectory = 0;
    f248 = 0;
    return 0;
}
#endif
