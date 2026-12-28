// srs/VIMaterial: what a new material looks like, and what moves on its layers. The class is partial.
#include "vimath.h"

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
    void Set(int ar, int ag, int ab, int aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIDictionary;

class VIRaster {
public:
    int ShareSurface(int surface);
    int ReleaseSurface(int surface, VIDictionary &dictionary);
};

enum VIMaterialWrapMode { VIWRAP_0, VIWRAP_1, VIWRAP_2, VIWRAP_3 };

struct VIMaterialLayer {
    int texture;                // 0x00: -1 for none
    int flags;                  // 0x04: 6 for the wrap mode
    VIColor32 color;            // 0x08
    int blendMode;              // 0x0C
    VIMatrix33 matrix;          // 0x10
    float lodBias;              // 0x34
    VIVect2 uvRate;             // 0x38: per second
    VIVect2 uvOffset;           // 0x40
    int f48;
    int unknown4C;
    long unknown50[8];          // 64-bit, as the addresses of a layer's fields show
};

struct VILink {
    VILink() { previous = 0; next = 0; }

    void *next;
    void *previous;
};

class VIMaterial {
public:
    VIMaterial();
    int Init(int count);
    int InitWireframe();
    int InitSolidFill();
    int SetLayerWrapMode(int layer, VIMaterialWrapMode mode);
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int Process(long time);
    int SetNumLayers(int count, VIRaster &raster, VIDictionary &dictionary);
    int CopyLayer(int from, int to, VIRaster &raster, VIDictionary &dictionary);

    VILink link;                // 0x00
    int layerCount;             // 0x08
    int flags;                  // 0x0C
    VIColor32 emissive;         // 0x10
    long lastTime;              // 0x18
    int dirty;                  // 0x20
    int f24;
    int unknown28[2];
    VIMaterialLayer layers[3];  // 0x30
};

VIMaterial::VIMaterial()
{
    flags = 19;
    layerCount = 0;
    emissive.Set(0, 0, 0, 0);
    dirty = 1;
    lastTime = 0;
    f24 = -1;
}

int VIMaterial::Init(int count)
{
    flags = 19;
    layerCount = count;
    emissive.Set(0, 0, 0, 0);
    dirty = 1;
    for (int i = 0; i < count; i++) {
        layers[i].texture = -1;
        layers[i].flags = 1;
        layers[i].color.r = 255;
        layers[i].color.g = 255;
        layers[i].color.b = 255;
        layers[i].color.a = 255;
        layers[i].blendMode = 0;
        layers[i].matrix.Identity();
        layers[i].uvOffset.Set(0.0f, 0.0f);
        layers[i].uvRate.Set(0.0f, 0.0f);
        layers[i].f48 = -1;
        layers[i].lodBias = 0.8f;
    }
    return 0;
}

int VIMaterial::InitWireframe()
{
    flags = 19;
    layerCount = 1;
    emissive.Set(0, 0, 0, 0);
    dirty = 1;
    layers[0].texture = -1;
    layers[0].flags = 0x21;
    layers[0].color.r = 255;
    layers[0].color.g = 255;
    layers[0].color.b = 255;
    layers[0].color.a = 255;
    layers[0].blendMode = 0;
    layers[0].matrix.Identity();
    layers[0].uvOffset.Set(0.0f, 0.0f);
    layers[0].uvRate.Set(0.0f, 0.0f);
    layers[0].f48 = -1;
    layers[0].lodBias = 0.8f;
    return 0;
}

int VIMaterial::InitSolidFill()
{
    flags = 19;
    layerCount = 1;
    emissive.Set(0, 0, 0, 0);
    dirty = 1;
    layers[0].texture = -1;
    layers[0].flags = 1;
    layers[0].color.r = 255;
    layers[0].color.g = 255;
    layers[0].color.b = 255;
    layers[0].color.a = 255;
    layers[0].blendMode = 0;
    layers[0].matrix.Identity();
    layers[0].uvOffset.Set(0.0f, 0.0f);
    layers[0].uvRate.Set(0.0f, 0.0f);
    layers[0].f48 = -1;
    layers[0].lodBias = 0.8f;
    return 0;
}

int VIMaterial::SetLayerWrapMode(int layer, VIMaterialWrapMode mode)
{
    switch (mode) {
    case VIWRAP_0:
        layers[layer].flags &= ~6;
        break;
    case VIWRAP_1:
        layers[layer].flags = (layers[layer].flags & ~6) | 2;
        break;
    case VIWRAP_2:
        layers[layer].flags = (layers[layer].flags & ~6) | 4;
        break;
    case VIWRAP_3:
        layers[layer].flags |= 6;
        break;
    default:
        return -1;
    }
    dirty = 1;
    return 0;
}

int VIMaterial::SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary)
{
    if (layers[layer].texture != -1)
        raster.ReleaseSurface(layers[layer].texture, dictionary);
    layers[layer].texture = texture;
    if (texture != -1)
        raster.ShareSurface(texture);
    dirty = 1;
    return 0;
}

// Keeps the fraction only.
static inline void Wrap(float &value)
{
    int whole = (int)value;
    if (value > 1.0f || value < -1.0f)
        value -= whole;
}

int VIMaterial::Process(long time)
{
    if (lastTime != time) {
        float seconds = (int)(time - lastTime) * 0.001f;
        for (int i = 0; i < layerCount; i++) {
            if (layers[i].texture >= 0) {
                VIVect2 &offset = layers[i].uvOffset;
                const VIVect2 &rate = layers[i].uvRate;
                offset.x += rate.x * seconds;
                offset.y += rate.y * seconds;
                Wrap(layers[i].uvOffset.x);
                Wrap(layers[i].uvOffset.y);
            }
        }
        lastTime = time;
    }
    return 0;
}

int VIMaterial::SetNumLayers(int count, VIRaster &raster, VIDictionary &dictionary)
{
    if (count > 3)
        return -1;
    if (layerCount < count) {
        for (int i = layerCount; i < count; i++) {
            layers[i].texture = -1;
            layers[i].flags = 1;
            layers[i].color.r = 255;
            layers[i].color.g = 255;
            layers[i].color.b = 255;
            layers[i].color.a = 255;
            layers[i].blendMode = 0;
            layers[i].matrix.Identity();
            layers[i].uvOffset.Set(0.0f, 0.0f);
        }
    } else if (count < layerCount) {
        for (int i = count; i < layerCount; i++) {
            if (layers[i].texture != -1)
                raster.ReleaseSurface(layers[i].texture, dictionary);
        }
    }
    layerCount = count;
    dirty = 1;
    return 0;
}

int VIMaterial::CopyLayer(int from, int to, VIRaster &raster, VIDictionary &dictionary)
{
    if (from != to) {
        layers[to].flags = layers[from].flags;
        layers[to].color = layers[from].color;
        layers[to].blendMode = layers[from].blendMode;
        layers[to].matrix = layers[from].matrix;
        layers[to].uvRate = layers[from].uvRate;
        layers[to].uvOffset = layers[from].uvOffset;
        layers[to].lodBias = layers[from].lodBias;
        int texture = layers[from].texture;
        if (layers[to].texture != -1)
            raster.ReleaseSurface(layers[to].texture, dictionary);
        layers[to].texture = texture;
        if (texture != -1)
            raster.ShareSurface(texture);
        dirty = 1;
    }
    return 0;
}
