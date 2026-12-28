// Vehicle::dualImpulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING: exact, but only with inline `min.s`/`max.s` (minF, maxF): retail has the constant first (0x2729b0, 0x272ab0: max.s before the loads that follow; the constant second here),
// where C++ (?:, if, <?) puts it second. The same helper as in camera.cpp; needs an entry in tools/fakematch_exceptions.txt.
#ifdef NONMATCHING
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"


static inline float maxF(float a, float b)
{
    float r;
    asm("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x2A0 - 0x1C];
    float invMass;              // 0x2A0
    char pad2A4[0x45C - 0x2A4];
    Matrix33 orient;            // 0x45C
    char pad480[0x4C8 - 0x480];
    Point3 invInertia;          // 0x4C8
    char pad4D4[0x860 - 0x4D4];
    int f860;                   // 0x860
    int f864;                   // 0x864
    Point3 getParticleVelocity(Point3 *at);
    void backupJustForces();
    void addImpulse(Point3 *imp, Point3 *at, int a);
    int dualImpulse(Vehicle *a, Vehicle *b, Point3 *at, Point3 *normal);
};

// Applies equal and opposite impulses along the normal to two colliding vehicles. Returns 0 if they are already separating.
int Vehicle::dualImpulse(Vehicle *a, Vehicle *b, Point3 *at, Point3 *normal)
{
    Point3 va;
    Point3 vb;
    Point3 t;
    Point3 u;
    Point3 ra;
    Point3 rb;
    Point3 imp;
    Point3 rel;
    va = a->getParticleVelocity(at);
    vb = b->getParticleVelocity(at);
    va.z = vb.z = 0.0f;
    sub(&rel, &va, &vb);
    float k = (a->f860 || b->f860) ? -2.0f : -1.5f;
    scaled(&t, &rel, k);
    float d = dot(t, *normal);
    if (d < 0.0f)
        return 0;

    sub(&ra, at, &a->pos);
    ra.x *= 1.0f / 39.0f;
    ra.y *= 1.0f / 39.0f;
    ra.z = 0.0f;
    cross(&t, &ra, normal);
    matTransform(&u, &a->orient, &a->invInertia);
    scale(&t, &u);
    cross(&u, &t, &ra);
    float da = maxF(dot(u, *normal), 0.0f);

    sub(&rb, at, &b->pos);
    rb.x *= 1.0f / 39.0f;
    rb.y *= 1.0f / 39.0f;
    rb.z = 0.0f;
    cross(&t, &rb, normal);
    matTransform(&u, &b->orient, &b->invInertia);
    scale(&t, &u);
    cross(&u, &t, &rb);
    float db = maxF(dot(u, *normal), 0.0f);

    float f = d / (a->invMass + b->invMass + da + db);
    a->backupJustForces();
    b->backupJustForces();
    float push;                 // three factors that were all tuned to 1: retail loads each
    if (a->f864 && !b->f864)
        push = 1.0f;
    else if (!a->f864 && b->f864)
        push = 1.0f;
    else
        push = 1.0f;
    scaled(&imp, normal, f * push);
    a->addImpulse(&imp, &ra, 0);
    scaled(&imp, normal, -f);
    b->addImpulse(&imp, &rb, 0);
    return 1;
}
#endif
