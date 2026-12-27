// VIZone: visiting one leaf of the zone's BSP (its room is visited once per pass), and walking a room's actors.

#include "vimath.h"

class VIRaster;
class VICamera;
class VIBBox;
class VISphere;
class VISceneQuery;

class VIScene {
public:
    void ReleaseSprite(int sprite);
    int QueryVisibleActor(int actor, VISphere &sphere, VISceneQuery &query);
    int QueryVolumeActor(int actor, VIBBox &box, VISceneQuery &query);
};

class VICollRay {
public:
    VIVect3 GetHitPoint();
};

class VIPickSegment {
public:
    VIVect3 GetHitPoint();
};

struct VIZoneActorNode {
    int pad0;
    int actor; // 0x4
    char pad8[8];
    VIZoneActorNode *next; // 0x10
};

struct VIZoneRoom {
    int flags; // 0x0
    char pad4[0x18];
    int sprite; // 0x1C
    int pass;   // 0x20
    char pad24[0x44];
    VIZoneActorNode *actors; // 0x68
    char pad6C[0xC];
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

struct VISceneCollVars {
    int pass;
    char pad4[8];
    VICollRay *ray; // 0xC
    char pad10[0x10];
    VIVect3 hit; // 0x20
};

struct VISceneCollRayVars {
    int pass;
    char pad4[8];
    VICollRay *ray; // 0xC
    char pad10[0x10];
    VIVect3 hit; // 0x20
};

struct VIScenePickVars {
    int pass;
    char pad4[8];
    VIPickSegment *segment; // 0xC
    char pad10[0x10];
    VIVect3 hit; // 0x20
};

struct VISceneProxQueryVars {
    int pass;
};

struct VISceneBBoxQueryVars {
    int pass;
    VIScene *scene;       // 0x4
    char box[0x18];       // 0x8: VIBBox
    VISceneQuery *query;  // 0x20
};

struct VISceneEmitterQueryVars {
    int pass;
};

struct VISceneIntersectVars {
    int pass;
};

struct VISceneVisQueryVars {
    int pass;
    VIScene *scene;      // 0x4
    char sphere[0x10];   // 0x8: VISphere
    VISceneQuery *query; // 0x18
    char pad1C[0x1C];
    int frustumOnly; // 0x38
};

struct VISceneRendVars {
    int pass;
    char pad4[0x28];
    int skipHidden; // 0x2C
};

struct VISceneStreamVars {
    int pass;
    VIScene *scene; // 0x4
};

class VIZone {
public:
    int CollideLeaf(int leaf, VISceneCollVars &vars);
    int CollideLeaf(int leaf, VISceneCollRayVars &vars);
    int PickLeaf(int leaf, VIScenePickVars &vars);
    int CollideRoom(int room, VISceneCollVars &vars);
    int CollideRoom(int room, VISceneCollRayVars &vars);
    int PickRoom(int room, VIScenePickVars &vars);
    int QueryProximalLeaf(int leaf, VISceneProxQueryVars &vars);
    int QueryProximalRoom(int room, VISceneProxQueryVars &vars);
    int QueryVolumeLeaf(int leaf, VISceneBBoxQueryVars &vars);
    int QueryVolumeRoom(int room, VISceneBBoxQueryVars &vars);
    int QueryEmittersLeaf(int leaf, VISceneEmitterQueryVars &vars);
    int QueryEmittersRoom(int room, VISceneEmitterQueryVars &vars);
    int QueryIntersectionLeaf(int leaf, VISceneIntersectVars &vars);
    int QueryIntersectionRoom(int room, VISceneIntersectVars &vars);
    int QueryVisibleLeaf(int leaf, VISceneVisQueryVars &vars);
    int QueryVisibleRoom(int room, VISceneVisQueryVars &vars);
    int QueryThroughPortals(int room, VISceneVisQueryVars &vars);
    int RenderLeaf(int leaf, VISceneRendVars &vars);
    int RenderRoom(int room, VISceneRendVars &vars);
    int StreamRoomOut(int room, VISceneStreamVars &vars);

    char pad0[0x4C];
    VIZoneLeafArray leaves; // 0x4C
    char pad54[8];
    VIZoneRoomArray rooms; // 0x5C
};

int VIZone::CollideLeaf(int leaf, VISceneCollVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    int result = 0;
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (CollideRoom(room, vars)) {
            result = 1;
            vars.hit = vars.ray->GetHitPoint();
        }
    }
    return result;
}

int VIZone::CollideLeaf(int leaf, VISceneCollRayVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    int result = 0;
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (CollideRoom(room, vars)) {
            result = 1;
            vars.hit = vars.ray->GetHitPoint();
        }
    }
    return result;
}

int VIZone::PickLeaf(int leaf, VIScenePickVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    int result = 0;
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (PickRoom(room, vars)) {
            result = 1;
            vars.hit = vars.segment->GetHitPoint();
        }
    }
    return result;
}

int VIZone::QueryProximalLeaf(int leaf, VISceneProxQueryVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (QueryProximalRoom(room, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryVolumeLeaf(int leaf, VISceneBBoxQueryVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (QueryVolumeRoom(room, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryEmittersLeaf(int leaf, VISceneEmitterQueryVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (QueryEmittersRoom(room, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryIntersectionLeaf(int leaf, VISceneIntersectVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if (QueryIntersectionRoom(room, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryVisibleLeaf(int leaf, VISceneVisQueryVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if ((r.flags & 1) || !vars.frustumOnly) {
            if (QueryVisibleRoom(room, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::RenderLeaf(int leaf, VISceneRendVars &vars)
{
    int room = leaves[leaf].room;
    VIZoneRoom &r = rooms[room];
    if (r.pass != vars.pass) {
        r.pass = vars.pass;
        if ((r.flags & 1) || !vars.skipHidden) {
            if (RenderRoom(room, vars) < 0)
                return -1;
        }
    }
    return 0;
}

int VIZone::StreamRoomOut(int room, VISceneStreamVars &vars)
{
    if (rooms[room].sprite != -1)
        vars.scene->ReleaseSprite(rooms[room].sprite);
    rooms[room].sprite = -1;
    rooms[room].flags |= 2;
    return 0;
}

int VIZone::QueryVolumeRoom(int room, VISceneBBoxQueryVars &vars)
{
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->QueryVolumeActor(node->actor, *(VIBBox *)vars.box, *vars.query) < 0)
            return -1;
        node = node->next;
    }
    return 0;
}

int VIZone::QueryVisibleRoom(int room, VISceneVisQueryVars &vars)
{
    if (QueryThroughPortals(room, vars) < 0)
        return -1;
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->QueryVisibleActor(node->actor, *(VISphere *)vars.sphere, *vars.query) < 0)
            return -1;
        node = node->next;
    }
    return 0;
}
