// VIFile: its buffer, and what it asks of the drive until it gets it. The class is partial.

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;          // 0x04
};
struct sceCdRMode;

extern "C" {
int printf(const char *format, ...);
void *memcpy(void *to, const void *from, unsigned int size);
int sceLseek(int file, int offset, int whence);
int sceWrite(int file, const void *data, int size);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdRead(unsigned int sector, unsigned int count, void *buffer, sceCdRMode *mode);
int sceCdGetError(void);
int sceCdDiskReady(int mode);
void FlushCache(int operation);
}
int VICdSearchFile(const char *name, unsigned int *lsn, unsigned int *size);
int VICdStreamRead(unsigned int sector, unsigned int count, void *buffer, int mode);
int VICdStreamSync(int mode);
void VIEEFileDelay(int lines);

class VIFile {
public:
    enum SeekOrigin { SEEK_CURRENT, SEEK_BEGIN, SEEK_END };

    int BufferFlush();
    int BufferedSeek(long offset, SeekOrigin origin);
    void BufferClear();
    int BufferedReadCopy(void *to, int size);
    int CDSearchFile(sceCdlFILE *file, const char *name);
    int CDRead(unsigned int sector, unsigned int count, void *buffer, sceCdRMode *mode);

    static int sIopStream;

    int file;                   // 0x00
    int f4;
    int f8;
    long position;              // 0x10
    long filePosition;          // 0x18
    int unknown20[11];
    unsigned int size;          // 0x4C
    int unknown50[8];
    int reading;                // 0x70
    unsigned int sector;        // 0x74
    unsigned int sectorCount;   // 0x78
    void *readBuffer;           // 0x7C
    sceCdRMode *readMode;       // 0x80
    long bufferPosition;        // 0x88
    long dirtyStart;            // 0x90
    long dirtyEnd;              // 0x98
    long bufferOffset;          // 0xA0
    int unknownA8[2];
    long bufferSize;            // 0xB0
    int fB8;
    char *buffer;               // 0xBC
};

int VIFile::BufferFlush()
{
    if (bufferSize) {
        if (dirtyStart != dirtyEnd) {
            int count = dirtyEnd - dirtyStart;
            long at = bufferPosition + dirtyStart;
            if (at != filePosition) {
                filePosition = sceLseek(file, at, 0);
                if (at != filePosition)
                    return -1;
            }
            int written = sceWrite(file, buffer + (int)dirtyStart, count);
            filePosition += written;
            if (written != count)
                return -1;
            dirtyStart = 0;
            dirtyEnd = 0;
        }
    }
    return 0;
}

int VIFile::BufferedSeek(long offset, SeekOrigin origin)
{
    if (origin == SEEK_BEGIN)
        position = offset;
    else if (origin == SEEK_CURRENT)
        position += offset;
    else if (origin == SEEK_END)
        position = size + offset;
    else
        return -1;
    if (bufferSize) {
        if (position < bufferPosition || position >= bufferPosition + bufferSize) {
            BufferFlush();
            BufferClear();
        } else {
            bufferOffset = position - bufferPosition;
        }
    }
    f8 = 0;
    return 0;
}

int VIFile::BufferedReadCopy(void *to, int count)
{
    int copied = 0;
    if (bufferSize) {
        copied = count < bufferSize - bufferOffset ? count : bufferSize - bufferOffset;
        if (copied) {
            if (sIopStream)
                memcpy(to, (void *)((unsigned int)(buffer + (int)bufferOffset) | 0x20000000), copied);
            else
                memcpy(to, buffer + (int)bufferOffset, copied);
            bufferOffset += copied;
            position += copied;
        }
    }
    return copied;
}

int VIFile::CDSearchFile(sceCdlFILE *result, const char *name)
{
    int found;
    if (!sIopStream) {
        while ((found = sceCdSearchFile(result, name)) == 0 && sceCdGetError() != 0) {
            printf("CDSearchFile: Error %d\n", sceCdGetError());
            while (sceCdDiskReady(0) != 2) {
                printf("CDSearchFile: Waiting for disk ready\n");
                VIEEFileDelay(480);
            }
        }
    } else {
        unsigned int lsn, length;
        if (VICdSearchFile(name, &lsn, &length) < 0)
            return 0;
        found = 1;
        result->lsn = lsn;
        result->size = length;
    }
    return found;
}

int VIFile::CDRead(unsigned int newSector, unsigned int count, void *to, sceCdRMode *mode)
{
    sector = newSector;
    sectorCount = count;
    readBuffer = to;
    readMode = mode;
    reading = 1;
    if (!sIopStream) {
        while (!sceCdRead(newSector, count, to, mode)) {
            printf("CDRead: Error %d\n", sceCdGetError());
            while (sceCdDiskReady(0) != 2) {
                printf("CDRead: Waiting for disk ready\n");
                VIEEFileDelay(480);
            }
        }
    } else {
        FlushCache(0);
        while (VICdStreamRead(newSector, count, to, 2) < 0)
            VICdStreamSync(0);
    }
    return 1;
}
