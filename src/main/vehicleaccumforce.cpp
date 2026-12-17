// Vehicle::accumForceAndTorque (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"

extern const float D_00482198;

struct V3 {
    float x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    V3 operator*(float s) const { return V3(x * s, y * s, z * s); }
    V3 &operator+=(const V3 &v) { x += v.x; y += v.y; z += v.z; return *this; }
};

inline void Cross(V3 &out, const V3 &a, const V3 &b)
{
    V3 t;
    t.x = a.y * b.z - a.z * b.y;
    t.y = a.z * b.x - a.x * b.z;
    t.z = a.x * b.y - a.y * b.x;
    out = t;
}

class Vehicle {
public:
    char pad000[0x45C];
    Matrix33 orient;            // 0x45C
    char pad480[0x7C8 - 0x480];
    V3 torqueA;                 // 0x7C8
    V3 forceA;                  // 0x7D4
    V3 forceB;                  // 0x7E0
    V3 torqueB;                 // 0x7EC
    void accumForceAndTorque(Point3 *ofs, Point3 *force, int second);
};

// Adds a force applied at `ofs` (in world units) to one of the two force/torque accumulators.
void Vehicle::accumForceAndTorque(Point3 *ofs, Point3 *force, int second)
{
    V3 v;
    V3 w;
    V3 r;

    r = *(V3 *)ofs * D_00482198;
    matUntransform((Point3 *)&v, &orient, force);
    Cross(w, r, v);

    if (second) {
        forceB += *(V3 *)force;
        torqueB += w;
    } else {
        forceA += *(V3 *)force;
        torqueA += w;
    }
}
