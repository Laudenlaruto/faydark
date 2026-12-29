// VINameSprite: the names over the heads, sorted and drawn after everything else where they do not cover each other. The classes are partial.
#define VIVECT4_PROJECT
#define VIMATRIX44_CTOR
#define VIMATRIX44_ASSIGN
#include "vimath.h"

extern "C" {
char *strcpy(char *to, const char *from);
void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
}

struct VIColor32F {
    float r, g, b, a;
};

class VICamera;
class VIScene;

class VIRaster {
public:
    VIMatrix44 *GetModelView() const;
    int SetModelView(const VIMatrix44 &matrix);
    int CalcCenteredStringScreenRect(int font, const VIVect3 &at, const char *text, VIRect &rect);
    int DrawCenteredString(int font, const VIVect3 &at, const VIColor32F &color, const char *text);
};

class VINameSprite {
public:
    struct NameDefer {
        float depth;            // 0x00
        int font;               // 0x04
        char name[32];          // 0x08
        VIColor32F color;       // 0x28
        VIRect rect;            // 0x38: of the screen
        VIMatrix44 matrix __attribute__((aligned(16)));     // 0x50
    };

    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    static int RasterDeferred(VIRaster &raster);

    static int NumNameDefers;
    static NameDefer NameDefers[24];

    int unknown0[12];
    float range;                // 0x30: names farther away are not drawn
    int unknown34[3];
    int font;                   // 0x40
    char name[32];              // 0x44
    VIColor32F color;           // 0x64
};

int VINameDeferSort(const void *a, const void *b);

int VINameSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    VIVect4 at;
    VIVect3 offset;
    VIVect2I unused;
    if (!name[0] || !(flags & 1))
        return 0;
    at.Set(0.0f, 0.6f, 0.0f, 1.0f);
    at = at * *raster.GetModelView();
    if (at.x * at.x + at.y * at.y + at.z * at.z + at.w * at.w >= range * range)
        return 0;
    offset.Set(0.0f, 0.6f, 0.0f);
    if (NumNameDefers < 24) {
        NameDefers[NumNameDefers].depth = at.z;
        NameDefers[NumNameDefers].color = color;
        NameDefers[NumNameDefers].font = font;
        strcpy(NameDefers[NumNameDefers].name, name);
        NameDefers[NumNameDefers].matrix = *raster.GetModelView();
        raster.CalcCenteredStringScreenRect(font, offset, name, NameDefers[NumNameDefers].rect);
        NumNameDefers++;
    }
    return 0;
}

int VINameSprite::RasterDeferred(VIRaster &raster)
{
    int shown = 0;
    int i;
    VIVect3 offset;
    qsort(NameDefers, NumNameDefers, sizeof(NameDefer), VINameDeferSort);
    for (i = 0; i < NumNameDefers; i++) {
        int j;
        for (j = 0; j < shown; j++) {
            if (NameDefers[i].rect.Intersects(NameDefers[j].rect))
                break;
        }
        if (j == shown) {
            NameDefers[shown] = NameDefers[i];
            shown++;
        }
    }
    offset.Set(0.0f, 0.6f, 0.0f);
    for (i = 0; i < shown; i++) {
        raster.SetModelView(NameDefers[i].matrix);
        raster.DrawCenteredString(NameDefers[i].font, offset, NameDefers[i].color, NameDefers[i].name);
    }
    NumNameDefers = 0;
    return 0;
}
