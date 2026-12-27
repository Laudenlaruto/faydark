// VIWorld: the whole-world forms of the queries, which start at the root (or at no particular zone) and count the pass.

struct VISceneInsertVars {
    int pass;
};

struct VISceneEmitterQueryVars {
    int pass;
};

struct VISceneIntersectVars {
    int pass;
};

struct VISceneProxQueryVars {
    int pass;
};

struct VISceneBBoxQueryVars {
    int pass;
};

struct VISceneRendVars {
    int pass;
};

struct VISceneBBoxStreamVars {
    int pass;
};

struct VISceneStreamRadialVars {
    int pass;
};

struct VISceneVisQueryVars {
    int pass;
    char pad4[0x30];
    int depth; // 0x34
};

class VIWorld {
public:
    int InsertActor(VISceneInsertVars &vars);
    int InsertActor(int flags, VISceneInsertVars &vars);
    int QueryEmitters(VISceneEmitterQueryVars &vars);
    int QueryEmitters(int flags, VISceneEmitterQueryVars &vars);
    int QueryIntersection(VISceneIntersectVars &vars);
    int QueryIntersection(int flags, VISceneIntersectVars &vars);
    int QueryProximal(VISceneProxQueryVars &vars);
    int QueryProximal(int flags, VISceneProxQueryVars &vars);
    int QueryVolume(VISceneBBoxQueryVars &vars);
    int QueryVolume(int flags, VISceneBBoxQueryVars &vars);
    int RenderByVolume(VISceneRendVars &vars);
    int RenderByVolume(int flags, VISceneRendVars &vars);
    int Stream(VISceneBBoxStreamVars &vars);
    int Stream(int flags, VISceneBBoxStreamVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int Stream(int flags, VISceneStreamRadialVars &vars);
    int QueryVisible(VISceneVisQueryVars &vars);
    int QueryVisible(int flags, VISceneVisQueryVars &vars);

    char pad0[0x34];
    int root; // 0x34
    char pad38[0xC];
    int pass; // 0x44
};

int VIWorld::InsertActor(VISceneInsertVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (InsertActor(0, vars) < 0)
            return -1;
    } else {
        if (InsertActor(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::QueryEmitters(VISceneEmitterQueryVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (QueryEmitters(0, vars) < 0)
            return -1;
    } else {
        if (QueryEmitters(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::QueryIntersection(VISceneIntersectVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (QueryIntersection(0, vars) < 0)
            return -1;
    } else {
        if (QueryIntersection(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::QueryProximal(VISceneProxQueryVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (QueryProximal(0, vars) < 0)
            return -1;
    } else {
        if (QueryProximal(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::QueryVolume(VISceneBBoxQueryVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (QueryVolume(0, vars) < 0)
            return -1;
    } else {
        if (QueryVolume(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::RenderByVolume(VISceneRendVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (RenderByVolume(0, vars) < 0)
            return -1;
    } else {
        if (RenderByVolume(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::Stream(VISceneBBoxStreamVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (Stream(0, vars) < 0)
            return -1;
    } else {
        if (Stream(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::Stream(VISceneStreamRadialVars &vars)
{
    vars.pass = pass;
    if (root) {
        if (Stream(0, vars) < 0)
            return -1;
    } else {
        if (Stream(0x40000000, vars) < 0)
            return -1;
    }
    pass++;
    return 0;
}

int VIWorld::QueryVisible(VISceneVisQueryVars &vars)
{
    vars.pass = pass;
    vars.depth++;
    if (root) {
        if (QueryVisible(0, vars) < 0)
            return -1;
    } else {
        if (QueryVisible(0x40000000, vars) < 0)
            return -1;
    }
    vars.depth = 0;
    pass++;
    return 0;
}
