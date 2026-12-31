// VISprite: what the actors of a scene show; the kinds of sprites (srs/VISimpleSprite, srs/VISkinSprite ...) come from it.
// viscene.h still has a copy of its own: do not include both.
#ifndef VISPRITE_H
#define VISPRITE_H

#include "vimath.h"
#include "vidictionary.h"

class VICamera;
class VICollide;
class VICollRay;
class VICollSphere;
class VIEmitterQuery;
class VIPickSegment;
class VIQueryTriList;
class VIRaster;
class VIScene;
class VISceneFilter;
class VISoundDevice;

enum VISpriteType {
    VISPRITE_SIMPLE = 1, VISPRITE_POINT, VISPRITE_SKIN, VISPRITE_HSPRITE, VISPRITE_CSPRITE, VISPRITE_NAME, VISPRITE_LOD, VISPRITE_LIGHT,
    VISPRITE_SOUND, VISPRITE_PARTICLE, VISPRITE_GROUP, VISPRITE_STREAMAUDIO, VISPRITE_FLORA, VISPRITE_EFFECTVOLUME
};

class VISprite : public VIResource {
public:
    VISprite();
    int GetType();
    VIBBox *GetBBox();
    VISphere *GetBSphere();
    float GetOffDist();

    void CopyBounds(const VISprite &sprite)
    {
        bounds = sprite.bounds;
        sphere = sprite.sphere;
        range = sprite.range;
        type = sprite.type;
    }

    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float range;                // 0x30: seen from this far
    VISpriteType type;          // 0x34
    int shared;                 // 0x38: another sprite it holds, or -1

    // The table is at 0x3C.
    virtual ~VISprite();
    virtual int GetInstType(VIScene &scene) const;  // 1 if every actor must have one of its own
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &matrix, VIEmitterQuery &query);
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &matrix, VIScene &scene);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
};

#endif
