// VIRFont: the texture with the characters that are in use: making it, its slots, and bringing the characters of a text in. The classes are partial.
#include "vimath.h"

extern "C" void *memcpy(void *to, const void *from, unsigned int size);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

enum VIPixelStore { VIPIXELSTORE_0 };
enum VIBitDepth {};
enum VIMaterialWrapMode { VIWRAPMODE_3 = 3 };
enum VIAlphaBlendMode { VIALPHABLEND_NONE, VIALPHABLEND_3 = 3 };

class VIDictionary;
class VIRaster;

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa = 255) { r = ar; g = ag; b = ab; a = aa; }
};

class VISurface {
public:
    int Init(VIRaster &raster, int width, int height, VIBitDepth depth, int levels);
    int LockMipLevel(int level, int &pitch, VIPixelStore &store, unsigned char **pixels);
    int UnlockMipLevel(int level);

    int unknown0[2];
    int width;                  // 0x08
    int height;                 // 0x0C
    int store;                  // 0x10
    int unknown14[5];
    int palettized;             // 0x28
    int unknown2C[2];
    int paletteStore;           // 0x34
};

class VIMaterial {
public:
    int Init(int layers);
    int SetLayerTexture(int layer, int surface, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerWrapMode(int layer, VIMaterialWrapMode mode);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    int SetLayerColor(int layer, const VIColor32 &color);
    int SetDither(int on);
};

class VIRaster {
public:
    int CreateSurface(int permanent);
    int ShareSurface(int index);
    VISurface *Surface(int index);
    int CreateMaterial(int permanent);
    int ShareMaterial(int index);
    VIMaterial *Material(int index);
};

class VIRFont {
public:
    struct Char {
        int offset;             // 0x00
        unsigned short size;    // 0x04: of a row
        unsigned short code;    // 0x06
        unsigned short slot;    // 0x08: 0xFFFF while it is not in the texture
        unsigned char width;    // 0x0A
        unsigned char unknownB;
    };
    struct Slot {
        int offset;             // 0x00
        int next;               // 0x04
        int previous;           // 0x08
        unsigned short character;   // 0x0C
        unsigned short unknownE;
        VIVect2I at;            // 0x10
        VIVect2 corners[4];     // 0x18
    };

    int CreateResources(VIRaster &raster, VIDictionary &dictionary, int count, int newHeight, VIBitDepth depth, int opaque);
    int InitSlots(VIRaster &raster);
    int FindChar(unsigned short code);
    int Cache(VIRaster &raster, const char *text, int limit, int *out);
    int Cache(VIRaster &raster, const unsigned short *text, int limit, int *out);

    int unknown0[3];
    int surface;                // 0x0C
    int material;               // 0x10
    int height;                 // 0x14
    int maxWidth;               // 0x18
    int store;                  // 0x1C
    int paletteStore;           // 0x20
    int charCount;              // 0x24
    int maxChars;               // 0x28
    int slotCount;              // 0x2C
    int maxSlots;               // 0x30
    int paletteSize;            // 0x34
    int firstSlot;              // 0x38: the one that was not used for the longest time
    int lastSlot;               // 0x3C
    Char *chars;                // 0x40
    Slot *slots;                // 0x44
    unsigned char *palette;     // 0x48
    unsigned char *bits;        // 0x4C
    int size;                   // 0x50
    unsigned char *data;        // 0x54
};

int VIRFont::CreateResources(VIRaster &raster, VIDictionary &dictionary, int count, int newHeight, VIBitDepth depth, int opaque)
{
    surface = raster.CreateSurface(0);
    if (surface < 0)
        return -1;
    if (raster.ShareSurface(surface) < 0)
        return -1;
    maxSlots = 256 / MAX(maxWidth, newHeight) * (256 / newHeight);
    if (maxSlots <= 0)
        return -1;
    VISurface *target = raster.Surface(surface);
    if (target->Init(raster, 256, 256, depth, 1) < 0)
        return -1;
    int bits = target->store;
    int palettized = target->palettized;
    store = bits;
    if (palettized) {
        paletteStore = target->paletteStore;
        if (store == 0)
            paletteSize = 16;
        else if (store == 1)
            paletteSize = 256;
        else
            return -1;
    } else {
        paletteSize = 0;
    }
    material = raster.CreateMaterial(0);
    if (material < 0)
        return -1;
    if (raster.ShareMaterial(material) < 0)
        return -1;
    VIMaterial *mat = raster.Material(material);
    mat->Init(1);
    mat->SetLayerTexture(0, surface, raster, dictionary);
    mat->SetLayerWrapMode(0, VIWRAPMODE_3);
    if (!opaque)
        mat->SetLayerBlendMode(0, VIALPHABLEND_3);
    else
        mat->SetLayerBlendMode(0, VIALPHABLEND_NONE);
    mat->SetLayerColor(0, VIColor32(255, 255, 255));
    mat->SetDither(0);
    return 0;
}

// The slots are squares as big as the biggest character, in a chain.
int VIRFont::InitSlots(VIRaster &raster)
{
    VISurface *target = raster.Surface(surface);
    int width = target->width;
    int bottom = target->height;
    unsigned char *pixels;
    int pitch;
    VIPixelStore pixelStore;
    if (target->LockMipLevel(0, pitch, pixelStore, &pixels) < 0)
        return -1;
    int side = MAX(maxWidth, height);
    if (pixelStore == 0)
        side += side & 1;
    int bytes;
    switch (pixelStore) {
    case 0:
        bytes = side >> 1;
        break;
    case 1:
        bytes = side;
        break;
    case 4:
        bytes = side * 3;
        break;
    case 5:
        bytes = side * 2;
        break;
    case 2:
        bytes = side * 4;
        break;
    case 3:
        bytes = side * 4;
        break;
    case 6:
        bytes = side * 4;
        break;
    default:
        return -1;
    }
    slotCount = width / side * (bottom / side);
    int index = 0;
    for (int y = 0; y + side <= bottom; y += side) {
        int offset = y * pitch;
        for (int x = 0; x + side <= width; x += side) {
            Slot &slot = slots[index];
            slot.character = 0xFFFF;
            slot.at.Set(x, y);
            slot.offset = offset;
            if (index) {
                slots[index].previous = index - 1;
            } else {
                firstSlot = 0;
                slots[index].previous = -1;
            }
            if (index != slotCount - 1) {
                slots[index].next = index + 1;
            } else {
                lastSlot = index;
                slots[index].next = -1;
            }
            index++;
            offset += bytes;
        }
    }
    return target->UnlockMipLevel(0) < 0 ? -1 : 0;
}

int VIRFont::Cache(VIRaster &raster, const char *text, int limit, int *out)
{
    int count;
    int locked = 0;
    VISurface *target = raster.Surface(surface);
    float inverseWidth = 1.0f / (float)target->width;
    float inverseHeight = 1.0f / (float)target->height;
    int pitch;
    VIPixelStore pixelStore;
    unsigned char *pixels;
    for (count = 0; *text && count < limit; text++) {
        int index = FindChar((unsigned char)*text);
        if (index < 0) {
            index = FindChar('?');
            if (index < 0)
                return -1;
        }
        int slot = chars[index].slot;
        if (slot == 0xFFFF) {
            slot = firstSlot;
            if (slots[slot].character != 0xFFFF)
                chars[slots[slot].character].slot = 0xFFFF;
            chars[index].slot = slot;
            slots[slot].character = index;
            float left = (float)slots[slot].at.x * inverseWidth;
            float top = (float)slots[slot].at.y * inverseHeight;
            float bottom = (float)(slots[slot].at.y + height) * inverseHeight;
            slots[slot].corners[0].Set(left, top);
            slots[slot].corners[1].Set((float)(slots[slot].at.x + chars[index].width) * inverseWidth, top);
            slots[slot].corners[2].Set((float)(slots[slot].at.x + chars[index].width) * inverseWidth, bottom);
            slots[slot].corners[3].Set(left, bottom);
            if (!locked) {
                if (target->LockMipLevel(0, pitch, pixelStore, &pixels) < 0)
                    return -1;
                locked = 1;
            }
            unsigned char *from = data + chars[index].offset;
            unsigned char *to = pixels + slots[slot].offset;
            int size = chars[index].size;
            for (int row = 0; row < height; row++) {
                memcpy(to, from, size);
                from += size;
                to += pitch;
            }
        }
        if (slots[slot].previous != -1)
            slots[slots[slot].previous].next = slots[slot].next;
        else
            firstSlot = slots[slot].next;
        if (slots[slot].next != -1)
            slots[slots[slot].next].previous = slots[slot].previous;
        else
            lastSlot = slots[slot].previous;
        slots[lastSlot].next = slot;
        slots[slot].next = -1;
        slots[slot].previous = lastSlot;
        lastSlot = slot;
        out[count++] = index;
    }
    if (slotCount < count)
        return -1;
    if (locked && target->UnlockMipLevel(0) < 0)
        return -1;
    return count;
}

int VIRFont::Cache(VIRaster &raster, const unsigned short *text, int limit, int *out)
{
    int count;
    int locked = 0;
    VISurface *target = raster.Surface(surface);
    float inverseWidth = 1.0f / (float)target->width;
    float inverseHeight = 1.0f / (float)target->height;
    int pitch;
    VIPixelStore pixelStore;
    unsigned char *pixels;
    for (count = 0; *text && count < limit; text++) {
        int index = FindChar(*text);
        if (index < 0) {
            index = FindChar('?');
            if (index < 0)
                return -1;
        }
        int slot = chars[index].slot;
        if (slot == 0xFFFF) {
            slot = firstSlot;
            if (slots[slot].character != 0xFFFF)
                chars[slots[slot].character].slot = 0xFFFF;
            chars[index].slot = slot;
            slots[slot].character = index;
            float left = (float)slots[slot].at.x * inverseWidth;
            float top = (float)slots[slot].at.y * inverseHeight;
            float bottom = (float)(slots[slot].at.y + height) * inverseHeight;
            slots[slot].corners[0].Set(left, top);
            slots[slot].corners[1].Set((float)(slots[slot].at.x + chars[index].width) * inverseWidth, top);
            slots[slot].corners[2].Set((float)(slots[slot].at.x + chars[index].width) * inverseWidth, bottom);
            slots[slot].corners[3].Set(left, bottom);
            if (!locked) {
                if (target->LockMipLevel(0, pitch, pixelStore, &pixels) < 0)
                    return -1;
                locked = 1;
            }
            unsigned char *from = data + chars[index].offset;
            unsigned char *to = pixels + slots[slot].offset;
            int size = chars[index].size;
            for (int row = 0; row < height; row++) {
                memcpy(to, from, size);
                from += size;
                to += pitch;
            }
        }
        if (slots[slot].previous != -1)
            slots[slots[slot].previous].next = slots[slot].next;
        else
            firstSlot = slots[slot].next;
        if (slots[slot].next != -1)
            slots[slots[slot].next].previous = slots[slot].previous;
        else
            lastSlot = slots[slot].previous;
        slots[lastSlot].next = slot;
        slots[slot].next = -1;
        slots[slot].previous = lastSlot;
        lastSlot = slot;
        out[count++] = index;
    }
    if (slotCount < count)
        return -1;
    if (locked && target->UnlockMipLevel(0) < 0)
        return -1;
    return count;
}
