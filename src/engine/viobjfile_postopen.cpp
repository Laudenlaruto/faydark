// VIObjFile: what follows the opening of the file. The classes are partial.
#include "vifile.h"
#include "viobjfile.h"

#ifdef NONMATCHING
// 79/80: "move v0,zero" is two instructions earlier.
int VIObjFile::PostOpen()
{
    if (mode == APPEND) {
        header.magic = 0x4F424A46;
        header.first = 32;
        header.directory = -1;
        header.numObjects = 0;
        header.fileType = 0;
        header.unknownC = 0;
        WriteFileHeader(0);
    } else {
        file.Seek(0, VIFile::SEEK_END);
        if (file.Tell() >= 32) {
            ReadFileHeader(0);
            if (header.magic == 0x4F424A46) {
                if (mode != WRITE) {
                    if (file.Tell() != header.first)
                        file.Seek(header.first, VIFile::SEEK_BEGIN);
                } else {
                    file.Seek(0, VIFile::SEEK_END);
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
        canWrite = 0;
        canRead = 1;
    } else {
        canWrite = 1;
        canRead = 0;
    }
    writing = 0;
    inDirectory = 0;
    reading = 0;
    return 0;
}
#endif
