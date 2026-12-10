// Vehicle::getNewRotAndPos (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 149/277 aligned, size 0x454 vs 0x450: same frame and structure (integrate, two clamps, move, turn); retail keeps
// &spin, &fwd, &top and &up in s2..s5 and `b` in s6 (seven saved registers), we only save five and rematerialise the addresses.
#ifdef NONMATCHING
#include "math3d.h"

extern "C" float acosf(float);
class GameObject;
void objectUpdateInGrid(GameObject *o);

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x2A0 - 0x1C];
    float invMass;              // 0x2A0
    char pad2A4[0x398 - 0x2A4];
    float pitchLimit;           // 0x398
    float rollLimit;            // 0x39C
    char pad3A0[0x45C - 0x3A0];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 vel;                 // 0x4A4
    Point3 spin;                // 0x4B0
    char pad4BC[0x4C8 - 0x4BC];
    Point3 invInertia;          // 0x4C8
    char pad4D4[0x874 - 0x4D4];
    int f874;                   // 0x874
    void changeOrientation(Point3 w);
    void buildCollisionBox();
    void getNewRotAndPos(Point3 *force, Point3 *torque, float dt, int a, int b);
};

extern const float D_0048219C;
extern const float D_004821A0;

static inline Point3 cross(Point3 *a, Point3 *b)
{
    Point3 r;
    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

static inline void scale(Point3 *out, Point3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline Point3 scaled(Point3 *v, float k)
{
    Point3 r;
    r.x = v->x * k;
    r.y = v->y * k;
    r.z = v->z * k;
    return r;
}

static inline void add(Point3 *a, Point3 *b)
{
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}

// Integrates the forces over dt into the velocity and spin, keeps the pitch and roll inside their limits, then moves and turns the
// body. Unless b is set it also rebuilds the collision box and puts the vehicle back in its grid cell.
void Vehicle::getNewRotAndPos(Point3 *force, Point3 *torque, float dt, int a, int b)
{
    Point3 t;
    Point3 v;
    Point3 up;
    Point3 fwd;
    Point3 row;
    Point3 right;
    Point3 top;
    Point3 *pv = &vel;
    Point3 *ps = &spin;
    Point3 *pf = &fwd;
    Point3 *pt = &top;
    Point3 *pu = &up;
    float z = 0.0f;
    scale(&v, force, invMass);
    scale(&t, &v, dt);
    add(pv, &t);
    spin.x += torque->x * invInertia.x * dt;
    spin.y += torque->y * invInertia.y * dt;
    spin.z += torque->z * invInertia.z * dt;
    up.x = z;
    up.y = z;
    up.z = 1.0f;
    fwd.x = -orient.m[3];
    fwd.y = -orient.m[4];
    fwd.z = -orient.m[5];
    row.x = orient.m[0];
    row.y = orient.m[1];
    row.z = orient.m[2];
    right = cross(&fwd, &up);
    top = cross(&right, &fwd);
    float ang = acosf(top.x * row.x + top.y * row.y + top.z * row.z) * D_0048219C - 90.0f;
    if (ang <= -pitchLimit && spin.y < z)
        spin.y = z;
    if (pitchLimit <= ang && spin.y > 0.0f)
        spin.y = 0.0f;
    matUntransform(&top, &orient, &up);
    ang = acosf(fwd.x * top.x + fwd.y * top.y + fwd.z * top.z) * D_004821A0 - 90.0f;
    if (ang <= -rollLimit && spin.x < 0.0f)
        spin.x = 0.0f;
    if (rollLimit <= ang && spin.x > 0.0f)
        spin.x = 0.0f;
    Point3 d;
    Point3 e;
    scale(&d, &vel, 39.0f);
    scale(&e, &d, dt);
    add(&pos, &e);
    Point3 w;
    scale(&w, &spin, dt);
    changeOrientation(w);
    if (!b) {
        f874 = 0;
        buildCollisionBox();
        objectUpdateInGrid((GameObject *)this);
    }
}
#endif
