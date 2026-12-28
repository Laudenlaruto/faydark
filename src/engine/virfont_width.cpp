// VIRFont: how wide a character is, the slots of its cache, and the size of its data. The class is partial.

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

enum VIPixelStore { VIPIXELS_32 = 2 };

class VISurface {
public:
    int LockPalette(int &size, VIPixelStore &store, unsigned char **data);
    int UnlockPalette();
};

class VIRaster {
public:
    VISurface *Surface(int index);
};

class VIRFont {
public:
    struct Char {
        int offset;             // 0x00
        unsigned short size;    // 0x04
        unsigned short code;    // 0x06
        short slot;             // 0x08: -1 while it is not in the cache
        unsigned char width;    // 0x0A
        unsigned char unknownB;
    };
    struct Slot {
        int unknown0;
        int next;               // 0x04
        int previous;           // 0x08
        short character;        // 0x0C
        short unknownE;
        int unknown10[10];
    };

    int FindChar(unsigned short code);
    int GetWidth(char c);
    int GetWidth(unsigned short c);
    int GetStringWidth(const char *text, int spacing);
    int GetStringWidth(const unsigned short *text, int spacing);
    int ResetCache(VIRaster &raster);
    int CalcDataSize(unsigned char *widths);

    int unknown0[3];
    int surface;                // 0x0C
    int unknown10;
    int height;                 // 0x14
    int unknown18;
    int store;                  // 0x1C
    int paletteStore;           // 0x20
    int charCount;              // 0x24
    int maxChars;               // 0x28
    int slotCount;              // 0x2C
    int maxSlots;               // 0x30
    int paletteSize;            // 0x34
    int firstSlot;              // 0x38
    int lastSlot;               // 0x3C
    Char *chars;                // 0x40
    Slot *slots;                // 0x44
    unsigned char *palette;     // 0x48
    unsigned char *bits;        // 0x4C
    int size;                   // 0x50
};

#ifdef NONMATCHING
// The index of a character of the font (they are in order), or -1: the one in virfont_findchar.cpp again,
// which retail expands here.
int VIRFont::FindChar(unsigned short code)
{
    int low = 0;
    int high = charCount - 1;
    int mid;

    while (low <= high) {
        mid = (low + high) >> 1;
        unsigned short c = chars[mid].code;
        if (c == code)
            break;
        if (code < chars[mid].code)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return low <= high ? mid : -1;
}

// 0x138 of 0x180 bytes: retail has the test of FindChar()'s expanded loop once more before the loop.
int VIRFont::GetWidth(char c)
{
    int index = FindChar(c);
    if (index < 0) {
        unsigned short unknown = '?';
        index = FindChar(unknown);
        if (index < 0)
            return -1;
    }
    return chars[index].width;
}

int VIRFont::GetWidth(unsigned short c)
{
    int index = FindChar(c);
    if (index < 0) {
        unsigned short unknown = '?';
        index = FindChar(unknown);
        if (index < 0)
            return -1;
    }
    return chars[index].width;
}

int VIRFont::GetStringWidth(const char *text, int spacing)
{
    int width = 0;
    while (*text) {
        int index = FindChar((unsigned char)*text);
        if (index < 0) {
            unsigned short unknown = '?';
        index = FindChar(unknown);
            if (index < 0)
                return -1;
        }
        width += chars[index].width + spacing;
        text++;
    }
    return width;
}

int VIRFont::GetStringWidth(const unsigned short *text, int spacing)
{
    int width = 0;
    while (*text) {
        int index = FindChar(*text);
        if (index < 0) {
            unsigned short unknown = '?';
        index = FindChar(unknown);
            if (index < 0)
                return -1;
        }
        width += chars[index].width + spacing;
        text++;
    }
    return width;
}
#endif

int VIRFont::ResetCache(VIRaster &raster)
{
    VISurface *target = raster.Surface(surface);
    int colors;
    unsigned char *data;
    VIPixelStore pixels;
    if (target->LockPalette(colors, pixels, &data) < 0)
        return -1;
    memcpy(data, palette, (paletteSize < colors ? paletteSize : colors) * 4);
    if (target->UnlockPalette() < 0)
        return -1;
    firstSlot = -1;
    lastSlot = -1;
    int i;
    for (i = 0; i < slotCount; i++) {
        slots[i].character = -1;
        if (i != 0) {
            slots[i].previous = i - 1;
        } else {
            firstSlot = i;
            slots[i].previous = -1;
        }
        if (i != slotCount - 1) {
            slots[i].next = i + 1;
        } else {
            lastSlot = i;
            slots[i].next = -1;
        }
    }
    for (i = 0; i < charCount; i++)
        chars[i].slot = -1;
    return 0;
}

// The bytes are the widths of the characters.
int VIRFont::CalcDataSize(unsigned char *widths)
{
    chars = 0;
    slots = (Slot *)(maxChars * sizeof(Char));
    size = (int)slots + maxSlots * sizeof(Slot);
    bits = (unsigned char *)size;
    for (int i = 0; i < maxChars; i++) {
        int bytes;
        switch (store) {
        case 0:
            if (widths[i] & 1)
                bytes = (widths[i] >> 1) + 1;
            else
                bytes = widths[i] >> 1;
            break;
        case 1:
            bytes = widths[i];
            break;
        case 4:
            bytes = widths[i] * 3;
            break;
        case 5:
            bytes = widths[i] * 2;
            break;
        case 2:
        case 3:
        case 6:
            bytes = widths[i] * 4;
            break;
        default:
            return -1;
        }
        size += bytes * height;
    }
    palette = (unsigned char *)size;
    if (paletteSize) {
        if (paletteStore != VIPIXELS_32)
            return -1;
        size += paletteSize * 4;
    }
    return 0;
}
