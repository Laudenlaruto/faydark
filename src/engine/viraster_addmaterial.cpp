// VIRaster::AddMaterial: the packet of a material to the list for the graphics chip. The classes are partial.
#include "vicontainers.h"

struct _sceDmaTag {
    unsigned short count;       // 0x00: quadwords
    unsigned char mark;
    unsigned char id;           // 0x03
    _sceDmaTag *next;           // 0x04
    int p[2];                   // 0x08
};

struct VIQWord { long l[2]; };

struct VIColor32 { unsigned char r, g, b, a; };

class VISurface;
class VIRaster;

class VIMaterialPass {
public:
    int surface;                // 0x00: -1 for none
    int unknown4[35];
};

class VIMaterial {
public:
    int ConstructDMAPacket(VIRaster &raster, VIQWord *to);

    int unknown0[2];
    int layerCount;             // 0x08
    int flags;                  // 0x0C: 4 for a new packet every time, 16 for the first dither matrix
    VIColor32 color;            // 0x10
    int unknown14[3];
    int dirty;                  // 0x20
    int recent;                 // 0x24: its place among those used last, or -1
    int unknown28[2];
    VIMaterialPass layers[3];   // 0x30
};

class VIEESurfCache {
public:
    int Cache(VISurface &surface, VIMaterial &material, VIMaterialPass &pass, VIRaster &raster, _sceDmaTag **tag, int locked);
};
extern VIEESurfCache SurfCache;

struct VIRasterMaterialLRU {
    VIQWord *packet;            // 0x00
    int size;                   // 0x04: quadwords
    int material;               // 0x08: -1 for none
    int frame;                  // 0x0C: the last one that used it
};

#define SPR_MATERIAL_COLOR (*(VIColor32 *)0x70000224)

class VIRaster {
public:
    int AddMaterial(int material, _sceDmaTag **tag);
    int SetGSDitherMatrix(int kind, _sceDmaTag **tag);
    int UploadPerMaterial(_sceDmaTag **tag);

    char pad0[0x458C];
    int overridden;             // 0x458C: the material stays as it is
    char pad4590[0x45A0 - 0x4590];
    int material;               // 0x45A0
    char pad45A4[0x4BB4 - 0x45A4];
    VIPool<VISurface *> surfaces;   // 0x4BB4
    char pad4BCC[0x4BFC - 0x4BCC];
    VIPool<VIRasterMaterialLRU> recentMaterials;    // 0x4BFC
    char *packets;              // 0x4C14
    int materialCount;          // 0x4C18: different ones in this picture
    char pad4C1C[0x4C2C - 0x4C1C];
    int frame;                  // 0x4C2C
};

static inline void AddTag(_sceDmaTag *&tag, int id, int count, void *data)
{
    tag->id = id;
    tag->next = (_sceDmaTag *)data;
    tag->count = count;
    tag++;
}

int VIRaster::AddMaterial(int index, _sceDmaTag **tag)
{
    VIMaterial &m = *(VIMaterial *)index;
    int i;
    if (!overridden) {
        for (i = 0; i < m.layerCount; i++) {
            if (m.layers[i].surface != -1) {
                if (SurfCache.Cache(*surfaces[m.layers[i].surface], m, m.layers[i], *this, tag, 0) < 0)
                    return -1;
            }
        }
        if (m.flags & 16)
            SetGSDitherMatrix(1, tag);
        else
            SetGSDitherMatrix(0, tag);
        if (m.dirty || (m.flags & 4) || m.recent == -1) {
            if (m.recent != -1) {
                recentMaterials[m.recent].material = -1;
                m.recent = -1;
            }
            i = recentMaterials.Begin();
            if (recentMaterials[i].material != -1) {
                ((VIMaterial *)recentMaterials[i].material)->recent = -1;
                recentMaterials[i].material = -1;
            }
            m.recent = recentMaterials.MoveToLast(i);
            recentMaterials[m.recent].material = index;
            recentMaterials[m.recent].size = m.ConstructDMAPacket(*this, recentMaterials[m.recent].packet);
            recentMaterials[m.recent].frame = frame;
            materialCount++;
        } else {
            m.recent = recentMaterials.MoveToLast(m.recent);
            if (recentMaterials[m.recent].frame != frame) {
                recentMaterials[m.recent].frame = frame;
                materialCount++;
            }
        }
        i = m.recent;
        AddTag(*tag, 48, recentMaterials[i].size, recentMaterials[i].packet);
        if (*(int *)&SPR_MATERIAL_COLOR != *(int *)&m.color) {
            SPR_MATERIAL_COLOR = m.color;
            UploadPerMaterial(tag);
        }
        material = index;
    }
    return 0;
}
