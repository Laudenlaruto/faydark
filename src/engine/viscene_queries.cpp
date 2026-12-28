// VIScene: what is asked of its world, and the actors in the rooms. The classes are partial.
#include "vicontainers.h"
#include "vimap.h"
#include "vimath.h"

class VIScene;
class VIRaster;
class VISoundDevice;
class VIDictionary;
class VILoader;
class VICollSphere;
class VICollRay;
class VISprite;
class VIEmitterQuery;
struct VIActor;

class VICollide {
public:
    int Cull(VICollSphere &sphere, VISphere &bounds);
    int Cull(VICollRay &ray, VISphere &bounds);
    int SetWorld(const VIMatrix44 &matrix);
};

// Which actors are left out.
class VISceneFilter {
public:
    int unknown0;
    int actor;                  // 0x04: the last one that was hit
    int sprite;                 // 0x08
    int attachment;             // 0x0C

    virtual int FilterActor(VIScene &scene, int actor);
};

class VISceneQuery {
public:
    int EndQuery();

    int limit;                  // 0x00
    int unknown4[3];
    VIMultiMap<float, int> actors;  // 0x10

    virtual int FilterActor(VIScene &scene, int actor);
};

class VIEmitterQuery {
public:
    int unknown0[2];
    int actor;                  // 0x08
    int sprite;                 // 0x0C
};

class VISprite {
public:
    int id;                     // 0x00
    int users;                  // 0x04
    int unknown8[12];
    int shared;                 // 0x38: another sprite it holds, or -1

    virtual ~VISprite();
    virtual int Raster();
    virtual int Pick();
    virtual int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    virtual int Unknown6();
    virtual int QueryEmitters(VIScene &scene, const VIMatrix44 &matrix, VIEmitterQuery &query);
    virtual int Unknown8();
    virtual int Unknown9();
    virtual int Release(VIScene &scene, VIDictionary &dictionary, VIRaster *raster, VISoundDevice *sound, VICollide &collide);
};

class VICamera {
public:
    int unknown0[7];
    VIVect3 location;           // 0x1C
    int unknown28[2];
    int view[16];               // 0x30: a VIMatrix44
};

struct VIActor {
    VIMatrix44 matrix;          // 0x00
    int flags;                  // 0x40
    VIVect3 location;           // 0x44
    int unknown50[4];
    int sprite;                 // 0x60
    int unknown64[7];
    int stamp;                  // 0x80: of the query that saw it last
    int unknown84;
    VISphere bounds;            // 0x88
    int firstOccup;             // 0x98
    int lastOccup;              // 0x9C
};

struct VIZoneRoom {
    int unknown0[26];
    int first;                  // 0x68: VISceneOccup
    int last;                   // 0x6C
    int unknown70[2];
};

struct VIZoneLeaf {
    int room;                   // 0x00
    unsigned int flags;         // 0x04
};

struct VIZone {
    int unknown0[19];
    VIArray<VIZoneLeaf> leaves; // 0x4C
    int unknown54[2];
    VIArray<VIZoneRoom> rooms;  // 0x5C
    int unknown64[123];
};

struct VISceneProxQueryVars {
    VISceneProxQueryVars() { sphere.c.Set(0.0f, 0.0f, 0.0f); sphere.r = 0.0f; }

    int f0;
    VIScene *scene;             // 0x04
    VISphere sphere;            // 0x08
    VISceneQuery *query;        // 0x18
};

struct VIScenePickVars;
struct VIPickSegment {
    VIVect3 from;               // 0x00
    VIVect3 to;                 // 0x0C
};

struct VIScenePickVars {
    int f0;
    VIScene *scene;             // 0x04
    VISceneFilter *filter;      // 0x08
    VIPickSegment *segment;     // 0x0C
    VIRaster *raster;           // 0x10
    VIVect3 from;               // 0x14
    VIVect3 to;                 // 0x20
};

struct VISceneStreamRadialVars {
    int f0;
    VIScene *scene;             // 0x04
    VIDictionary *dictionary;   // 0x08
    VIRaster *raster;           // 0x0C
    int unknown10;
    VICollide *collide;         // 0x14
    VILoader *loader;           // 0x18
    int f1C;
    int f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    VIVect3 location;           // 0x38
};

class VIWorld {
public:
    int QueryProximal(VISceneProxQueryVars &vars);
    int Pick(VIScenePickVars &vars);
    int Stream(VISceneStreamRadialVars &vars);
    int FindLeaf(const VIVect3 &at, int &zone, int &leaf) const;

    VIVect3 f0;
    int unknownC[5];
    float size;                 // 0x20
    int unknown24[9];
    VIArray<VIZone> zones;      // 0x48
    int unknown50[2];
};

class VIClipStack {
public:
    int Reset();
};

class VILoader {
public:
    int CompleteAll(VIScene &scene);
    int AllComplete();
};

class VIResource {
public:
    int id;                     // 0x00
    int users;                  // 0x04
};

class VIRefMap : public VIResource {
public:
    VIMap<int, int> map;        // 0x08
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VIScene {
public:
    struct VISceneOccup {
        short zone;                 // 0x00
        short room;                 // 0x02
        VIActor *actor;             // 0x04
        int next;                   // 0x08: of the same actor
        int previous;               // 0x0C
        int nextInRoom;             // 0x10
        int previousInRoom;         // 0x14
    };

    int QueryProximalActors(const VISphere &sphere, VISceneQuery &query);
    int Pick(VIPickSegment &segment, VISceneFilter &filter);
    int StreamFillCache(const VIVect3 &location, VILoader &loader, int a);
    int StreamClearCache(VILoader &loader, int a);
    int ReleaseSprite(int index);
    int ReleaseRefMap(int index);
    int UpdateActors();
    int UpdateProxyActor(int actor);
    int InsertActor(int actor, int zone, int room);
    int RemoveActor(int actor);
    int CollideActor(VICollSphere &sphere, VISceneFilter &filter, int actor);
    int CollideActor(VICollRay &ray, VISceneFilter &filter, int actor);
    int QueryProximalActor(int actor, VISphere &sphere, VISceneQuery &query);
    int QueryEmittersAtLocation(const VICamera &camera, VIEmitterQuery &query);
    int QueryEmittersAtLocationActor(int actor, const VICamera &camera, VIEmitterQuery &query);
    int QueryEmittersActor(int actor, const VICamera &camera, const VISphere &sphere, VIEmitterQuery &query);

    int unknown0;
    VIWorld world;              // 0x0004
    int unknown5C[223];
    VIList<VISceneOccup> occups;    // 0x03D8
    VIPool<VISprite *> sprites; // 0x03E4
    int unknown3FC[6];
    VIPool<VIRefMap *> refMaps; // 0x0414
    int unknown42C[8];
    int f44C;
    int unknown450[32];
    VIMatrix44 view;            // 0x04D0
    VIClipStack clip;           // 0x0510
    int unknown514[12];
    int stamp;                  // 0x0544: one more after every query
    char unknown548[0x2A48 - 0x548];
    float streamNear[2];        // 0x2A48
    float streamFar[2];         // 0x2A50
    float f2A58;
    float usedNear[2];          // 0x2A5C
    float usedFar[2];           // 0x2A64
    char unknown2A6C[0x4B98 - 0x2A6C];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
    VICollide *collide;         // 0x4BA4
};

int VIScene::QueryProximalActors(const VISphere &sphere, VISceneQuery &query)
{
    VISceneProxQueryVars vars;
    vars.f0 = 0;
    vars.scene = this;
    vars.sphere = sphere;
    vars.query = &query;
    if (world.QueryProximal(vars) < 0)
        return -1;
    query.EndQuery();
    stamp++;
    return 0;
}

int VIScene::Pick(VIPickSegment &segment, VISceneFilter &filter)
{
    VIScenePickVars vars;
    vars.f0 = 0;
    vars.scene = this;
    vars.segment = &segment;
    vars.filter = &filter;
    vars.raster = raster;
    vars.from = segment.from;
    vars.to = segment.to;
    int picked = world.Pick(vars);
    stamp++;
    return picked;
}

#ifdef NONMATCHING
// 63/78: the order of the stores into the variables.
int VIScene::StreamFillCache(const VIVect3 &location, VILoader &loader, int a)
{
    VISceneStreamRadialVars vars;
    f44C = 0;
    usedNear[1] = streamNear[1];
    usedNear[0] = streamNear[0];
    usedFar[1] = streamFar[1];
    usedFar[0] = streamFar[0];
    vars.f0 = 0;
    vars.scene = this;
    vars.dictionary = dictionary;
    vars.raster = raster;
    vars.collide = collide;
    vars.loader = &loader;
    vars.f1C = a;
    vars.f20 = -1;
    vars.f24 = usedNear[1];
    vars.f28 = usedNear[0];
    vars.f2C = usedFar[1];
    vars.f30 = usedFar[0];
    vars.f34 = 1000000.0f;
    vars.location = location;
    do {
        if (loader.CompleteAll(*this) < 0)
            return -1;
        if (world.Stream(vars) < 0)
            return -1;
        vars.f34 = f2A58;
        stamp++;
    } while (!loader.AllComplete());
    if (UpdateActors() < 0)
        return -1;
    f44C = 0;
    return 0;
}
#endif

#ifdef NONMATCHING
// 22/64: the order of the stores into the variables.
int VIScene::StreamClearCache(VILoader &loader, int a)
{
    VISceneStreamRadialVars vars;
    usedNear[1] = streamNear[1];
    usedNear[0] = streamNear[0];
    usedFar[1] = streamFar[1];
    usedFar[0] = streamFar[0];
    vars.f0 = 0;
    vars.scene = this;
    vars.dictionary = dictionary;
    vars.raster = raster;
    vars.collide = collide;
    vars.loader = &loader;
    vars.f1C = a;
    vars.f20 = -1;
    vars.f24 = 0.0f;
    vars.f28 = usedNear[0];
    vars.f2C = 0.0f;
    vars.f30 = usedFar[0];
    vars.f34 = 1000000.0f;
    vars.location = world.f0;
    vars.location.x -= world.size;
    vars.location.y -= world.size;
    vars.location.z -= world.size;
    return world.Stream(vars) < 0 ? -1 : 0;
}
#endif

int VIScene::ReleaseSprite(int index)
{
    if (sprites[index]->shared != -1)
        ReleaseSprite(sprites[index]->shared);
    if (--sprites[index]->users <= 0) {
        if (sprites[index]->Release(*this, *dictionary, raster, sound, *collide) < 0)
            return -1;
        delete sprites[index];
        if (sprites.Erase(index) < 0)
            return -1;
    }
    return 0;
}

int VIScene::ReleaseRefMap(int index)
{
    VIRefMap *refs = refMaps[index];
    if (--refs->users <= 0) {
        if (refs->id && dictionary->Remove(*refs) < 0)
            return -1;
        delete refs;
        if (refMaps.Erase(index) < 0)
            return -1;
    }
    return 0;
}

int VIScene::UpdateProxyActor(int index)
{
    VIActor *actor = (VIActor *)index;
    int zone;
    int leaf;
    if (world.FindLeaf(actor->location, zone, leaf) < 0)
        return -1;
    int room = world.zones[zone].leaves[leaf].room;
    if (RemoveActor(index) < 0)
        return -1;
    return InsertActor(index, zone, room) < 0 ? -1 : 0;
}

int VIScene::InsertActor(int index, int zone, int room)
{
    VIActor *actor = (VIActor *)index;
    int added = occups.Add();
    if (added < 0)
        return -1;
    VISceneOccup *occup = (VISceneOccup *)added;
    VIZoneRoom &place = world.zones[zone].rooms[room];
    if (place.first != -1) {
        ((VISceneOccup *)place.last)->nextInRoom = added;
        occup->previousInRoom = place.last;
    } else {
        occup->previousInRoom = -1;
        place.first = added;
    }
    place.last = added;
    occup->nextInRoom = -1;
    if (actor->firstOccup != -1) {
        ((VISceneOccup *)actor->lastOccup)->next = added;
        occup->previous = actor->lastOccup;
    } else {
        occup->previous = -1;
        actor->firstOccup = added;
    }
    actor->lastOccup = added;
    occup->zone = zone;
    occup->room = room;
    occup->actor = actor;
    occup->next = -1;
    return 0;
}

#ifdef NONMATCHING
// 40/76: retail calculates the zone before it reads the room.
int VIScene::RemoveActor(int index)
{
    VIActor *actor = (VIActor *)index;
    int i = actor->firstOccup;
    while (i != -1) {
        VISceneOccup *occup = (VISceneOccup *)i;
        int zone = occup->zone;
        int room = occup->room;
        int next = occup->next;
        if (occup->nextInRoom != -1)
            ((VISceneOccup *)occup->nextInRoom)->previousInRoom = occup->previousInRoom;
        else
            world.zones[zone].rooms[room].last = occup->previousInRoom;
        if (occup->previousInRoom != -1)
            ((VISceneOccup *)occup->previousInRoom)->nextInRoom = occup->nextInRoom;
        else
            world.zones[zone].rooms[room].first = occup->nextInRoom;
        if (occups.Erase(i) < 0)
            return -1;
        i = next;
    }
    actor->lastOccup = -1;
    actor->firstOccup = -1;
    return 0;
}
#endif

int VIScene::CollideActor(VICollSphere &sphere, VISceneFilter &filter, int index)
{
    int hit = 0;
    VIActor *actor = (VIActor *)index;
    if (!collide->Cull(sphere, actor->bounds)) {
        if (actor->stamp != stamp && !(actor->flags & 0x14)) {
            actor->stamp = stamp;
            if (!filter.FilterActor(*this, index)) {
                VISprite *sprite = sprites[actor->sprite];
                collide->SetWorld(actor->matrix);
                hit = sprite->Collide(sphere, filter, *this, *collide);
                if (hit) {
                    filter.actor = index;
                    filter.sprite = actor->sprite;
                    filter.attachment = -1;
                }
            }
        }
    } else {
        actor->stamp = stamp;
    }
    return hit;
}

int VIScene::CollideActor(VICollRay &ray, VISceneFilter &filter, int index)
{
    VIActor *actor = (VIActor *)index;
    int hit = 0;
    if (actor->stamp != stamp && !(actor->flags & 0x14)) {
        actor->stamp = stamp;
        if (!filter.FilterActor(*this, index)) {
            VISprite *sprite = sprites[actor->sprite];
            if (!collide->Cull(ray, actor->bounds)) {
                collide->SetWorld(actor->matrix);
                hit = sprite->Collide(ray, filter, *this, *collide);
                if (hit) {
                    filter.actor = index;
                    filter.sprite = actor->sprite;
                    filter.attachment = -1;
                }
            }
        }
    }
    return hit;
}

int VIScene::QueryProximalActor(int index, VISphere &sphere, VISceneQuery &query)
{
    VIActor *actor = (VIActor *)index;
    if (actor->stamp != stamp && !(actor->flags & 4) && !query.FilterActor(*this, index)) {
        VIActor *seen = (VIActor *)index;
        seen->stamp = stamp;
        const VIVect3 &at = seen->location;
        float x = at.x - sphere.c.x;
        float y = at.y - sphere.c.y;
        float z = at.z - sphere.c.z;
        float distance = x * x + y * y + z * z;
        if (distance < sphere.r * sphere.r) {
            query.actors.Insert(distance, index);
            if (query.actors.Size() > query.limit)
                query.actors.Erase(query.actors.Prev(query.actors.End()));
        }
    }
    return 0;
}

int VIScene::QueryEmittersAtLocation(const VICamera &camera, VIEmitterQuery &query)
{
    int zone;
    int leaf;
    if (world.FindLeaf(camera.location, zone, leaf) < 0)
        return -1;
    VIZone &place = world.zones[zone];
    int i = place.rooms[place.leaves[leaf].room].first;
    while (i != -1) {
        VISceneOccup *occup = (VISceneOccup *)i;
        if (QueryEmittersAtLocationActor((int)occup->actor, camera, query) < 0)
            return -1;
        i = occup->nextInRoom;
    }
    stamp++;
    return 0;
}

#ifdef NONMATCHING
// 34/59: retail keeps the actor and then the matrix in s0, ours in two registers.
int VIScene::QueryEmittersAtLocationActor(int index, const VICamera &camera, VIEmitterQuery &query)
{
    VIActor *actor = (VIActor *)index;
    if (actor->stamp != stamp && !(actor->flags & 0x24)) {
        actor->stamp = stamp;
        if (actor->bounds.PointInSolid(camera.location)) {
            int sprite = actor->sprite;
            query.actor = (int)actor;
            query.sprite = sprite;
            VIMatrix44 &toView = view;
            toView.Mul(actor->matrix, *(const VIMatrix44 *)camera.view);
            if (sprites[sprite]->QueryEmitters(*this, toView, query) < 0)
                return -1;
        }
    }
    return 0;
}
#endif

#ifdef NONMATCHING
// As QueryEmittersAtLocationActor().
int VIScene::QueryEmittersActor(int index, const VICamera &camera, const VISphere &sphere, VIEmitterQuery &query)
{
    VIActor *actor = (VIActor *)index;
    if (actor->stamp != stamp && !(actor->flags & 0xD)) {
        actor->stamp = stamp;
        if (sphere.PointInSolid(actor->bounds.c)) {
            int sprite = actor->sprite;
            query.actor = (int)actor;
            query.sprite = sprite;
            VIMatrix44 &toView = view;
            toView.Mul(actor->matrix, *(const VIMatrix44 *)camera.view);
            if (sprites[sprite]->QueryEmitters(*this, toView, query) < 0)
                return -1;
        }
    }
    return 0;
}
#endif
