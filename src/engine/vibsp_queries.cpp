// VIZone and VIWorld: the query walks down the BSP tree. A query by sphere follows the side or sides the sphere
// reaches; a query by box follows the side or sides its eight corners are on.

#include "vimath.h"

struct VIBspNode {
    VIPlane plane;
    int front; // 0x10
    int back;  // 0x14

    float Dist(const VIVect3 &p) const { return p.Dot(plane.n) + plane.d; }
};

struct VIBspTree {
    int root;
    VIBspNode *nodes;

    VIBspNode &Node(int i) const { return nodes[i]; }
};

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
    VIBspTree tree; // 0x44
    char pad4C[0x204];
};

class VIWorld {
public:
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
