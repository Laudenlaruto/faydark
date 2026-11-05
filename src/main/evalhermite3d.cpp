// Unit main/evalHermite3D: matrix, quaternion and plane math.
#include "math3d.h"
#include "creature.h"       // Point2
#include "light.h"          // Box
#include "body.h"           // Quat

extern "C" float atan2f(float y, float x);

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

#ifdef NONMATCHING
// Draft, 0x134 bytes against retail's 0x130: retail keeps each of the four products (p0, p1, m0, m1 times the basis
// values) in a 16-byte stack Point3 and accumulates the sum from copies of the registers (mov.s); written with
// plain locals or with an inline `Point3 scaledPoint(Point3 *, float)` it comes out 0xE4 / 0x1A4 bytes, but with the
// Point3(x, y, z) constructor (item.h) the locals take the stack slots and the mov.s copies like retail's. What is left
// is the order: retail loads each point z, y, x (ours x, y, z), and stores only d.x of the fourth product.
// Cubic Hermite spline point: the basis of evalHermite applied to each coordinate of the end points and tangents.
void evalHermite3D(float t, Point3 *p0, Point3 *p1, Point3 *m0, Point3 *m1, Point3 *out)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float h0 = 2.0f * t3 - t2 * 3.0f + 1.0f;
    float h1 = t3 * -2.0f + t2 * 3.0f;
    float h2 = t3 - 2.0f * t2 + t;
    float h3 = t3 - t2;
    float az = p0->z * h0, ay = p0->y * h0, ax = p0->x * h0;
    Point3 a(ax, ay, az);
    float bz = p1->z * h1, by = p1->y * h1, bx = p1->x * h1;
    Point3 b(bx, by, bz);
    float cz = m0->z * h2, cy = m0->y * h2, cx = m0->x * h2;
    Point3 c(cx, cy, cz);
    float dz = m1->z * h3, dy = m1->y * h3, dx = m1->x * h3;
    Point3 d(dx, dy, dz);
    out->z = a.z + b.z + c.z + d.z;
    out->x = a.x + b.x + c.x + d.x;
    out->y = a.y + b.y + c.y + d.y;
}
#endif

#ifdef NONMATCHING
// Draft (0x140 bytes against retail's 0x13c), same shape as evalHermite3D: the derivative of the Hermite spline, each
// product kept in a Point3 local built with the constructor.
void evalHermite3DDYDX(float t, Point3 *p0, Point3 *p1, Point3 *m0, Point3 *m1, Point3 *out)
{
    float t2 = t * t;
    float s = t * 6.0f;
    float t3 = t2 * 3.0f;
    float h0 = t2 * 6.0f - s;
    Point3 a(p0->x * h0, p0->y * h0, p0->z * h0);
    float h1 = t2 * -6.0f + s;
    Point3 b(p1->x * h1, p1->y * h1, p1->z * h1);
    float h2 = t3 - t * 4.0f + 1.0f;
    Point3 c(m0->x * h2, m0->y * h2, m0->z * h2);
    float h3 = t3 - 2.0f * t;
    Point3 d(m1->x * h3, m1->y * h3, m1->z * h3);
    out->z = a.z + b.z + c.z + d.z;
    out->x = a.x + b.x + c.x + d.x;
    out->y = a.y + b.y + c.y + d.y;
}
#endif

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

static inline void transformPoint(Point3 *out, Matrix34 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[3] * t.y + m->m[6] * t.z + m->m[9];
    out->y = m->m[1] * t.x + m->m[4] * t.y + m->m[7] * t.z + m->m[10];
    out->z = m->m[2] * t.x + m->m[5] * t.y + m->m[8] * t.z + m->m[11];
}

Point3 *matTransform(Point3 *out, Matrix34 *m, Point3 *in)
{
    transformPoint(out, m, in);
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

// Perspective projection: x and y scaled by `scale` times their half sizes, depth mapped between the near and far
// distances (d0..d1 is the depth range the output is mapped to).
void matMakeViewMatrix(Matrix44 *m, float sx, float sy, float scale, float d0, float d1, float nearZ, float farZ)
{
    float a = (d1 - d0) * farZ;
    float w = a * nearZ / (farZ - nearZ);
    float z = d1 - a / (farZ - nearZ);
    m->m[0] = scale * sx;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 0.0f;
    m->m[5] = scale * sy;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 0.0f;
    m->m[9] = 0.0f;
    m->m[10] = z;
    m->m[11] = 1.0f;
    m->m[12] = 0.0f;
    m->m[13] = 0.0f;
    m->m[14] = w;
    m->m[15] = 0.0f;
}

// The same projection as matMakeViewMatrix with the depth terms scaled by 16 and 2^46 (the character and world
// passes keep their depth in that range).
void matMakeCharViewMatrix(Matrix44 *m, float sx, float sy, float scale, float d0, float d1, float nearZ, float farZ)
{
    float a = (d1 - d0) * farZ;
    float w = a * nearZ / (farZ - nearZ);
    float z = d1 - a / (farZ - nearZ);
    m->m[0] = scale * sx;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 0.0f;
    m->m[5] = scale * sy;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 0.0f;
    m->m[9] = 0.0f;
    m->m[10] = z * 16.0f * 70368744177664.0f;
    m->m[11] = 1.0f;
    m->m[12] = 0.0f;
    m->m[13] = 0.0f;
    m->m[14] = w * 16.0f * 70368744177664.0f;
    m->m[15] = 0.0f;
}

void matMakeWorldViewMatrix(Matrix44 *m, float sx, float sy, float scale, float d0, float d1, float nearZ, float farZ)
{
    float a = (d1 - d0) * farZ;
    float w = a * nearZ / (farZ - nearZ);
    float z = d1 - a / (farZ - nearZ);
    m->m[0] = scale * sx;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 0.0f;
    m->m[5] = scale * sy;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 0.0f;
    m->m[9] = 0.0f;
    m->m[10] = z * 16.0f * 70368744177664.0f;
    m->m[11] = 1.0f;
    m->m[12] = 0.0f;
    m->m[13] = 0.0f;
    m->m[14] = w * 16.0f * 70368744177664.0f;
    m->m[15] = 0.0f;
}

// Signed distance-like dot product of n with (p - a) in the xy plane.
float distanceToPlane2(Point3 *a, Point2 *n, Point3 *p)
{
    float dx = p->x - a->x;
    float dy = p->y - a->y;
    return n->x * dx + n->y * dy;
}

#ifdef NONMATCHING
// 9/13 aligned: the same code, but retail's frame is 32 bytes (ours 16): it has a 16-byte local that nothing reads.
extern const float D_0047FF1C;      // 32768 / pi: radians to the 16-bit angle units

int iatan2(float y, float x)
{
    return (short)(int)(atan2f(y, x) * D_0047FF1C);
}
#endif

// Index of the highest set bit (0 for negative values and for 0 and 1).
int lilog2(long v)
{
    int r = 0;
    int result = 0;
    if (v >= 0) {
        v >>= 1;
        while (v) {
            v >>= 1;
            r++;
        }
        result = r;
    }
    return result;
}

void matMakeTrans(Matrix34 *m, Point3 p)
{
    m->m[0] = 1.0f;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 1.0f;
    m->m[5] = 0.0f;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 1.0f;
    m->m[9] = p.x;
    m->m[10] = p.y;
    m->m[11] = p.z;
}

#ifdef NONMATCHING
// icos 21/36 and isin 14/37 aligned, same size: the series is retail's, but retail computes x*x into $f1 and x^3 into $f2
// (we use them the other way round) and keeps the sign in $f7 (ours $f8); rasolve reaches 25/36 only with partial
// allocation changes (pseudo 103 last), so it is not the allocation alone.
extern const float D_0047FEFC;      // radians per angle unit (2 pi / 131072)
extern const float D_0047FF00;      // sine series: 1/6, 1/120, 1/5040 (approximately)
extern const float D_0047FF04;
extern const float D_0047FF08;
extern const float D_0047FF0C;
extern const float D_0047FF10;
extern const float D_0047FF14;
extern const float D_0047FF18;

// Cosine of a 16-bit angle (65536 = a full turn): the angle is folded into half a quadrant, sin(x) is taken from a
// series, and cos(2x) = 1 - 2 sin(x)^2 gives the result; the sign follows the quadrant.
float icos(int angle)
{
    float sign = 1.0f;
    short a = angle;
    if ((a ^ (a << 1)) & 0x8000) {
        sign = -1.0f;
        a = (a << 17) >> 17;
    }
    float x = (float)a * D_0047FEFC;
    float x2 = x * x;
    float x3 = x * x2;
    float s = x - x3 * D_0047FF00;
    float x5 = x3 * x2;
    s = s + x5 * D_0047FF04;
    float x7 = x5 * x2;
    s = s - x7 * D_0047FF08;
    return sign * (1.0f - (s + s) * s);
}

float isin(int angle)
{
    float sign = 1.0f;
    short a = angle - 0x4000;
    if ((a ^ (a << 1)) & 0x8000) {
        sign = -1.0f;
        a = (a << 17) >> 17;
    }
    float x = (float)a * D_0047FF0C;
    float x2 = x * x;
    float x3 = x * x2;
    float s = x - x3 * D_0047FF10;
    float x5 = x3 * x2;
    s = s + x5 * D_0047FF14;
    float x7 = x5 * x2;
    s = s - x7 * D_0047FF18;
    return sign * (1.0f - (s + s) * s);
}
#endif

// Which way round the shortest turn from b to a goes: -1 when a is ahead, 1 otherwise; the angular distance goes to
// *dist when given.
int fastestRotDirection(short a, short b, int *dist)
{
    if (dist) {
        short s = a - b;
        *dist = s < 0 ? -s : s;
    }
    return (short)(a - b) > 0 ? -1 : 1;
}

// fastestRotDirection as retail inlines it into lerpShortRot.
static inline int rotDirection(short a, short b, int *dist)
{
    if (dist) {
        short s = a - b;
        *dist = s < 0 ? -s : s;
    }
    return (short)(a - b) > 0 ? -1 : 1;
}

#ifdef NONMATCHING
// Draft: the cosine and sine retail inlines into matMakeTransYaw (icos's series with this file's own constant copies).
extern const float D_0047FED4;
extern const float D_0047FED8;
extern const float D_0047FEDC;
extern const float D_0047FEE0;

static inline float cosineOf(int angle)
{
    float sign = 1.0f;
    short a = angle;
    if ((a ^ (a << 1)) & 0x8000) {
        sign = -1.0f;
        a = (a << 17) >> 17;
    }
    float x = (float)a * D_0047FED4;
    float x2 = x * x;
    float x3 = x * x2;
    float s = x - x3 * D_0047FED8;
    float x5 = x3 * x2;
    s = s + x5 * D_0047FEDC;
    float x7 = x5 * x2;
    s = s - x7 * D_0047FEE0;
    return sign * (1.0f - (s + s) * s);
}

// 39/89 aligned, same size: retail's frame is 32 bytes (ours 16) with the by-value pos copy at sp+0 and nothing in
// sp+16..31, as in iatan2 and matMakeYPRScale34_ReallySlow (an unexplained 16-byte slot in this unit's functions);
// it also numbers the registers differently (cos/sin inlined as in icos, whose own draft has the x2/x3 swap).
// A rotation by `yaw` about the vertical axis at pos.
void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw)
{
    float c = cosineOf(yaw);
    float s = cosineOf(yaw - 0x4000);
    m->m[0] = c;
    m->m[4] = c;
    m->m[8] = 1.0f;
    m->m[2] = 0.0f;
    m->m[5] = 0.0f;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[9] = pos.x;
    m->m[10] = pos.y;
    m->m[11] = pos.z;
    m->m[1] = s;
    m->m[3] = -s;
}

// Draft, as above (also with the unexplained 16-byte slot below the by-value pos copy): the same matrix, scaled.
void matMakeTransYawScale(Matrix34 *m, Point3 pos, short yaw, float scale)
{
    float c = cosineOf(yaw) * scale;
    m->m[0] = c;
    m->m[4] = c;
    m->m[8] = scale;
    m->m[2] = 0.0f;
    m->m[5] = 0.0f;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[9] = pos.x;
    m->m[10] = pos.y;
    m->m[11] = pos.z;
    float s = cosineOf(yaw - 0x4000) * scale;
    m->m[1] = s;
    m->m[3] = -s;
}
#endif

// Turns angle a towards b by `speed` times their distance, at least lo and at most hi per call (-1 means no limit).
short lerpShortRot(short a, short b, float speed, float lo, float hi)
{
    int dist;
    int dir = rotDirection(a, b, &dist);
    float step = dist * speed;
    if (lo != -1.0f) {
        if (step < lo)
            step = lo;
    }
    if (hi != -1.0f) {
        if (hi < step)
            step = hi;
    }
    return a + (int)step * dir;
}

int boxIntersects(Box *a, Box *b)
{
    if (a->max.x < b->min.x || a->max.y < b->min.y || a->max.z < b->min.z || a->min.x > b->max.x ||
        a->min.y > b->max.y || a->min.z > b->max.z)
        return 0;
    return 1;
}

// Transforms in by the full 4x4 matrix (row vector convention, translation in the fourth row); returns w.
float matTransform(Point3 *out, Matrix44 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[4] * t.y + m->m[8] * t.z + m->m[12];
    out->y = m->m[1] * t.x + m->m[5] * t.y + m->m[9] * t.z + m->m[13];
    out->z = m->m[2] * t.x + m->m[6] * t.y + m->m[10] * t.z + m->m[14];
    return m->m[3] * t.x + m->m[7] * t.y + m->m[11] * t.z + m->m[15];
}

float matUntransform(Point3 *out, Matrix44 *m, Point3 *in)
{
    Point3 t = *in;
    out->x = m->m[0] * t.x + m->m[1] * t.y + m->m[2] * t.z + m->m[3];
    out->y = m->m[4] * t.x + m->m[5] * t.y + m->m[6] * t.z + m->m[7];
    out->z = m->m[8] * t.x + m->m[9] * t.y + m->m[10] * t.z + m->m[11];
    return m->m[3] * t.x + m->m[7] * t.y + m->m[11] * t.z + m->m[15];
}

Quat *quatMul(Quat *out, Quat *a, Quat *b)
{
    Quat r;
    r.w = a->w * b->w - (a->x * b->x + a->y * b->y + a->z * b->z);
    r.x = a->w * b->x + b->w * a->x + (a->y * b->z - a->z * b->y);
    r.y = a->w * b->y + b->w * a->y + (a->z * b->x - a->x * b->z);
    r.z = a->w * b->z + b->w * a->z + (a->x * b->y - a->y * b->x);
    *out = r;
    return out;
}

#ifdef NONMATCHING
// Draft, 56/113 aligned and 4 bytes short (0x1c0 vs 0x1c4): q * (0, v) * conjugate(q) with quatMul's body inlined twice
// (each expansion has its own 16-byte result; the frame, the two block copies and the product order are retail's). Retail
// loads and negates the conjugate z first; a Quat constructor and z-first assignments did not move it.
static inline void quatMulInline(Quat *out, Quat *a, Quat *b)
{
    Quat r;
    r.w = a->w * b->w - (a->x * b->x + a->y * b->y + a->z * b->z);
    r.x = a->w * b->x + b->w * a->x + (a->y * b->z - a->z * b->y);
    r.y = a->w * b->y + b->w * a->y + (a->z * b->x - a->x * b->z);
    r.z = a->w * b->z + b->w * a->z + (a->x * b->y - a->y * b->x);
    *out = r;
}

// Rotates the vector v by the quaternion q.
void quatTransform(Point3 *out, Quat *q, Point3 *v)
{
    Quat conj;
    conj.x = -q->x;
    conj.y = -q->y;
    conj.z = -q->z;
    conj.w = q->w;
    Quat p;
    p.x = v->x;
    p.y = v->y;
    p.z = v->z;
    p.w = 0.0f;
    quatMulInline(&p, q, &p);
    quatMulInline(&p, &p, &conj);
    out->x = p.x;
    out->y = p.y;
    out->z = p.z;
}
#endif

#ifdef NONMATCHING
// Draft from the asm, 137/295 aligned, 0x4a4 against retail's 0x4c4: the structure is retail's (chained copy of pts[0]
// into the six extreme points at sp+0x50 down to sp+0, two Newton-free loops); retail reads the extreme points through
// the address registers it keeps for them (t0..t4) and numbers those registers differently, and is 32 bytes longer.
// Ritter's bounding sphere. The six extreme points (copied whole) give the widest of the three
// spans as the first sphere; every point outside it then pulls the sphere towards itself.
void getBoundingSphere(Point3 *pts, int n, Point3 *center, float *radius)
{
    Point3 maxX, maxY, maxZ, minX, minY, minZ, c, pa, pb;
    maxX = maxY = maxZ = minX = minY = minZ = pts[0];
    Point3 *p = pts + 1;
    for (int i = 1; i < n; i++, p++) {
        if (p->x < minX.x)
            minX = *p;
        if (p->y < minY.y)
            minY = *p;
        if (p->z < minZ.z)
            minZ = *p;
        if (maxX.x < p->x)
            maxX = *p;
        if (maxY.y < p->y)
            maxY = *p;
        if (maxZ.z < p->z)
            maxZ = *p;
    }
    float spanX = (maxX.x - minX.x) * (maxX.x - minX.x) + (maxX.y - minX.y) * (maxX.y - minX.y) +
                  (maxX.z - minX.z) * (maxX.z - minX.z);
    float spanY = (maxY.x - minY.x) * (maxY.x - minY.x) + (maxY.y - minY.y) * (maxY.y - minY.y) +
                  (maxY.z - minY.z) * (maxY.z - minY.z);
    float spanZ = (maxZ.x - minZ.x) * (maxZ.x - minZ.x) + (maxZ.y - minZ.y) * (maxZ.y - minZ.y) +
                  (maxZ.z - minZ.z) * (maxZ.z - minZ.z);
    pa = minX;
    pb = maxX;
    if (spanX < spanY) {
        pa = minY;
        pb = maxY;
        spanX = spanY;
    }
    if (spanX < spanZ) {
        pa = minZ;
        pb = maxZ;
    }
    c.x = (pa.x + pb.x) * 0.5f;
    c.y = (pa.y + pb.y) * 0.5f;
    c.z = (pa.z + pb.z) * 0.5f;
    float r = sqrtf((c.x - pb.x) * (c.x - pb.x) + (c.y - pb.y) * (c.y - pb.y) + (c.z - pb.z) * (c.z - pb.z));
    float r2 = r * r;
    for (int i = 0; i < n; i++) {
        float dx = pts[i].x - c.x;
        float dy = pts[i].y - c.y;
        float dz = pts[i].z - c.z;
        float d2 = dx * dx + dy * dy + dz * dz;
        if (r2 < d2) {
            float d = sqrtf(d2);
            r = (r + d) * 0.5f;
            float k = d - r;
            c.x = (r * c.x + k * pts[i].x) / d;
            c.y = (r * c.y + k * pts[i].y) / d;
            c.z = (r * c.z + k * pts[i].z) / d;
            r2 = r * r;
        }
    }
    *center = c;
    *radius = r;
}
#endif

// HSV (each clamped to 0..1) to a packed 0xFFBBGGRR colour: the usual six sectors of the hue circle.
static inline unsigned packColor(float r, float g, float b)
{
    return (unsigned)(r * 255.0f) | ((unsigned)(g * 255.0f) << 8) | ((unsigned)(b * 255.0f) << 16) | 0xFF000000;
}

unsigned hsv(float h, float s, float v)
{
    if (h < 0.0f)
        h = 0.0f;
    if (h > 1.0f)
        h = 1.0f;
    if (s < 0.0f)
        s = 0.0f;
    if (s > 1.0f)
        s = 1.0f;
    if (v < 0.0f)
        v = 0.0f;
    if (v > 1.0f)
        v = 1.0f;
    if (s == 0.0f)
        return packColor(v, v, v);
    h *= 6.0f;
    float p = v * (1.0f - s);
    int i = (int)h;
    float f = h - (float)i;
    float q = v * (1.0f - s * f);
    float t = v * (1.0f - s * (1.0f - f));
    switch (i) {
    case 0:
        return packColor(v, t, p);
    case 1:
        return packColor(q, v, p);
    case 2:
        return packColor(p, v, t);
    case 3:
        return packColor(p, q, v);
    case 4:
        return packColor(t, p, v);
    case 5:
        return packColor(v, p, q);
    }
    return 0xFF000000;
}

// Scales the quaternion to unit length.
void quatNormalize(Quat *q)
{
    float n = q->w * q->w + q->x * q->x + q->y * q->y + q->z * q->z;
    float inv = 1.0f / sqrtf(n);
    q->w *= inv;
    q->x *= inv;
    q->y *= inv;
    q->z *= inv;
}

// Rotation matrix of a quaternion (not required to be unit length: it is scaled by 2 / |q|^2). The products are
// declared in the textbook order (wx wy wz, xx xy xz, yy yz zz), which is the order retail schedules them in.
void quatToMat(Matrix33 *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    m->m[0] = 1.0f - (yy + zz);
    m->m[1] = xy + wz;
    m->m[2] = xz - wy;
    m->m[3] = xy - wz;
    m->m[4] = 1.0f - (xx + zz);
    m->m[5] = yz + wx;
    m->m[6] = xz + wy;
    m->m[7] = yz - wx;
    m->m[8] = 1.0f - (xx + yy);
}

// The same rotation in a Matrix34, with a zero translation.
void quatToMat(Matrix34 *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    m->m[11] = 0.0f;
    m->m[9] = 0.0f;
    m->m[10] = 0.0f;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    m->m[0] = 1.0f - (yy + zz);
    m->m[1] = xy + wz;
    m->m[2] = xz - wy;
    m->m[3] = xy - wz;
    m->m[4] = 1.0f - (xx + zz);
    m->m[5] = yz + wx;
    m->m[6] = xz + wy;
    m->m[7] = yz - wx;
    m->m[8] = 1.0f - (xx + yy);
}

// quatToMat's rotation written as three columns of four floats (the fourth entry of each is zero).
void quatToVUMat(VUMatrix34 *m, Quat *q)
{
    float x = q->x;
    float y = q->y;
    float z = q->z;
    float w = q->w;
    m->m[11] = 0.0f;
    m->m[3] = 0.0f;
    m->m[7] = 0.0f;
    float s = 2.0f / (x * x + y * y + z * z + w * w);
    float xs = x * s;
    float ys = y * s;
    float zs = z * s;
    float wx = w * xs;
    float wy = w * ys;
    float wz = w * zs;
    float xx = x * xs;
    float xy = x * ys;
    float xz = x * zs;
    float yy = y * ys;
    float yz = y * zs;
    float zz = z * zs;
    m->m[0] = 1.0f - (yy + zz);
    m->m[4] = xy + wz;
    m->m[8] = xz - wy;
    m->m[1] = xy - wz;
    m->m[5] = 1.0f - (xx + zz);
    m->m[9] = yz + wx;
    m->m[2] = xz + wy;
    m->m[6] = yz - wx;
    m->m[10] = 1.0f - (xx + yy);
}

// Quaternion of a rotation by `angle` (65536 = a full turn) round the axis (x, y, z), which need not be unit length.
void makeQuaternion(Quat *q, short angle, float x, float y, float z)
{
    float inv = 1.0f / sqrtf(x * x + y * y + z * z);
    int half = angle >> 1;
    float c = icos(half);
    float s = isin(half);
    q->w = c;
    s = s * inv;
    q->x = s * x;
    q->y = s * y;
    q->z = s * z;
}

extern short noiseTable[256];

// One-dimensional value noise: x has four fractional bits; the table entries are interpolated linearly.
static inline float noiseAt(int x)
{
    float f = (float)(x & 15) * (1.0f / 16.0f);
    int i = x >> 4;
    float a = noiseTable[i & 255];
    float b = noiseTable[(i + 1) & 255];
    return (a * (1.0f - f) + b * f) * (1.0f / 32768.0f);
}

float ef1Noise(int x)
{
    return noiseAt(x);
}

extern const float D_0047FEF8;      // 32768 (table entries are 16-bit)
extern unsigned int eRandState;

// Fills the noise table: four octaves; each walks a linear ramp towards a new random value every 2^j entries (the last
// 15 entries ramp to 0 so that the table wraps), and the entry is the sum of the octaves weighted by powf(1 << (3 - j), -1).
void initNoiseTable()
{
    float v[4], d[4], w[4];
    for (int i = 0; i < 4; i++) {
        w[i] = powf((float)(1 << (3 - i)), -1.0f);
        v[0] = 0.0f;
        d[0] = 0.0f;
    }
    int k = 0;
    for (int n = 0; n < 256; n++) {
        for (int j = 0; j < 4; j++) {
            int bit = 1 << j;
            if (((bit - 1) & k) == 0) {
                eRandState = eRandState * 0x19660D + 0x3C6EF35F;
                float r = (float)(int)(eRandState >> 16) * (1.0f / 65536.0f) - 0.5f;
                if (n >= 241)
                    r = 0.0f;
                d[j] = (r - v[j]) * (1.0f / bit);
            }
            v[j] += d[j];
        }
        k++;
        float sum = 0.0f;
        for (int m = 0; m < 4; m++)
            sum += v[m] * w[m];
        noiseTable[n] = (int)(sum * D_0047FEF8);
    }
}

// Three noise samples along a line: x, x + step and x + 2 * step. Built with the Point3 constructor so that the result
// goes straight into the return buffer (a named local is copied out).
Point3 ef1Noisev(int x, int step)
{
    return Point3(noiseAt(x), noiseAt(x + step), noiseAt(x + step + step));
}

extern const float D_0047FEC4;      // below this the ray is treated as parallel
extern const float D_0047FEC8;      // the (large) result used then

#ifdef NONMATCHING
// 47/71 aligned: the logic, the by-pointer fill of v and the copy w are retail's; retail numbers the float registers one
// lower from the dir loads on (the zero constant lands in $f5 and t in $f4, ours $f10 and $f5) and branches over
// the else path with a plain bc1f instead of the likely form.
// Distance along the ray (origin p, direction dir) to the plane through c with the normal n, scaled by the cosine
// term; -1 when the ray is moving away from the plane or starts behind it.
float rayHit(Point3 *p, Point3 *dir, Point3 *c, Point3 *n)
{
    float facing = dir->x * n->x + dir->y * n->y + dir->z * n->z;
    float t = n->x * (p->x - c->x) + n->y * (p->y - c->y) + n->z * (p->z - c->z);
    if (facing >= 0.0f || t < 0.0f)
        return -1.0f;
    Point3 w;
    Point3 v;
    Point3 *pv = &v;
    pv->x = n->x * t;
    v.y = n->y * t;
    v.z = n->z * t;
    w = v;
    float k = -(w.x * dir->x + w.y * dir->y + w.z * dir->z);
    if (fabsf(k) > D_0047FEC4)
        return t * (t / k);
    return t * (t * D_0047FEC8);
}
#endif

extern const float D_0047FECC;      // smallest positive divisor
extern const float D_0047FED0;      // largest negative divisor

#ifdef NONMATCHING
// Draft from the asm, 40/135 aligned and 28 bytes short (0x218 vs 0x234): the logic is retail's (the Point3
// constructor locals d, w, e take their stack slots); retail also writes w and e through a pointer register and reloads d
// from the stack for the second dot product (so the stores may alias), as in rayHit's by-pointer fill.
// Does the segment from..to, which must be moving against `dir`, cross the plane through `a` with
// the normal `dir` inside the span a..b (with a quarter unit to spare)? `hit` gets the crossing point.
int segmentLineHit(Point3 *a, Point3 *b, Point3 *dir, Point3 *to, Point3 *from, Point3 *hit)
{
    Point3 d(to->x - from->x, to->y - from->y, to->z - from->z);
    if (d.x * dir->x + d.y * dir->y + d.z * dir->z >= 0.0f)
        return 0;
    Point3 w(a->x - from->x, a->y - from->y, a->z - from->z);
    float den = d.x * dir->x + d.y * dir->y + d.z * dir->z;
    float num = w.x * dir->x + w.y * dir->y + w.z * dir->z;
    if (den > 0.0f) {
        if (den < D_0047FECC)
            den = D_0047FECC;
    }
    if (den < 0.0f) {
        if (den > D_0047FED0)
            den = D_0047FED0;
    }
    float t = num / den;
    if (t < 0.0f || t > 1.0f)
        return 0;
    hit->x = from->x + d.x * t;
    hit->y = from->y + d.y * t;
    hit->z = from->z + d.z * t;
    Point3 e(a->x - b->x, a->y - b->y, a->z - b->z);
    float len = sqrtf(e.x * e.x + e.y * e.y + e.z * e.z);
    float inv = 1.0f / len;
    e.x *= inv;
    e.y *= inv;
    e.z *= inv;
    float along = e.x * (hit->x - b->x) + e.y * (hit->y - b->y) + e.z * (hit->z - b->z);
    if (along < -0.25f)
        return 0;
    return len + 0.25f < along;
}
#endif

#ifdef NONMATCHING
// 128/138 aligned, same size: only the operand order of the ten `addu` that form &m[i][...] differs (retail adds the
// scaled index to the matrix pointer, ours the pointer to the index). `float t[4]` before the `nxt` table puts the
// table copy at sp+16, `s` is one variable for both branches, `m[i][i] - (m[j][j] + m[k][k])` is retail's grouping.
// The usual rotation-matrix to quaternion conversion (largest diagonal element picks the axis).
void matToQuaternion(Quat *q, Matrix34 *mat)
{
    float t[4];
    float s;
    int nxt[3] = {1, 2, 0};
    float (*m)[3] = (float (*)[3])mat->m;       // rows of three, the translation is the fourth row
    float trace = m[0][0] + m[1][1] + m[2][2];
    if (trace > 0.0f) {
        s = sqrtf(trace + 1.0f);
        q->w = s * 0.5f;
        s = 0.5f / s;
        q->x = (m[1][2] - m[2][1]) * s;
        q->y = (m[2][0] - m[0][2]) * s;
        q->z = (m[0][1] - m[1][0]) * s;
        return;
    }
    int i = 0;
    if (m[0][0] < m[1][1])
        i = 1;
    if (m[i][i] < m[2][2])
        i = 2;
    int j = nxt[i];
    int k = nxt[j];
    s = sqrtf(m[i][i] - (m[j][j] + m[k][k]) + 1.0f);
    t[i] = s * 0.5f;
    if (s != 0.0f)
        s = 0.5f / s;
    t[3] = (m[j][k] - m[k][j]) * s;
    t[j] = (m[i][j] + m[j][i]) * s;
    t[k] = (m[i][k] + m[k][i]) * s;
    q->x = t[0];
    q->y = t[1];
    q->z = t[2];
    q->w = t[3];
}
#endif

extern const float D_0047FEF4;      // pivots at or below this make the matrix singular

#ifdef NONMATCHING
// 111/184 aligned, 0x2d8 against retail's 0x2e8: loops written `!= 4` count up like retail's (`< 4` counts down), the
// identity is an inline helper with `zero`/`one` float locals (retail holds them in $f0/$f1 and again in $f5/$f6 for
// the singular exit). Left: retail tests `col + 1 != 4` before computing fabsf(pivot) and has a second copy of it on
// the not-taken side (the abs is inside both arms), and its registers are numbered one higher from the first loop on.
// Draft from the asm: Gauss-Jordan elimination with row pivoting on a copy `a`, while `out` starts as the identity and
// receives the same row operations; a singular matrix gives the identity. Elements are m[column * 4 + row].
static inline void matSetIdentity(Matrix44 *m)
{
    float zero = 0.0f;
    float one = 1.0f;
    float *o = m->m;
    o[0] = one;
    o[1] = zero;
    o[2] = zero;
    o[3] = zero;
    o[4] = zero;
    o[5] = one;
    o[6] = zero;
    o[7] = zero;
    o[8] = zero;
    o[9] = zero;
    o[10] = one;
    o[11] = zero;
    o[12] = zero;
    o[13] = zero;
    o[14] = zero;
    o[15] = one;
}

void matInvert(Matrix44 *out, Matrix44 *in)
{
    Matrix44 a = *in;
    matSetIdentity(out);
    for (int col = 0; col != 4; col++) {
        int best = col;
        float pivot = a.m[col * 4 + col];
        float big = fabsf(pivot);
        for (int r = col + 1; r != 4; r++) {
            float v = a.m[col * 4 + r];
            float av = fabsf(v);
            if (big < av) {
                pivot = v;
                big = av;
                best = r;
            }
        }
        if (best != col) {
            for (int c = 0; c != 4; c++) {
                float t = out->m[c * 4 + col];
                out->m[c * 4 + col] = out->m[c * 4 + best];
                out->m[c * 4 + best] = t;
                t = a.m[c * 4 + col];
                a.m[c * 4 + col] = a.m[c * 4 + best];
                a.m[c * 4 + best] = t;
            }
        }
        if (big <= D_0047FEF4) {
            matSetIdentity(out);
            return;
        }
        float inv = 1.0f / pivot;
        for (int c = 0; c != 4; c++) {
            a.m[c * 4 + col] *= inv;
            out->m[c * 4 + col] *= inv;
        }
        for (int r = 0; r != 4; r++) {
            if (r == col)
                continue;
            float f = a.m[col * 4 + r];
            for (int c = 0; c != 4; c++) {
                a.m[c * 4 + r] -= a.m[c * 4 + col] * f;
                out->m[c * 4 + r] -= out->m[c * 4 + col] * f;
            }
        }
    }
}
#endif

// Inverts through the 4x4 inverse: the 3x4 matrix is widened with a (0, 0, 0, 1) column.
void matInvert(Matrix34 *out, Matrix34 *in)
{
    Matrix44 t;
    for (int i = 0; i < 4; i++) {
        t.m[i * 4] = in->m[i * 3];
        t.m[i * 4 + 1] = in->m[i * 3 + 1];
        t.m[i * 4 + 2] = in->m[i * 3 + 2];
    }
    t.m[3] = 0.0f;
    t.m[15] = 1.0f;
    t.m[7] = 0.0f;
    t.m[11] = 0.0f;
    matInvert(&t, &t);
    for (int i = 0; i < 4; i++) {
        out->m[i * 3] = t.m[i * 4];
        out->m[i * 3 + 1] = t.m[i * 4 + 1];
        out->m[i * 3 + 2] = t.m[i * 4 + 2];
    }
}

#ifdef NONMATCHING
// 47/132 aligned, 8 bytes over: the prologue, the icos/isin calls, the switch layout (case 1 first, then 0 and 2) and the
// per-case arithmetic are retail's, but retail loads all six elements of a case in one block before the products,
// and stores them m3, m4, m6, m7, m8, m5 (m[5] last); neither the locals-first form nor temporaries reproduce it.
// The other five matRot/matPostRot variants (Matrix34/44) are this plus translation handling.
// Rotates the matrix about one of its axes (0 = x, 1 = y, 2 = z) by `angle`: rows are mixed in place.
void matRot(Matrix33 *a, int axis, short angle)
{
    float c = icos(angle);
    float s = isin(angle);
    float *m = a->m;
    switch (axis) {
    case 0: {
        float a3 = m[3], a4 = m[4], a5 = m[5], a6 = m[6], a7 = m[7], a8 = m[8];
        m[3] = c * a3 + s * a6;
        m[4] = c * a4 + s * a7;
        m[5] = c * a5 + s * a8;
        m[6] = -s * a3 + c * a6;
        m[7] = -s * a4 + c * a7;
        m[8] = -s * a5 + c * a8;
        break;
    }
    case 1: {
        float a0 = m[0], a1 = m[1], a2 = m[2], a6 = m[6], a7 = m[7], a8 = m[8];
        m[0] = c * a0 - s * a6;
        m[1] = c * a1 - s * a7;
        m[2] = c * a2 - s * a8;
        m[6] = s * a0 + c * a6;
        m[7] = s * a1 + c * a7;
        m[8] = s * a2 + c * a8;
        break;
    }
    case 2: {
        float a0 = m[0], a1 = m[1], a2 = m[2], a3 = m[3], a4 = m[4], a5 = m[5];
        m[0] = c * a0 + s * a3;
        m[1] = c * a1 + s * a4;
        m[2] = c * a2 + s * a5;
        m[3] = -s * a0 + c * a3;
        m[4] = -s * a1 + c * a4;
        m[5] = -s * a2 + c * a5;
        break;
    }
    }
}
#endif

void matRot(Matrix34 *a, int axis, short angle);

#ifdef NONMATCHING
// Draft from the m2c structure (loads of a case first, stores in the order m2c shows), 40/131 aligned, 8 bytes short:
// same problem as matRot(Matrix33 *) above; retail keeps sin in $f13 (ours $f12) and interleaves the loads with the
// products (two loads, then products, ...) instead of loading all six first.
// Rotates the matrix about one of its axes (0 = x, 1 = y, 2 = z) by `angle` from the other side: columns are mixed in place.
void matPostRot(Matrix33 *a, int axis, short angle)
{
    float c = icos(angle);
    float s = isin(angle);
    float *m = a->m;
    switch (axis) {
    case 0: {
        float a1 = m[1], a2 = m[2], a4 = m[4], a5 = m[5], a7 = m[7], a8 = m[8];
        m[1] = c * a1 - s * a2;
        m[4] = c * a4 - s * a5;
        m[2] = s * a1 + c * a2;
        m[5] = s * a4 + c * a5;
        m[8] = s * a7 + c * a8;
        m[7] = c * a7 - s * a8;
        break;
    }
    case 1: {
        float a0 = m[0], a2 = m[2], a3 = m[3], a5 = m[5], a6 = m[6], a8 = m[8];
        m[0] = c * a0 + s * a2;
        m[3] = c * a3 + s * a5;
        m[6] = c * a6 + s * a8;
        m[2] = -s * a0 + c * a2;
        m[5] = -s * a3 + c * a5;
        m[8] = -s * a6 + c * a8;
        break;
    }
    case 2: {
        float a0 = m[0], a1 = m[1], a3 = m[3], a4 = m[4], a6 = m[6], a7 = m[7];
        m[0] = c * a0 - s * a1;
        m[3] = c * a3 - s * a4;
        m[6] = c * a6 - s * a7;
        m[1] = s * a0 + c * a1;
        m[4] = s * a3 + c * a4;
        m[7] = s * a6 + c * a7;
        break;
    }
    }
}
#endif

#ifdef NONMATCHING
// 61/84 aligned, same size: the calls, the scale products and the by-value pos copy are retail's; retail's frame is 80
// bytes (ours 64) and it keeps 0.0 in $f0 and 1.0 in $f1 (we have them the other way round), storing the identity in a
// different order. Swapping the declaration order of `one`/`zero` did not change it.
// Builds the matrix the slow way: identity at pos, rotated by yaw (a quarter turn ahead), pitch and roll, then scaled.
void matMakeYPRScale34_ReallySlow(Matrix34 *m, Point3 pos, short yaw, short pitch, short roll, float scale)
{
    float one = 1.0f;
    float zero = 0.0f;
    m->m[7] = zero;
    m->m[8] = one;
    m->m[9] = pos.x;
    m->m[10] = pos.y;
    m->m[11] = pos.z;
    m->m[0] = one;
    m->m[1] = zero;
    m->m[2] = zero;
    m->m[3] = zero;
    m->m[4] = one;
    m->m[5] = zero;
    m->m[6] = zero;
    matRot(m, 2, yaw + 0x4000);
    matRot(m, 1, pitch);
    matRot(m, 0, roll);
    m->m[0] *= scale;
    m->m[1] *= scale;
    m->m[2] *= scale;
    m->m[3] *= scale;
    m->m[4] *= scale;
    m->m[5] *= scale;
    m->m[6] *= scale;
    m->m[7] *= scale;
    m->m[8] *= scale;
}
#endif

// The box that bounds the transformed corners (the corners are transformed in place, then each axis is put back in
// min/max order).
void boxTransform(Box *b, Matrix34 *m)
{
    transformPoint(&b->min, m, &b->min);
    transformPoint(&b->max, m, &b->max);
    if (b->max.x < b->min.x) {
        float t = b->min.x;
        b->min.x = b->max.x;
        b->max.x = t;
    }
    if (b->max.y < b->min.y) {
        float t = b->min.y;
        b->min.y = b->max.y;
        b->max.y = t;
    }
    if (b->max.z < b->min.z) {
        float t = b->min.z;
        b->min.z = b->max.z;
        b->max.z = t;
    }
}

#ifdef NONMATCHING
// 56/98 aligned: retail keeps 255 and 0 in $a0/$a1 for every channel (li/move after the multiply, so the clamp is an
// inline taking lo/hi as variables) and overwrites the value with movz; our version of the clamp overwrites $a0 (the
// bound) with movn and so numbers every following register differently. The four channels, the unsigned-to-float
// conversions and the packing are retail's.
static inline int clampInt(int v, int lo, int hi)
{
    v = v < hi ? v : hi;
    return lo < v ? v : lo;
}

#define clampByte(v) clampInt(v, 0, 255)

// Scales the four 8-bit channels of a packed color by f, clamping each to 0..255.
unsigned int colorScale(float f, unsigned int color)
{
    int r = clampByte((int)((float)(color & 0xFF) * f));
    int g = clampByte((int)((float)((color >> 8) & 0xFF) * f));
    int b = clampByte((int)((float)((color >> 16) & 0xFF) * f));
    int a = clampByte((int)((float)((color >> 24) & 0xFF) * f));
    return (a << 24) | (b << 16) | (g << 8) | r;
}
#endif
