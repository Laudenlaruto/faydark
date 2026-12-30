// Vehicle::getNewRotAndPos (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
#include "math3d.h"
#include "vec.h"
#include "vecptr.h"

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

// Moves the vehicle for a frame of `dt`: force and torque change its speed and spin, the spin is kept inside the limits of pitch and roll, and both move its
// body. Unless b is set it also rebuilds the collision box and puts the vehicle back in its grid cell.
void Vehicle::getNewRotAndPos(Point3 *force, Point3 *torque, float dt, int a, int b)
{
    vel += *force * invMass * dt;
    spin.x += torque->x * invInertia.x * dt;
    spin.y += torque->y * invInertia.y * dt;
    spin.z += torque->z * invInertia.z * dt;
    // The damping, which vehicles do not have. The factor leaves no instruction; retail's order of the stores and its registers show that both vectors were
    // written here, in the USA, in Europe and in Return to Arms (other code). PhysProp::msg_run damps the same two by 0.95 at this place.
    vel *= 1.0f;
    spin *= 1.0f;

    Point3 up;
    Point3 fwd;
    Point3 row;
    Point3 right;
    Point3 top;
    set(&up, 0.0f, 0.0f, 1.0f);
    set(&fwd, -orient.m[3], -orient.m[4], -orient.m[5]);
    set(&row, orient.m[0], orient.m[1], orient.m[2]);
    cross(&right, &fwd, &up);
    cross(&top, &right, &fwd);
    float ang = acosf(dot(top, row)) * 57.2948f - 90.0f;
    if (ang <= -pitchLimit) {
        if (spin.y < 0.0f)
            spin.y = 0.0f;
    }
    if (ang >= pitchLimit) {
        if (spin.y > 0.0f)
            spin.y = 0.0f;
    }
    matUntransform(&top, &orient, &up);
    ang = acosf(dot(fwd, top)) * 57.2948f - 90.0f;
    if (ang <= -rollLimit) {
        if (spin.x < 0.0f)
            spin.x = 0.0f;
    }
    if (ang >= rollLimit) {
        if (spin.x > 0.0f)
            spin.x = 0.0f;
    }

    pos += vel * 39.0f * dt;
    changeOrientation(spin * dt);
    if (!b) {
        f874 = 0;
        buildCollisionBox();
        objectUpdateInGrid((GameObject *)this);
    }
}
