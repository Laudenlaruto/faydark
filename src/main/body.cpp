// Rigid-body physics (main/quaternionToMatrix).
#include "body.h"

#ifdef NONMATCHING
void bodyGetVelocity(_body *b, Point3 *p, Point3 *out)
{
    Point3 r;
    r.x = p->x - b->pos.x;
    r.y = p->y - b->pos.y;
    r.z = p->z - b->pos.z;
    Point3 w = b->angVel;
    Point3 c;
    c.x = w.y * r.z - w.z * r.y;
    c.y = w.z * r.x - w.x * r.z;
    c.z = w.x * r.y - w.y * r.x;
    *out = c;
    Point3 t;
    t.x = b->vel.x * b->invMass;
    t.y = b->vel.y * b->invMass;
    t.z = b->vel.z * b->invMass;
    out->x += t.x;
    out->y += t.y;
    out->z += t.z;
}
#endif

void testFCF()
{
    F2 a = D_00483E78[0];
    F4 b = D_00463168;
    float c[4];
    findContactForces(2, a.v, b.v, c);
}
