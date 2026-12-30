// VIStreamAudioSprite::QueryEmitters: the sound that is heard from inside a box, the nearer to its middle the sooner. The classes are partial.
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

class VIStreamAudioSprite {
public:
    int QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query);

    int unknown0[2];
    VIBBox box;                 // 0x08
    int unknown20[5];
    int type;                   // 0x34
    int unknown38[3];
    int priority;               // 0x44
};

int VIStreamAudioSprite::QueryEmitters(VIScene &scene, const VIMatrix44 &world, VIEmitterQuery &query)
{
    if (query.type == type) {
        VIVect3 at;
        VIEmitterEntry entry;
        float key;
        VIMatrix44 inverse;
        inverse.InvertAffine(world);
        at[0] = inverse.row[3][0];
        at[1] = inverse.row[3][1];
        at[2] = inverse.row[3][2];
        if (box.Contains(at)) {
            switch (priority) {
            case 0:
                key = 1.0f;
                break;
            case 1:
                key = 2.0f;
                break;
            case 2:
                key = 3.0f;
                break;
            default:
                return -1;
            }
            at[0] -= (box.min[0] + box.max[0]) * 0.5f;
            at[1] -= (box.min[1] + box.max[1]) * 0.5f;
            at[2] -= (box.min[2] + box.max[2]) * 0.5f;
            key -= at.Magnitude() * 0.0001f;
            entry.unknown0 = query.unknown8;
            entry.sprite = query.sprite;
            sceVu0CopyMatrix(&entry.world, &world);
            query.found.Insert(key, entry);
            if (query.found.Size() > query.limit)
                query.found.Erase(query.found.Begin());
        }
    }
    return 0;
}
