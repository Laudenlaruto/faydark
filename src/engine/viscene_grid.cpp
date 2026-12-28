// VIScene: places in the grid of the world, and the times of the day. The classes are partial.
#include "vimath.h"

class VIWorld {
public:
    int unknown0[6];
    int columns;                // 0x18
    int rows;                   // 0x1C
    float size;                 // 0x20: of a zone
    VIVect3 origin;             // 0x24
    int unknown30[10];
};

struct VITerrainProfile {
    float nearClip;             // 0x00
    float farClip;              // 0x04
    int unknown8[8];
};

struct VITerrainProfileBlend {
    int profiles[4];            // 0x00
    float weights[4];           // 0x10
};

class VIScene {
public:
    int GetWorldGridCenter(int column, int row, VIVect3 &center) const;
    int CalcWorldLocation(int column, int row, const VIVect3 &offset, VIVect3 &location) const;
    int CalcWorldGridOffset(const VIVect3 &location, int &column, int &row, VIVect3 &offset) const;
    int CalcTimeOfDayClipPlanes(VITerrainProfileBlend &blend, float &nearClip, float &farClip);

    int unknown0;
    VIWorld world;              // 0x04
    VITerrainProfile profiles[20];  // 0x5C
};

#ifdef NONMATCHING
// Retail stores the zero of y as an integer and reads it back (0x113d2bc).
int VIScene::GetWorldGridCenter(int column, int row, VIVect3 &center) const
{
    if (world.columns == 1 && world.rows == 1) {
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
    } else {
        center.x = column * world.size;
        center.y = 0.0f;
        center.z = row * world.size;
        center += world.origin;
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// 34/39: retail stores the second zero of y as an integer (0x113d348).
int VIScene::CalcWorldLocation(int column, int row, const VIVect3 &offset, VIVect3 &location) const
{
    VIVect3 corner;
    if (world.columns != 1 || world.rows != 1) {
        corner.x = column * world.size;
        corner.y = 0.0f;
        corner.z = row * world.size;
    }
    location = corner;
    location += offset;
    return 0;
}
#endif

int VIScene::CalcWorldGridOffset(const VIVect3 &location, int &column, int &row, VIVect3 &offset) const
{
    if (world.columns == 1 && world.rows == 1) {
        row = 0;
        column = 0;
        offset = location;
    } else {
        column = (int)(location.x / world.size);
        row = (int)(location.z / world.size);
        offset = location;
        offset[0] -= column * world.size;
        offset[2] -= row * world.size;
        offset -= world.origin;
    }
    return 0;
}

int VIScene::CalcTimeOfDayClipPlanes(VITerrainProfileBlend &blend, float &nearClip, float &farClip)
{
    nearClip = profiles[blend.profiles[0]].nearClip * blend.weights[0];
    nearClip += profiles[blend.profiles[1]].nearClip * blend.weights[1];
    nearClip += profiles[blend.profiles[2]].nearClip * blend.weights[2];
    nearClip += profiles[blend.profiles[3]].nearClip * blend.weights[3];
    farClip = profiles[blend.profiles[0]].farClip * blend.weights[0];
    farClip += profiles[blend.profiles[1]].farClip * blend.weights[1];
    farClip += profiles[blend.profiles[2]].farClip * blend.weights[2];
    farClip += profiles[blend.profiles[3]].farClip * blend.weights[3];
    return 0;
}
