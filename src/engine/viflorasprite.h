// VIFloraSprite: grass and flowers (srs/VIFloraSprite).
#ifndef VIFLORASPRITE_H
#define VIFLORASPRITE_H

#include "visprite.h"

class VIFloraSprite : public VISprite {
public:
    VIFloraSprite();
    virtual ~VIFloraSprite();
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;
    int SetMaterialPal(int palette, VIDictionary &dictionary, VIRaster &raster);
    int SetMaterialPalDither(int dither, VIRaster &raster);

    int primBuffer;             // 0x40: -1 for none
    int materialPal;            // 0x44
};

#endif
