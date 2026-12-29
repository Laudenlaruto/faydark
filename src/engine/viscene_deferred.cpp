// VIScene::RenderDeferredList: the sprites that the zones have put aside, either those with a place of their own or those of the sky. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VICamera;
class VIScene;

class VIRaster {
public:
    int SetModelView(const VIMatrix44 &matrix);
    int SetStaticLighting(const VIColor32F &color);
};

class VISprite {
public:
    int unknown0[15];

    virtual ~VISprite();        // the table is at 0x3C
    virtual int NeedsCopy(VIScene &scene);
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
};

class VICamera {
public:
    int unknown0[12];
    VIMatrix44 worldToView;     // 0x30
};

class VIZone {
public:
    int SetPretranslations(VIRaster &raster, VICamera &camera);

    int unknown0[148];
};

struct VISceneOccup {
    VIMatrix44 place;           // 0x00
    int unknown40[11];
    int lights;                 // 0x6C
    VIColor32F color;           // 0x70
};

struct VISceneDisplayElem {
    int zone;                   // 0x00
    VISceneOccup *occup;        // 0x04: -1: in the sky
    int sprite;                 // 0x08
};

class VIScene {
public:
    int RenderDeferredList(VICamera &camera, int placed, int sky);

    int unknown0[19];
    VIArray<VIZone> zones;      // 0x004C
    int unknown54[228];
    VIPool<VISprite *> sprites; // 0x03E4
    int unknown3FC[18];
    int occupLights;            // 0x0444
    int occupZone;              // 0x0448
    int unknown44C[3];
    VIVector<VISceneDisplayElem> display;   // 0x0458
    int unknown464[4558];
    VIRaster *raster;           // 0x4B9C
};

int VIScene::RenderDeferredList(VICamera &camera, int placed, int sky)
{
    VIMatrix44 modelView;
    int i;
    int lastZone = -1;
    for (i = 0; i < display.Size(); i++) {
        int zone = display[i].zone;
        if (zone != -1 && zone != lastZone)
            zones[zone].SetPretranslations(*raster, camera);
        lastZone = zone;
        VISceneOccup *occup = display[i].occup;
        int sprite = display[i].sprite;
        if (occup == (VISceneOccup *)-1) {
            if (sky) {
                sceVu0CopyMatrix(&modelView, &camera.worldToView);
                modelView.row[3].x = 0.0f;
                modelView.row[3].y = 0.0f;
                modelView.row[3].z = 0.0f;
                modelView.row[3].w = 1.0f;
                raster->SetModelView(modelView);
                raster->SetStaticLighting(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
                sprites[sprite]->Raster(camera, *this, *raster, 2);
            }
        } else if (placed) {
            modelView.Mul(occup->place, camera.worldToView);
            raster->SetModelView(modelView);
            occupLights = occup->lights;
            occupZone = -1;
            raster->SetStaticLighting(occup->color);
            sprites[sprite]->Raster(camera, *this, *raster, 2);
            occupLights = -1;
            occupZone = -1;
        }
    }
    return 0;
}
