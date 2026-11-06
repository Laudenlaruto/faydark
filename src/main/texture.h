// A loaded texture, as far as the code decompiled so far reads it (the other files still carry partial local copies).
#ifndef TEXTURE_H
#define TEXTURE_H

struct _drawRecord;

struct _texture {
    short width;                    // 0x00
    short height;                   // 0x02
    unsigned short blockSize;       // 0x04: drawAddToList drops textures whose size is not below textureMaxBlockSize
    short size6;                    // 0x06: size of the texture data in 128-byte units (textureInitTexture)
    short flags;                    // 0x08: 1 = one block, 0x100 = a table of blocks
    short f0A;                      // 0x0A
    char pad0C[4];
    int tableAt;                    // 0x10: an offset from the texture until textureInitTexture, then the address of the table
    char *data;                     // 0x14
    short flag18;                   // 0x18
    short cacheIndex;               // 0x1A
    int drawFrame;                  // 0x1C: drawFrameNm when the lists below were last reset
    _drawRecord *drawn[8];          // 0x20: the last record added to each of the eight lists for this texture
};

// Where a texture page of the level lives in the level's .tex file (8 bytes).
struct TexPageInfo {
    int offset;                     // 0x00: in the file
    int size;                       // 0x04
};

// The world, as far as the texture code reads it.
struct _worldHeader {
    char pad000[0x58];
    int firstPage;                  // 0x58: the number of the first texture page
    char pad05C[0x64 - 0x5C];
    TexPageInfo *pages;             // 0x64: one entry per page from firstPage on
    char pad068[0x70 - 0x68];
    int megatiled;                  // 0x70: non-zero for a world built from megatiles (random levels)
};

struct AlwaysLoadedPage {
    int page;                       // 0x00: texture page number
    char *data;                     // 0x04: where it was loaded
};

// One 4 KB page of the decompression buffer: the texture living in it and the next page of that texture (8 bytes).
struct UncompEntry {
    _texture *owner;                // 0x00
    UncompEntry *next;              // 0x04
};

// One slot of the ring of textures held in the cache (12 bytes).
struct TexCacheEntry {
    _texture *tex;                  // 0x00
    short f04;                      // 0x04
    short f06;                      // 0x06
    unsigned short refs;            // 0x08
    char pad0A[2];
};

#endif
