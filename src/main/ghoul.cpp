// Unit main/Ghoul.
#include "monsters.h"
#include "gameobject.h"

extern GameObject::resourceMap ghoulResourceMap[];
extern GameObject::resourceMap ghoulBlueResourceMap[];
void objectAddToSlowRunList(GameObject *o);
void animRandomizeTime(AnimationState *a);

Ghoul::Ghoul(Point3 pos, short heading, int blue, char **tags)
    : Creature(pos, heading, blue ? ghoulBlueResourceMap : ghoulResourceMap,
               (float)(int)((eRand() & 7) + ((eRand() & 7) + (eRand() & 7)) + 0x12), tags)
{
    moveSpeed = 170.0f;
    turnSpeed = 0.7f;
    radius = 18.0f;
    f58[4] = 0.3f;
    f58[3] = 1.0f;
    f58[2] = 1.0f;
    createdFrame = frameNm;
    fAC = 0x10;
    flags64 |= 0x8000LL << 18;
    active = 0;
    state = 0;
    setParameters(1.3f, 1.0f, 1.0f, 1.0f, 1.0f, 1);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[21].anim, 1);
    animRandomizeTime(&animation);
    objectAddToSlowRunList(this);
    setAnimEventFlags(3, 0.2f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(4, 0.2f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.2f, 2, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(5, 0.2f, 2, 0.4f, 2, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0x11, 0.1f, 1, 0.4f, 2, 0.425f, 4, 0.0f, 0);
    setAnimEventFlags(0x12, 0.1f, 1, 0.4f, 2, 0.425f, 4, 0.0f, 0);
    setAnimEventFlags(0x13, 0.1f, 1, 0.4f, 2, 0.425f, 4, 0.0f, 0);
    setAnimEventFlags(0x14, 0.1f, 1, 0.4f, 2, 0.425f, 4, 0.0f, 0);
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    finishConstruction();
}

// The chunk of the model that the lost parts (mask) leave behind.
static inline GutChunk *makeChunk(Ghoul *g, long long mask)
{
    GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
    if (chunk)
        new (chunk) GutChunk(g->pos, g->heading, (_modelHeader *)g->resources[1].anim, &g->animation,
                             (char *)g->resources[0].id, (char *)g->resources[1].id, (char *)g->resources[2].id, mask, 7, 0,
                             1.0f);
    return chunk;
}

// Marks body part `part` as lost and throws it off as a chunk, hopping up.
void Ghoul::loseBodyPart(int part)
{
    long long mask = 0;
    switch (part) {
    case 0:
        mask = 8;
        chunkSet |= 2;
        break;
    case 1:
        mask = 0x10;
        chunkSet |= 4;
        break;
    case 2:
        mask = 0x20;
        chunkSet |= 8;
        break;
    case 3:
        mask = 0x40;
        chunkSet |= 0x10;
        break;
    case 4:
        mask = 2;
        chunkSet |= 1;
        break;
    }
    GutChunk *chunk = makeChunk(this, mask);
    if (chunk)
        chunk->body.vel.z += 2.0f;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
}

// A Ghoul calling an alert (kind 0) gets the others still idle or wandering (state 0 or 1) going to where.
void Ghoul::msg_alert(int kind, float radius, Point3 where, GameObject *who)
{
    if (kind == 0 && who && typeid(*who) == typeid(Ghoul) && (unsigned short)state < 2) {
        setState(13);
        wanderTarget = where;
    }
}
