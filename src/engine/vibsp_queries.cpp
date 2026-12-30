// VIZone and VIWorld: the query walks down the BSP tree. A query by sphere follows the side or sides the sphere
// reaches; a query by box follows the side or sides its eight corners are on.

#include "vimath.h"

struct VIBspNode {
    VIPlane plane;
    int front; // 0x10
    int back;  // 0x14

    float Dist(const VIVect3 &p) const { return p.Dot(plane.n) + plane.d; }
    int Front() const { return front; }
    int Back() const { return back; }
};

struct VIBspTree {
    int root;
    VIBspNode *nodes;

    VIBspNode &Node(int i) const { return nodes[i]; }
};

class VIRaster;
class VICamera;

struct VISceneProxQueryVars {
    int pass;
    char pad4[4];
    VISphere sphere; // 0x8
};

struct VISceneEmitterQueryVars {
    int pass;
    char pad4[8];
    VISphere sphere; // 0xC
};

struct VISceneBBoxQueryVars {
    int pass;
    char pad4[0x20];
    VIVect3 corners[8]; // 0x24
};

class VIScene {
public:
    int InsertActor(int actor, int zone, int room);
};

struct VISceneInsertVars {
    int pass;
    int actor;     // 0x4
    int zone;      // 0x8
    VIScene *scene; // 0xC
    VIVect3 corners[8]; // 0x10
    VISphere sphere;    // 0x70
};

struct VIZoneRoom {
    int flags; // 0x0
    char pad4[0x1C];
    int pass; // 0x20
    char pad24[0x54];
};

struct VIZoneLeaf {
    int room;
    int pad4;
};

struct VIZoneLeafArray {
    int count;
    VIZoneLeaf *data;

    VIZoneLeaf &operator[](int i) const { return data[i]; }
};

struct VIZoneRoomArray {
    int count;
    VIZoneRoom *data;

    VIZoneRoom &operator[](int i) const { return data[i]; }
};

struct VIRendCamera {
    char pad0[0x1C];
    VIVect3 position; // 0x1C
};

struct VISceneRendVars {
    int pass;
    char pad4[8];
    VIRendCamera *camera; // 0xC
    VIRaster *raster; // 0x10
    char pad14[4];
    int count;       // 0x18
    VIVect3 *points; // 0x1C
    char pad20[0x10];
    int f30;
};

struct VISceneVisQueryVars {
    int pass;
    char pad4[4];
    VISphere sphere; // 0x8
    char pad18[0xC];
    int count;       // 0x24
    VIVect3 *points; // 0x28
};

struct VISceneIntersectVars {
    int pass;
    char pad4[0x28];
    VIVect3 corners[8]; // 0x2C
    VISphere sphere;    // 0x8C
};

struct VISceneStreamRadialVars {
    int pass;
    char pad4[0x30];
    float radius;   // 0x34
    VIVect3 center; // 0x38
};

struct VISceneBBoxStreamVars {
    int pass;
    char pad4[0x50];
    VIVect3 corners[8]; // 0x54
};

struct VIIntArray {
    int count;
    int *data;

    int &operator[](int i) const { return data[i]; }
};

class VIZone {
public:
    int QueryVisible(VISceneVisQueryVars &vars);
    int QueryVisible(int node, VISceneVisQueryVars &vars);
    int QueryVisibleLeaf(int leaf, VISceneVisQueryVars &vars);
    int RenderByVolume(VISceneRendVars &vars, int zone);
    int SetPretranslations(VIRaster &raster, VICamera &camera);
    int FindLeaf(const VIVect3 &p) const;
    int RenderByVolume(int node, VISceneRendVars &vars);
    int RenderLeaf(int leaf, VISceneRendVars &vars);
    int RenderByVolume(VISceneRendVars &vars);
    int InsertActor(int node, VISceneInsertVars &vars);
    int InsertActor(VISceneInsertVars &vars);
    int QueryIntersection(VISceneIntersectVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int QueryIntersection(int node, VISceneIntersectVars &vars);
    int QueryIntersectionLeaf(int leaf, VISceneIntersectVars &vars);
    int Stream(int node, VISceneStreamRadialVars &vars);
    int StreamLeaf(int leaf, VISceneStreamRadialVars &vars);
    int QueryProximal(VISceneProxQueryVars &vars);
    int QueryEmitters(VISceneEmitterQueryVars &vars);
    int QueryVolume(VISceneBBoxQueryVars &vars);
    int Stream(VISceneBBoxStreamVars &vars);
    int QueryProximal(int node, VISceneProxQueryVars &vars);
    int QueryProximalLeaf(int leaf, VISceneProxQueryVars &vars);
    int QueryEmitters(int node, VISceneEmitterQueryVars &vars);
    int QueryEmittersLeaf(int leaf, VISceneEmitterQueryVars &vars);
    int QueryVolume(int node, VISceneBBoxQueryVars &vars);
    int QueryVolumeLeaf(int leaf, VISceneBBoxQueryVars &vars);
    int Stream(int node, VISceneBBoxStreamVars &vars);
    int StreamLeaf(int leaf, VISceneBBoxStreamVars &vars);

    char pad0[0x44];
    VIBspTree tree;         // 0x44
    VIZoneLeafArray leaves; // 0x4C
    char pad54[8];
    VIZoneRoomArray rooms; // 0x5C
    char pad64[0x1EC];
};

class VIWorld {
public:
    int QueryVisible(int node, VISceneVisQueryVars &vars);
    int RenderByVolume(int node, VISceneRendVars &vars);
    int InsertActor(int node, VISceneInsertVars &vars);
    int StreamLeaf(int leaf, VISceneStreamRadialVars &vars);
    int Stream(int node, VISceneStreamRadialVars &vars);
    int QueryIntersection(int node, VISceneIntersectVars &vars);
    int StreamLeaf(int leaf, VISceneBBoxStreamVars &vars);
    int QueryProximal(int node, VISceneProxQueryVars &vars);
    int QueryEmitters(int node, VISceneEmitterQueryVars &vars);
    int QueryVolume(int node, VISceneBBoxQueryVars &vars);
    int Stream(int node, VISceneBBoxStreamVars &vars);

    char pad0[0x34];
    VIBspTree tree;      // 0x34
    VIIntArray leafZone; // 0x3C
    char pad44[8];
    VIZone *zones; // 0x4C
};

int VIZone::QueryProximal(int node, VISceneProxQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return QueryProximalLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
    } else if (d > 0.0f) {
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryEmitters(int node, VISceneEmitterQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return QueryEmittersLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
    } else if (d > 0.0f) {
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryVolume(int node, VISceneBBoxQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return QueryVolumeLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    for (int i = 0; i < 8; i++) {
        if (vars.corners[i].Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d > 0.0f)
            front = 1;
        else
            back = 1;
    }
    if (front) {
        if (QueryVolume(tree.Node(node).front, vars) < 0)
            return -1;
    }
    if (back) {
        if (QueryVolume(tree.Node(node).back, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::Stream(int node, VISceneBBoxStreamVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    for (int i = 0; i < 8; i++) {
        if (vars.corners[i].Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d > 0.0f)
            front = 1;
        else
            back = 1;
    }
    if (front) {
        if (Stream(tree.Node(node).front, vars) < 0)
            return -1;
    }
    if (back) {
        if (Stream(tree.Node(node).back, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::InsertActor(int node, VISceneInsertVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
        {
            node &= 0x0FFFFFFF;
            int room = leaves[node].room;
            VIZoneRoom &r = rooms[room];
            if (r.pass != vars.pass) {
                r.pass = vars.pass;
                if (vars.scene->InsertActor(vars.actor, vars.zone, room) < 0)
                    return -1;
            }
            return 0;
        }
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (InsertActor(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (InsertActor(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < 8; i++) {
            if (tree.Node(node).Dist(vars.corners[i]) > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (front) {
            if (InsertActor(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (InsertActor(tree.Node(node).back, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::QueryIntersection(int node, VISceneIntersectVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return QueryIntersectionLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryIntersection(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryIntersection(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < 8; i++) {
            if (tree.Node(node).Dist(vars.corners[i]) > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (front) {
            if (QueryIntersection(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (QueryIntersection(tree.Node(node).back, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::Stream(int node, VISceneStreamRadialVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = vars.center.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    int front = 1;
    int back = 1;
    int frontFirst = 0;
    if (d < -vars.radius)
        front = 0;
    if (d > vars.radius)
        back = 0;
    if (d > 0.0f)
        frontFirst = 1;
    if (frontFirst) {
        if (front) {
            if (Stream(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (Stream(tree.Node(node).back, vars) < 0)
                return -1;
        }
    } else {
        if (back) {
            if (Stream(tree.Node(node).back, vars) < 0)
                return -1;
        }
        if (front) {
            if (Stream(tree.Node(node).front, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::RenderByVolume(int node, VISceneRendVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return RenderLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    for (int i = 0; i < vars.count; i++) {
        if (tree.Node(node).Dist(vars.points[i]) > 0.0f) {
            front = 1;
            if (back)
                break;
        } else {
            back = 1;
            if (front)
                break;
        }
    }
    int behind = 0;
    if (tree.Node(node).Dist(vars.camera->position) < 0.0f)
        behind = 1;
    if (behind) {
        if (front) {
            if (RenderByVolume(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (RenderByVolume(tree.Node(node).back, vars) < 0)
                return -1;
        }
    } else {
        if (back) {
            if (RenderByVolume(tree.Node(node).back, vars) < 0)
                return -1;
        }
        if (front) {
            if (RenderByVolume(tree.Node(node).front, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::QueryVisible(int node, VISceneVisQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return QueryVisibleLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = tree.Node(node).Dist(vars.sphere.c);
    if (d > vars.sphere.r) {
        if (QueryVisible(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryVisible(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < vars.count; i++) {
            d = tree.Node(node).Dist(vars.points[i]);
            if (d > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (d < 0.0f) {
            if (front) {
                if (QueryVisible(tree.Node(node).front, vars) < 0)
                    return -1;
            }
            if (back) {
                if (QueryVisible(tree.Node(node).back, vars) < 0)
                    return -1;
            }
        } else {
            if (back) {
                if (QueryVisible(tree.Node(node).back, vars) < 0)
                    return -1;
            }
            if (front) {
                if (QueryVisible(tree.Node(node).front, vars) < 0)
                    return -1;
            }
        }
    }
    return 0;
}

int VIWorld::QueryProximal(int node, VISceneProxQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].QueryProximal(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
    } else if (d > 0.0f) {
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        if (QueryProximal(tree.Node(node).back, vars) < 0)
            return -1;
        if (QueryProximal(tree.Node(node).front, vars) < 0)
            return -1;
    }
    return 0;
}

int VIWorld::QueryEmitters(int node, VISceneEmitterQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].QueryEmitters(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
    } else if (d > 0.0f) {
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        if (QueryEmitters(tree.Node(node).back, vars) < 0)
            return -1;
        if (QueryEmitters(tree.Node(node).front, vars) < 0)
            return -1;
    }
    return 0;
}

int VIWorld::QueryVolume(int node, VISceneBBoxQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].QueryVolume(vars);
        }
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    for (int i = 0; i < 8; i++) {
        if (vars.corners[i].Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d > 0.0f)
            front = 1;
        else
            back = 1;
    }
    if (front) {
        if (QueryVolume(tree.Node(node).front, vars) < 0)
            return -1;
    }
    if (back) {
        if (QueryVolume(tree.Node(node).back, vars) < 0)
            return -1;
    }
    return 0;
}

int VIWorld::Stream(int node, VISceneBBoxStreamVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    for (int i = 0; i < 8; i++) {
        if (vars.corners[i].Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d > 0.0f)
            front = 1;
        else
            back = 1;
    }
    if (front) {
        if (Stream(tree.Node(node).front, vars) < 0)
            return -1;
    }
    if (back) {
        if (Stream(tree.Node(node).back, vars) < 0)
            return -1;
    }
    return 0;
}

int VIWorld::QueryIntersection(int node, VISceneIntersectVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            if (zones[leafZone[node]].QueryIntersection(vars) < 0)
                return -1;
            return 0;
        }
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (QueryIntersection(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryIntersection(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < 8; i++) {
            if (tree.Node(node).Dist(vars.corners[i]) > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (front) {
            if (QueryIntersection(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (QueryIntersection(tree.Node(node).back, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIWorld::Stream(int node, VISceneStreamRadialVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) return StreamLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d = vars.center.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    int front = 1;
    int back = 1;
    int frontFirst = 0;
    if (d < -vars.radius)
        front = 0;
    if (d > vars.radius)
        back = 0;
    if (d > 0.0f)
        frontFirst = 1;
    if (frontFirst) {
        if (front) {
            if (Stream(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (Stream(tree.Node(node).back, vars) < 0)
                return -1;
        }
    } else {
        if (back) {
            if (Stream(tree.Node(node).back, vars) < 0)
                return -1;
        }
        if (front) {
            if (Stream(tree.Node(node).front, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIWorld::InsertActor(int node, VISceneInsertVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            vars.zone = leafZone[node];
            if (zones[leafZone[node]].InsertActor(vars) < 0)
                return -1;
            return 0;
        }
        node &= 0x0FFFFFFF;
    }
    float d = vars.sphere.c.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d > vars.sphere.r) {
        if (InsertActor(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (InsertActor(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < 8; i++) {
            if (tree.Node(node).Dist(vars.corners[i]) > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (front) {
            if (InsertActor(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (InsertActor(tree.Node(node).back, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIWorld::RenderByVolume(int node, VISceneRendVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            int zone = leafZone[node];
            return zones[zone].RenderByVolume(vars, zone);
        }
        node &= 0x0FFFFFFF;
    }
    int front = 0;
    int back = 0;
    int behind = 0;
    for (int i = 0; i < vars.count; i++) {
        if (tree.Node(node).Dist(vars.points[i]) > 0.0f) {
            front = 1;
        } else {
            back = 1;
        }
    }
    if (tree.Node(node).Dist(vars.camera->position) < 0.0f)
        behind = 1;
    if (behind) {
        if (front) {
            if (RenderByVolume(tree.Node(node).front, vars) < 0)
                return -1;
        }
        if (back) {
            if (RenderByVolume(tree.Node(node).back, vars) < 0)
                return -1;
        }
    } else {
        if (back) {
            if (RenderByVolume(tree.Node(node).back, vars) < 0)
                return -1;
        }
        if (front) {
            if (RenderByVolume(tree.Node(node).front, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIWorld::QueryVisible(int node, VISceneVisQueryVars &vars)
{
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].QueryVisible(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d = tree.Node(node).Dist(vars.sphere.c);
    if (d > vars.sphere.r) {
        if (QueryVisible(tree.Node(node).front, vars) < 0)
            return -1;
    } else if (d < -vars.sphere.r) {
        if (QueryVisible(tree.Node(node).back, vars) < 0)
            return -1;
    } else {
        int front = 0;
        int back = 0;
        for (int i = 0; i < vars.count; i++) {
            d = tree.Node(node).Dist(vars.points[i]);
            if (d > 0.0f)
                front = 1;
            else
                back = 1;
        }
        if (d < 0.0f) {
            if (front) {
                if (QueryVisible(tree.Node(node).front, vars) < 0)
                    return -1;
            }
            if (back) {
                if (QueryVisible(tree.Node(node).back, vars) < 0)
                    return -1;
            }
        } else {
            if (back) {
                if (QueryVisible(tree.Node(node).back, vars) < 0)
                    return -1;
            }
            if (front) {
                if (QueryVisible(tree.Node(node).front, vars) < 0)
                    return -1;
            }
        }
    }
    return 0;
}

int VIZone::RenderByVolume(VISceneRendVars &vars, int zone)
{
    vars.f30 = zone;
    if (SetPretranslations(*vars.raster, *(VICamera *)vars.camera) < 0)
        return -1;
    if (tree.root) {
        if (RenderByVolume(0, vars) < 0)
            return -1;
    } else {
        if (RenderByVolume(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::FindLeaf(const VIVect3 &p) const
{
    const VIBspTree &bsp = tree;
    if (bsp.root) {
        int node = 0;
        const VIBspNode *nodes = bsp.nodes;
        do {
            float d = nodes[node].Dist(p);
            node &= 0x0FFFFFFF;
            if (d >= 0.0f)
                node = nodes[node].Front();
            else
                node = nodes[node].Back();
        } while (!(node & 0x40000000));
        return node & 0x0FFFFFFF;
    }
    return 0;
}
