// VIScene: what is asked of its sprites and actors. The classes are partial.
#include "vicontainers.h"

class VIScene;
class VIRaster;
class VISoundDevice;
class VICollide;
class VICollSphere;
class VICollRay;
class VIPickSegment;
class VIBBox;
class VIMatrix44;
class VIQueryTriList;

class VISceneFilter {
public:
    int f0;
    int node;                   // 0x04
    int sprite;                 // 0x08
    int triangle;               // 0x0C
};

class VISpriteBase {
public:
    char pad0[60];
    virtual ~VISpriteBase();    // vtable at 0x3C
};

class VISprite : public VISpriteBase {
public:
    virtual int Raster();
    virtual int Update();
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster *raster);
    virtual int f7();
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &transform, VIScene &scene);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int from);
};

struct VIActor {
    char pad0[64];
    unsigned int flags;         // 0x40
    char pad44[104 - 68];
    int loading;                // 0x68
    char pad6C[160 - 108];
};

class VILoader {
public:
    int Release(int handle, VIScene &scene);
};

struct VISceneStreamVars {
    char pad0[24];
    VILoader *loader;           // 0x18
};

class VIScene {
public:
    int CopySprite(int index, int from);
    int SetTimeOfDay(float hour);
    int CollideSprite(VICollSphere &sphere, VISceneFilter &filter, int index);
    int CollideSprite(VICollRay &ray, VISceneFilter &filter, int index);
    int PickSprite(VIPickSegment &segment, VISceneFilter &filter, int index);
    int QueryIntersectionSprite(int index, VIBBox &box, const VIMatrix44 &transform, VIQueryTriList &list);
    int RemoveAllActors();
    int UpdateAllActors();
    int UpdateActors();
    int RemoveActor(int actor);
    int UpdateActor(int actor);
    int StreamInCompleteActor(int actor, VISceneStreamVars &vars);
    int StreamHaltStaticActor(int actor, VISceneStreamVars &vars);

    char pad0[972];
    VIList<VIActor> actors;     // 0x03CC
    char pad3D8[996 - 984];
    VIPool<VISprite *> sprites; // 0x03E4
    char pad3FC[1100 - 1020];
    int updateCount;            // 0x044C
    VIArray<int> updates;       // 0x0450
    char pad458[8160 - 1112];
    float hour;                 // 0x1FE0
    char pad1FE4[19356 - 8164];
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
    VICollide *collide;         // 0x4BA4
};

int VIScene::CopySprite(int index, int from)
{
    return sprites[index]->Copy(*this, raster, sound, *collide, from);
}

int VIScene::SetTimeOfDay(float newHour)
{
    newHour = newHour < 0.0f ? 0.0f : newHour;
    newHour = newHour > 23.99999f ? 23.99999f : newHour;
    hour = newHour;
    return 0;
}

int VIScene::CollideSprite(VICollSphere &sphere, VISceneFilter &filter, int index)
{
    int hit = sprites[index]->Collide(sphere, filter, *this, *collide);
    if (hit) {
        filter.node = -1;
        filter.sprite = index;
        filter.triangle = -1;
    }
    return hit;
}

int VIScene::CollideSprite(VICollRay &ray, VISceneFilter &filter, int index)
{
    int hit = sprites[index]->Collide(ray, filter, *this, *collide);
    if (hit) {
        filter.node = -1;
        filter.sprite = index;
        filter.triangle = -1;
    }
    return hit;
}

int VIScene::PickSprite(VIPickSegment &segment, VISceneFilter &filter, int index)
{
    int hit = sprites[index]->Pick(segment, filter, *this, raster);
    if (hit) {
        filter.node = -1;
        filter.sprite = index;
        filter.triangle = -1;
    }
    return hit;
}

int VIScene::QueryIntersectionSprite(int index, VIBBox &box, const VIMatrix44 &transform, VIQueryTriList &list)
{
    return sprites[index]->QueryIntersection(box, list, transform, *this);
}

int VIScene::RemoveAllActors()
{
    for (int i = actors.Begin(); i != actors.End(); i = actors.Next(i))
        RemoveActor(i);
    return 0;
}

int VIScene::UpdateAllActors()
{
    for (int i = actors.Begin(); i != actors.End(); i = actors.Next(i)) {
        if (UpdateActor(i) < 0)
            return -1;
    }
    return 0;
}

int VIScene::UpdateActors()
{
    for (int i = 0; i < updateCount; i++) {
        if (UpdateActor(updates[i]) < 0)
            return -1;
    }
    updateCount = 0;
    return 0;
}

int VIScene::StreamInCompleteActor(int actor, VISceneStreamVars &)
{
    ((VIActor *)actor)->flags &= ~4;
    updates[updateCount] = actor;
    updateCount++;
    return 0;
}

int VIScene::StreamHaltStaticActor(int index, VISceneStreamVars &vars)
{
    VIActor *actor = (VIActor *)index;
    if (actor->loading != -1) {
        if (vars.loader->Release(actor->loading, *this) < 0)
            return -1;
        actor->loading = -1;
    }
    return 0;
}
