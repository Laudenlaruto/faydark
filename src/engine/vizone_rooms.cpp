// VIZone: testing what a room holds (its own sprite once per pass, then the actors in it), and the pick of a whole zone.

#include "vimath.h"

class VIMatrix44;
class VICollRay;
class VICollSphere;
class VIPickSegment;
class VISceneFilter;
class VISceneQuery;
class VIActorFilter;
class VIQueryTriList;

class VIScene {
public:
    int CollideSprite(VICollSphere &sphere, VISceneFilter &filter, int sprite);
    int CollideSprite(VICollRay &ray, VISceneFilter &filter, int sprite);
    int PickSprite(VIPickSegment &segment, VISceneFilter &filter, int sprite);
    int CollideActor(VICollSphere &sphere, VISceneFilter &filter, int actor);
    int CollideActor(VICollRay &ray, VISceneFilter &filter, int actor);
    int PickActor(VIPickSegment &segment, VISceneFilter &filter, int actor);
    int QueryProximalActor(int actor, VISphere &sphere, VISceneQuery &query);
    int QueryIntersectionSprite(int sprite, VIBBox &box, const VIMatrix44 &world, VIQueryTriList &tris);
    int QueryIntersectionActor(int actor, VIBBox &box, VIActorFilter &filter, VIQueryTriList &tris);

    char pad0[0x544];
    int pass; // 0x544
};

class VICollide {
public:
    void SetWorld(const VIMatrix44 &world);
};

class VIRaster {
public:
    void SetModelView(const VIMatrix44 &world);
    int SetPreTranslations(int count, VIVect3 *translations, const VIVect3 &offset);
};

struct VIZoneActorNode {
    int pad0;
    int actor; // 0x4
    char pad8[8];
    VIZoneActorNode *next; // 0x10
};

struct VIZoneRoomPoly {
    char pad00[0x14];
    int numVerts; // 0x14
    char pad18[8];
};

struct VIZoneRoom {
    int flags;     // 0x0
    VIBBox bounds; // 0x4
    int sprite;    // 0x1C
    int pass;      // 0x20
    int testPass;  // 0x24
    char pad28[0x24];
    int poly;                  // 0x4C
    int pad50;
    int numVerts;              // 0x54
    int pad58;
    VIZoneRoomPoly *polys;     // 0x5C
    VIVect3 *verts;            // 0x60
    int pad64;

    int Vertex(VIVect3 &v);
    VIZoneActorNode *actors; // 0x68
    char pad6C[0xC];
};

struct VIZoneRoomArray {
    int count;
    VIZoneRoom *data;

    VIZoneRoom &operator[](int i) const { return data[i]; }
};

struct VIPreTranslations {
    int count;
    VIVect3 *data;

    int Count() const { return count; }
    VIVect3 *Data() const { return data; }
};

struct VISceneCollVars {
    int pass;
    VIScene *scene;        // 0x4
    VISceneFilter *filter; // 0x8
    VICollSphere *sphere;  // 0xC
    VICollide *collide;    // 0x10
};

struct VISceneCollRayVars {
    int pass;
    VIScene *scene;        // 0x4
    VISceneFilter *filter; // 0x8
    VICollRay *ray;        // 0xC
    VICollide *collide;    // 0x10
};

struct VIScenePickVars {
    int pass;
    VIScene *scene;          // 0x4
    VISceneFilter *filter;   // 0x8
    VIPickSegment *segment;  // 0xC
    VIRaster *raster;        // 0x10
};

struct VISceneProxQueryVars {
    int pass;
    VIScene *scene;      // 0x4
    char sphere[0x10];   // 0x8: VISphere
    VISceneQuery *query; // 0x18
};

struct VISceneIntersectVars {
    int pass;
    VIBBox box;             // 0x4
    VIScene *scene;         // 0x1C
    VIActorFilter *filter;  // 0x20
    int pad24;
    VIQueryTriList *tris;   // 0x28
};

class VIZone {
public:
    static VIMatrix44 IdentityMatrix;

    int Pick(VIScenePickVars &vars);
    int Pick(int flags, VIScenePickVars &vars);
    int CollideRoom(int room, VISceneCollVars &vars);
    int CollideRoom(int room, VISceneCollRayVars &vars);
    int PickRoom(int room, VIScenePickVars &vars);
    int QueryProximalRoom(int room, VISceneProxQueryVars &vars);
    int QueryIntersectionRoom(int room, VISceneIntersectVars &vars);

    char pad0[0x44];
    int root; // 0x44
    char pad48[0xC];
    VIPreTranslations preTranslations; // 0x54
    VIZoneRoomArray rooms;             // 0x5C
};

int VIZone::Pick(VIScenePickVars &vars)
{
    int result = 0;
    if (preTranslations.Count() > 0) {
        if (vars.raster->SetPreTranslations(preTranslations.Count(), preTranslations.Data(), VIVect3()) < 0)
            return -1;
    }
    if (root) {
        if (Pick(0, vars))
            result = 1;
    } else {
        result = Pick(0x40000000, vars) != 0;
    }
    return result;
}

int VIZone::CollideRoom(int room, VISceneCollVars &vars)
{
    int result = 0;
    if (rooms[room].testPass != vars.scene->pass) {
        int sprite = rooms[room].sprite;
        rooms[room].testPass = vars.scene->pass;
        if (sprite != -1) {
            vars.collide->SetWorld(IdentityMatrix);
            result = vars.scene->CollideSprite(*vars.sphere, *vars.filter, sprite) != 0;
        }
    }
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->CollideActor(*vars.sphere, *vars.filter, node->actor))
            result = 1;
        node = node->next;
    }
    return result;
}

int VIZone::CollideRoom(int room, VISceneCollRayVars &vars)
{
    int result = 0;
    if (rooms[room].testPass != vars.scene->pass) {
        int sprite = rooms[room].sprite;
        rooms[room].testPass = vars.scene->pass;
        if (sprite != -1) {
            vars.collide->SetWorld(IdentityMatrix);
            result = vars.scene->CollideSprite(*vars.ray, *vars.filter, sprite) != 0;
        }
    }
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->CollideActor(*vars.ray, *vars.filter, node->actor))
            result = 1;
        node = node->next;
    }
    return result;
}

int VIZone::PickRoom(int room, VIScenePickVars &vars)
{
    int result = 0;
    if (rooms[room].testPass != vars.scene->pass) {
        int sprite = rooms[room].sprite;
        rooms[room].testPass = vars.scene->pass;
        if (sprite != -1) {
            vars.raster->SetModelView(IdentityMatrix);
            result = vars.scene->PickSprite(*vars.segment, *vars.filter, sprite);
        }
    }
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->PickActor(*vars.segment, *vars.filter, node->actor))
            result = 1;
        node = node->next;
    }
    return result;
}

int VIZone::QueryProximalRoom(int room, VISceneProxQueryVars &vars)
{
    if (rooms[room].bounds.CullIntersect(*(VISphere *)vars.sphere))
        return 0;
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->QueryProximalActor(node->actor, *(VISphere *)vars.sphere, *vars.query) < 0)
            return -1;
        node = node->next;
    }
    return 0;
}

int VIZone::QueryIntersectionRoom(int room, VISceneIntersectVars &vars)
{
    if (rooms[room].testPass != vars.scene->pass) {
        rooms[room].testPass = vars.scene->pass;
        if (rooms[room].sprite != -1) {
            if (vars.scene->QueryIntersectionSprite(rooms[room].sprite, vars.box, IdentityMatrix, *vars.tris) < 0)
                return -1;
        }
    }
    VIZoneActorNode *node = rooms[room].actors;
    while (node != (VIZoneActorNode *)-1) {
        if (vars.scene->QueryIntersectionActor(node->actor, vars.box, *vars.filter, *vars.tris) < 0)
            return -1;
        node = node->next;
    }
    return 0;
}

int VIZoneRoom::Vertex(VIVect3 &v)
{
    verts[numVerts] = v;
    numVerts++;
    polys[poly].numVerts++;
    return 0;
}
