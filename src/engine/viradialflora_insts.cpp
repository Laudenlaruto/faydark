// VIRadialFloraSystem::CreateFloraInsts: the plants of a swatch, on the triangles of the ground, by chance but always the same. The classes are partial.
#define VIVECT3_CROSS
#include "vimath.h"

extern "C" {
int rand();
void srand(unsigned int seed);
float atan2f(float y, float x);
void sceVu0CopyMatrix(VIMatrix44 &to, const VIMatrix44 &from);
}

#define PI 3.14159265f
#define MOST 500                // plants in a swatch
#define CHANCE 1023             // the greatest of rand() & CHANCE

template <class T> class VIArray {
public:
    VIArray();
    ~VIArray();
    int Init(int count);
    T &operator[](int i) const { return data[i]; }

    int size;                   // 0x00
    T *data;                    // 0x04
};

template <class T> class VIVector {
public:
    int Size() const { return size; }
    T &operator[](int i) const { return data[i]; }

    int size;                   // 0x00
    int capacity;               // 0x04
    T *data;                    // 0x08
};

class VIScene;

class VIActorFilter {
public:
    VIActorFilter();
    virtual int FilterActor(VIScene &scene, int actor);

    int mask;                   // 0x00
};

class VIRadialFloraFilter : public VIActorFilter {
public:
    virtual int FilterActor(VIScene &scene, int actor);
};

class VIQueryTriList {
public:
    VIQueryTriList();
    ~VIQueryTriList();
    int Init(int capacity, const VIBBox &box, const VIVect3 &up, float angle);

    struct Triangle {
        int flora;              // 0x00: what grows on it, -1 for nothing
        VIVect3 corners[3];     // 0x04
    };

    VIVector<Triangle> triangles; // 0x00
    int unknownC[33];
};

struct VIRadialFloraModel {
    int sprite;                 // 0x00
    int buffer;                 // 0x04
    int texture;                // 0x08
    VISphere sphere;            // 0x0C
};

struct VIRadialFloraDist {
    unsigned int flags;         // 0x00: 1 to stand on the slope
    float low;                  // 0x04: chosen by a number from low to high
    float high;                 // 0x08
    int model;                  // 0x0C
    int unknown10;
    float size;                 // 0x14
    float spread;               // 0x18
};

struct VIRadialFloraSet {
    int first;                  // 0x00
    int count;                  // 0x04
    float density;              // 0x08
};

class VIZoneRadialFlora {
public:
    VIArray<VIRadialFloraModel> models; // 0x00
    VIArray<VIRadialFloraDist> kinds;   // 0x08
    VIArray<VIRadialFloraSet> sets;     // 0x10
};

class VIZone {
public:
    int unknown0[29];
    VIZoneRadialFlora flora;    // 0x074
    int unknown8C[113];
};

class VIScene {
public:
    int QueryIntersection(VIBBox &box, VIActorFilter &filter, VIQueryTriList &triangles);
    long GetTime();

    int unknown0[19];
    VIArray<VIZone> zones;      // 0x4C
};

struct VIRadialFloraInst {
    VIRadialFloraInst &operator=(const VIRadialFloraInst &other)
    {
        sceVu0CopyMatrix(matrix, other.matrix);
        sphere = other.sphere;
        buffer = other.buffer;
        texture = other.texture;
        return *this;
    }

    VIMatrix44 matrix;          // 0x00
    VISphere sphere;            // 0x40
    int buffer;                 // 0x50
    int texture;                // 0x54
    int unknown58[2];
};

struct VIRadialFloraLoc {
    int zone;                   // 0x00
    VIVect2I grid;              // 0x04
    VIVect2I cell;              // 0x0C
};

struct VIRadialFloraSwatch {
    VIBBox box;                 // 0x00
    VIRadialFloraLoc location;  // 0x18
    VIArray<VIRadialFloraInst> plants;  // 0x2C
};

class VIRadialFloraSystem {
public:
    int CreateFloraInsts(int index);

    VIScene *scene;             // 0x00
    int unknown4[7];
    VIRadialFloraSwatch *swatches[9];   // 0x20
};

static inline void Cross(VIVect3 &out, const VIVect3 &a, const VIVect3 &b)
{
    out.x = a.y * b.z - a.z * b.y;
    out.y = -a.x * b.z + a.z * b.x;
    out.z = a.x * b.y - a.y * b.x;
}

static inline void Scale(VIVect3 &out, const VIVect3 &v, float s)
{
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
}

int VIRadialFloraSystem::CreateFloraInsts(int index)
{
    VIVect3 at;
    VIVect3 hpr;
    VIQueryTriList list;
    VIRadialFloraFilter filter;
    VIVect3 a;
    VIVect3 b;
    VIVect3 cross;
    VIVect3 normal;
    VIArray<VIRadialFloraInst> made;
    int i;
    int j;

    VIRadialFloraSwatch *swatch = swatches[index];
    srand(swatch->location.cell[0] * 100 + swatch->location.cell[1]);
    VIZone &zone = scene->zones[swatch->location.zone];
    VIZoneRadialFlora &flora = zone.flora;
    if (!zone.flora.sets.size)
        return 0;
    if (made.Init(MOST) < 0)
        return -1;
    int count = 0;
    if (list.Init(100, swatch->box, VIVect3(0.0f, 1.0f, 0.0f), 30.0f) < 0)
        return -1;
    if (scene->QueryIntersection(swatches[index]->box, filter, list) < 0)
        return -1;
    for (i = 0; i < list.triangles.Size() && count < MOST; i++) {
        int set = list.triangles[i].flora;
        if (set == -1)
            continue;
        a = list.triangles[i].corners[1];
        a -= list.triangles[i].corners[0];
        b = list.triangles[i].corners[2];
        b -= list.triangles[i].corners[0];
        cross = b ^ a;
        normal = cross;
        normal.Normalize();
        int number = (int)(cross.Dot(normal) * 0.5f * flora.sets[set].density);
        for (j = 0; j < number && count < MOST; j++) {
            float pick = (rand() & CHANCE) / (float)CHANCE;
            int kind;
            int low = flora.sets[set].first;
            int high = low + flora.sets[set].count - 1;
            while (low <= high) {
                kind = (low + high) >> 1;
                if (pick >= flora.kinds[kind].low && pick < flora.kinds[kind].high)
                    break;
                if (pick >= flora.kinds[kind].high)
                    low = kind + 1;
                else
                    high = kind - 1;
            }
            int model = flora.kinds[kind].model;
            made[count].buffer = flora.models[model].buffer;
            made[count].texture = flora.models[model].texture;
            float size = flora.kinds[kind].size * (1.0f + flora.kinds[kind].spread - flora.kinds[kind].spread * (rand() & CHANCE) / (float)CHANCE * 2.0f);
            size = size >? 0.0f;
            hpr[0] = (rand() & CHANCE) * (2.0f * PI) / (float)CHANCE;
            if (flora.kinds[kind].flags & 1) {
                a.HPR(hpr[0], 0.0f, 0.0f);
                Cross(b, normal, a);
                b.Normalize();
                Cross(a, b, normal);
                hpr[1] = -atan2f(a.y, sqrtf(1.0f - a.y * a.y));
                hpr[2] = atan2f(b.y, sqrtf(1.0f - b.y * b.y));
            } else {
                hpr[1] = 0.0f;
                hpr[2] = 0.0f;
            }
            float u = (rand() & CHANCE) / (float)CHANCE;
            float v = (rand() & CHANCE) / (float)CHANCE;
            if (u + v > 1.0f) {
                u = 1.0f - u;
                v = 1.0f - v;
            }
            Scale(at, list.triangles[i].corners[0], 1.0f - u - v);
            at.AddScaled(list.triangles[i].corners[1], u);
            at.AddScaled(list.triangles[i].corners[2], v);
            made[count].matrix.Transform(hpr, size, at);
            made[count].matrix.Mul(flora.models[model].sphere.c, made[count].sphere.c);
            made[count].sphere.r = size * flora.models[model].sphere.r;
            count++;
        }
    }
    if (swatch->plants.Init(count) < 0)
        return -1;
    for (i = 0; i < count; i++)
        swatch->plants[i] = made[i];
    srand((int)scene->GetTime());
    return 0;
}
