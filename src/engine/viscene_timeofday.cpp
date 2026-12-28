// VIScene: the light, the fog and the sky at a time of the day. The classes are partial.
#define VISPHERE_CTOR
#include "vicontainers.h"
#include "vimap.h"
#include "vimath.h"

inline double Abs(double x) { return x < 0.0 ? -x : x; }

struct VIColor32F;

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
    VIColor32(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa = 255) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32 &operator=(const VIColor32F &c);
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    VIColor32F &operator=(const VIColor32 &c)
    {
        r = c.r * (1.0f / 255.0f);
        g = c.g * (1.0f / 255.0f);
        b = c.b * (1.0f / 255.0f);
        a = c.a * (1.0f / 255.0f);
        return *this;
    }
    VIColor32F &operator+=(const VIColor32F &c) { r += c.r; g += c.g; b += c.b; a += c.a; return *this; }
    VIColor32F &operator-=(const VIColor32F &c) { r -= c.r; g -= c.g; b -= c.b; a -= c.a; return *this; }
    VIColor32F &operator*=(const VIColor32F &c) { r *= c.r; g *= c.g; b *= c.b; a *= c.a; return *this; }
    VIColor32F &operator*=(float s) { r *= s; g *= s; b *= s; a *= s; return *this; }
    void Mul(const VIColor32F &c, float s) { r = c.r * s; g = c.g * s; b = c.b * s; a = c.a * s; }
    void AddScaled(const VIColor32F &c, float s) { r += c.r * s; g += c.g * s; b += c.b * s; a += c.a * s; }
    void Max(float s) { r = r > s ? r : s; g = g > s ? g : s; b = b > s ? b : s; a = a > s ? a : s; }

    // (color - c) * s + c: scaled about c
    void ScaleAbout(const VIColor32F &c, float s) { *this -= c; *this *= s; *this += c; }
};

inline VIColor32 &VIColor32::operator=(const VIColor32F &c)
{
    r = (unsigned int)(c.r * 255.0f + 0.5f);
    g = (unsigned int)(c.g * 255.0f + 0.5f);
    b = (unsigned int)(c.b * 255.0f + 0.5f);
    a = (unsigned int)(c.a * 255.0f + 0.5f);
    return *this;
}

struct VITerrainProfile {
    float nearClip;                 // 0x00
    float farClip;                  // 0x04
    VIColor32F color;               // 0x08
    int sky;                        // 0x18
    float density;                  // 0x1C
    int weather;                    // 0x20
    float lavastorm;                // 0x24
};

struct VITerrainProfileBlend {
    int profiles[4];                // 0x00
    float weights[4];               // 0x10
};

// The looks of one hour of the day, with a clear sky and an overcast one.
struct VIHourProfile {
    VIColor32F ambient[2];          // 0x00
    VIVect3 sunDirection;           // 0x20
    VIColor32F sun[2];              // 0x2C
    VIColor32F fog[2];              // 0x4C
};

class VIScene;

class VICamera {
public:
    int unknown0[7];
    VIVect3 position;               // 0x1C
    int unknown28[2];
    VIMatrix44 view;                // 0x30
};

class VIAtmosphere {
public:
    int unknown0[18];
    float rain;                     // 0x48
    int unknown4C[1292];

    float Rain() const { return rain; }
    float GetOvercastInterp();
    int GetLightning(float *strength);
    int SetSkyColor(VIScene &scene, const VIColor32 &color);
    void SetLavastormIntensity(float intensity);
};

struct VIRasterPointLight {
    VIVect3 position;               // 0x00
    float radius;                   // 0x0C
    VIColor32F color;               // 0x10
};

struct VIRasterDirLight {
    VIVect3 direction;              // 0x00
    VIColor32F color;               // 0x0C
};

class VIRaster {
public:
    int SetAmbient(const VIColor32F &color);
    int EnableAmbient(int on);
    int SetSunLight(const VIMatrix44 &view, const VIRasterDirLight &light);
    int EnableSunLight(int on);
    int EnableAllDirLights(int on);
    int MaxPointLights();
    int SetPointLight(int i, const VIMatrix44 &view, const VIRasterPointLight &light);
    int EnablePointLight(int i, int on);
    int EnableTessellation(int on);
    int SetFog(int mode, float start, float end, const VIColor32F &color);
};

class VISprite {
public:
    int unknown0[11];
};

class VIPointLightSprite : public VISprite {
public:
    VIColor32F GetColor() const { return color; }

    float radius;                   // 0x2C
    int unknown30[4];
    VIColor32F color;               // 0x40
};

struct VIEmitterEntry {
    int unknown0[4];
    int sprite;                     // 0x10
    int unknown14[2];
    VIMatrix44 matrix;              // 0x1C
};

enum VISpriteType { VISPRITE_POINTLIGHT = 8 };

class VIEmitterQuery {
public:
    int Init(int size, VISpriteType type);
    int Begin() const { return entries.Begin(); }
    int End() const { return entries.End(); }
    int Next(int i) const { return entries.Next(i); }
    VIEmitterEntry &operator[](int i) const { return entries[i]; }

    VISpriteType type;              // 0x00
    int size;                       // 0x04
    int f8;
    int fC;
    VIMultiMap<float, VIEmitterEntry> entries;  // 0x10
};

struct VISceneEmitterQueryVars {
    int pass;                       // 0x00
    VIScene *scene;                 // 0x04
    VICamera *camera;               // 0x08
    VISphere sphere;                // 0x0C
    VIEmitterQuery *query;          // 0x1C
};

class VIWorld {
public:
    int QueryEmitters(VISceneEmitterQueryVars &vars);

    int unknown0[22];
    VITerrainProfile profiles[22];  // 0x58
};

class VIScene {
public:
    int InitTimeOfDay();
    int SetupTimeOfDay(VICamera &camera, VITerrainProfileBlend &blend, unsigned int flags);
    int SetupTimeOfDayLights(VICamera &camera, VITerrainProfileBlend &blend);
    int SetupTimeOfDayFog(VITerrainProfileBlend &blend, unsigned int flags);
    int SetupTimeOfDaySky(VITerrainProfileBlend &blend);
    int CalcTimeOfDayClipPlanes(VITerrainProfileBlend &blend, float &nearClip, float &farClip);

    int unknown0;
    VIWorld world;                  // 0x0004
    int unknown3CC[6];
    VIPool<VISprite *> sprites;     // 0x03E4
    int unknown3FC[33];
    long time;                      // 0x0480
    int unknown488[47];
    int pass;                       // 0x0544: of the walks through the world
    int unknown548[62];
    VIAtmosphere atmosphere;        // 0x0640
    int unknown1ABC;
    float outdoors;                 // 0x1AC0
    int unknown1AC4[327];
    float hour;                     // 0x1FE0: 0 to 24
    VIColor32F sunColor;            // 0x1FE4
    VIHourProfile hours[24];        // 0x1FF4
    unsigned int handLightMode;     // 0x2A14: 0 by itself, 1 always
    VIVect3 handLightPosition;      // 0x2A18
    float handLightRadius;          // 0x2A24
    VIColor32F handLightColor;      // 0x2A28
    long handLightTime;             // 0x2A38
    float handLightReach;           // 0x2A40: grows to the radius when the light goes on
    int unknown2A44[7];
    float farLimit;                 // 0x2A60
    int unknown2A64[2126];
    VIRaster *raster;               // 0x4B9C
};

int VIScene::InitTimeOfDay()
{
    int i;

    hours[0].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[1].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[2].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[3].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[4].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[5].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[6].ambient[0] = VIColor32(85, 85, 85, 0);
    hours[7].ambient[0] = VIColor32(85, 85, 85, 0);
    hours[8].ambient[0] = VIColor32(95, 95, 95, 0);
    hours[9].ambient[0] = VIColor32(100, 100, 100, 0);
    hours[10].ambient[0] = VIColor32(100, 100, 100, 0);
    hours[11].ambient[0] = VIColor32(102, 102, 102, 0);
    hours[12].ambient[0] = VIColor32(102, 102, 102, 0);
    hours[13].ambient[0] = VIColor32(100, 100, 100, 0);
    hours[14].ambient[0] = VIColor32(100, 100, 100, 0);
    hours[15].ambient[0] = VIColor32(100, 100, 100, 0);
    hours[16].ambient[0] = VIColor32(95, 95, 95, 0);
    hours[17].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[18].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[19].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[20].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[21].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[22].ambient[0] = VIColor32(75, 75, 100, 0);
    hours[23].ambient[0] = VIColor32(75, 75, 100, 0);

    hours[0].sun[0] = VIColor32(70, 0, 190, 0);
    hours[1].sun[0] = VIColor32(80, 0, 220, 0);
    hours[2].sun[0] = VIColor32(85, 0, 240, 0);
    hours[3].sun[0] = VIColor32(90, 0, 255, 0);
    hours[4].sun[0] = VIColor32(120, 55, 240, 0);
    hours[5].sun[0] = VIColor32(170, 55, 240, 0);
    hours[6].sun[0] = VIColor32(255, 175, 55, 0);
    hours[7].sun[0] = VIColor32(255, 210, 100, 0);
    hours[8].sun[0] = VIColor32(255, 248, 160, 0);
    hours[9].sun[0] = VIColor32(255, 250, 200, 0);
    hours[10].sun[0] = VIColor32(255, 250, 210, 0);
    hours[11].sun[0] = VIColor32(255, 250, 230, 0);
    hours[12].sun[0] = VIColor32(255, 250, 240, 0);
    hours[13].sun[0] = VIColor32(255, 250, 230, 0);
    hours[14].sun[0] = VIColor32(255, 250, 210, 0);
    hours[15].sun[0] = VIColor32(255, 250, 200, 0);
    hours[16].sun[0] = VIColor32(255, 248, 160, 0);
    hours[17].sun[0] = VIColor32(255, 210, 100, 0);
    hours[18].sun[0] = VIColor32(255, 175, 55, 0);
    hours[19].sun[0] = VIColor32(170, 55, 240, 0);
    hours[20].sun[0] = VIColor32(120, 55, 240, 0);
    hours[21].sun[0] = VIColor32(90, 0, 255, 0);
    hours[22].sun[0] = VIColor32(85, 0, 240, 0);
    hours[23].sun[0] = VIColor32(80, 0, 220, 0);

    for (i = 0; i < 24; i++)
        hours[i].fog[0] = hours[i].sun[0];
    for (i = 0; i < 24; i++) {
        hours[i].ambient[1] = hours[i].ambient[0];
        hours[i].ambient[1] *= 0.9f;
        hours[i].ambient[1].g = hours[i].ambient[1].b = hours[i].ambient[1].r;
        float noon = Abs((i - 12) / 12.0f);
        float light = (1.0f - noon) * 0.7f;
        light = light > 0.2f ? light : 0.2f;
        hours[i].sun[1] = VIColor32F(0.0f, 0.0f, 0.0f, 0.0f);
        hours[i].fog[1] = VIColor32F(light, light, light, 0.0f);
    }
    for (i = 0; i < 24; i++) {
        float angle = i * (1.0f / 24.0f * 360.0f);
        angle = angle * (3.1415927f / 180.0f);
        float s = sinf(angle);
        float c = cosf(angle);
        hours[i].sunDirection.Set(-s, c, 0.0f);
    }
    hour = 10.0f;
    return 0;
}

int VIScene::SetupTimeOfDayLights(VICamera &camera, VITerrainProfileBlend &blend)
{
    VIColor32F ambient;
    VIEmitterQuery query;
    VISphere sphere;
    VISceneEmitterQueryVars vars;
    VIRasterPointLight light;
    VIRasterDirLight sun;
    VIColor32F color[2];
    float overcast = atmosphere.GetOvercastInterp();
    int from = (int)hour;
    int to = from + 1;
    if (to == 24)
        to = 0;
    float t = hour - from;
    float density = world.profiles[blend.profiles[0]].density * blend.weights[0];
    density += world.profiles[blend.profiles[1]].density * blend.weights[1];
    density += world.profiles[blend.profiles[2]].density * blend.weights[2];
    density += world.profiles[blend.profiles[3]].density * blend.weights[3];
    float amount = overcast * density;
    color[0] = hours[to].ambient[0];
    color[0].ScaleAbout(hours[from].ambient[0], t);
    color[1] = hours[to].ambient[1];
    color[1].ScaleAbout(hours[from].ambient[1], t);
    ambient = color[1];
    ambient.ScaleAbout(color[0], amount);
    raster->SetAmbient(ambient);
    raster->EnableAmbient(1);

    color[0] = hours[to].sun[0];
    color[0].ScaleAbout(hours[from].sun[0], t);
    color[1] = hours[to].sun[1];
    color[1].ScaleAbout(hours[from].sun[1], t);
    sun.color = color[1];
    sun.color.ScaleAbout(color[0], amount);
    sun.direction = hours[to].sunDirection;
    sun.direction -= hours[from].sunDirection;
    sun.direction *= t;
    sun.direction += hours[from].sunDirection;
    sun.direction.Normalize();
    float lightning;
    if (atmosphere.GetLightning(&lightning)) {
        VIColor32F flash = sun.color;
        flash.r += (1.0f - flash.r) * (lightning * 0.9f) * outdoors;
        flash.g += (1.0f - flash.g) * (lightning * 0.9f) * outdoors;
        flash.b += (1.0f - flash.b) * lightning * outdoors;
        sun.color = flash;
        sun.direction = hours[10].sunDirection;
    }
    raster->SetSunLight(camera.view, sun);
    raster->EnableSunLight(1);
    sunColor = sun.color;
    raster->EnableAllDirLights(0);

    if (raster->MaxPointLights() > 0) {
        for (int i = 0; i < raster->MaxPointLights(); i++)
            raster->EnablePointLight(i, 0);
        raster->EnableTessellation(0);
        if (handLightMode < 2) {
            float step = time - handLightTime > 0 ? (time - handLightTime) * 0.002f : 0.0f;
            if (handLightMode == 1 || hour < 6.0f || hour > 16.0f || (atmosphere.Rain() > 0.0f && outdoors > 0.05f && overcast > 0.5f))
                handLightReach += step;
            else
                handLightReach -= step;
            float reach = handLightReach > 0.0f ? handLightReach : 0.0f;
            reach = reach > handLightRadius ? handLightRadius : reach;
            handLightReach = reach;
            if (handLightReach > 0.0f) {
                light.position = handLightPosition;
                light.radius = handLightReach;
                light.color = handLightColor;
                raster->SetPointLight(0, camera.view, light);
                raster->EnablePointLight(0, 1);
                raster->EnableTessellation(1);
            }
            handLightTime = time;
        }
        if (raster->MaxPointLights() >= 2) {
            query.Init(raster->MaxPointLights() - 1, VISPRITE_POINTLIGHT);
            vars.pass = 0;
            vars.scene = this;
            vars.camera = &camera;
            vars.sphere.c = camera.position;
            vars.sphere.r = 500.0f;
            vars.query = &query;
            if (world.QueryEmitters(vars) < 0)
                return -1;
            int n = 1;
            for (int i = query.Begin(); i != query.End(); i = query.Next(i)) {
                VIPointLightSprite *sprite = (VIPointLightSprite *)sprites[query[i].sprite];
                light.position.Set(0.0f, 0.0f, 0.0f);
                light.radius = sprite->radius;
                light.color = sprite->GetColor();
                raster->SetPointLight(n, query[i].matrix, light);
                raster->EnablePointLight(n, 1);
                n++;
            }
        }
        pass++;
    }
    return 0;
}

int VIScene::SetupTimeOfDayFog(VITerrainProfileBlend &blend, unsigned int flags)
{
    VIColor32F color;
    VIColor32F fog[2];
    float nearClip, farClip;
    VIColor32F tint;
    float overcast = atmosphere.GetOvercastInterp();
    int from = (int)hour;
    int to = from + 1;
    if (to == 24)
        to = 0;
    float t = hour - from;
    CalcTimeOfDayClipPlanes(blend, nearClip, farClip);
    if (flags & 1) {
        tint = sunColor;
        tint.Max(0.4f);
        color.Set(0.0f, tint.g * 0.5f, tint.b, tint.a);
        nearClip = 0.0f;
        farClip = farClip < 20.0f ? farClip : 20.0f;
    } else if (flags & 4) {
        color.Set(1.0f, 0.0f, 0.0f, 1.0f);
        nearClip = 0.0f;
        farClip = farClip < 20.0f ? farClip : 20.0f;
    } else if (flags & 2) {
        tint = sunColor;
        tint.Max(0.4f);
        color.Set(0.18f, 0.56f, 0.313f, 1.0f);
        color *= tint;
        nearClip = 0.0f;
        farClip = farClip < 20.0f ? farClip : 20.0f;
    } else if (flags & 8) {
        tint = sunColor;
        tint.Max(0.4f);
        color = VIColor32(70, 65, 50);
        color *= tint;
        nearClip = 0.0f;
        farClip = farClip < 5.0f ? farClip : 5.0f;
    } else {
        tint.Mul(world.profiles[blend.profiles[0]].color, blend.weights[0]);
        tint.AddScaled(world.profiles[blend.profiles[1]].color, blend.weights[1]);
        tint.AddScaled(world.profiles[blend.profiles[2]].color, blend.weights[2]);
        tint.AddScaled(world.profiles[blend.profiles[3]].color, blend.weights[3]);
        fog[0] = hours[to].fog[0];
        fog[0].ScaleAbout(hours[from].fog[0], t);
        fog[1] = hours[to].fog[1];
        fog[1].ScaleAbout(hours[from].fog[1], t);
        color = fog[1];
        color.ScaleAbout(fog[0], overcast);
        color *= tint;
    }
    farClip = farClip > farLimit ? farLimit : farClip;
    raster->SetFog(1, nearClip, farClip, color);
    return 0;
}

int VIScene::SetupTimeOfDaySky(VITerrainProfileBlend &blend)
{
    VIColor32F color;
    VIColor32 skyColor;
    VIColor32F tint;
    VIColor32 unused;
    VIColor32F fog[2];
    float overcast = atmosphere.GetOvercastInterp();
    int from = (int)hour;
    int to = from + 1;
    if (to == 24)
        to = 0;
    float t = hour - from;
    tint.Mul(world.profiles[blend.profiles[0]].color, blend.weights[0]);
    tint.AddScaled(world.profiles[blend.profiles[1]].color, blend.weights[1]);
    tint.AddScaled(world.profiles[blend.profiles[2]].color, blend.weights[2]);
    tint.AddScaled(world.profiles[blend.profiles[3]].color, blend.weights[3]);
    fog[0] = hours[to].fog[0];
    fog[0].ScaleAbout(hours[from].fog[0], t);
    fog[1] = hours[to].fog[1];
    fog[1].ScaleAbout(hours[from].fog[1], t);
    color = fog[1];
    color.ScaleAbout(fog[0], overcast);
    color *= tint;
    skyColor = color;
    atmosphere.SetSkyColor(*this, skyColor);
    float lavastorm = world.profiles[blend.profiles[0]].lavastorm * blend.weights[0];
    lavastorm += world.profiles[blend.profiles[1]].lavastorm * blend.weights[1];
    lavastorm += world.profiles[blend.profiles[2]].lavastorm * blend.weights[2];
    lavastorm += world.profiles[blend.profiles[3]].lavastorm * blend.weights[3];
    atmosphere.SetLavastormIntensity(lavastorm);
    return 0;
}

int VIScene::SetupTimeOfDay(VICamera &camera, VITerrainProfileBlend &blend, unsigned int flags)
{
    SetupTimeOfDayLights(camera, blend);
    SetupTimeOfDayFog(blend, flags);
    SetupTimeOfDaySky(blend);
    return 0;
}
