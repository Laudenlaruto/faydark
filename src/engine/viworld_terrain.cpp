#include "vimath.h"

class VICamera {
public:
    char pad0[0x1C];
    VIVect3 position; // 0x1C
};

class VIClipStack {
public:
    int PushFrustum(VICamera &camera);
    int GetTop(int &pointCount, VIVect3 **points, int &planeCount, VIPlane **planes);
    int Pop();
};

struct VISceneRendVars {
    char pad0[8];
    class VIWorld *world;   // 0x8
    VICamera *camera;       // 0xC
    char pad10[4];
    VIClipStack *clip;      // 0x14
    int pointCount;         // 0x18
    VIVect3 *points;        // 0x1C
    int planeCount;         // 0x20
    VIPlane *planes;        // 0x24
    int f28;
};

struct VIBspTree {
    int root;
    void *nodes;
};

struct VIIntArray {
    int count;
    int *data;
};

inline int VIClamp(int value, int low, int high)
{
    if (value < low)
        value = low;
    if (value > high)
        value = high;
    return value;
}

class VIWorld {
public:
    int RenderByFrustum(VISceneRendVars &vars);
    int RenderByVolume(VISceneRendVars &vars);
    int CalcTerrainProfile(const VIVect3 &pos) const;
    void CalcTerrainCell(const VIVect3 &pos, int &row, int &col) const;
    int CalcTerrainCellBVolume(int row, int col, VIBBox &box) const;

    bool IsEmpty() const { if (tree.root || leafZone.count) return false; return true; }

    VIBBox bounds;      // 0x0
    int rows;           // 0x18
    int cols;           // 0x1C
    float zoneSize;     // 0x20
    VIVect3 origin;     // 0x24
    int cells;          // 0x30
    VIBspTree tree;     // 0x34
    VIIntArray leafZone; // 0x3C
    int pass;           // 0x44
    int type;           // 0x48
    char pad4C[8];
    unsigned char *profiles; // 0x54
};

int VIWorld::RenderByFrustum(VISceneRendVars &vars)
{
    vars.f28 = 1;
    vars.world = this;
    if (IsEmpty())
        return 0;
    if (vars.clip->PushFrustum(*vars.camera) < 0)
        return -1;
    vars.clip->GetTop(vars.pointCount, &vars.points, vars.planeCount, &vars.planes);
    if (RenderByVolume(vars) < 0)
        return -1;
    return vars.clip->Pop() < 0 ? -1 : 0;
}

#ifdef NONMATCHING
// Register allocation / load order differs from retail (profile lookup 11/21,
// cell clamp 27/55, cell box 7/65).
int VIWorld::CalcTerrainProfile(const VIVect3 &pos) const
{
    int row, col;
    CalcTerrainCell(pos, row, col);
    int index = row * cols * cells + col;
    return profiles[index];
}

void VIWorld::CalcTerrainCell(const VIVect3 &pos, int &row, int &col) const
{
    float size = zoneSize;
    float scale = (float)cells / size;
    VIVect3 rel = pos - origin;
    float half = size * 0.5f;
    rel[0] += half;
    rel[2] += half;
    row = (int)(rel[2] * scale);
    col = (int)(rel[0] * scale);
    row = VIClamp(row, 0, rows * cells - 1);
    col = VIClamp(col, 0, cols * cells - 1);
}

int VIWorld::CalcTerrainCellBVolume(int row, int col, VIBBox &box) const
{
    float size = zoneSize / (float)cells;
    box.min.x = col * size;
    box.min[1] = bounds.min[1];
    box.min.z = row * size;
    box.max.x = (col + 1) * size;
    box.max.y = bounds.max.y;
    box.max.z = (row + 1) * size;
    if (type == 1) {
        VIVect3 offset(-origin.x, -origin.y, -origin.z);
        box.min += offset;
        box.max += offset;
    }
    return 0;
}
#endif
