// Rigid-body physics (main/quaternionToMatrix).
#ifndef BODY_H
#define BODY_H

#include "item.h"
#include "math3d.h"

struct F2 {
    float v[2];
};
struct F4 {
    float v[4];
};

extern const F2 D_00483E78[];
extern const F4 D_00463168;

struct Quat {
    float x, y, z, w;
};

// Vector arithmetic of the physics code.
inline Point3 operator-(const Point3 &a, const Point3 &b) { return Point3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Point3 operator*(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }
inline Point3 &operator+=(Point3 &a, const Point3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

void quaternionToMatrix(float *m, Quat *q);
void quaternionToMatrixT(Matrix33 *m, Quat *q);

// Offsets known so far.
struct _body {
    float invMass;              // 0x00
    float invInertia[3];        // 0x04: diagonal inverse inertia, body space
    Point3 pos;                 // 0x10
    Quat quat;                  // 0x1C
    Point3 vel;                 // 0x2C
    Point3 angMom;              // 0x38
    Matrix33 orient;            // 0x44: from the quaternion at 0x1C
    Matrix33 rot;               // 0x68
    Point3 angVel;              // 0x8C
    char pad98[0xA0 - 0x98];
};

void bodyInit(_body *b, float mass, float k, float sx, float sy, float sz);
void quatNormalize(Quat *q);
Quat *quatMul(Quat *out, Quat *a, Quat *b);
void makeQuaternion(Quat *q, short angle, float x, float y, float z);
void bodyApplyForce(_body *b, Point3 force, Point3 torque, float dt);
void bodyUpdateMatrix(_body *b);
void bodyGetVelocity(_body *b, Point3 *p, Point3 *out);
void bodyApplyImpulse(_body *b, Point3 p, Point3 n, float e);
float computeDelAccel(_body *b, Point3 *p, Point3 n);
void bodyAddForce(_body *b, Point3 *p, Point3 *f, Point3 *forceSum, Point3 *torqueSum);
void bodyGetAcceleration(_body *b, Point3 *p, Point3 *lin, Point3 *ang, Point3 *out);
void findContactForces(int n, float *a, float *b, float *out);
void testFCF();

#endif
