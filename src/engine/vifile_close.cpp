// VIFile: closing, and writing in the background. The class is partial.

extern "C" int printf(const char *format, ...);

class VIFile {
public:
    enum SeekOrigin { SEEK_START, SEEK_UNKNOWN, SEEK_END };

    int Close();
    int WriteAsynch(long to, void *data, int size);
    int BufferFlush();
    int IsAsynchComplete();
    long MemorySeek(long to, SeekOrigin origin);
    int BufferedWrite(const void *data, int size);
    int MemoryWrite(const void *data, int size);
    int MemorySegmWrite(const void *data, int size);

    int handle;                 // 0x00
    int f4;
    int f8;
    int fC;
    long f10;
    long f18;
    long f20;
    long f28;
    char *memory;               // 0x30
    int f34;
    char *segments;             // 0x38
    int f3C;
    long f40;
    char pad48[112 - 72];
    int f70;
    char pad74[184 - 116];
    char *buffer;               // 0xB8
    int fBC;
};

int VIFile::Close()
{
    if (handle >= 0) {
        BufferFlush();
        printf("VIEEFile: Close\n");
        if (handle & 0x40) {
            while (!IsAsynchComplete())
                ;
        }
        handle = -1;
    }
    f4 = 0;
    f8 = 0;
    f10 = 0;
    f18 = 0;
    if (buffer) {
        delete[] buffer;
        buffer = 0;
        fBC = 0;
    }
    f20 = 0;
    f28 = 0;
    memory = 0;
    f34 = 0;
    if (segments) {
        delete[] segments;
        segments = 0;
    }
    f3C = 0;
    f40 = 0;
    f70 = 0;
    return 0;
}

#ifdef NONMATCHING
// 49/56: retail does not merge the three early returns.
int VIFile::WriteAsynch(long to, void *data, int size)
{
    if (handle >= 0 || !memory || MemorySeek(to, SEEK_UNKNOWN) < 0)
        return -1;
    int written;
    if (handle >= 0)
        written = BufferedWrite(data, size) == size ? 0 : -1;
    else if (memory)
        written = MemoryWrite(data, size);
    else if (segments)
        written = MemorySegmWrite(data, size);
    else
        written = -1;
    return written < 0 ? -1 : 0;
}
#endif
