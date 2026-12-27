// VIZone: the whole-zone forms of the queries, which start at the root leaf when the zone has one, else at room 0.

struct VIVect3;

class VIScene {
public:
    void UpdateActors();
};

struct VISceneInsertVars;
struct VISceneStreamRadialVars;
struct VISceneProxQueryVars;
struct VISceneVisQueryVars;
struct VISceneBBoxQueryVars;
struct VISceneEmitterQueryVars;

struct VISceneBBoxStreamVars {
    int pass;
    VIScene *scene; // 0x4
};

class VICollide {
public:
    int SetPreTranslations(int count, VIVect3 *translations);
};

struct VISceneCollVars {
    int pass;
    char pad4[0xC];
    VICollide *collide; // 0x10
};

struct VISceneCollRayVars {
    int pass;
    char pad4[0xC];
    VICollide *collide; // 0x10
};

struct VIPreTranslations {
    int count;
    VIVect3 *data;

    int Count() const { return count; }
    VIVect3 *Data() const { return data; }
};

class VIZone {
public:
    int InsertActor(VISceneInsertVars &vars);
    int InsertActor(int flags, VISceneInsertVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int Stream(int flags, VISceneStreamRadialVars &vars);
    int Stream(VISceneBBoxStreamVars &vars);
    int Stream(int flags, VISceneBBoxStreamVars &vars);
    int QueryProximal(VISceneProxQueryVars &vars);
    int QueryProximal(int flags, VISceneProxQueryVars &vars);
    int QueryVisible(VISceneVisQueryVars &vars);
    int QueryVisible(int flags, VISceneVisQueryVars &vars);
    int QueryVolume(VISceneBBoxQueryVars &vars);
    int QueryVolume(int flags, VISceneBBoxQueryVars &vars);
    int QueryEmitters(VISceneEmitterQueryVars &vars);
    int QueryEmitters(int flags, VISceneEmitterQueryVars &vars);
    int Collide(VISceneCollVars &vars);
    int Collide(int flags, VISceneCollVars &vars);
    int Collide(VISceneCollRayVars &vars);
    int Collide(int flags, VISceneCollRayVars &vars);

    char pad0[0x44];
    int root; // 0x44
    char pad48[0xC];
    VIPreTranslations preTranslations; // 0x54
};

class VIWorld {
public:
    int Collide(VISceneCollVars &vars);
    int Collide(int flags, VISceneCollVars &vars);
    int Collide(VISceneCollRayVars &vars);
    int Collide(int flags, VISceneCollRayVars &vars);

    char pad0[0x34];
    int root; // 0x34
    char pad38[0xC];
    int pass; // 0x44
};

int VIZone::InsertActor(VISceneInsertVars &vars)
{
    if (root) {
        if (InsertActor(0, vars) < 0)
            return -1;
    } else {
        if (InsertActor(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::Stream(VISceneStreamRadialVars &vars)
{
    if (root) {
        if (Stream(0, vars) < 0)
            return -1;
    } else {
        if (Stream(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryProximal(VISceneProxQueryVars &vars)
{
    if (root) {
        if (QueryProximal(0, vars) < 0)
            return -1;
    } else {
        if (QueryProximal(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryVisible(VISceneVisQueryVars &vars)
{
    if (root) {
        if (QueryVisible(0, vars) < 0)
            return -1;
    } else {
        if (QueryVisible(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryVolume(VISceneBBoxQueryVars &vars)
{
    if (root) {
        if (QueryVolume(0, vars) < 0)
            return -1;
    } else {
        if (QueryVolume(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::QueryEmitters(VISceneEmitterQueryVars &vars)
{
    if (root) {
        if (QueryEmitters(0, vars) < 0)
            return -1;
    } else {
        if (QueryEmitters(0x40000000, vars) < 0)
            return -1;
    }
    return 0;
}

int VIZone::Stream(VISceneBBoxStreamVars &vars)
{
    if (root) {
        if (Stream(0, vars) < 0)
            return -1;
    } else {
        if (Stream(0x40000000, vars) < 0)
            return -1;
    }
    vars.scene->UpdateActors();
    return 0;
}

int VIZone::Collide(VISceneCollVars &vars)
{
    int result = 0;
    if (preTranslations.Count() > 0) {
        if (vars.collide->SetPreTranslations(preTranslations.Count(), preTranslations.Data()) < 0)
            return -1;
    }
    if (root) {
        if (Collide(0, vars))
            result = 1;
    } else {
        result = Collide(0x40000000, vars) != 0;
    }
    return result;
}

int VIWorld::Collide(VISceneCollVars &vars)
{
    vars.pass = pass;
    int result = 0;
    if (root) {
        if (Collide(0, vars))
            result = 1;
    } else {
        result = Collide(0x40000000, vars) != 0;
    }
    pass++;
    return result;
}

int VIZone::Collide(VISceneCollRayVars &vars)
{
    int result = 0;
    if (preTranslations.Count() > 0) {
        if (vars.collide->SetPreTranslations(preTranslations.Count(), preTranslations.Data()) < 0)
            return -1;
    }
    if (root) {
        if (Collide(0, vars))
            result = 1;
    } else {
        result = Collide(0x40000000, vars) != 0;
    }
    return result;
}

int VIWorld::Collide(VISceneCollRayVars &vars)
{
    vars.pass = pass;
    int result = 0;
    if (root) {
        if (Collide(0, vars))
            result = 1;
    } else {
        result = Collide(0x40000000, vars) != 0;
    }
    pass++;
    return result;
}
