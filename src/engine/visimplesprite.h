// VISimpleSprite: a sprite of one primitive buffer that does not move by itself.
#ifndef VISIMPLESPRITE_H
#define VISIMPLESPRITE_H

#include "visprite.h"

class VISimpleSprite : public VISprite {
public:
    VISimpleSprite();
    virtual ~VISimpleSprite();
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryIntersection(const VIBBox &box, VIQueryTriList &list, const VIMatrix44 &matrix, VIScene &scene);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;
    int SetMaterialPal(int palette, VIDictionary &dictionary, VIRaster &raster);
    int SetMaterialPalDither(int dither, VIRaster &raster);

    int primBuffer;             // 0x40: -1 for none
    int collBuffer;             // 0x44
    int materialPal;            // 0x48
};

#endif
