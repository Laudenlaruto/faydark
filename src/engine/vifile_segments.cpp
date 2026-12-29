// VIFile: a file that lies in the memory in pieces. The class is partial.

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
    int MemorySegmRead(void *to, int size);
    int MemorySegmWrite(const void *from, int size);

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

#ifdef NONMATCHING
// Registers and order: retail takes the place to write to only behind the test of the count.
int VIFile::MemorySegmRead(void *data, int size)
{
    atEnd = 0;
    int count = length - position < size ? length - position : size;
    char *to = (char *)data;
    for (int rest = count; rest > 0;) {
        int part = rest < pieces[piece].segment.size - offset ? rest : pieces[piece].segment.size - offset;
        memcpy(to, (char *)pieces[piece].segment.data + offset, part);
        rest -= part;
        to += part;
        offset += part;
        if (offset >= pieces[piece].segment.size && piece != pieceCount) {
            piece++;
            offset = 0;
        }
    }
    position += count;
    if (count < size) {
        atEnd = 1;
        return -1;
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// As in MemorySegmRead().
int VIFile::MemorySegmWrite(const void *data, int size)
{
    atEnd = 0;
    int count = limit - position < size ? limit - position : size;
    const char *from = (const char *)data;
    for (int rest = count; rest > 0;) {
        int part = rest < pieces[piece].segment.size - offset ? rest : pieces[piece].segment.size - offset;
        memcpy((char *)pieces[piece].segment.data + offset, from, part);
        rest -= part;
        from += part;
        offset += part;
        if (offset >= pieces[piece].segment.size && piece != pieceCount) {
            piece++;
            offset = 0;
        }
    }
    position += count;
    length = position < length ? length : position;
    return count == size ? 0 : -1;
}
#endif
