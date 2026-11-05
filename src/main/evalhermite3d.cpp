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

// Cubic Hermite basis: t in [0, 1], end points p0/p1 and tangents m0/m1.
float evalHermite(float t, float p0, float p1, float m0, float m1)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float t23 = t2 * 3.0f;
    return (2.0f * t3 - t23) * p0 + p0 + (t3 * -2.0f + t23) * p1 + (t3 - 2.0f * t2 + t) * m0 + (t3 - t2) * m1;
}

// out = a * b (row vectors times columns; the result is built aside so that out may be a or b).
Matrix33 *matMul(Matrix33 *out, Matrix33 *a, Matrix33 *b)
{
    Matrix33 r;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 3] + a->m[i * 3 + 2] * b->m[j + 6];
    }
    *out = r;
    return out;
}

Matrix33 *matTranspose(Matrix33 *out, Matrix33 *m)
{
    Matrix33 r;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++)
            r.m[i * 3 + j] = m->m[j * 3 + i];
    }
    *out = r;
    return out;
}

// The vector is copied first, so that out may alias it.
Point3 *matUntransform(Point3 *out, Matrix33 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[1] * t.y + m->m[2] * t.z;
    out->y = m->m[3] * t.x + m->m[4] * t.y + m->m[5] * t.z;
    out->z = m->m[6] * t.x + m->m[7] * t.y + m->m[8] * t.z;
    return out;
}

Point3 *matTransform(Point3 *out, Matrix33 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[3] * t.y + m->m[6] * t.z;
    out->y = m->m[1] * t.x + m->m[4] * t.y + m->m[7] * t.z;
    out->z = m->m[2] * t.x + m->m[5] * t.y + m->m[8] * t.z;
    return out;
}

Point3 *matTransform(Point3 *out, Matrix34 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[3] * t.y + m->m[6] * t.z + m->m[9];
    out->y = m->m[1] * t.x + m->m[4] * t.y + m->m[7] * t.z + m->m[10];
    out->z = m->m[2] * t.x + m->m[5] * t.y + m->m[8] * t.z + m->m[11];
    return out;
}

Point3 *matTransform34Vec(Point3 *out, Matrix34 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[3] * t.y + m->m[6] * t.z;
    out->y = m->m[1] * t.x + m->m[4] * t.y + m->m[7] * t.z;
    out->z = m->m[2] * t.x + m->m[5] * t.y + m->m[8] * t.z;
    return out;
}

Point3 *matUntransform34Vec(Point3 *out, Matrix34 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[1] * t.y + m->m[2] * t.z;
    out->y = m->m[3] * t.x + m->m[4] * t.y + m->m[5] * t.z;
    out->z = m->m[6] * t.x + m->m[7] * t.y + m->m[8] * t.z;
    return out;
}

// Moves the matrix's translation by (x, y, z) taken in its own rotated frame.
void matTrans(Matrix34 *a, float x, float y, float z)
{
    a->m[9] += a->m[0] * x + a->m[3] * y + a->m[6] * z;
    a->m[10] += a->m[1] * x + a->m[4] * y + a->m[7] * z;
    a->m[11] += a->m[2] * x + a->m[5] * y + a->m[8] * z;
}

void matTrans(Matrix44 *a, float x, float y, float z)
{
    a->m[12] += a->m[0] * x + a->m[4] * y + a->m[8] * z;
    a->m[13] += a->m[1] * x + a->m[5] * y + a->m[9] * z;
    a->m[14] += a->m[2] * x + a->m[6] * y + a->m[10] * z;
    a->m[15] += a->m[3] * x + a->m[7] * y + a->m[11] * z;
}

Matrix44 *matMul(Matrix44 *out, Matrix44 *a, Matrix44 *b)
{
    Matrix44 r;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++)
            r.m[i * 4 + j] = a->m[i * 4] * b->m[j] + a->m[i * 4 + 1] * b->m[j + 4] + a->m[i * 4 + 2] * b->m[j + 8] +
                             a->m[i * 4 + 3] * b->m[j + 12];
    }
    *out = r;
    return out;
}

// The translation row of a is carried through b as well.
Matrix34 *matMul(Matrix34 *out, Matrix34 *a, Matrix34 *b)
{
    Matrix34 r;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            r.m[i * 3 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 3] + a->m[i * 3 + 2] * b->m[j + 6];
    }
    for (j = 0; j < 3; j++)
        r.m[i * 3 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 3] + a->m[i * 3 + 2] * b->m[j + 6] +
                         b->m[j + 9];
    *out = r;
    return out;
}

// Rotates b by the 3x3 matrix a; the translation of b is carried over.
Matrix34 *matMul(Matrix34 *out, Matrix33 *a, Matrix34 *b)
{
    Matrix34 r;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            r.m[i * 3 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 3] + a->m[i * 3 + 2] * b->m[j + 6];
    }
    for (j = 0; j < 3; j++)
        r.m[i * 3 + j] = b->m[j + 9];
    *out = r;
    return out;
}

// a is a 3x3 rotation with its translation as the fourth row; b is a full 4x4 matrix.
Matrix44 *matMul(Matrix44 *out, Matrix34 *a, Matrix44 *b)
{
    Matrix44 r;
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++)
            r.m[i * 4 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 4] + a->m[i * 3 + 2] * b->m[j + 8];
    }
    for (j = 0; j < 4; j++)
        r.m[i * 4 + j] = a->m[i * 3] * b->m[j] + a->m[i * 3 + 1] * b->m[j + 4] + a->m[i * 3 + 2] * b->m[j + 8] +
                         b->m[j + 12];
    *out = r;
    return out;
}
