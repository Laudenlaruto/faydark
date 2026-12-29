// VIFile: closing, and writing in the background. The class is partial.
#include "vifile.h"

extern "C" int printf(const char *format, ...);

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
    mode = 0;
    atEnd = 0;
    position = 0;
    filePosition = 0;
    if (bufferMemory) {
        delete[] bufferMemory;
        bufferMemory = 0;
        buffer = 0;
    }
    limit = 0;
    length = 0;
    memory = 0;
    pieceCount = 0;
    if (pieces) {
        delete[] pieces;
        pieces = 0;
    }
    piece = 0;
    offset = 0;
    reading = 0;
    return 0;
}

#ifdef NONMATCHING
// 49/56: retail does not merge the three early returns.
int VIFile::WriteAsynch(long to, void *data, int size)
{
    if (handle >= 0 || !memory || MemorySeek(to, SEEK_BEGIN) < 0)
        return -1;
    int written;
    if (handle >= 0)
        written = BufferedWrite(data, size) == size ? 0 : -1;
    else if (memory)
        written = MemoryWrite(data, size);
    else if (pieces)
        written = MemorySegmWrite(data, size);
    else
        written = -1;
    return written < 0 ? -1 : 0;
}
#endif
