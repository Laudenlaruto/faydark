// Vehicle::doAI (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but with inline `min.s` and `max.s` (minF, maxF): retail has the constant first (0x274b30: min.s f20.. with 1.0, 0x274b50,
// 0x274bc0: max.s with 0.0), where C++ (?:, if, <?) puts it second. The same helper as in camera.cpp; needs an entry in
// tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "math3d.h"
#include "vec.h"

extern "C" float sqrtf(float);
extern "C" float powf(float, float);

static inline float minF(float a, float b)
{
    float r;
    asm("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

// A stretch of road the AI follows: where it starts, where it is heading and the line between them.
struct AIPath {
    Point3 from;                // 0x00
    Point3 to;                  // 0x0C
    Point3 line;                // 0x18
};

struct AITarget {
    char pad00[0x38];
    float radius;               // 0x38
};

class Vehicle {
public:
    char pad000[0x254];
    Point3 steerDir;            // 0x254
    char pad260[0x290 - 0x260];
    Point3 location;            // 0x290
    char pad29C[0x324 - 0x29C];
    float probe[3];             // 0x324
    char pad330[0x33C - 0x330];
    float lineDist;             // 0x33C
    float f340;                 // 0x340
    char pad344[0x350 - 0x344];
    float speedTarget;          // 0x350
    float f354;                 // 0x354
    char pad358[0x3FC - 0x358];
    int offLine;                // 0x3FC
    char pad400[0x468 - 0x400];
    float headX;                // 0x468
    float headY;                // 0x46C
    char pad470[0x7BC - 0x470];
    Point3 heading2d;           // 0x7BC
    char pad7C8[0x8DC - 0x7C8];
    Vehicle *blocker;           // 0x8DC
    char pad8E0[0x910 - 0x8E0];
    AIPath *path;               // 0x910
    AITarget *target;           // 0x914
    Vehicle *getBlockingVehicle(float *probe);
    void doAI();
};

// Steers towards the next point of the path and slows for the line, for whoever is in front and for sharp turns.
void Vehicle::doAI()
{
    offLine = 0;
    AIPath *p = path;
    lineDist = distanceToPlane(&p->from, &p->line, &location);
    if (f354 < __builtin_fabsf(lineDist)) {
        Point3 *d = &steerDir;
        *d = p->line;
        if (lineDist > 0.0f) {
            d->x = -d->x;
            d->y = -d->y;
            d->z = -d->z;
        }
        offLine = 1;
    } else {
        steerDir = p->to;
    }
    float zero = 0.0f;
    float hx = -headX;
    float hy = -headY;
    float inv = 1.0f / sqrtf(hx * hx + hy * hy);
    Point3 *h = &heading2d;
    h->z = zero;
    h->x = hx * inv;
    h->y = hy * inv;
    blocker = getBlockingVehicle(probe);
    float r = target->radius + target->radius;
    float reach = minF(1.0f, r);
    float away = -distanceToPlane((Point3 *)target, &p->to, &location);
    if (away < zero)
        away = zero;
    float k = away * 0.001666666591f;
    float t = reach * (1.0f - minF(1.0f, k));
    speedTarget = f340 + (1.0f - f340) * t;
    f354 = (1.0f - t) * 240.0f;
    if (blocker == 0) {
        speedTarget *= powf(maxF(0.0f, dot(p->to, heading2d)), 3.0f);
    }
    if (speedTarget < 2.0f)
        speedTarget = 2.0f;
}
#endif
