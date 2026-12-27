// VIZone and VIWorld: the walks down the BSP tree. A node index with any of the top four bits set names a leaf when
// bit 30 is set.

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

struct VISceneCollRayVars {
    int pass;
    char pad4[0x10];
    VIVect3 start; // 0x14
    VIVect3 end;   // 0x20
};

struct VIScenePickVars {
    int pass;
    char pad4[0x10];
    VIVect3 start; // 0x14
    VIVect3 end;   // 0x20
};

struct VISceneCollVars {
    int pass;
    char pad4[0x10];
    VIVect3 start; // 0x14
    VIVect3 end;   // 0x20
    float radius;  // 0x2C
};

struct VIIntArray {
    int count;
    int *data;

    int &operator[](int i) const { return data[i]; }
};

struct VIEnvRay {
    VIVect3 start;     // 0x0
    VIVect3 end;       // 0xC
    VIVect3 direction; // 0x18
    float length;      // 0x24
    float invLength;   // 0x28
    int mask;          // 0x2C
    int lastZone;      // 0x30
    int retest;        // 0x34
    float hitTime;     // 0x38

    virtual int Hit(int zone, VIVect3 &point, float time);
};

struct VIZoneLeaf {
    int f0;
    int flags;
};

struct VIZoneLeaves {
    int count;
    VIZoneLeaf *data;
    VIZoneLeaf &operator[](int i) const { return data[i]; }
};

class VIZone {
public:
    int Collide(int node, VIEnvRay &ray, VIVect3 &start, VIVect3 &end);
    int Collide(VIEnvRay &ray, VIVect3 &start, VIVect3 &end);
    int CollideLeaf(int leaf, VIEnvRay &ray, VIVect3 &start);
    int Pick(VIScenePickVars &vars);
    int Collide(VISceneCollVars &vars);
    int Pick(int node, VIScenePickVars &vars);
    int PickLeaf(int leaf, VIScenePickVars &vars);
    int Collide(VISceneCollRayVars &vars);
    int Collide(int node, VISceneCollRayVars &vars);
    int CollideLeaf(int leaf, VISceneCollRayVars &vars);
    int Collide(int node, VISceneCollVars &vars);
    int CollideLeaf(int leaf, VISceneCollVars &vars);

    char pad0[0x44];
    VIBspTree tree; // 0x44
    VIZoneLeaves leaves; // 0x4C
    char pad54[0x1FC];
};

class VIWorld {
public:
    int Collide(int node, VISceneCollVars &vars);
    int Collide(int node, VISceneCollRayVars &vars);
    int Pick(int node, VIScenePickVars &vars);
    int Collide(int node, VIEnvRay &ray, VIVect3 &start, VIVect3 &end);

    char pad0[0x34];
    VIBspTree tree; // 0x34
    VIIntArray leafZone; // 0x3C
    char pad44[8];
    VIZone *zones; // 0x4C

};

int VIZone::Collide(int node, VISceneCollVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return CollideLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > vars.radius + 0.03125f && d1 > vars.radius + 0.03125f) {
        if (Collide(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < -0.03125f - vars.radius && d1 < -0.03125f - vars.radius) {
        if (Collide(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Collide(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < vars.radius + 0.03125f || d1 < vars.radius + 0.03125f) {
            if (Collide(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Collide(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > -0.03125f - vars.radius || d1 > -0.03125f - vars.radius) {
            if (Collide(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}

int VIZone::Collide(int node, VISceneCollRayVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return CollideLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > 0.03125f && d1 > 0.03125f) {
        if (Collide(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < -0.03125f && d1 < -0.03125f) {
        if (Collide(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Collide(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < 0.03125f || d1 < 0.03125f) {
            if (Collide(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Collide(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > -0.03125f || d1 > -0.03125f) {
            if (Collide(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}

int VIWorld::Collide(int node, VISceneCollVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].Collide(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > vars.radius + 0.03125f && d1 > vars.radius + 0.03125f) {
        if (Collide(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < -0.03125f - vars.radius && d1 < -0.03125f - vars.radius) {
        if (Collide(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Collide(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < vars.radius + 0.03125f || d1 < vars.radius + 0.03125f) {
            if (Collide(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Collide(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > -0.03125f - vars.radius || d1 > -0.03125f - vars.radius) {
            if (Collide(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}

int VIWorld::Collide(int node, VISceneCollRayVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].Collide(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > 0.03125f && d1 > 0.03125f) {
        if (Collide(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < -0.03125f && d1 < -0.03125f) {
        if (Collide(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Collide(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < 0.03125f || d1 < 0.03125f) {
            if (Collide(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Collide(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > -0.03125f || d1 > -0.03125f) {
            if (Collide(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}

int VIZone::Pick(int node, VIScenePickVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return PickLeaf(node & 0x0FFFFFFF, vars);
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > 0.0f && d1 > 0.0f) {
        if (Pick(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < 0.0f && d1 < 0.0f) {
        if (Pick(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Pick(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < 0.0f || d1 < 0.0f) {
            if (Pick(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Pick(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > 0.0f || d1 > 0.0f) {
            if (Pick(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}


int VIWorld::Pick(int node, VIScenePickVars &vars)
{
    int result = 0;
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].Pick(vars);
        }
        node &= 0x0FFFFFFF;
    }
    float d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    float d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
    if (d0 > 0.0f && d1 > 0.0f) {
        if (Pick(tree.Node(node).front, vars))
            result = 1;
    } else if (d0 < 0.0f && d1 < 0.0f) {
        if (Pick(tree.Node(node).back, vars))
            result = 1;
    } else if (d0 > 0.0f) {
        result = Pick(tree.Node(node).front, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 < 0.0f || d1 < 0.0f) {
            if (Pick(tree.Node(node).back, vars))
                result = 1;
        }
    } else {
        result = Pick(tree.Node(node).back, vars) != 0;
        d0 = vars.start.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        d1 = vars.end.Dot(tree.Node(node).plane.n) + tree.Node(node).plane.d;
        if (d0 > 0.0f || d1 > 0.0f) {
            if (Pick(tree.Node(node).front, vars))
                result = 1;
        }
    }
    return result;
}


int VIZone::Collide(int node, VIEnvRay &ray, VIVect3 &start, VIVect3 &end)
{
    int result = 0;
    VIVect3 mid;
    if (node & 0xF0000000) {
        if (node & 0x40000000)
            return CollideLeaf(node & 0x0FFFFFFF, ray, start);
        node &= 0x0FFFFFFF;
    }
    float d0 = tree.Node(node).Dist(start);
    float d1 = tree.Node(node).Dist(end);
    if (d0 >= 0.0f && d1 >= 0.0f) {
        if (Collide(tree.Node(node).front, ray, start, end))
            result = 1;
    } else if (d0 <= 0.0f && d1 <= 0.0f) {
        if (Collide(tree.Node(node).back, ray, start, end))
            result = 1;
    } else {
        float t = d0 / (d0 - d1);
        mid.x = (end.x - start.x) * t + start.x;
        mid.y = (end.y - start.y) * t + start.y;
        mid.z = (end.z - start.z) * t + start.z;
        if (d0 > 0.0f) {
            result = Collide(tree.Node(node).front, ray, start, mid) != 0;
            if (!result) {
                if (Collide(tree.Node(node).back, ray, mid, end))
                    result = 1;
            }
        } else {
            result = Collide(tree.Node(node).back, ray, start, mid) != 0;
            if (!result) {
                result = Collide(tree.Node(node).front, ray, mid, end) != 0;
            }
        }
    }
    return result;
}

int VIWorld::Collide(int node, VIEnvRay &ray, VIVect3 &start, VIVect3 &end)
{
    int result = 0;
    VIVect3 mid;
    if (node & 0xF0000000) {
        if (node & 0x40000000) {
            node &= 0x0FFFFFFF;
            return zones[leafZone[node]].Collide(ray, start, end);
        }
        node &= 0x0FFFFFFF;
    }
    float d0 = tree.Node(node).Dist(start);
    float d1 = tree.Node(node).Dist(end);
    if (d0 >= 0.0f && d1 >= 0.0f) {
        if (Collide(tree.Node(node).front, ray, start, end))
            result = 1;
    } else if (d0 <= 0.0f && d1 <= 0.0f) {
        if (Collide(tree.Node(node).back, ray, start, end))
            result = 1;
    } else {
        float t = d0 / (d0 - d1);
        mid.x = (end.x - start.x) * t + start.x;
        mid.y = (end.y - start.y) * t + start.y;
        mid.z = (end.z - start.z) * t + start.z;
        if (d0 > 0.0f) {
            result = Collide(tree.Node(node).front, ray, start, mid) != 0;
            if (!result) {
                if (Collide(tree.Node(node).back, ray, mid, end))
                    result = 1;
            }
        } else {
            result = Collide(tree.Node(node).back, ray, start, mid) != 0;
            if (!result) {
                result = Collide(tree.Node(node).front, ray, mid, end) != 0;
            }
        }
    }
    return result;
}

int VIZone::CollideLeaf(int leaf, VIEnvRay &ray, VIVect3 &start)
{
    int result = 0;
    int zone = leaves[leaf].flags & ray.mask;
    if (ray.retest || ray.lastZone != zone) {
        float time = start.Dot(ray.direction) - ray.start.Dot(ray.direction);
        time *= ray.invLength;
        result = ray.Hit(zone, start, time);
        if (result)
            ray.hitTime = time;
        ray.lastZone = zone;
        ray.retest = 0;
    }
    return result;
}
