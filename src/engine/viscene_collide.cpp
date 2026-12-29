// VIScene: running into things, and what is done with all actors of a list. The classes are partial.
#include "vimath.h"

template <class T> class VIArray {
public:
    T &operator[](int i) const { return data[i]; }

    int size;                   // 0x00
    T *data;                    // 0x04
};

template <class T> class VIStack {
public:
    int Size() const { return size; }
    T &operator[](int i) const { return data[i]; }

    int size;                   // 0x00
    int capacity;               // 0x04
    T *data;                    // 0x08
};

class VIScene;
class VISceneFilter;

class VICollRay {
public:
    VIVect3 from;               // 0x00
    VIVect3 to;                 // 0x0C
};

class VICollSphere {
public:
    VIVect3 from;               // 0x00
    VIVect3 to;                 // 0x0C
    int unknown18[16];
    float radius;               // 0x58
};

struct VISceneCollVars {
    int hits;                   // 0x00
    VIScene *scene;             // 0x04
    VISceneFilter *filter;      // 0x08
    VICollSphere *sphere;       // 0x0C
    int stamp;                  // 0x10
    VIVect3 from;               // 0x14
    VIVect3 to;                 // 0x20
    float radius;               // 0x2C
};

struct VISceneCollRayVars {
    int hits;                   // 0x00
    VIScene *scene;             // 0x04
    VISceneFilter *filter;      // 0x08
    VICollRay *ray;             // 0x0C
    int stamp;                  // 0x10
    VIVect3 from;               // 0x14
    VIVect3 to;                 // 0x20
};

class VIWorld {
public:
    int Collide(VISceneCollVars &vars);
    int Collide(VISceneCollRayVars &vars);

    int unknown0[336];
};

struct VISceneQuery {
    int unknown0;
    VIStack<int> actors;        // 0x04
};

struct VIActor {
    int unknown0[16];
    int flags;                  // 0x40
};

struct VIMaterialPal {
    int unknown0[2];
    VIArray<int> entries;       // 0x08
};

class VIScene {
public:
    int Collide(VICollSphere &sphere, VISceneFilter &filter);
    int Collide(VICollRay &ray, VISceneFilter &filter);
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VISceneQuery &query);
    int CollideActor(VICollSphere &sphere, VISceneFilter &filter, int actor);
    int UpdateActors(VIArray<int> &actors);
    int UpdateActor(int actor);
    int UpdateProxyActor(int actor);
    int stamp() const { return queryStamp; }

    int unknown0;
    VIWorld world;              // 0x0004
    int collisions;             // 0x0544
    int unknown548[4503];
    int queryStamp;             // 0x4BA4
};

int VIScene::Collide(VICollSphere &sphere, VISceneFilter &filter)
{
    VISceneCollVars vars;
    vars.hits = 0;
    vars.scene = this;
    vars.sphere = &sphere;
    vars.filter = &filter;
    vars.stamp = queryStamp;
    vars.from = sphere.from;
    vars.to = sphere.to;
    vars.radius = sphere.radius;
    int result = world.Collide(vars);
    collisions++;
    return result;
}

int VIScene::Collide(VICollRay &ray, VISceneFilter &filter)
{
    VISceneCollRayVars vars;
    vars.hits = 0;
    vars.scene = this;
    vars.ray = &ray;
    vars.filter = &filter;
    vars.stamp = queryStamp;
    vars.from = ray.from;
    vars.to = ray.to;
    int result = world.Collide(vars);
    collisions++;
    return result;
}

int VIScene::Collide(VICollSphere &sphere, VISceneFilter &filter, VISceneQuery &query)
{
    int hit = 0;
    for (int i = 0; i < query.actors.Size(); i++) {
        if (CollideActor(sphere, filter, query.actors[i]))
            hit = 1;
    }
    collisions++;
    return hit;
}

int VIScene::UpdateActors(VIArray<int> &actors)
{
    for (int i = 0; i < actors.size; i++) {
        int actor = actors[i];
        if (((VIActor *)actor)->flags & 4) {
            if (UpdateProxyActor(actor) < 0)
                return -1;
        } else {
            if (UpdateActor(actor) < 0)
                return -1;
        }
    }
    return 0;
}
