// VIScene::Render: one picture of the world. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#include "vicontainers.h"

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

class VIScene;

struct VISceneDisplayElem { int unknown[3]; };
struct VITerrainProfileBlend { int unknown[8]; };

class VIRaster {
public:
    int SetTime(long time);
    int SetProjection(const VIMatrix44 &matrix);
    int SetModelView(const VIMatrix44 &matrix);
    int SetStaticLighting(const VIColor32F &color);
    int EnableAllLights(int on);
};

class VICamera {
public:
    float nearClip;             // 0x00
    float farClip;              // 0x04
    int unknown8[5];
    VIVect3 location;           // 0x1C
    int unknown28[2];
    VIMatrix44 worldToView;     // 0x30
    VIMatrix44 viewToClip;      // 0x70
};

class VIClipStack {
public:
    void Reset();

    int unknown0[13];
};

struct VISceneRendVars {
    int pass;                   // 0x00
    VIScene *scene;             // 0x04
    int unknown8;
    VICamera *camera;           // 0x0C
    VIRaster *raster;           // 0x10
    VIClipStack *clipStack;     // 0x14
    int count;                  // 0x18
    VIVect3 *points;            // 0x1C
    int unknown20;
    int unknown24;
    int unknown28;
    int byPortals;              // 0x2C
    int unknown30;
    float farClip;              // 0x34
};

class VIWorld {
public:
    void CalcProfileBlend(const VIVect3 &position, VITerrainProfileBlend &blend);
    int RenderByFrustum(VISceneRendVars &vars);
    int RenderByPortals(VISceneRendVars &vars);

    int unknown0[277];
};

class VIParticleSystem {
public:
    int Render(long time, VIRaster &raster);

    int unknown0[60];
    int frame;                  // 0xF0
    int unknownF4;
};

class VIAtmosphere {
public:
    void Update(VIScene &scene, VICamera &camera, long time, float hour, float part);
    void RenderSky(VIScene &scene, VICamera &camera);
    void RenderWeather(VIScene &scene, VICamera &camera);

    int unknown0[1312];
};

class VISpellEffectSystem {
public:
    int Process();

    int unknown0[284];
};

class VIRadialFloraSystem {
public:
    int Update(const VIVect3 &at);
    int Render(VICamera &camera);

    int unknown0[2118];
};

class VINameSprite {
public:
    static int RasterDeferred(VIRaster &raster);
};

int VITrailFxRender(long time, VIRaster &raster, VICamera &camera);

class VIScene {
public:
    int Render(VICamera &camera);
    void ClearShadowQueue();
    void CalcOutdoorsIntensity(VICamera &camera);
    unsigned int GetEnvFlags(const VIVect3 &at);
    int SetupTimeOfDay(VICamera &camera, VITerrainProfileBlend &blend, unsigned int flags);
    int SetupTimeOfDayFog(VITerrainProfileBlend &blend, unsigned int flags);
    int RenderDeferredList(VICamera &camera, int placed, int sky);
    int UpdateSoundEmitters(VICamera &camera);
    int RenderShadows();

    int flags;                          // 0x0000: 1: not by portals
    VIWorld world;                      // 0x0004
    VIVector<VISceneDisplayElem> display;   // 0x0458
    int unknown464[7];
    long time;                          // 0x0480
    int unknown488[34];
    VIClipStack clipStack;              // 0x0510
    int frame;                          // 0x0544
    VIParticleSystem particles;         // 0x0548
    VIAtmosphere atmosphere;            // 0x0640
    float unknown1AC0;
    int unknown1AC4[43];
    VISpellEffectSystem spellEffects;   // 0x1B70
    float hour;                         // 0x1FE0
    int unknown1FE4[678];
    VIRadialFloraSystem flora;          // 0x2A7C
    int floraMode;                      // 0x4B94
    int unknown4B98;
    VIRaster *raster;                   // 0x4B9C
    int soundEmitters;                  // 0x4BA0
};

int VIScene::Render(VICamera &camera)
{
    VIMatrix44 unused;
    VISceneRendVars vars;
    VITerrainProfileBlend blend;
    if (!raster)
        return -1;
    raster->SetTime(time);
    ClearShadowQueue();
    raster->SetProjection(camera.viewToClip);
    CalcOutdoorsIntensity(camera);
    raster->SetStaticLighting(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    atmosphere.Update(*this, camera, time, hour, unknown1AC0);
    if (floraMode == 1 && flora.Update(camera.location) < 0)
        return -1;
    unsigned int env = GetEnvFlags(camera.location);
    world.CalcProfileBlend(camera.location, blend);
    SetupTimeOfDay(camera, blend, env);
    atmosphere.RenderSky(*this, camera);
    SetupTimeOfDayFog(blend, env);
    raster->SetModelView(camera.worldToView);
    clipStack.Reset();
    display.Init(1000);
    vars.camera = &camera;
    vars.scene = this;
    vars.unknown8 = 0;
    vars.clipStack = &clipStack;
    vars.raster = raster;
    vars.count = 0;
    vars.points = 0;
    vars.unknown20 = 0;
    vars.unknown24 = 0;
    vars.unknown28 = 0;
    vars.byPortals = !(flags & 1);
    vars.unknown30 = -1;
    float farClip;
    if (camera.farClip <= 500.0f)
        farClip = camera.farClip;
    else
        farClip = 500.0f;
    vars.farClip = farClip;
    if (!vars.byPortals) {
        if (world.RenderByFrustum(vars) < 0)
            return -1;
    } else {
        if (world.RenderByPortals(vars) < 0)
            return -1;
    }
    RenderDeferredList(camera, 0, 1);
    if (floraMode == 1)
        flora.Render(camera);
    RenderDeferredList(camera, 1, 0);
    frame++;
    if (soundEmitters) {
        UpdateSoundEmitters(camera);
        particles.frame++;
    }
    VINameSprite::RasterDeferred(*raster);
    raster->SetModelView(camera.worldToView);
    particles.Render(time, *raster);
    raster->SetModelView(camera.worldToView);
    RenderShadows();
    spellEffects.Process();
    raster->EnableAllLights(0);
    VITrailFxRender(time, *raster, camera);
    atmosphere.RenderWeather(*this, camera);
    raster->SetStaticLighting(VIColor32F(0.0f, 0.0f, 0.0f, 1.0f));
    return 0;
}
