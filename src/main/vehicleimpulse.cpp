// Vehicle::addImpulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
struct Point3 {
    float x, y, z;
};

struct Matrix33 {
    float m[3][3];
};

Point3 *matUntransform(Point3 *out, Matrix33 *m, Point3 *in);

class Vehicle {
public:
    char pad000[0x2A0];
    float step;                 // 0x2A0
    char pad2A4[0x45C - 0x2A4];
    Matrix33 orient;            // 0x45C
    char pad480[0x4A4 - 0x480];
    Point3 pos;                 // 0x4A4
    Point3 spin;                // 0x4B0
    char pad4BC[0x4C8 - 0x4BC];
    Point3 inertia;             // 0x4C8
    char pad4D4[0x860 - 0x4D4];
    int impulsed;               // 0x860
    void addImpulse(Point3 *impulse, Point3 *at, int);
};

#ifdef NONMATCHING
// 14/84 aligned, 0x144 vs 0x12c: retail has the torque in one stack temp and copies it once into the argument of
// matUntransform (three Point3 slots); the by-value cross() makes two copies, an open-coded torque is optimized away
static inline Point3 cross(Point3 *a, Point3 *b)
{
    Point3 r;
    r.z = a->x * b->y - a->y * b->x;
    r.y = a->z * b->x - a->x * b->z;
    r.x = a->y * b->z - a->z * b->y;
    return r;
}

// Pushes the vehicle by an impulse applied at a point relative to it: the position moves at once, the spin by the torque
// the impulse makes about the center, in the vehicle's own axes.
void Vehicle::addImpulse(Point3 *impulse, Point3 *at, int)
{
    float k = step;
    pos.x += impulse->x * k;
    pos.y += impulse->y * k;
    pos.z += impulse->z * k;
    Point3 world;
    world = cross(at, impulse);
    Point3 local;
    matUntransform(&local, &orient, &world);
    local.x *= inertia.x;
    impulsed = 1;
    local.y *= inertia.y;
    local.z *= inertia.z;
    spin.y += local.y;
    spin.z += local.z;
    spin.x += local.x;
}
#endif
