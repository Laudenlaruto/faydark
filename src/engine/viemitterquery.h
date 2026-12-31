// VIEmitterQuery: the nearest of the sprites of one kind that make sounds or light (VISprite::QueryEmitters).
#ifndef VIEMITTERQUERY_H
#define VIEMITTERQUERY_H

#ifndef VIMATRIX44_COPY
#define VIMATRIX44_COPY         // an entry is copied into the map
#endif
#include "vimath.h"
#include "vimap.h"
#include "visprite.h"

struct VIEmitterEntry {
    int actor;                  // 0x00: a VIActor
    int sprite;                 // 0x04
    VIMatrix44 world __attribute__((aligned(16)));      // 0x10
};

class VIEmitterQuery {
public:
    int Init(int size, VISpriteType newType);

    VISpriteType type;          // 0x00
    int limit;                  // 0x04
    int actor;                  // 0x08: the one that is asked now, a VIActor
    int sprite;                 // 0x0C
    VIMultiMap<float, VIEmitterEntry> found;    // 0x10: by their distance
};

#endif
