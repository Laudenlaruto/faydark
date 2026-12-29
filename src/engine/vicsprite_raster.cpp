// VICSprite::Raster. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

class VICamera;
class VIScene;

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
};

class VIHSprite {
public:
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
};

class VICSprite : public VIHSprite {
public:
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    int ProcessWeaponTrails(VICamera &camera, VIScene &scene, VIMatrix44 &modelView);
    int UpdateParticleEmitters(VICamera &camera, VIScene &scene, VIRaster &raster, VIMatrix44 &modelView);
};

int VICSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    VIMatrix44 modelView;
    sceVu0CopyMatrix(&modelView, &raster.GetModelView());
    int result = VIHSprite::Raster(camera, scene, raster, flags);
    ProcessWeaponTrails(camera, scene, modelView);
    UpdateParticleEmitters(camera, scene, raster, modelView);
    return result;
}
