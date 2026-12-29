// VIFile: its buffer, and what it asks of the drive until it gets it. The class is partial.

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;          // 0x04
};
struct sceCdRMode {
    unsigned char trycount, spindlctrl, datapattern, pad;
};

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
    int BufferedWrite(const void *from, int count);
    int BufferedSeek(long offset, SeekOrigin origin);
    void BufferClear();
    int BufferedRead(void *to, int count);
    int BufferedReadCopy(void *to, int size);
    int CDSync(int mode);
    int CDSearchFile(sceCdlFILE *file, const char *name);
    int CDRead(unsigned int sector, unsigned int count, void *buffer, sceCdRMode *mode);

    static int sIopStream;

    int file;                   // 0x00
    int f4;
    int f8;                     // 0x08: a read went over the end
    long position;              // 0x10
    long filePosition;          // 0x18
    int unknown20[10];
    unsigned int lsn;           // 0x48
    unsigned int size;          // 0x4C
    int unknown50[7];
    sceCdRMode mode;            // 0x6C
    int reading;                // 0x70
    unsigned int sector;        // 0x74
    unsigned int sectorCount;   // 0x78
    void *readBuffer;           // 0x7C
    sceCdRMode *readMode;       // 0x80
    long bufferPosition;        // 0x88
    long dirtyStart;            // 0x90
    long dirtyEnd;              // 0x98
    long bufferOffset;          // 0xA0
    int last;                   // 0xA8: the end of the file is in the buffer
    int unknownAC;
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

#ifdef NONMATCHING
// 158/192: retail has one call of memcpy for both branches at the end.
int VIFile::BufferedWrite(const void *from, int count)
{
    f8 = 0;
    if (count > 2048) {
        BufferFlush();
        BufferClear();
        if (filePosition != position) {
            filePosition = sceLseek(file, position, 0);
            if (filePosition != position)
                return -1;
        }
        int written = sceWrite(file, from, count);
        filePosition += written;
        position += written;
        return written == count ? written : -1;
    }
    if (!bufferSize)
        bufferPosition = position;
    if (bufferOffset >= 0 && bufferOffset + count < 32768) {
        memcpy(buffer + (int)bufferOffset, from, count);
    } else {
        if (bufferSize)
            BufferFlush();
        int kept = bufferSize > 0 ? 0 : bufferSize;
        for (int i = (int)position - kept; i < position; i++)
            buffer[0] = buffer[i];
        bufferOffset = kept;
        dirtyEnd = kept;
        bufferSize = kept;
        dirtyStart = kept;
        bufferPosition = position - kept;
        memcpy(buffer + (int)bufferOffset, from, count);
    }
    long end = bufferOffset + count;
    bufferSize = bufferSize < end ? end : bufferSize;
    dirtyStart = bufferOffset < dirtyStart ? bufferOffset : dirtyStart;
    dirtyEnd = end < dirtyEnd ? dirtyEnd : end;
    position += count;
    bufferOffset = end;
    return count;
}
#endif

// What is in the buffer; then the sector in which the place is, whole sectors 16 at a time, and at last up to 16 into the buffer.
int VIFile::BufferedRead(void *to, int count)
{
    int sector, sectors, copied, done;

    f8 = 0;
    copied = BufferedReadCopy(to, count);
    done = copied;
    count -= copied;
    if (count == 0)
        return copied;
    if (last) {
        f8 = 1;
        return copied;
    }
    if (position % 2048) {
        BufferFlush();
        BufferClear();
        sector = position / 2048;
        bufferPosition = sector * 2048;
        bufferOffset = position - sector * 2048;
        if (CDSync(0))
            return -1;
        if (!CDRead(sector + lsn, 1, buffer, &mode))
            return -1;
        if (CDSync(0))
            return -1;
        long left = size - bufferPosition;
        if (left < 2048) {
            bufferSize = left;
            last = 1;
        } else {
            bufferSize = 2048;
            last = 0;
        }
        copied = BufferedReadCopy((char *)to + done, count);
        done += copied;
        count -= copied;
        if (count == 0)
            return done;
        if (last) {
            f8 = 1;
            return done;
        }
    }
    if (count > 2048) {
        BufferFlush();
        BufferClear();
        long left = size - position;
        sector = position / 2048;
        sectors = (left < count ? left : count) / 2048;
        while (sectors > 0) {
            int run = sectors > 16 ? 16 : sectors;
            sectors -= run;
            if (CDSync(0))
                return -1;
            if (!CDRead(sector + lsn, run, buffer, &mode))
                return -1;
            if (CDSync(0))
                return -1;
            bufferPosition = sector * 2048;
            bufferOffset = position - sector * 2048;
            bufferSize = run * 2048;
            sector += run;
            copied = BufferedReadCopy((char *)to + done, count);
            done += copied;
            count -= copied;
        }
        if (count == 0)
            return done;
    }
    BufferFlush();
    BufferClear();
    if (position != size) {
        long rest = (size - position) / 2048;
        sector = position / 2048;
        sectors = rest > 16 ? 16 : rest < 1 ? 1 : rest;
        bufferPosition = sector * 2048;
        bufferOffset = position - sector * 2048;
        if (CDSync(0))
            return -1;
        if (!CDRead(sector + lsn, sectors, buffer, &mode))
            return -1;
        if (CDSync(0))
            return -1;
        long left = size - position;
        if (left < sectors * 2048) {
            bufferSize = left;
            last = 1;
        } else {
            bufferSize = sectors * 2048;
            last = 0;
        }
        copied = BufferedReadCopy((char *)to + done, count);
        done += copied;
        count -= copied;
        if (count == 0)
            return done;
        if (last) {
            f8 = 1;
            return done;
        }
    } else {
        f8 = 1;
        return done;
    }
    return done;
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
