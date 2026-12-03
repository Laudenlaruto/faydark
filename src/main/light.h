// Lighting (main/Light).
#ifndef LIGHT_H
#define LIGHT_H

#include "item.h"
#include "creature.h"   // sqrtf

// The scene lighting block (0x38 bytes). Field meanings are inferred from lightResetOptionalParams.
struct SceneLights {
    Point3 dir0;                // 0x00
    Point3 dirA;                // 0x0C: primary directional (view space source)
    Point3 dirB;                // 0x18: secondary directional
    unsigned char colA[4];      // 0x24: primary directional colour (a at 0x27 is shared)
    unsigned char colB[4];      // 0x28
    unsigned char colC[4];      // 0x2C
    unsigned char ambient[4];   // 0x30: r, g, b, a
    int pad34;
};

// A light; lights are kept in a 90x90 grid of intrusive lists (cells of 256 units, origin -0x2D00).
struct Light {
    Light *next;                // 0x00
    Light *prev;                // 0x04: previous light, or the grid cell (whose first word is `next`)
    char mode;                  // 0x08: interface mode the light belongs to
    char castsFloorLight;       // 0x09
    short colR;                 // 0x0A
    short colG;                 // 0x0C
    short colB;                 // 0x0E
    short f10;                  // 0x10
    unsigned short worldCol[4]; // 0x12: colour written for world lighting
    char pad1A[0x1C - 0x1A];
    float radius;               // 0x1C
    float intensity;            // 0x20
    float worldRadius;          // 0x24: radius for world lighting (0 = unused)
    float worldDirZ;            // 0x28
    float worldDirW;            // 0x2C: sort key for world lights (>= 1 goes last)
    float x;                    // 0x30
    float y;                    // 0x34
    float z;                    // 0x38
    ~Light();
    Light() {}
    Light(const Light &o);
};

struct Box {
    Point3 min;                 // 0x00
    Point3 max;                 // 0x0C
};

// The part of a world polyset header that lightSetupForWorld reads.
struct ParticleEmitterData;
struct PolysetHeader {
    ParticleEmitterData *emitter;   // 0x00: the state of the particle emitter, for an emitter polyset
    unsigned dynLight;          // 0x04: bit 31 = flag, low bits = number of its dynamic light slot + 1 (0 = none); for an
                                // emitter polyset, its emitter type
    Box box;                    // 0x08: bounding box
    unsigned flags;             // 0x20
    unsigned lightFlags;        // 0x24: bit 0 = lights are directional (use the matrix below)
    int x4, y4, z4;             // 0x28: where the polyset sits, in quarter units (an emitter's position)
    union {
        int dirFlags;           // 0x34: bit 16 = negate x, bit 17 = negate z, bit 18 = swap x/y
        struct {
            short pad34;
            short yaw;          // 0x36: when lightFlags bit 0 is clear
        };
    };
    short pitch;                // 0x38
};

// A GS/VIF packet under construction: words are appended at `cur`.
struct Packet {
    unsigned *cur;              // 0x00
    unsigned *tag;              // 0x04: the last DMA tag written (animLoadIdentityMatricies)
    unsigned *gif;              // 0x08: the GIF tag of the open GS packet (_textureDrawColor)
    unsigned *vif;              // 0x0C: its DIRECT code
};

struct _worldHeader;
extern _worldHeader *world;
float worldQueryLightMap(_worldHeader *header, Point3 pos);

extern Light *lightGrid[];
extern Light *offTheGrid_00486848;

// The lights that shade a character: three (x, y, attenuation) byte triples, then the scene direction.
struct LightResult {
    signed char light[3][3];    // 0x00
    signed char dirX;           // 0x09
    signed char dirY;           // 0x0A
    signed char flags;          // 0x0B
};

extern Light *saveBestList[3];
extern int saveValid;
void lightCharacterShadow(Point3 pos, LightResult *out);

struct Matrix34;
extern SceneLights scene;
extern SceneLights savedScene;
extern float worldCharViewMatrix[16];
extern Point3 worldCameraPos;
void lightVU0StoppedProcessing();
extern Point3 charDirectDir;
extern Point3 charDirectDir2;
extern Matrix34 worldCameraMatrix;
Point3 *matTransform34Vec(Point3 *out, Matrix34 *m, Point3 *in);
void transformSceneLightTask();
extern short charAmbient[4];
extern short charDirect[4];
extern short charDirect2[4];
extern int ambientOnly;
extern int disableVolumetricLighting;
extern int interfaceMode;
extern float globalCharLightScale;
extern const float D_0047FCB8;
extern const float D_0047FCBC;
extern const float D_0047FCC0;
extern float charScaleR;
extern float charScaleG;
extern float charScaleB;

inline int maxInt(int a, int b) { return a > b ? a : b; }

extern const char D_00461DD0[];  // "transformSceneLight"
void engineAddTask(void (*task)(), int priority, char *name, int flags);
void lightInit();
void lightSetSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level);
void lightPushSceneLights(Point3 dir, int r, int g, int b, int a, int ar, int ag, int ab, int aa, int level);
void lightSetColorScale(float r, float g, float b);
void lightResetOptionalParams();
void lightAdd(Light *l);

// Copying a linked light registers the copy in the light grid on its own.
inline Light::Light(const Light &o)
{
    *this = o;
    if (next || prev) {
        next = 0;
        prev = 0;
        lightAdd(this);
    }
}
void lightActivate(Light *l);
void lightDeactivate(Light *l);
void lightUpdatePosition(Light *l);
void lightClear();
void lightPopSceneLights();
void lightSetPrimaryDirectional(Point3 dir, short *color);
void lightSetSecondaryDirectional(Point3 dir, short *color);
void lightGetAmbient(short *out);
void lightSetAmbientOffset(short *offset);
void lightSetAmbientColor(short *color);
void lightSetAmbientOnly();
void lightDisableLocalLights();
void lightDisableVolumetricLighting();
void lightGlobalCharLightScale(float scale);
void lightSetCharLightBoost(float boost);
void findLightsInBox_forWorld(Box box, Light **out, int max);
void findLightsAtPoint(Point3 pos, Light **out, int max);
unsigned lightFloorSprite(Point3 pos);
void lightSetupAmbientAndDirOnly(Packet *pkt, Point3 pos, float scale);
void lightSetupAmbientWorld(Packet *pkt, int level);
void lightSetupAmbientOnly(Packet *pkt);
int lightSetupForWorld(Packet *pkt, PolysetHeader *hdr);
extern const float D_0047FCC4;
void lightSetupNonDirectionalDirectional(Packet *pkt);

#endif
