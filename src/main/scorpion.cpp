// Unit main/Scorpion.
#include "monsters.h"
#include "gameobject.h"

// The chunk of the model that the lost parts (mask) leave behind.
static inline GutChunk *makeChunk(Scorpion *s, long long mask)
{
    GutChunk *chunk = (GutChunk *)blockAlloc(0x268);
    if (chunk)
        new (chunk) GutChunk(s->pos, s->heading, (_modelHeader *)s->resources[1].anim, &s->animation,
                             (char *)s->resources[0].id, (char *)s->resources[1].id, (char *)s->resources[2].id, mask, 14, 2,
                             1.0f);
    return chunk;
}

// Marks body part `part` as lost and throws what was showing of it off as a chunk, hopping up.
void Scorpion::loseBodyPart(int part)
{
    long long before = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    chunkSet |= 1 << part;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    before &= ~activeChunks;
    GutChunk *chunk = makeChunk(this, before);
    if (chunk)
        chunk->body.vel.z += 2.0f;
}

extern GameObject::resourceMap scorpionResourceMap[];
extern const float D_00480D68;
extern const float D_00480D6C;
extern const float D_00480D70;
extern const float D_00480D74;
extern const float D_00480D78;
void objectAddToSlowRunList(GameObject *o);

// NONMATCHING: 176/180 identical. Retail loads the 0.5 for $f22 one instruction later and keeps the state store in the
// delay slot of setParameters; the locals below get the constants close but not into those slots.
#ifdef NONMATCHING
Scorpion::Scorpion(Point3 pos, short h, char **tags) : Creature(pos, h, scorpionResourceMap, 10.0f, tags)
{
    c28 = 0x46;
    radius = 30.0f;
    createdFrame = frameNm;
    turnSpeed = D_00480D68;
    fAC = 0x12;
    flags64 |= 0x8000001000LL;
    fD8 = 1;
    moveSpeed = 0;
    damageTaken = 0;
    active = 0;
    state = 0;
    float ev = D_00480D70;
    setParameters(D_00480D6C, D_00480D68, 1.0f, 1.0f, 1.0f, 1);
    float half = 0.5f;
    chunkSet = 0;
    f58[2] = D_00480D74;
    speedScale = (float)((int)(eRand() % 6) * D_00480D78 + 0.75);
    radius *= speedScale;
    variant = eRand() & 1;
    activeChunks = modelGetActiveChunks((_modelHeader *)resources[1].anim, chunkSet);
    animInitState(&animation);
    animAdd(&animation, (AnimationHeader *)resources[16].anim, 1);
    objectAddToSlowRunList(this);
    setAnimEventFlags(5, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(6, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(7, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(8, ev, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xB, half, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    setAnimEventFlags(0xC, half, 1, 0.0f, 0, 0.0f, 0, 0.0f, 0);
    finishConstruction();
}
#endif
