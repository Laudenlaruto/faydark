// VILODSprite: the sprite for the distance. The classes are partial.
#include "vimath.h"

class VICamera;
class VIScene;
class VISceneFilter;

class VIPickSegment {
public:
    VIVect3 from;               // 0x00
};

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
};

class VISprite {
public:
    int unknown0[15];

    virtual ~VISprite();        // the table is at 0x3C
    virtual int NeedsCopy(VIScene &scene);
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int CollideSphere();
    virtual int CollideRay();
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
};

class VIScene {
public:
    int GetSpriteType(int sprite);
    int GetNextColorBuffer();
    int RasterSprite(VICamera &camera, int sprite, unsigned int flags);
    VISprite *Sprite(int index);
};

class VILODSprite {
public:
    struct Level {
        float distance;         // 0x00: up to here
        int sprite;             // 0x04
    };

    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);

    int unknown0[16];
    int flags;                  // 0x40: 1: not shown
    int count;                  // 0x44
    Level levels[1];            // 0x48
};

int VILODSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int rasterFlags)
{
    VIVect3 at;
    const VIMatrix44 &modelView = raster.GetModelView();
    if (flags & 1)
        return 0;
    at[0] = modelView.row[3][0];
    at[1] = modelView.row[3][1];
    at[2] = modelView.row[3][2];
    float distance = at[0] * at[0] + at[1] * at[1] + at[2] * at[2];
    int i = 0;
    while (levels[i].distance * levels[i].distance < distance && i < count) {
        if (scene.GetSpriteType(levels[i].sprite) == 1)
            scene.GetNextColorBuffer();
        i++;
    }
    if (i != count)
        return scene.RasterSprite(camera, levels[i].sprite, rasterFlags);
    return 0;
}

int VILODSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    VIVect3 at;
    const VIMatrix44 &modelView = raster.GetModelView();
    at[0] = modelView.row[3][0];
    at[1] = modelView.row[3][1];
    at[2] = modelView.row[3][2];
    at -= segment.from;
    float distance = at[0] * at[0] + at[1] * at[1] + at[2] * at[2];
    int i = 0;
    while (levels[i].distance * levels[i].distance < distance && i < count)
        i++;
    if (i != count)
        return scene.Sprite(levels[i].sprite)->Pick(segment, filter, scene, raster);
    return 0;
}
