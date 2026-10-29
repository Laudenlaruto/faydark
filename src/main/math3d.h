// 3D math types and helpers (unit main/evalHermite3D).
#ifndef MATH3D_H
#define MATH3D_H

#include "item.h"

struct Matrix33 {
    float m[9];
};

float distanceToPlane(Point3 *a, Point3 *b, Point3 *c);
void matUntransform(Point3 *out, Matrix33 *m, Point3 *in);
void matConvertToGL(float *out, Matrix33 *m, Point3 *p);

#endif
