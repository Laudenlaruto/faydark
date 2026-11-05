// A loaded texture, as far as the code decompiled so far reads it (the other files still carry partial local copies).
#ifndef TEXTURE_H
#define TEXTURE_H

struct _drawRecord;

struct _texture {
    short width;                    // 0x00
    short height;                   // 0x02
    unsigned short blockSize;       // 0x04: drawAddToList drops textures whose size is not below textureMaxBlockSize
    char pad06[0x14 - 0x06];
    char *data;                     // 0x14
    short flag18;                   // 0x18
    short cacheIndex;               // 0x1A
    int drawFrame;                  // 0x1C: drawFrameNm when the lists below were last reset
    _drawRecord *drawn[8];          // 0x20: the last record added to each of the eight lists for this texture
};

#endif
