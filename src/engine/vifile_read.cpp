// VIFile::BufferedRead: from the buffer as far as it goes, then sector by sector from the drive. The class is partial.

struct sceCdlFILE {
    unsigned int lsn;           // 0x00
    unsigned int size;          // 0x04
};

struct sceCdRMode {
    unsigned char retry, speed, format, padding;
};

extern "C" {
int sceLseek(int file, int offset, int whence);
int sceWrite(int file, const void *data, int size);
}

class VIFile {
public:
    int BufferedRead(void *to, int count);
    int BufferedReadCopy(void *to, int size);
    void BufferClear();
    int CDSync(int mode);
    int CDRead(unsigned int sector, unsigned int count, void *buffer, sceCdRMode *mode);

    // expanded in retail
    int BufferFlush()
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

    int file;                   // 0x00
    int f4;
    int atEnd;                  // 0x08
    long position;              // 0x10
    long filePosition;          // 0x18
    int unknown20[10];
    sceCdlFILE disc;            // 0x48
    int unknown50[7];
    sceCdRMode discMode;        // 0x6C
    int unknown70[6];
    long bufferPosition;        // 0x88
    long dirtyStart;            // 0x90
    long dirtyEnd;              // 0x98
    long bufferOffset;          // 0xA0
    int bufferLast;             // 0xA8: the buffer holds the end of the file
    long bufferSize;            // 0xB0
    int fB8;
    char *buffer;               // 0xBC
};

#ifdef NONMATCHING
// 335/338: at the very end retail reads bufferLast into v0 and copies the result again.
int VIFile::BufferedRead(void *to, int count)
{
    int sector, sectors, copied, done;

    atEnd = 0;
    copied = BufferedReadCopy(to, count);
    done = copied;
    count -= copied;
    if (count == 0)
        return copied;
    if (bufferLast) {
        atEnd = 1;
        return copied;
    }
    if (position % 2048) {
        BufferFlush();
        BufferClear();
        sector = position / 2048;
        bufferPosition = sector * 2048;
        bufferOffset = position - sector * 2048;
        if (CDSync(0))
            goto error;
        if (!CDRead(sector + disc.lsn, 1, buffer, &discMode))
            goto error;
        if (CDSync(0))
            goto error;
        long left = disc.size - bufferPosition;
        if (left < 2048) {
            bufferSize = left;
            bufferLast = 1;
        } else {
            bufferSize = 2048;
            bufferLast = 0;
        }
        copied = BufferedReadCopy((char *)to + done, count);
        done += copied;
        count -= copied;
        if (count == 0)
            return done;
        if (bufferLast) {
            atEnd = 1;
            return done;
        }
    }
    if (count > 2048) {
        BufferFlush();
        BufferClear();
        long left = disc.size - position;
        sector = position / 2048;
        sectors = (left < count ? left : count) / 2048;
        while (sectors > 0) {
            int run = sectors > 16 ? 16 : sectors;
            sectors -= run;
            if (CDSync(0))
                goto error;
            if (!CDRead(sector + disc.lsn, run, buffer, &discMode))
                goto error;
            if (CDSync(0))
                goto error;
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
    if (position != disc.size) {
        long rest = (disc.size - position) / 2048;
        sector = position / 2048;
        sectors = rest > 16 ? 16 : rest < 1 ? 1 : rest;
        bufferPosition = sector * 2048;
        bufferOffset = position - sector * 2048;
        if (CDSync(0))
            goto error;
        if (!CDRead(sector + disc.lsn, sectors, buffer, &discMode))
            goto error;
        if (CDSync(0))
            goto error;
        long left = disc.size - position;
        if (left < sectors * 2048) {
            bufferSize = left;
            bufferLast = 1;
        } else {
            bufferSize = sectors * 2048;
            bufferLast = 0;
        }
        copied = BufferedReadCopy((char *)to + done, count);
        done += copied;
        if (count == copied)
            return done;
        if (!bufferLast)
            return done;
    }
    atEnd = 1;
    return done;

error:
    return -1;
}
#endif
