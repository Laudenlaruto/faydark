// VIAtmosphere: the sky with its sun, moon and stars, and the patches that a flash of lightning lights up. The classes are partial.
#define VIMATRIX44_CTOR
#define VIVECT4_PROJECT
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

extern "C" {
float sinf(float angle);
float cosf(float angle);
int rand();
}

#define PI 3.1415926f

class VICamera;
class VIScene;

class VIRaster {
public:
    int SetModelView(const VIMatrix44 &matrix);
};

class VISprite {
public:
    int unknown0[15];

    virtual ~VISprite();        // the table is at 0x3C
    virtual int NeedsCopy(VIScene &scene);
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
};

class VIScene {
public:
    VISprite *Sprite(int index);

    int unknown0[4839];
    VIRaster *raster;           // 0x4B9C
};

class VICamera {
public:
    int unknown0[12];
    VIMatrix44 worldToView;     // 0x30
};

class VILList {
public:
    VILList();

    int unknown0[3];
};

class VIAtmosphere {
public:
    VIAtmosphere();
    void Update(VIScene &scene, VICamera &camera, long time, float hour, float part);
    void RenderSky(VIScene &scene, VICamera &camera);
    void RecomputeLightningPatches();
    void ProcessWeather(VIScene &scene, VICamera &camera);
    void ProcessTransitions(VIScene &scene, float hour, float part);
    void RenderStars(VIScene &scene, VICamera &camera);

    int unknown0[3];
    int unknownC;
    int unknown10;
    VILList unknown14;
    int unknown20;
    VILList unknown24;
    int unknown30;
    int unknown34[2];
    VIVect3 unknown3C;
    int unknown48[2];
    VIVect3 unknown50[2];
    VIVect3 unknown68[2];
    int unknown80[10];
    VIVect3 unknownA8[64];
    int unknown3A8[64];
    float seconds;              // 0x4A8: since the last update
    int unknown4AC[8];
    int ready;                  // 0x4CC
    int unknown4D0[4];
    int skySprite;              // 0x4E0
    int unknown4E4[2];
    int sunSprite;              // 0x4EC
    int haloSprite;             // 0x4F0
    int moonSprite;            // 0x4F4
    int unknown4F8[2];
    VIMatrix44 sun;             // 0x500
    VIMatrix44 halo;            // 0x540: of the sun
    VIMatrix44 moon;            // 0x580: across from the sun
    float haloScale;            // 0x5C0
    int skyIsLit;               // 0x5C4
    long time;                  // 0x5C8
    long lastTime;              // 0x5D0
    int unknown5D8[16];
    int indoors;                // 0x618
    int unknown61C;
    VIVect4 unknown620[128];
    int unknownE20[68];
    VIVect3 unknownF30;
    VIVect3 unknownF3C;
    int unknownF48[6];
    VIVect4 lightningPatches[32];   // 0xF60: w: when it is lit
    VILList unknown1160;
    int unknown116C;
    VILList unknown1170;
    int unknown117C;
};

VIAtmosphere::VIAtmosphere()
{
    ready = 0;
    unknownC = 0;
    unknown30 = 0;
    unknown117C = 0;
}

void VIAtmosphere::Update(VIScene &scene, VICamera &camera, long now, float hour, float part)
{
    if (ready) {
        lastTime = time;
        seconds = (int)(now - time) * 0.001f;
        time = now;
        float angle = hour * 0.2617993f;
        sun.RotateHPR(VIVect3(0.0f, 0.0f, angle));
        sun.row[3][0] = sinf(angle) * 35.0f;
        sun.row[3][1] = cosf(angle) * -35.0f;
        VIMatrix44 scale;
        scale.Scale(haloScale);
        halo.Mul(scale, sun);
        moon.RotateHPR(VIVect3(0.0f, 0.0f, hour * 0.2617993f + PI));
        moon.row[3][0] = -sun.row[3][0];
        moon.row[3][1] = -sun.row[3][1];
        ProcessWeather(scene, camera);
        ProcessTransitions(scene, hour, part);
    }
}

void VIAtmosphere::RenderSky(VIScene &scene, VICamera &camera)
{
    if (ready) {
        VIMatrix44 view;
        VIRaster *raster = scene.raster;
        sceVu0CopyMatrix(&view, &camera.worldToView);
        view.row[3].x = 0.0f;
        view.row[3].y = 0.0f;
        view.row[3].z = 0.0f;
        raster->SetModelView(view);
        scene.Sprite(skySprite)->Raster(camera, scene, *raster, 3);
        if (!indoors && skyIsLit) {
            VIMatrix44 place;
            place.Mul(sun, view);
            raster->SetModelView(place);
            scene.Sprite(sunSprite)->Raster(camera, scene, *raster, 3);
            place.Mul(halo, view);
            raster->SetModelView(place);
            scene.Sprite(haloSprite)->Raster(camera, scene, *raster, 3);
            place.Mul(moon, view);
            raster->SetModelView(place);
            scene.Sprite(moonSprite)->Raster(camera, scene, *raster, 3);
        }
        raster->SetModelView(view);
        if (!indoors)
            RenderStars(scene, camera);
    }
}

// 153/155: exact when the assembly of VIMatrix44's constructor stands in .set noreorder (0x0106A0FC: an empty slot behind its last sqc2).
inline int RandomByte(int divisor)
{
    return (rand() / divisor) & 0xFF;
}

void VIAtmosphere::RecomputeLightningPatches()
{
    for (int i = 0; i < 14; i++) {
        VIMatrix44 turn;
        float heading = (128 - RandomByte(137)) * PI * (0.9f / 256.0f);
        float pitch = (128 - RandomByte(137)) * PI * (0.64f / 256.0f);
        float roll = (128 - RandomByte(137)) * PI * (0.64f / 256.0f);
        turn.RotateHPR(VIVect3(heading, pitch, roll));
        turn.Mul(VIVect4(0.0f, 100.0f, 0.0f, 1.0f), lightningPatches[i]);
        lightningPatches[i].w = RandomByte(131) * (1.0f / 255.0f) * 20.0f + 70.0f;
    }
}
