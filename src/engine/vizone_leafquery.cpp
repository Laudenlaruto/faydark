// VIZone leaf queries: visit the leaf's room once per query.

struct VIZoneQueryVars {
    int stamp;
};

struct VISceneEmitterQueryVars : VIZoneQueryVars {};
struct VISceneIntersectVars : VIZoneQueryVars {};
struct VISceneProxQueryVars : VIZoneQueryVars {};
struct VISceneBBoxQueryVars : VIZoneQueryVars {};

struct VIZoneLeaf {
    int room;
    int f4;
};

struct VIZoneRoom {
    char pad0[0x20];
    int stamp;
    char pad24[0x78 - 0x24];
};

class VIZone {
public:
    int QueryEmittersLeaf(int leaf, VISceneEmitterQueryVars &vars);
    int QueryEmittersRoom(int room, VISceneEmitterQueryVars &vars);
    int QueryIntersectionLeaf(int leaf, VISceneIntersectVars &vars);
    int QueryIntersectionRoom(int room, VISceneIntersectVars &vars);
    int QueryProximalLeaf(int leaf, VISceneProxQueryVars &vars);
    int QueryProximalRoom(int room, VISceneProxQueryVars &vars);
    int QueryVolumeLeaf(int leaf, VISceneBBoxQueryVars &vars);
    int QueryVolumeRoom(int room, VISceneBBoxQueryVars &vars);

    char pad0[0x50];
    VIZoneLeaf *mLeaves;
    char pad54[0xC];
    VIZoneRoom *mRooms;

    int LeafRoom(int leaf) { return mLeaves[leaf].room; }
    VIZoneRoom &Room(int room) { return mRooms[room]; }
};

#ifdef NONMATCHING
// not yet matching: register allocation differs
int VIZone::QueryEmittersLeaf(int leaf, VISceneEmitterQueryVars &vars)
{
    int stamp = vars.stamp;
    int room = LeafRoom(leaf);
    VIZoneRoom &entry = Room(room);

    if (entry.stamp != stamp) {
        entry.stamp = stamp;
        if (QueryEmittersRoom(room, vars) < 0) {
            return -1;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// not yet matching: register allocation differs
int VIZone::QueryIntersectionLeaf(int leaf, VISceneIntersectVars &vars)
{
    int stamp = vars.stamp;
    int room = LeafRoom(leaf);
    VIZoneRoom &entry = Room(room);

    if (entry.stamp != stamp) {
        entry.stamp = stamp;
        if (QueryIntersectionRoom(room, vars) < 0) {
            return -1;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// not yet matching: register allocation differs
int VIZone::QueryProximalLeaf(int leaf, VISceneProxQueryVars &vars)
{
    int stamp = vars.stamp;
    int room = LeafRoom(leaf);
    VIZoneRoom &entry = Room(room);

    if (entry.stamp != stamp) {
        entry.stamp = stamp;
        if (QueryProximalRoom(room, vars) < 0) {
            return -1;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// not yet matching: register allocation differs
int VIZone::QueryVolumeLeaf(int leaf, VISceneBBoxQueryVars &vars)
{
    int stamp = vars.stamp;
    int room = LeafRoom(leaf);
    VIZoneRoom &entry = Room(room);

    if (entry.stamp != stamp) {
        entry.stamp = stamp;
        if (QueryVolumeRoom(room, vars) < 0) {
            return -1;
        }
    }
    return 0;
}
#endif
