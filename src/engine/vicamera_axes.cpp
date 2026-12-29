// VICamera: pointing it by a direction or by its three axes. The class is partial.
#include "vimath.h"

class VIRaster;

class VICamera {
public:
    int operator()(VIVect3 &at, VIVect3 &direction);
    int operator()(VIVect3 &at, VIVect3 &x, VIVect3 &y, VIVect3 &z);
    int operator()(VIRaster &raster, float aspect);
    int CalcAxes(const VIVect3 &direction, VIVect3 &x, VIVect3 &y, VIVect3 &z);
    int Update(const VIVect3 &at, VIVect3 &x, VIVect3 &y, VIVect3 &z, VIMatrix44 &matrix);
    int Init(VIRaster &raster, const VIVect3 &at, const VIVect3 &direction, float nearClip, float farClip, float fov, float aspect);

    float fov;                  // 0x00
    int unknown4;
    VIVect3 direction;          // 0x08
    float nearClip;             // 0x14
    float farClip;              // 0x18
    VIVect3 location;           // 0x1C
    int unknown28[18];
    VIMatrix44 worldToView;     // 0x70
};

int VICamera::operator()(VIVect3 &at, VIVect3 &newDirection)
{
    VIVect3 x;
    VIVect3 y;
    VIVect3 z;
    CalcAxes(newDirection, x, y, z);
    return Update(at, x, y, z, worldToView) < 0 ? -1 : 0;
}

int VICamera::operator()(VIVect3 &at, VIVect3 &x, VIVect3 &y, VIVect3 &z)
{
    x.Normalize();
    y.Normalize();
    z.Normalize();
    direction = z;
    return Update(at, x, y, z, worldToView) < 0 ? -1 : 0;
}

int VICamera::operator()(VIRaster &raster, float aspect)
{
    return Init(raster, location, direction, nearClip, farClip, fov, aspect);
}
