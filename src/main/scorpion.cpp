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
