// VISkinSprite: a sprite whose vertices follow the bones of a VIHSprite.
#ifndef VISKINSPRITE_H
#define VISKINSPRITE_H

#include "visprite.h"

class VISkinSprite : public VISprite {
public:
    VISkinSprite();
    virtual ~VISkinSprite();
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int SetVisible(int visible);
    int GetMaterialPal() const;
    int SetMaterialPal(int palette, VIRaster &raster, VIDictionary &dictionary);

    int flags;                  // 0x40: 1 hidden
    int primBuffer;             // 0x44: -1 for none
    int materialPal;            // 0x48
};

#endif
