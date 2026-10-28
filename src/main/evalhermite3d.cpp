// Unit main/evalHermite3D: matrix, quaternion and plane math.
#include "math3d.h"

float distanceToPlane(Point3 *a, Point3 *b, Point3 *c)
{
    float f0 = c->x - a->x;
    float f1 = b->x;
    float f2 = c->y - a->y;
    float f3 = b->y;
    float f4 = c->z - a->z;
    float f5 = b->z;

    return (f1 * f0) + (f3 * f2) + (f5 * f4);
}

void matConvertToGL(float *out, Matrix33 *m, Point3 *p)
{
    out[0] = m->m[0];
    out[4] = m->m[1];
    out[8] = m->m[2];
    out[12] = p->x;
    out[1] = m->m[3];
    out[5] = m->m[4];
    out[9] = m->m[5];
    out[13] = p->y;
    out[2] = m->m[6];
    out[6] = m->m[7];
    out[10] = m->m[8];
    out[14] = p->z;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[15] = 1.0f;
}
