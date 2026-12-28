// VIFile: files in memory, whole or in pieces. The class is partial.

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

class VIFile {
public:
    struct MemSegm {
        long size;              // 0x00
        long data;              // 0x08
    };
    struct Piece {
        long start;             // 0x00
        MemSegm segment;        // 0x08
    };

    int MemoryRead(void *to, int size);
    int MemoryWrite(const void *from, int size);
    int MemorySegmOpen(int count, MemSegm *segments, int newMode, long newLimit);
    int MemorySegmCalcSegm();

    int handle;                 // 0x00
    int mode;                   // 0x04
    int atEnd;                  // 0x08
    int fC;
    long position;              // 0x10
    long f18;
    long limit;                 // 0x20
    long length;                // 0x28
    char *memory;               // 0x30
    int pieceCount;             // 0x34
    Piece *pieces;              // 0x38
    int piece;                  // 0x3C
    long offset;                // 0x40
};

int VIFile::MemoryRead(void *to, int size)
{
    atEnd = 0;
    int count = length - position < size ? length - position : size;
    if (count > 0)
        memcpy(to, memory + position, count);
    position += count;
    if (count < size) {
        atEnd = 1;
        return -1;
    }
    return 0;
}

int VIFile::MemoryWrite(const void *from, int size)
{
    atEnd = 0;
    int count = limit - position < size ? limit - position : size;
    if (count > 0)
        memcpy(memory + position, from, count);
    position += count;
    length = position < length ? length : position;
    return count == size ? 0 : -1;
}

int VIFile::MemorySegmOpen(int count, MemSegm *segments, int newMode, long newLimit)
{
    mode = newMode;
    if (!(newMode & 7))
        return -1;
    pieceCount = count;
    pieces = new Piece[count];
    if (!pieces)
        return -1;
    limit = 0;
    for (int i = 0; i < count; i++) {
        pieces[i].start = limit;
        pieces[i].segment = segments[i];
        limit += pieces[i].segment.size;
    }
    length = newLimit;
    if (newMode & 8) {
        length = 0;
        position = 0;
    } else if (newMode & 16 && newMode & 6) {
        position = newLimit;
    } else {
        position = 0;
    }
    MemorySegmCalcSegm();
    atEnd = 0;
    return 0;
}

#ifdef NONMATCHING
// 36/44 aligned: retail compares the start once and tests the result twice.
// The piece that holds the position.
int VIFile::MemorySegmCalcSegm()
{
    int low = 0;
    int high = pieceCount - 1;
    int middle;
    while (low <= high) {
        middle = (low + high) >> 1;
        if (position >= pieces[middle].start && position < pieces[middle].start + pieces[middle].segment.size)
            break;
        if (position < pieces[middle].start)
            high = middle - 1;
        else
            low = middle + 1;
    }
    piece = middle;
    offset = position - pieces[middle].start;
    return 0;
}
#endif
