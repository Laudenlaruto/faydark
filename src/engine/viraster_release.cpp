// VIRaster: dropping references to what it hands out. The classes are partial.
#include "vicontainers.h"

class VIResource {
public:
    int id;                     // 0x00
    int users;                  // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VIPrimBuffer : public VIResource {
public:
    int unknown8[2];
    int frame;                  // 0x10
};

class VIColorBuffer : public VIResource {
public:
    ~VIColorBuffer();

    int unknown8;
    int primBuffer;             // 0x0C: -1 for none
};

class VISurface : public VIResource {
public:
    int unknown8[7];
    int frame;                  // 0x24
};

struct VIMaterialLayer {
    int texture;                // 0x00: -1 for none
    int unknown4[35];
};

class VIMaterial : public VIResource {
public:
    int layerCount;             // 0x08
    int unknownC[6];
    int recent;                 // 0x24: its place among those used last, or -1
    int unknown28[2];
    VIMaterialLayer layers[3];  // 0x30
};

class VIMaterialPal : public VIResource {
public:
    VIArray<int> materials;     // 0x08
};

struct VIRasterMaterialLRU {
    int unknown0[2];
    int material;               // 0x08
    int unknownC;
};

class VIEESurfCache {
public:
    int Decache(VISurface &surface);
};
extern VIEESurfCache SurfCache;

class VIRaster {
public:
    int ReleasePrimBuffer(int index, VIDictionary &dictionary);
    int ReleaseColorBuffer(int index, VIDictionary &dictionary);
    int ReleaseSurface(int index, VIDictionary &dictionary);
    int ReleaseMaterial(int index, VIDictionary &dictionary);
    int ReleaseMaterialPal(int index, VIDictionary &dictionary);

    char pad0[0x45D8];
    int frame;                                  // 0x45D8
    char pad45DC[0x4B78 - 0x45DC];
    VIPool<VIPrimBuffer *> primBuffers;         // 0x4B78
    VIList<VIPrimBuffer *> releasedPrimBuffers; // 0x4B90
    VIPool<VIColorBuffer *> colorBuffers;       // 0x4B9C
    VIPool<VISurface *> surfaces;               // 0x4BB4
    VIList<VISurface *> releasedSurfaces;       // 0x4BCC
    VIList<VIMaterial> materials;               // 0x4BD8
    VIPool<VIMaterialPal *> materialPals;       // 0x4BE4
    VIPool<VIRasterMaterialLRU> recentMaterials;    // 0x4BFC
};

// The one that uses another comes first: retail does not expand it.
int VIRaster::ReleaseMaterialPal(int index, VIDictionary &dictionary)
{
    VIPool<VIMaterialPal *> &pool = materialPals;
    VIMaterialPal *pal = pool[index];
    if (--pal->users <= 0) {
        VIArray<int> &list = pal->materials;
        for (int i = 0; i < list.size; i++) {
            if (ReleaseMaterial(list[i], dictionary) < 0)
                return -1;
        }
        if (pal->id && dictionary.Remove(*pal) < 0)
            return -1;
        delete pal;
        if (pool.Erase(index) < 0)
            return -1;
    }
    return 0;
}

int VIRaster::ReleaseMaterial(int index, VIDictionary &dictionary)
{
    VIMaterial *material = (VIMaterial *)index;
    if (--material->users <= 0) {
        if (material->recent != -1)
            recentMaterials[material->recent].material = -1;
        for (int i = 0; i < material->layerCount; i++) {
            if (material->layers[i].texture != -1)
                ReleaseSurface(material->layers[i].texture, dictionary);
        }
        if (materials.Erase(index) < 0)
            return -1;
    }
    return 0;
}

#ifdef NONMATCHING
// 54/56: retail loads the frame in the delay slot of the test of the name, and again after Remove().
int VIRaster::ReleaseSurface(int index, VIDictionary &dictionary)
{
    VIPool<VISurface *> &pool = surfaces;
    VISurface *surface = pool[index];
    if (--surface->users <= 0) {
        if (SurfCache.Decache(*surface) < 0)
            return -1;
        if (surface->id && dictionary.Remove(*surface) < 0)
            return -1;
        surface->frame = frame;
        if (releasedSurfaces.Add(surface) < 0)
            return -1;
        if (pool.Erase(index) < 0)
            return -1;
    }
    return 0;
}
#endif

static inline int ReleasePrimBufferOf(VIRaster &raster, int index, VIDictionary &dictionary)
{
    VIPool<VIPrimBuffer *> &pool = raster.primBuffers;
    VIPrimBuffer *buffer = pool[index];
    if (--buffer->users <= 0) {
        if (buffer->id && dictionary.Remove(*buffer) < 0)
            return -1;
        buffer->frame = raster.frame;
        if (raster.releasedPrimBuffers.Add(buffer) < 0)
            return -1;
        if (pool.Erase(index) < 0)
            return -1;
    }
    return 0;
}

int VIRaster::ReleaseColorBuffer(int index, VIDictionary &dictionary)
{
    VIPool<VIColorBuffer *> &pool = colorBuffers;
    VIColorBuffer *buffer = pool[index];
    if (--buffer->users <= 0) {
        if (pool.Erase(index) < 0)
            return -1;
        int primBuffer = buffer->primBuffer;
        if (primBuffer != -1) {
            ReleasePrimBufferOf(*this, primBuffer, dictionary);
            buffer->primBuffer = -1;
        }
        delete buffer;
    }
    return 0;
}

