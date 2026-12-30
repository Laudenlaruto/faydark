// VIWorld: zones that come and go, and what is seen from one.
#define VISCENE_PROFILEKIND
#include "viscene.h"

int VIWorld::StreamLeaf(int leaf, VISceneStreamRadialVars &vars)
{
    int zone = tree.leaves[leaf].zone;
    float distance = zones[zone].bounds.DistanceSquared(vars.location);
    if (zones[zone].flags & 1) {
        if (distance < vars.f24 * vars.f24) {
            if (zones[zone].transfer == -1) {
                zones[zone].transfer = vars.loader->Load(vars.f1C, 0, zones[zone].resourceID, zones[zone].size, zone);
                if (zones[zone].transfer < 0)
                    return -1;
            } else if (vars.loader->IsComplete(zones[zone].transfer)) {
                if (vars.loader->Release(zones[zone].transfer, *vars.scene) < 0)
                    return -1;
                zones[zone].transfer = -1;
                zones[zone].flags &= ~1;
            }
        } else if (zones[zone].transfer != -1) {
            if (vars.loader->Release(zones[zone].transfer, *vars.scene) < 0)
                return -1;
            zones[zone].transfer = -1;
        }
    }
    if (!(zones[zone].flags & 1)) {
        if (distance > vars.f28 * vars.f28) {
            VIArray<int> actors;
            if (vars.scene->ReleaseStatic(zones[zone], *vars.loader) < 0)
                return -1;
            if (vars.scene->RemoveActorsFromZone(zones[zone], actors) < 0)
                return -1;
            if (zones[zone].ResetToProxy(*vars.scene) < 0)
                return -1;
            if (vars.scene->UpdateActors(actors) < 0)
                return -1;
            return 0;
        }
        vars.f20 = zone;
        if (zones[zone].Stream(vars) < 0)
            return -1;
        vars.f20 = -1;
    }
    return 0;
}

int VIWorld::StreamLeaf(int leaf, VISceneBBoxStreamVars &vars)
{
    int zone = tree.leaves[leaf].zone;
    VIVect3 unused;
    if (zones[zone].flags & 1) {
        if (vars.in.Intersects(zones[zone].bounds)) {
            if (zones[zone].transfer == -1) {
                zones[zone].transfer = vars.loader->Load(vars.f1C, 0, zones[zone].resourceID, zones[zone].size, zone);
                if (zones[zone].transfer < 0)
                    return -1;
            } else if (vars.loader->IsComplete(zones[zone].transfer)) {
                if (vars.loader->Release(zones[zone].transfer, *vars.scene) < 0)
                    return -1;
                zones[zone].transfer = -1;
                zones[zone].flags &= ~1;
            }
        } else if (zones[zone].transfer != -1) {
            if (vars.loader->Release(zones[zone].transfer, *vars.scene) < 0)
                return -1;
            zones[zone].transfer = -1;
        }
    }
    if (!(zones[zone].flags & 1)) {
        if (!vars.out.Intersects(zones[zone].bounds)) {
            VIArray<int> actors;
            if (vars.scene->ReleaseStatic(zones[zone], *vars.loader) < 0)
                return -1;
            if (vars.scene->RemoveActorsFromZone(zones[zone], actors) < 0)
                return -1;
            if (zones[zone].ResetToProxy(*vars.scene) < 0)
                return -1;
            if (vars.scene->UpdateActors(actors) < 0)
                return -1;
            return 0;
        }
        vars.f20 = zone;
        if (zones[zone].Stream(vars) < 0)
            return -1;
        vars.f20 = -1;
    }
    return 0;
}

int VIWorld::RenderByPortals(VISceneRendVars &vars)
{
    vars.world = this;
    if (IsEmpty())
        return 0;
    int zone;
    int leaf;
    if (FindLeaf(vars.camera->location, zone, leaf) < 0)
        return -1;
    int room = zones[zone].tree.leaves[leaf].room;
    if (zones[zone].rooms[room].flags & 1) {
        if (RenderByFrustum(vars) < 0)
            return -1;
    } else {
        vars.zone = zone;
        if (zones[zone].SetPretranslations(*vars.raster, *vars.camera) < 0)
            return -1;
        if (vars.clip->PushFrustum(*vars.camera) < 0)
            return -1;
        vars.clip->GetTop(vars.numCorners, &vars.corners, vars.numPlanes, &vars.planes);
        if (zones[zone].RenderRoom(room, vars) < 0)
            return -1;
        if (vars.clip->Pop() < 0)
            return -1;
    }
    return 0;
}

// What the planes on top of the stack leave visible.
static inline int QueryTop(VIWorld &world, VISceneVisQueryVars &vars)
{
    vars.clip->GetTop(vars.numCorners, &vars.corners, vars.numPlanes, &vars.planes);
    return world.QueryVisible(vars);
}

int VIWorld::QueryVisibleBySphere(VISceneVisQueryVars &vars)
{
    vars.world = this;
    VIBBox box;
    if (!IsEmpty()) {
        Enclose(box, vars.center, vars.radius);
        if (vars.clip->PushBBox(box) < 0 || QueryTop(*this, vars) < 0)
            return -1;
        return vars.clip->Pop() < 0 ? -1 : 0;
    }
    return 0;
}

int VIWorld::QueryVisibleWithPortals(VISceneVisQueryVars &vars)
{
    vars.world = this;
    if (IsEmpty())
        return 0;
    int zone;
    int leaf;
    if (FindLeaf(vars.center, zone, leaf) < 0)
        return -1;
    int room = zones[zone].tree.leaves[leaf].room;
    if (zones[zone].rooms[room].flags & 1) {
        if (QueryVisibleBySphere(vars) < 0)
            return -1;
    } else {
        VIBBox box;
        Enclose(box, vars.center, vars.radius);
        if (vars.clip->PushBBox(box) < 0)
            return -1;
        vars.clip->GetTop(vars.numCorners, &vars.corners, vars.numPlanes, &vars.planes);
        if (zones[zone].QueryVisibleRoom(room, vars) < 0)
            return -1;
        if (vars.clip->Pop() < 0)
            return -1;
    }
    return 0;
}

int VIWorld::Init(int numZones, int newColumns, int newRows, int newLayers, float newSize, const VIVect3 &newOrigin, const VIBBox &newBounds)
{
    if (zones.Init(numZones) < 0)
        return -1;
    for (int i = 0; i < numZones; i++) {
        if (zones[i].Init() < 0)
            return -1;
    }
    if (numZones == 1) {
        zones[0].bounds = newBounds;
        zones[0].rooms[0].bounds = newBounds;
    }
    if (tree.Init(0, 1) < 0)
        return -1;
    size = newSize;
    origin = newOrigin;
    tree.leaves[0].zone = 0;
    columns = newColumns;
    rows = newRows;
    layers = newLayers;
    bounds = newBounds;
    if (regions.Init((newColumns * newLayers) * (newLayers * newRows)) < 0)
        return -1;
    return SetProfiles() < 0 ? -1 : 0;
}

int VIWorld::FindLeaf(const VIVect3 &at, int &zone, int &leaf) const
{
    int node;
    if (tree.Nodes().size) {
        node = 0;
        do {
            const VIZoneNode &plane = tree.Nodes()[node];
            node &= 0x0FFFFFFF;
            if (at.x * plane.normal.x + at.y * plane.normal.y + at.z * plane.normal.z + plane.distance >= 0.0f)
                node = tree.Nodes()[node].front;
            else
                node = tree.Nodes()[node].back;
        } while (!(node & 0x40000000));
        node &= 0x0FFFFFFF;
    } else {
        node = 0;
    }
    zone = tree.leaves[node].zone;
    leaf = zones[zone].FindLeaf(at);
    if (leaf < 0)
        return -1;
    return 0;
}

int VIWorld::CalcProfileBlend(const VIVect3 &at, VITerrainProfileBlend &blend)
{
    int corner[4];
    VIVect3 p;
    p = at;
    p -= origin;
    float scale = layers / size;
    float cell = 1.0f / scale;
    int lastRow = rows * layers - 1;
    int lastColumn = columns * layers - 1;
    p[0] += size * 0.5f;
    p[2] += size * 0.5f;
    float z = p[2] - cell * 0.5f;
    float x = p[0] - cell * 0.5f;
    int column = (int)(z * scale);
    int row = (int)(x * scale);
    if (column < 0)
        column = 0;
    if (column > lastColumn)
        column = lastColumn;
    if (row < 0)
        row = 0;
    if (row > lastRow)
        row = lastRow;
    float down = (z - column * cell) * scale;
    float across = (x - row * cell) * scale;
    down = down > 0.0f ? down : 0.0f;
    down = down < 1.0f ? down : 1.0f;
    across = across > 0.0f ? across : 0.0f;
    across = across < 1.0f ? across : 1.0f;
    corner[0] = column * rows * layers + row;
    if (row != lastRow)
        corner[1] = corner[0] + 1;
    else
        corner[1] = corner[0];
    if (column != columns * layers - 1) {
        corner[2] = corner[0] + rows * layers;
        corner[3] = corner[1] + rows * layers;
    } else {
        corner[2] = corner[0];
        corner[3] = corner[1];
    }
    blend.profile[0] = (VITerrainKind)regions[corner[0]].kind;
    blend.profile[1] = (VITerrainKind)regions[corner[1]].kind;
    blend.profile[2] = (VITerrainKind)regions[corner[2]].kind;
    blend.profile[3] = (VITerrainKind)regions[corner[3]].kind;
    blend.weight[0] = (1.0f - across) * (1.0f - down);
    blend.weight[1] = across * (1.0f - down);
    blend.weight[2] = (1.0f - across) * down;
    blend.weight[3] = across * down;
    return 0;
}
