// VINameSprite: a name over a head. They are drawn after everything else, where they do not cover each other.
#ifndef VINAMESPRITE_H
#define VINAMESPRITE_H

#include "visprite.h"
#include "vicolor.h"

class VINameSprite : public VISprite {
public:
    struct NameDefer {
        float depth;            // 0x00
        int font;               // 0x04
        char name[32];          // 0x08
        VIColor32F color;       // 0x28
        VIRect rect;            // 0x38: of the screen
        VIMatrix44 matrix __attribute__((aligned(16)));     // 0x50
    };

    VINameSprite();
    virtual ~VINameSprite();
    virtual int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    virtual int Copy(VIScene &scene, VIRaster *raster, VISoundDevice *sound, VICollide &collide, int hold);
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
    int Init(const char *newName, int newFont, const VIColor32F &newColor, VIRaster *raster);
    int Clear();
    int SetName(const char *text);
    int SetColor(const VIColor32F &newColor);
    static int RasterDeferred(VIRaster &raster);

    static int NumNameDefers;
    static NameDefer NameDefers[24];

    int font;                   // 0x40
    char name[32];              // 0x44
    VIColor32F color;           // 0x64
};

#endif
