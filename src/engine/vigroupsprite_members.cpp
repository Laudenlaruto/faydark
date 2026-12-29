// VIGroupSprite: what is done for each of its members, at its place in the group. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

class VIPickSegment;
class VISceneFilter;
class VICamera;
class VICollSphere;
class VICollRay;
class VIQueryTriList;
class VIScene;

struct VIEmitterQuery {
    int unknown0[3];
    int sprite;                 // 0x0C
};

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
    void SetModelView(const VIMatrix44 &matrix);
};

class VICollide {
public:
    const VIMatrix44 &GetWorld() const;
    int SetWorld(const VIMatrix44 &matrix);
};

class VISprite {
public:
    int unknown0[15];

    virtual ~VISprite();        // the table is at 0x3C
    virtual int NeedsCopy(VIScene &scene);
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene);
};

class VIScene {
public:
    VISprite *Sprite(int index);
    int RasterSprite(VICamera &camera, int sprite, unsigned int flags);
};

class VIGroupSprite : public VISprite {
public:
    struct Member {
        int sprite;             // 0x00
        VIVect3 position;       // 0x04
        float scale;            // 0x10
        VIVect3 hpr;            // 0x14
    };

    virtual ~VIGroupSprite();
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);
    int QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene);

    int count;                  // 0x40
    Member members[5];          // 0x44
};

int VIGroupSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    VIMatrix44 world;
    VIMatrix44 local;
    VIMatrix44 place;
    int result = 0;
    sceVu0CopyMatrix(&world, &raster.GetModelView());
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        raster.SetModelView(place);
        if (scene.RasterSprite(camera, members[i].sprite, flags))
            result = 1;
    }
    return result;
}

int VIGroupSprite::Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    VIMatrix44 world;
    VIMatrix44 local;
    VIMatrix44 place;
    sceVu0CopyMatrix(&world, &collide.GetWorld());
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        collide.SetWorld(place);
        if (scene.Sprite(members[i].sprite)->Collide(sphere, filter, scene, collide))
            return 1;
    }
    return 0;
}

int VIGroupSprite::Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    VIMatrix44 world;
    VIMatrix44 local;
    VIMatrix44 place;
    sceVu0CopyMatrix(&world, &collide.GetWorld());
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        collide.SetWorld(place);
        if (scene.Sprite(members[i].sprite)->Collide(ray, filter, scene, collide))
            return 1;
    }
    return 0;
}

int VIGroupSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    VIMatrix44 world;
    VIMatrix44 local;
    VIMatrix44 place;
    sceVu0CopyMatrix(&world, &raster.GetModelView());
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        raster.SetModelView(place);
        if (scene.Sprite(members[i].sprite)->Pick(segment, filter, scene, raster))
            return 1;
    }
    return 0;
}

int VIGroupSprite::QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query)
{
    VIMatrix44 local;
    VIMatrix44 place;
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        query.sprite = members[i].sprite;
        if (scene.Sprite(members[i].sprite)->QueryEmitters(scene, place, query) < 0)
            return -1;
    }
    return 0;
}

int VIGroupSprite::QueryIntersection(const VIBBox &box, VIQueryTriList &triangles, const VIMatrix44 &world, VIScene &scene)
{
    VIMatrix44 local;
    VIMatrix44 place;
    for (int i = 0; i < count; i++) {
        local.Transform(members[i].position, members[i].scale, members[i].hpr);
        place.Mul(local, world);
        if (scene.Sprite(members[i].sprite)->QueryIntersection(box, triangles, place, scene) < 0)
            return -1;
    }
    return 0;
}
