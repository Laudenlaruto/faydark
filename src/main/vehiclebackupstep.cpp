// Vehicle::backup (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"

struct Quat {
    float x, y, z, w;
};

Quat *quatMul(Quat *out, Quat *a, Quat *b);
void quatNormalize(Quat *q);
void quatToMat(Matrix33 *m, Quat *q);

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x43C - 0x1C];
    Quat quat;                  // 0x43C
    char pad44C[0x45C - 0x44C];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 vel;                 // 0x4A4
    Point3 spin;                // 0x4B0
    void backupJustForces();
    void backup();
};

static inline void scale(Point3 *out, Point3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline void sub(Point3 *a, Point3 *b)
{
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}

// Steps the body back by one frame of its velocity and turns it back by one frame of its spin.
void Vehicle::backup()
{
    Point3 d;
    Point3 t;
    Point3 w;
    Quat h;
    Quat o;
    backupJustForces();
    scale(&t, &vel, 39.0f);
    scale(&d, &t, 0.016666666f);
    sub(&pos, &d);
    scale(&w, &spin, -0.016666666f);
    h.x = w.x * 0.5f;
    h.y = w.y * 0.5f;
    h.z = w.z * 0.5f;
    h.w = 0.0f;
    quatMul(&o, &quat, &h);
    quat.x += o.x;
    quat.y += o.y;
    quat.z += o.z;
    quat.w += o.w;
    quatNormalize(&quat);
    quatToMat(&orient, &quat);
}
