// VIRadialFloraSystem::Render: the plants around the camera, the farthest first. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

extern "C" void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

class VIRaster {
public:
    int SetModelView(const VIMatrix44 &matrix);
    int DrawPrimBuffer(int buffer, int texture, float alpha, unsigned int flags);
};

class VIFrustum {
public:
    int Cull(const VIBBox &box, const VIMatrix44 &matrix) const;
};

class VICamera {
public:
    int unknown0[12];
    VIMatrix44 worldToView;     // 0x030
    int unknown70[48];
    VIFrustum frustum;          // 0x130
};

struct VIRadialFloraInst {
    VIMatrix44 matrix;          // 0x00
    int unknown40[4];
    int buffer;                 // 0x50
    int texture;                // 0x54
    int unknown58[2];
};

struct VIRadialFloraSwatch {
    VIBBox box;                 // 0x00
    int unknown18[5];
    VIArray<VIRadialFloraInst> plants;  // 0x2C
};

struct VIRadialFloraOrder {
    float distance;             // 0x00
    int swatch;                 // 0x04
    int plant;                  // 0x08
};

class VIRadialFloraSystem {
public:
    int Render(VICamera &camera);
    int DrawSwatch(int index, VICamera &camera);
    static int QSortCompare(const void *a, const void *b);

    int unknown0;
    VIRaster *raster;           // 0x04
    int unknown8[6];
    VIRadialFloraSwatch *swatches[9];   // 0x20
    int drawCount;              // 0x44
    VIRadialFloraOrder order[1];        // 0x48
};

int VIRadialFloraSystem::Render(VICamera &camera)
{
    VIMatrix44 identity;
    VIMatrix44 modelView;
    int i;
    drawCount = 0;
    identity.Identity();
    for (i = 0; i < 9; i++)
        if (swatches[i] && !camera.frustum.Cull(swatches[i]->box, identity))
            DrawSwatch(i, camera);
    qsort(order, drawCount, sizeof(VIRadialFloraOrder), QSortCompare);
    for (i = drawCount - 1; i >= 0; i--) {
        VIRadialFloraSwatch *swatch = swatches[order[i].swatch];
        modelView.Mul(swatch->plants[order[i].plant].matrix, camera.worldToView);
        raster->SetModelView(modelView);
        float alpha = 1.0f;
        if (order[i].distance > 10.0f)
            alpha = 1.0f - (order[i].distance - 10.0f) / 30.0f;
        raster->DrawPrimBuffer(swatch->plants[order[i].plant].buffer, swatch->plants[order[i].plant].texture, alpha, 3);
    }
    return 0;
}
