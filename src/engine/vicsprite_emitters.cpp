// VICSprite::UpdateParticleEmitters: the emitters go with the nodes of the body. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"
#define VIARRAY_SIZE
#include "vicontainers.h"

class VIScene {
public:
    long GetTime();
};

class VIRaster;

inline float DistanceSquared(const VIVect3 &a, const VIVect3 &b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}

class VICamera {
public:
    int unknown0[7];
    VIVect3 location;           // 0x1C
    int unknown28[34];
    VIMatrix44 viewToWorld;     // 0xB0
};

class VIParticleEmitter {
public:
    void SetLocation(const VIVect3 &at);
    void SetDirection(const VIMatrix33 &direction);
    void SetDirection(const VIVect3 &direction);
    void SetSpace(const VIMatrix44 &space);
    void Update();
    void Purge();

    int unknown0[248];
};

struct VICSpritePartEmitter {
    int unknown0[4];
    VIParticleEmitter emitter;  // 0x010
    int mode;                   // 0x3F0: 1: for a time only
    int flags;                  // 0x3F4
    int node;                   // 0x3F8
    int inWorld;                // 0x3FC
    int unknown400[2];
    int duration;               // 0x408
    int unknown40C;
    long start;                 // 0x410
    int unknown418[2];
};

struct VIHSpriteNode {
    int unknown0[12];
    VIMatrix44 place;           // 0x30
    int unknown70[36];
};

class VIHSprite {
public:
    int CalcTransAboutCenter(const VIMatrix44 &world, VIScene &scene, VIMatrix44 &result);

    int unknown0[16];
    VIVector<VIHSpriteNode> nodes;      // 0x0040
};

class VICSprite : public VIHSprite {
public:
    int UpdateParticleEmitters(VICamera &camera, VIScene &scene, VIRaster &raster, VIMatrix44 &modelView);

    int unknown4C[81];
    int flags;                          // 0x0190
    int unknown194[1051];
    long emitterTime;                   // 0x1200
    VIArray<VICSpritePartEmitter> emitters;     // 0x1208
};

int VICSprite::UpdateParticleEmitters(VICamera &camera, VIScene &scene, VIRaster &raster, VIMatrix44 &modelView)
{
    VIMatrix44 centered;
    VIMatrix44 place;
    VIVect3 at;
    if (scene.GetTime() != emitterTime) {
        emitterTime = scene.GetTime();
        place.Mul(modelView, camera.viewToWorld);
        CalcTransAboutCenter(place, scene, centered);
        for (int i = 0; i < emitters.Size(); i++) {
            if ((emitters[i].flags & 1) && !(flags & 4))
                continue;
            place.Mul(nodes[emitters[i].node].place, centered);
            at.Set(place.row[3].x, place.row[3].y, place.row[3].z);
            if (DistanceSquared(at, camera.location) > 10000.0f) {
                emitters[i].emitter.Purge();
            } else {
                if (emitters[i].inWorld)
                    emitters[i].emitter.SetLocation(at);
                else
                    emitters[i].emitter.SetLocation(VIVect3(0.0f, 0.0f, 0.0f));
                if (emitters[i].inWorld) {
                    VIMatrix33 direction;
                    direction.row[0][0] = place.row[0][0];
                    direction.row[0][1] = place.row[0][1];
                    direction.row[0][2] = place.row[0][2];
                    direction.row[1][0] = place.row[1][0];
                    direction.row[1][1] = place.row[1][1];
                    direction.row[1][2] = place.row[1][2];
                    direction.row[2][0] = place.row[2][0];
                    direction.row[2][1] = place.row[2][1];
                    direction.row[2][2] = place.row[2][2];
                    emitters[i].emitter.SetDirection(direction);
                } else {
                    emitters[i].emitter.SetDirection(VIVect3(0.0f, 0.0f, 1.0f));
                    emitters[i].emitter.SetSpace(place);
                }
                if (emitters[i].mode != 1 || emitters[i].start + emitters[i].duration >= scene.GetTime())
                    emitters[i].emitter.Update();
            }
        }
    }
    return 0;
}
