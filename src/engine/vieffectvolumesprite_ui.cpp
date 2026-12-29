// VIEffectVolumeSprite: the picture that stands for it in the editor's view. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

class VIPickSegment;
class VISceneFilter;
class VICamera;

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
    void SetModelView(const VIMatrix44 &matrix);
};

class VIScene {
public:
    int GetStreamAudioUISprite();
    int RasterUISprite(VICamera &camera, int sprite, unsigned int flags);
    int PickSprite(VIPickSegment &segment, VISceneFilter &filter, int sprite);
};

class VIEffectVolumeSprite {
public:
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
};

int VIEffectVolumeSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    if (scene.GetStreamAudioUISprite() != -1) {
        VIMatrix44 matrix;
        sceVu0CopyMatrix(&matrix, &raster.GetModelView());
        raster.SetModelView(matrix);
        return scene.PickSprite(segment, filter, scene.GetStreamAudioUISprite());
    }
    return 0;
}
