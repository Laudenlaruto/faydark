// VIAtmosphere: the sky, the stars and the weather (srs/VIAtmosphere). The classes are partial.
#ifndef VIATMOSPHERE_H
#define VIATMOSPHERE_H

#include "vimath.h"

extern "C" {
int rand(void);
float sinf(float x);
float cosf(float x);
}

class VIColor32F {
public:
    float r, g, b, a;

    VIColor32F() { r = 0.0f; g = 0.0f; b = 0.0f; a = 0.0f; }
    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

// 0 to 255 each
class VIColor32 {
public:
    unsigned char r, g, b, a;

    VIColor32() {}
    VIColor32(unsigned char ar, unsigned char ag, unsigned char ab, unsigned char aa) { r = ar; g = ag; b = ab; a = aa; }
#ifdef VIATMOSPHERE_LIGHTNING
    unsigned char &operator[](int i) { return (&r)[i]; }
#endif
#ifdef VIATMOSPHERE_SKYCOLOR
    unsigned char &Alpha() { return a; }
#endif
};

class VILNode {
public:
#ifdef VIATMOSPHERE_INIT
    VILNode();
#endif
    void Remove();

    VILNode *next, *previous;
    int unknown8[2];
};

class VILList {
public:
    void Init();
    void AddTail(VILNode *node);
    VILNode *RemHead();

    VILNode *head, *tail, *last;
};

// A square that faces the camera.
struct VIBillboard {
    VIVect3 position;           // 0x00
    int flags;                  // 0x0C
    float width;                // 0x10
    float height;               // 0x14
    int unknown18[2];
    VIColor32F color;           // 0x20

    void SetColor(const VIColor32F &c) { color = c; }
    void SetColor(float r, float g, float b, float a) { color = VIColor32F(r, g, b, a); }
};

class VIRaster;
class VIDictionary;
enum VIResourceType {};
#ifdef VIATMOSPHERE_INIT
enum VIAlphaBlendMode { VIALPHABLEND_1 = 1, VIALPHABLEND_3 = 3 };
enum VIMaterialFillType { VIMATERIALFILL_0 };
#else
enum VIAlphaBlendMode { VIALPHABLEND_3 = 3 };
#endif
enum VISOUNDCLASS { VISOUNDCLASS_0 };

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
};

class VIMaterial {
public:
#ifdef VIATMOSPHERE_INIT
    int Init(int layers);
    int SetLayerFillType(int layer, VIMaterialFillType type);
    int SetLayerModulate(int layer, int modulate);
#endif
    int SetDither(int on);
    int SetZTest(int on);
    int SetZWrite(int on);
    int GetLayerTexture(int layer);
    int SetLayerTexture(int layer, int texture, VIRaster &raster, VIDictionary &dictionary);
    int SetLayerTextureLODBias(int layer, float bias);
    int SetLayerBlendMode(int layer, VIAlphaBlendMode mode);
    VIColor32 GetLayerColor(int layer) const;
    int SetLayerColor(int layer, const VIColor32 &color);
    int SetNumLayers(int count, VIRaster &raster, VIDictionary &dictionary);
    int CopyLayer(int from, int to, VIRaster &raster, VIDictionary &dictionary);

    int unknown0[2];
    int layerCount;             // 0x08
};

class VISimpleSprite {
public:
    int GetMaterialPal() const;
};

class VISoundDevice {
public:
    int Play(int sound, int priority, VISOUNDCLASS type);
    void Stop(int handle);
    void SetPan(int handle, float pan);
    void SetVolume(int handle, float volume);
    void SetPitch(int handle, int pitch);
};

class VIRaster {
public:
#ifdef VIATMOSPHERE_INIT
    int CreateMaterial(int hold);
#endif
    VIMaterial *Material(int index);
    int GetMaterialPalSize(int palette);
    VIMaterial *GetMaterialPalEntry(int palette, int index);
    int SetFog(int mode, float start, float end, const VIColor32F &color);
#ifdef VIATMOSPHERE_LIGHTNING
    int ReleaseMaterial(int index, VIDictionary &dictionary);
#endif
    int SetMaterial(int material);
    int SetModelView(const VIMatrix44 &matrix);
    int BeginBillboards(VIBillboard **billboard, int count);
    int EndBillboards();
};

class VIFrustum {
public:
    const VIPlane &Plane(int index) const;

    int unknown0[48];
};

class VICamera {
public:
    int unknown00[2];
    VIVect3 direction;          // 0x08
    int unknown14[2];
    VIVect3 position;           // 0x1C
    int unknown28[2];
    VIMatrix44 view;            // 0x30
    int unknown70[48];
    VIFrustum frustum;          // 0x130
};

class VIParticleAttributes {
public:
    float Lifespan() const;
    void SetLifespan(float value);
    void SetDeltaSpawn(float value);
};

class VIParticleDefinition : public VIParticleAttributes {
};

class VIParticleSystem {
public:
    VIParticleDefinition *ParticleDefinition(int index);
    float DeltaTime() const;

    int unknown0;
};

class VICollRay;
class VIEnvRay;
class VISceneFilter;

class VIScene {
public:
    int Collide(VIEnvRay &ray);
    int Collide(VICollRay &ray, VISceneFilter &filter);

    VISimpleSprite *Sprite(int index);

    int unknown0[338];
    VIParticleSystem particles; // 0x0548
    int unknown54C[4499];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
};

class VIParticleEmitter {
public:
#ifdef VIATMOSPHERE_INIT
    VIParticleEmitter();
    ~VIParticleEmitter();
#endif
    int Create(VIParticleSystem *system, VIParticleDefinition *definition);
    void Destroy();
    void SetLocation(const VIVect3 &location);
    int ParticleCount() const;
    void Update();

#ifdef VIATMOSPHERE_INIT
    int unknown0[24];
    VIMatrix44 space __attribute__((aligned(16)));  // 0x060
    int unknownA0[208];
#else
    int unknown0[248];
#endif
};

class VIAtmosphere {
public:
    struct DROP {
        VIVect3 position;       // 0x00
        VIColor32F color;       // 0x0C
        float floor;            // 0x1C
        int onWater;            // 0x20
    };
    struct STAR {
        VIVect3 position;       // 0x00
        float size;             // 0x0C
    };
    struct FIREBALL : public VILNode {
        VIVect3 from;           // 0x010
        VIVect3 to;             // 0x01C
        float progress;         // 0x028
        float speed;            // 0x02C
        int landed;             // 0x030
        int unknown34[3];
        VIParticleEmitter fire;     // 0x040
        VIParticleEmitter smoke;    // 0x420
    };

#ifdef VIATMOSPHERE_LIGHTNING
    struct SPLASH : public VILNode {
        VIVect3 position;       // 0x010
        float light;            // 0x01C
        int frame;              // 0x020: of 4
    };
#endif
    enum WXTYPE { WX_CLEAR };
    enum SKYTYPE { SKY_0, SKY_1, SKY_2 };

    float ThunderVolume(float volume) const { float v = (1.0f - distance) * volume; v *= (1.0f - effectMix) * intensity; return v; }
    float RainVolume(float volume) const { return volume * ((1.0f - effectMix) * 0.5f); }

#ifdef VIATMOSPHERE_INIT
    int Init(long time, VIRaster &raster, int unused);
    void SetEffectMix(float value);
    void SetLavastormIntensity(float value);
#endif
#ifdef VIATMOSPHERE_LIGHTNING
    void Clear(VIScene &scene);
    int SetSkyColor(VIScene &scene, const VIColor32 &color);
    int GetLightning(float *light);
    void RecomputeLightningPatches();
    void ClearAllFireballs();
#endif
    int SetResources(VIScene &scene);
    int SetWeather(WXTYPE type, const bool now);
    int SetDefaultSky(SKYTYPE type, const bool now);
    void SetIntensity(float value);
    void ClearAllSplashes();
    void ResetLightning();
    void ProcessTransitions(VIScene &scene, float hour, float volume);
    void AddSplash(VIVect3 &at);
    void ProcessWeather(VIScene &scene, VICamera &camera);
    void RenderWeather(VIScene &scene, VICamera &camera);
    void RenderStars(VIScene &scene, VICamera &camera);
    void RenderSplashes(VIScene &scene, VICamera &camera);
    void ProcessLavastorm(VIScene &scene, VICamera &camera);

    VIParticleSystem *particles;    // 0x0000
    float boxSize;              // 0x0004: the drops are in a cube round the camera
    int dropCapacity;           // 0x0008
    DROP *drops;                // 0x000C
    float particleScale;        // 0x0010
    VILList splashes;           // 0x0014
    int splashCount;            // 0x0020
    VILList freeSplashes;       // 0x0024
    void *splashPool;           // 0x0030
    int splashTexture;          // 0x0034
    int splashMaterial;         // 0x0038
    VIVect3 dropOffset;         // 0x003C
    float intensity;            // 0x0048
    float lavastormIntensity;   // 0x004C
    VIVect3 turbulence[2];      // 0x0050
    VIVect3 falling[2];         // 0x0068
    float effectMix;            // 0x0080
    float phase;                // 0x0084
    float dropSizes[2];         // 0x0088: of the second kind and of the first
    float narrower[2];          // 0x0090: how much less when the camera looks up or down
    float lower[2];             // 0x0098
    int dropMaterials[2];       // 0x00A0
    VIVect3 noise[64];          // 0x00A8
    float fallSpeeds[64];       // 0x03A8
    float time;                 // 0x04A8
#ifdef VIATMOSPHERE_INIT
    float frameSeconds[8];      // 0x04AC
#else
    int unknown4AC[8];
#endif
    int active;                 // 0x04CC
    int skyTextures[3];         // 0x04D0
    int starMaterial;           // 0x04DC
    int plane;                  // 0x04E0: one of the next two
    int planes[2];              // 0x04E4
    int sun;                    // 0x04EC
    int corona;                 // 0x04F0
    int moon;                   // 0x04F4
    int unknown4F8[50];
    float sunLight;             // 0x05C0
    int sunShown;               // 0x05C4
#ifdef VIATMOSPHERE_INIT
    long lastTime;              // 0x05C8
    long currentTime;           // 0x05D0
    int unknown5D8[2];
    int unknown5E0[3];
#else
    int unknown5C8[9];
#endif
    int stormy;                 // 0x05EC
    int nextStormy;             // 0x05F0
    int skyTexture;             // 0x05F4
    int nextSkyTexture;         // 0x05F8
    WXTYPE weather;              // 0x05FC
    WXTYPE nextWeather;          // 0x0600
    WXTYPE wantedWeather;        // 0x0604
    float blend;                // 0x0608: 0 when nothing changes
    SKYTYPE sky;                 // 0x060C
    SKYTYPE nextSky;             // 0x0610
    SKYTYPE wantedSky;           // 0x0614
    int unknown618;
    float starLight;            // 0x061C
    float stars[128][4];        // 0x0620: x, y, z and the size
    signed char starPhases[128];    // 0x0E20
    float twinkles[32];         // 0x0EA0
    int starTexture;            // 0x0F20
    float twinkle;              // 0x0F24
    float shootingDelay;        // 0x0F28
    float shooting;             // 0x0F2C: 0 to 1
    VIVect3 shootingFrom;       // 0x0F30
    VIVect3 shootingTo;         // 0x0F3C
    float brightStarLight;      // 0x0F48
    int brightStarTexture;      // 0x0F4C
    int brightStarMaterial;     // 0x0F50
    int unknownF54[3];
    STAR brightStars[14];       // 0x0F60
    int unknown1040[72];
    VILList fireballs;          // 0x1160
    int fireballCount;          // 0x116C
    VILList freeFireballs;      // 0x1170
    FIREBALL *fireballPool;     // 0x117C
    int fireDefinition;         // 0x1180
    int smokeDefinition;        // 0x1184
    int rainSound;              // 0x1188
    int thunderSound;           // 0x118C
    int rain[2];                // 0x1190: left and right
    float thunderDelay;         // 0x1198
    float flashDelay;           // 0x119C
    float flash;                // 0x11A0
    float unknown11A4;
    float distance;             // 0x11A8: of the thunderstorm
};

#endif
