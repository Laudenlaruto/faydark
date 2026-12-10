// Vehicle::dualImpulse (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft: the relative velocity, the restitution factor and the final impulse pair follow retail; the two angular terms
// (cross of the arm with the normal, through the inverse inertia) are approximated.
#ifdef NONMATCHING
#include "math3d.h"

extern const float D_004821AC;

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
    Point3 va = a->getParticleVelocity(at);
    Point3 vb = b->getParticleVelocity(at);
    va.z = 0.0f;
    vb.z = 0.0f;
    Point3 rel;
    rel.x = va.x - vb.x;
    rel.y = va.y - vb.y;
    rel.z = va.z - vb.z;
    float k = (a->f860 || b->f860) ? -2.0f : -1.5f;
    Point3 j;
    j.x = rel.x * k;
    j.y = rel.y * k;
    j.z = rel.z * k;
    float dot = j.x * normal->x + j.y * normal->y + j.z * normal->z;
    if (dot < 0.0f)
        return 0;
    Point3 ra;
    ra.x = (at->x - a->pos.x) * D_004821AC;
    ra.y = (at->y - a->pos.y) * D_004821AC;
    ra.z = 0.0f;
    Point3 ta;
    ta.x = ra.y * normal->z;
    ta.y = -(ra.x * normal->z);
    ta.z = ra.x * normal->y - ra.y * normal->x;
    Point3 wa;
    matTransform(&wa, &a->orient, &a->invInertia);
    ta.x *= wa.x;
    Point3 ua;
    ua.x = ta.y * ra.z - ta.z * ra.y;
    ua.y = ta.z * ra.x - ta.x * ra.z;
    ua.z = ta.x * ra.y - ta.y * ra.x;
    float da = ua.x * normal->x + ua.y * normal->y + ua.z * normal->z;
    if (da < 0.0f)
        da = 0.0f;
    Point3 rb;
    rb.x = (at->x - b->pos.x) * D_004821AC;
    rb.y = (at->y - b->pos.y) * D_004821AC;
    rb.z = 0.0f;
    Point3 tb;
    tb.x = rb.y * normal->z;
    tb.y = -(rb.x * normal->z);
    tb.z = rb.x * normal->y - rb.y * normal->x;
    Point3 wb;
    matTransform(&wb, &b->orient, &b->invInertia);
    tb.x *= wb.x;
    Point3 ub;
    ub.x = tb.y * rb.z - tb.z * rb.y;
    ub.y = tb.z * rb.x - tb.x * rb.z;
    ub.z = tb.x * rb.y - tb.y * rb.x;
    float db = ub.x * normal->x + ub.y * normal->y + ub.z * normal->z;
    if (db < 0.0f)
        db = 0.0f;
    float f = dot / (a->invMass + b->invMass + da + db);
    a->backupJustForces();
    b->backupJustForces();
    float s = (a->f864 || b->f864) ? 1.0f : 1.0f;
    Point3 imp;
    imp.x = normal->x * f * s;
    imp.y = normal->y * f * s;
    imp.z = normal->z * f * s;
    a->addImpulse(&imp, at, 0);
    imp.x = normal->x * -f;
    imp.y = normal->y * -f;
    imp.z = normal->z * -f;
    b->addImpulse(&imp, at, 0);
    return 1;
}
#endif
