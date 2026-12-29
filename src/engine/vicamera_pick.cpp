// VICamera: the line and the space behind a place on the screen. The classes are partial.
#define VIMATRIX44_CTOR
#define VIVECT4_PROJECT
#include "vimath.h"

VIVect4 operator*(const VIVect4 &v, const VIMatrix44 &m);

class VIRaster {
public:
    int GetViewport(int &left, int &top, int &right, int &bottom) const;
};

class VIFrustum {
public:
    int CalcPlanes();

    VIVect3 vertices[8];
};

class VICamera {
public:
    int CalcPick(const VIRaster &raster, const VIVect2I &at, float distance, VIVect3 &from, VIVect3 &to) const;
    int CalcPickFrustum(const VIRaster &raster, const VIRect &area, float distance, VIFrustum &frustum) const;

    int unknown0[2];
    VIVect3 direction;          // 0x08
    int unknown14[2];
    VIVect3 location;           // 0x1C
    int unknown28[50];
    VIMatrix44 worldToScreen;   // 0xF0
};

int VICamera::CalcPick(const VIRaster &raster, const VIVect2I &at, float distance, VIVect3 &from, VIVect3 &to) const
{
    int left, top, right, bottom;
    VIVect4 point;
    VIVect3 near;
    VIVect3 far;
    VIVect3 direction;
    VIMatrix44 toWorld;
    if (toWorld.Invert(worldToScreen) < 0)
        return -1;
    if (raster.GetViewport(left, top, right, bottom) < 0)
        return -1;
    float halfWidth = (right - left) * 0.5f;
    float halfHeight = (bottom - top) * 0.5f;

    point[0] = (at[0] - halfWidth) / halfWidth;
    point[1] = (at[1] - halfHeight) / -halfHeight;
    point[2] = -1.0f;
    point[3] = 1.0f;
    point = point * toWorld;
    point *= 1.0f / point[3];
    near[0] = point[0];
    near[1] = point[1];
    near[2] = point[2];

    point[0] = (at[0] - halfWidth) / halfWidth;
    point[1] = (at[1] - halfHeight) / -halfHeight;
    point[2] = 1.0f;
    point[3] = 1.0f;
    point = point * toWorld;
    point *= 1.0f / point[3];
    far[0] = point[0];
    far[1] = point[1];
    far[2] = point[2];

    direction = far;
    direction -= near;
    direction.Normalize();
    from.Set(near[0], near[1], near[2]);
    to.Set(direction[0] * distance + near[0], direction[1] * distance + near[1], direction[2] * distance + near[2]);
    return 0;
}

#ifdef NONMATCHING
// 424/533, 508 with `depth = corner.z`: registers. The compiler drops what it knows after 1000 instructions; in retail that is inside the last corner,
// after corner[1]. With area.min.x instead of area.min[0] it is there too, but retail has the addresses of area.min[1], max[0], max[1] in registers.
int VICamera::CalcPickFrustum(const VIRaster &raster, const VIRect &area, float distance, VIFrustum &frustum) const
{
    int left, top, right, bottom;
    VIVect4 corner;
    VIMatrix44 toWorld;
    if (toWorld.Invert(worldToScreen) < 0)
        return -1;
    if (raster.GetViewport(left, top, right, bottom) < 0)
        return -1;
    float halfWidth = (right - left) * 0.5f;
    float halfHeight = (bottom - top) * 0.5f;
    corner[0] = location.x + direction.x * distance;
    corner[1] = location.y + direction.y * distance;
    corner[2] = location.z + direction.z * distance;
    corner[3] = 1.0f;
    corner = corner * worldToScreen;
    corner *= 1.0f / corner[3];
    float depth = corner[2];

    corner[0] = (area.min[0] - halfWidth) / halfWidth;
    corner[1] = (area.min[1] - halfHeight) / -halfHeight;
    corner[2] = -1.0f;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[0][0] = corner[0];
    frustum.vertices[0][1] = corner[1];
    frustum.vertices[0][2] = corner[2];

    corner[0] = (area.min[0] - halfWidth) / halfWidth;
    corner[1] = (area.min[1] - halfHeight) / -halfHeight;
    corner[2] = depth;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[4][0] = corner[0];
    frustum.vertices[4][1] = corner[1];
    frustum.vertices[4][2] = corner[2];

    corner[0] = (area.max[0] - halfWidth) / halfWidth;
    corner[1] = (area.min[1] - halfHeight) / -halfHeight;
    corner[2] = -1.0f;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[1][0] = corner[0];
    frustum.vertices[1][1] = corner[1];
    frustum.vertices[1][2] = corner[2];

    corner[0] = (area.max[0] - halfWidth) / halfWidth;
    corner[1] = (area.min[1] - halfHeight) / -halfHeight;
    corner[2] = depth;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[5][0] = corner[0];
    frustum.vertices[5][1] = corner[1];
    frustum.vertices[5][2] = corner[2];

    corner[0] = (area.max[0] - halfWidth) / halfWidth;
    corner[1] = (area.max[1] - halfHeight) / -halfHeight;
    corner[2] = -1.0f;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[2][0] = corner[0];
    frustum.vertices[2][1] = corner[1];
    frustum.vertices[2][2] = corner[2];

    corner[0] = (area.max[0] - halfWidth) / halfWidth;
    corner[1] = (area.max[1] - halfHeight) / -halfHeight;
    corner[2] = depth;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[6][0] = corner[0];
    frustum.vertices[6][1] = corner[1];
    frustum.vertices[6][2] = corner[2];

    corner[0] = (area.min[0] - halfWidth) / halfWidth;
    corner[1] = (area.max[1] - halfHeight) / -halfHeight;
    corner[2] = -1.0f;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[3][0] = corner[0];
    frustum.vertices[3][1] = corner[1];
    frustum.vertices[3][2] = corner[2];

    corner[0] = (area.min[0] - halfWidth) / halfWidth;
    corner[1] = (area.max[1] - halfHeight) / -halfHeight;
    corner[2] = depth;
    corner[3] = 1.0f;
    corner = corner * toWorld;
    corner *= 1.0f / corner[3];
    frustum.vertices[7][0] = corner[0];
    frustum.vertices[7][1] = corner[1];
    frustum.vertices[7][2] = corner[2];

    frustum.CalcPlanes();
    return 0;
}
#endif
