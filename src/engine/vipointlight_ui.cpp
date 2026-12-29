// VIPointLight: the picture that stands for a light in the editor's view. The classes are partial.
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
    int GetLightUISprite();
    int RasterUISprite(VICamera &camera, int sprite, unsigned int flags);
    int PickSprite(VIPickSegment &segment, VISceneFilter &filter, int sprite);
};

class VIPointLight {
public:
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    void ClampScale(VIMatrix44 &matrix);
};

int VIPointLight::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    if (scene.GetLightUISprite() != -1) {
        VIMatrix44 matrix;
        sceVu0CopyMatrix(&matrix, &raster.GetModelView());
        ClampScale(matrix);
        raster.SetModelView(matrix);
        scene.RasterUISprite(camera, scene.GetLightUISprite(), flags);
    }
    return 0;
}

int VIPointLight::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    if (scene.GetLightUISprite() != -1) {
        VIMatrix44 matrix;
        sceVu0CopyMatrix(&matrix, &raster.GetModelView());
        ClampScale(matrix);
        raster.SetModelView(matrix);
        return scene.PickSprite(segment, filter, scene.GetLightUISprite());
    }
    return 0;
}
