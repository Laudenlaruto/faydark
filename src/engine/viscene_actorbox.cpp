// VIScene::RasterActorBBox: the box round an actor in white lines, whole or only its corners. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"

class VICamera;

class VIColor32F {
public:
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIRaster {
public:
    int SetSolidFillUIMaterial();
    int BeginLines();
    int EndLines();
    int Color(const VIColor32F &color);
    int Normal(const VIVect3 &normal);
    int Vertex(const VIVect3 &at);
};

class VISprite {
public:
    int unknown0[2];
    VIBBox bounds;              // 0x08
};

struct VIActor {
    int unknown0[24];
    int sprite;                 // 0x60
};

class VIScene {
public:
    int RasterActorBBox(VICamera &camera, int actor);

    int unknown0[249];
    VIPool<VISprite *> sprites; // 0x03E4
    char pad3FC[0x2A78 - 0x3FC];
    int wholeBoxes;             // 0x2A78
    char pad2A7C[0x4B9C - 0x2A7C];
    VIRaster *raster;           // 0x4B9C
};

#define VIMIN(a, b) ((a) > (b) ? (b) : (a))

#define BEGIN_LINES() \
    raster->BeginLines(); \
    raster->Color(color); \
    raster->Normal(normal)

// from a corner a bit along each of its three edges
#define CORNER_LINES(x, y, z) \
    end = corner; \
    end[0] x length; \
    raster->Vertex(corner); \
    raster->Vertex(end); \
    end = corner; \
    end[1] y length; \
    raster->Vertex(corner); \
    raster->Vertex(end); \
    end = corner; \
    end[2] z length; \
    raster->Vertex(corner); \
    raster->Vertex(end); \
    raster->EndLines()

int VIScene::RasterActorBBox(VICamera &camera, int actor)
{
    VIColor32F color;
    VIVect3 normal;
    VIBBox box;

    box = sprites[((VIActor *)actor)->sprite]->bounds;
    raster->SetSolidFillUIMaterial();
    color.Set(1.0f, 1.0f, 1.0f, 1.0f);
    normal.Set(0.0f, 0.0f, 0.0f);
    if (!wholeBoxes) {
        VIVect3 corner;
        VIVect3 end;
        VIVect3 size;
        size = box.max;
        size -= box.min;
        float length = VIMIN(VIMIN(size[0], size[1]), size[2]);
        length *= 0.4f;

        BEGIN_LINES();
        corner = box.min;
        CORNER_LINES(+=, +=, +=);

        BEGIN_LINES();
        corner = box.min;
        corner[0] = box.max[0];
        CORNER_LINES(-=, +=, +=);

        BEGIN_LINES();
        corner = box.min;
        corner[1] = box.max[1];
        CORNER_LINES(+=, -=, +=);

        BEGIN_LINES();
        corner = box.min;
        corner[2] = box.max[2];
        CORNER_LINES(+=, +=, -=);

        BEGIN_LINES();
        corner = box.max;
        CORNER_LINES(-=, -=, -=);

        BEGIN_LINES();
        corner = box.max;
        corner[0] = box.min[0];
        CORNER_LINES(+=, -=, -=);

        BEGIN_LINES();
        corner = box.max;
        corner[1] = box.min[1];
        CORNER_LINES(-=, +=, -=);

        BEGIN_LINES();
        corner = box.max;
        corner[2] = box.min[2];
        CORNER_LINES(-=, -=, +=);
    } else {
        VIVect3 corners[8];
        box.Store(corners);
        BEGIN_LINES();
        raster->Vertex(corners[0]);
        raster->Vertex(corners[1]);
        raster->Vertex(corners[1]);
        raster->Vertex(corners[2]);
        raster->Vertex(corners[2]);
        raster->Vertex(corners[3]);
        raster->Vertex(corners[3]);
        raster->Vertex(corners[0]);
        raster->EndLines();
        BEGIN_LINES();
        raster->Vertex(corners[0]);
        raster->Vertex(corners[4]);
        raster->Vertex(corners[1]);
        raster->Vertex(corners[5]);
        raster->Vertex(corners[2]);
        raster->Vertex(corners[6]);
        raster->Vertex(corners[3]);
        raster->Vertex(corners[7]);
        raster->EndLines();
        BEGIN_LINES();
        raster->Vertex(corners[4]);
        raster->Vertex(corners[5]);
        raster->Vertex(corners[5]);
        raster->Vertex(corners[6]);
        raster->Vertex(corners[6]);
        raster->Vertex(corners[7]);
        raster->Vertex(corners[7]);
        raster->Vertex(corners[4]);
        raster->EndLines();
    }
    return 0;
}
