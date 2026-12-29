// srs/VITrailFx: drawing a trail as two sided strips. The classes are partial.
#include "vimath.h"

struct VIColor32F { float r, g, b, a; };

class VIRaster {
public:
    int SetModelView(const VIMatrix44 &matrix);
    int SetMaterial(int material);
    int BeginTriStrip();
    int EndTriStrip();
    int Color(const VIColor32F &color);
    int Vertex(const VIVect3 &at);
};

class VICamera {
public:
    const VIMatrix44 &View() const { return view; }

    int unknown0[12];
    VIMatrix44 view;            // 0x30
};

class VILNode {
public:
    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    int Length() const;

    VILNode *head;              // 0x00
    VILNode *tail;              // 0x04
    VILNode *last;              // 0x08
};

extern int sMaterialHandle_0118E7D8;

class VITrailFx : public VILNode {
public:
    struct SEGMENT : public VILNode {
        void Fade(float life)
        {
            float alpha = 1.0f - age / life;
            alpha = alpha >? 0.0f;
            alpha = alpha <? 1.0f;
            colorA.a = alpha;
            colorB.a = alpha;
        }

        int unknown8[2];
        VIVect3 a, b;           // 0x10
        VIColor32F colorA, colorB;  // 0x28
        float age;              // 0x48
    };

    int Render(VIRaster &raster, VICamera &camera);

    int unknown8[2];
    long time;                  // 0x10
    float life;                 // 0x18
    VILList segments;           // 0x1C
    VILList unused;             // 0x28
};

int VITrailFx::Render(VIRaster &raster, VICamera &camera)
{
    if (segments.Length() < 2)
        return 0;
    raster.SetModelView(camera.View());
    raster.SetMaterial(sMaterialHandle_0118E7D8);
    int vertices = 0;
    raster.BeginTriStrip();
    SEGMENT *segment;
    for (segment = (SEGMENT *)segments.head; segment->next; segment = (SEGMENT *)segment->next) {
        segment->Fade(life);
        raster.Color(segment->colorA);
        raster.Vertex(segment->a);
        raster.Color(segment->colorB);
        raster.Vertex(segment->b);
        vertices += 2;
        if (vertices == 24) {
            raster.EndTriStrip();
            vertices = 0;
            if (segment->next->next) {
                raster.BeginTriStrip();
                raster.Color(segment->colorA);
                raster.Vertex(segment->a);
                raster.Color(segment->colorB);
                raster.Vertex(segment->b);
                vertices = 2;
            }
        }
    }
    if (vertices)
        raster.EndTriStrip();
    vertices = 0;
    raster.BeginTriStrip();
    for (segment = (SEGMENT *)segments.head; segment->next; segment = (SEGMENT *)segment->next) {
        segment->Fade(life);
        raster.Color(segment->colorB);
        raster.Vertex(segment->b);
        raster.Color(segment->colorA);
        raster.Vertex(segment->a);
        vertices += 2;
        if (vertices == 24) {
            raster.EndTriStrip();
            vertices = 0;
            if (segment->next->next) {
                raster.BeginTriStrip();
                raster.Color(segment->colorB);
                raster.Vertex(segment->b);
                raster.Color(segment->colorA);
                raster.Vertex(segment->a);
                vertices = 2;
            }
        }
    }
    if (vertices)
        raster.EndTriStrip();
    return 0;
}
