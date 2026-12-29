// VICamera::Init. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

extern "C" float tanf(float angle);

#define PI 3.14159265f

class VIRaster {
public:
    void Frustum(VIMatrix44 &matrix, float left, float right, float bottom, float top, float nearClip, float farClip);
};

class VICamera {
public:
    int Init(VIRaster &raster, const VIVect3 &at, const VIVect3 &direction, float fov, float aspect, float nearClip, float farClip);
    int CalcAxes(const VIVect3 &direction, VIVect3 &x, VIVect3 &y, VIVect3 &z);
    int Update(const VIVect3 &at, VIVect3 &x, VIVect3 &y, VIVect3 &z, VIMatrix44 &matrix);

    float nearClip;             // 0x00
    float farClip;              // 0x04
    VIVect3 direction;          // 0x08
    float fov;                  // 0x14: from the top to the bottom, in degrees
    float aspect;               // 0x18
};

int VICamera::Init(VIRaster &raster, const VIVect3 &at, const VIVect3 &direction, float newFov, float newAspect, float newNear, float newFar)
{
    VIMatrix44 projection;
    VIVect3 x;
    VIVect3 y;
    VIVect3 z;
    float slope = tanf(newFov * (PI / 180.0f) * 0.5f);
    float bottom = slope * newNear;
    float top = -slope * newNear;
    raster.Frustum(projection, top * newAspect, bottom * newAspect, bottom, top, newNear, newFar);
    nearClip = newNear;
    farClip = newFar;
    fov = newFov;
    aspect = newAspect;
    CalcAxes(direction, x, y, z);
    if (Update(at, x, y, z, projection) < 0)
        return -1;
    return 0;
}
