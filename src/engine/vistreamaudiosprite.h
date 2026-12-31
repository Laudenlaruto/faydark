// VIStreamAudioSprite: a place from which a sound file is played.
#ifndef VISTREAMAUDIOSPRITE_H
#define VISTREAMAUDIOSPRITE_H

#include "visprite.h"

class VIStreamAudioSprite : public VISprite {
public:
    VIStreamAudioSprite();
    virtual ~VIStreamAudioSprite();
    virtual int GetInstType(VIScene &scene) const;
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &matrix, VIEmitterQuery &query);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int Init(const VIBBox &box);
    int ClampScale(VIMatrix44 &matrix);
    int IsLooping() const;
    int GetPriority() const;
    const char *GetRelativePathname() const;

    int looping;                // 0x40
    int priority;               // 0x44
    char name[128];             // 0x48
};

#endif
