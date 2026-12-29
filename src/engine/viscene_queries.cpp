// VIScene: what is asked of its world, and the actors in the rooms.
#include "viscene.h"

int VIScene::QueryProximalActors(const VISphere &sphere, VISceneQuery &query)
{
    VISceneProxQueryVars vars;
    vars.f0 = 0;
    vars.scene = this;
    vars.center = sphere.c;
    vars.radius = sphere.r;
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

int VIScene::StreamFillCache(const VIVect3 &location, VILoader &loader, int a)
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
    vars.f24 = usedNear[1];
    vars.f28 = usedNear[0];
    vars.f2C = usedFar[1];
    vars.f30 = usedFar[0];
    vars.f34 = 1000000.0f;
    vars.location = location;
    f44C = 0;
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

static inline void enlarge(VIBBox &box, float by)
{
    VIVect3 &min = box.min;
    min.x -= by;
    min.y -= by;
    min.z -= by;
    VIVect3 &max = box.max;
    max.x += by;
    max.y += by;
    max.z += by;
}

int VIScene::StreamFillCache(const VIBBox &box, VILoader &loader, int a)
{
    VISceneBBoxStreamVars vars;
    VIBBox reach;
    vars.f0 = 0;
    vars.scene = this;
    vars.dictionary = dictionary;
    vars.raster = raster;
    vars.collide = collide;
    vars.loader = &loader;
    vars.f1C = a;
    vars.f20 = -1;
    vars.in = box;
    enlarge(vars.in, 100.0f);
    vars.out = vars.in;
    enlarge(vars.out, 100.0f);
    reach = vars.out;
    enlarge(reach, 1000000.0f);
    reach.Store(vars.corners);
    f44C = 0;
    do {
        if (loader.CompleteAll(*this) < 0)
            return -1;
        if (world.Stream(vars) < 0)
            return -1;
        reach = vars.out;
        enlarge(reach, 100.0f);
        stamp++;
        reach.Store(vars.corners);
    } while (!loader.AllComplete());
    if (UpdateActors() < 0)
        return -1;
    f44C = 0;
    return 0;
}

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
    VIVect3 &at = vars.location;
    at = world.bounds.min;
    at.x -= world.size;
    at.y -= world.size;
    at.z -= world.size;
    return world.Stream(vars) < 0 ? -1 : 0;
}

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
    int room = world.zones[zone].tree.leaves[leaf].room;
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
    occup->next = -1;
    occup->actor = index;
    return 0;
}

int VIScene::RemoveActor(int index)
{
    VIActor *actor = (VIActor *)index;
    int i = actor->firstOccup;
    while (i != -1) {
        VISceneOccup *occup = (VISceneOccup *)i;
        int next = occup->next;
        int zone = occup->zone;
        int room = occup->room;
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
    actor->firstOccup = -1;
    actor->lastOccup = -1;
    return 0;
}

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
    int i = place.rooms[place.tree.leaves[leaf].room].first;
    while (i != -1) {
        VISceneOccup *occup = (VISceneOccup *)i;
        if (QueryEmittersAtLocationActor(occup->actor, camera, query) < 0)
            return -1;
        i = occup->nextInRoom;
    }
    stamp++;
    return 0;
}

int VIScene::QueryEmittersAtLocationActor(int index, const VICamera &camera, VIEmitterQuery &query)
{
    VIActor *actor = (VIActor *)index;
    if (actor->stamp != stamp && !(actor->flags & 0x24)) {
        actor->stamp = stamp;
        int sprite = actor->sprite;
        if (actor->bounds.PointInSolid(camera.location)) {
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

int VIScene::QueryEmittersActor(int index, const VICamera &camera, const VISphere &sphere, VIEmitterQuery &query)
{
    VIActor *actor = (VIActor *)index;
    if (actor->stamp != stamp && !(actor->flags & 0xD)) {
        actor->stamp = stamp;
        int sprite = actor->sprite;
        if (sphere.PointInSolid(actor->bounds.c)) {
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
