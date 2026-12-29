// VISprite::QueryEmitters: a sprite that is itself of the kind that is asked for. The classes are partial.
#define VIMATRIX44_CTOR
#define VIMATRIX44_COPY
#include "vimath.h"
#include "vimap.h"

extern "C" void sceVu0CopyMatrix(VIMatrix44 *to, const VIMatrix44 *from);

class VIScene;

struct VIEmitterEntry {
    int unknown0;
    int sprite;                 // 0x04
    VIMatrix44 world __attribute__((aligned(16)));      // 0x10
};

// The nearest emitters, by their distance.
struct VIEmitterQuery {
    int type;                   // 0x00
    int limit;                  // 0x04
    int unknown8;
    int sprite;                 // 0x0C
    VIMultiMap<float, VIEmitterEntry> found;    // 0x10
};

class VISprite {
public:
    int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);

    int unknown0[11];
    float radius;               // 0x2C
    int unknown30;
    int type;                   // 0x34
};

int VISprite::QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query)
{
    float key;
    VIVect3 at;
    VIEmitterEntry entry;
    if (query.type == type) {
        at[0] = world.row[3].x;
        at[1] = world.row[3].y;
        at[2] = world.row[3].z;
        float inverse = 1.0f / sqrtf(at[0] * at[0] + at[1] * at[1] + at[2] * at[2]);
        key = radius * sqrtf(world.row[0].x * world.row[0].x + world.row[0].y * world.row[0].y + world.row[0].z * world.row[0].z) * inverse;
        entry.unknown0 = query.unknown8;
        entry.sprite = query.sprite;
        sceVu0CopyMatrix(&entry.world, &world);
        query.found.Insert(key, entry);
        if (query.found.Size() > query.limit)
            query.found.Erase(query.found.Begin());
    }
    return 0;
}
