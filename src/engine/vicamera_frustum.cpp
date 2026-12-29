// VICamera::CalcFrustum: the corners of what the camera sees. The classes are partial.
#define VIVECT4_PROJECT
#include "vimath.h"

VIVect4 operator*(const VIVect4 &v, const VIMatrix44 &m);

class VIFrustum {
public:
    int CalcPlanes();

    VIVect3 vertices[8];
};

class VICamera {
public:
    int CalcFrustum(const VIMatrix44 &fromScreen, const VIMatrix44 &toWorld);

    int unknown0[76];
    VIFrustum frustum;          // 0x130
};

int VICamera::CalcFrustum(const VIMatrix44 &fromScreen, const VIMatrix44 &toWorld)
{
    VIVect4 corner;

    corner.Set(-1.0f, 1.0f, -1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[0]);

    corner.Set(1.0f, 1.0f, -1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[1]);

    corner.Set(1.0f, -1.0f, -1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[2]);

    corner.Set(-1.0f, -1.0f, -1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[3]);

    corner.Set(-1.0f, 1.0f, 1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[4]);

    corner.Set(1.0f, 1.0f, 1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[5]);

    corner.Set(1.0f, -1.0f, 1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[6]);

    corner.Set(-1.0f, -1.0f, 1.0f, 1.0f);
    corner = corner * fromScreen;
    corner *= 1.0f / corner[3];
    toWorld.Mul(corner, frustum.vertices[7]);

    frustum.CalcPlanes();
    return 0;
}
