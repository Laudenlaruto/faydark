// srs/VIMatrix44D: the double-precision 4x4 matrix (soft-float: dpmul, dpadd...).
#include "vimath.h"

// Retail's soft-float calls keep a `nop` in their delay slot (see viquatd.cpp): `.set nomove` reproduces it for the next function.
#define NOMOVE __asm__(".set nomove");

VIMatrix44D::VIMatrix44D()
{
    Zero();
}

NOMOVE
VIMatrix44D::VIMatrix44D(const VIMatrix44D &m)
{
    row[0] = m.row[0];
    row[1] = m.row[1];
    row[2] = m.row[2];
    row[3] = m.row[3];
}

NOMOVE
VIMatrix44D &VIMatrix44D::operator=(const VIMatrix44D &m)
{
    row[0] = m.row[0];
    row[1] = m.row[1];
    row[2] = m.row[2];
    row[3] = m.row[3];
    return *this;
}

NOMOVE
VIMatrix44D &VIMatrix44D::operator=(const VIMatrix44 &m)
{
    const VIVect4 *m1 = &m.row[1], *m2 = &m.row[2], *m3 = &m.row[3];
    VIVect4D *d1 = &row[1], *d2 = &row[2], *d3 = &row[3];
    row[0].x = m.row[0].x;
    row[0].y = m.row[0].y;
    row[0].z = m.row[0].z;
    row[0].w = m.row[0].w;
    d1->x = m1->x;
    d1->y = m1->y;
    d1->z = m1->z;
    d1->w = m1->w;
    d2->x = m2->x;
    d2->y = m2->y;
    d2->z = m2->z;
    d2->w = m2->w;
    d3->x = m3->x;
    d3->y = m3->y;
    d3->z = m3->z;
    d3->w = m3->w;
    return *this;
}

VIMatrix44D::~VIMatrix44D()
{
}

// A `double z = 0.0` local puts the zero in v0 like retail. The scheduler emits the last source store of each row first, so each
// row is written rotated: y,z,w,x for row 0 (retail x,y,z,w) and x,y,z,w for rows 1..3 (retail w,x,y,z).
NOMOVE
void VIMatrix44D::Transpose()
{
    for (int i = 0; i < 4; i++)
        for (int j = i; j < 4; j++) {
            double t = row[i][j];
            row[i][j] = row[j][i];
            row[j][i] = t;
        }
}

void VIMatrix44D::Transpose(const VIMatrix44D &m)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            row[j][i] = m.row[i][j];
}

void VIMatrix44D::SwapRows(int i, int j)
{
    VIVect4D t;
    t = row[i];
    row[i] = row[j];
    row[j] = t;
}

void VIMatrix44D::Store(double *p) const
{
    for (int i = 0; i < 4; i++) {
        *p++ = row[i].x;
        *p++ = row[i].y;
        *p++ = row[i].z;
        *p++ = row[i].w;
    }
}

void VIMatrix44D::Identity()
{
    Zero();
    row[0].x = 1.0;
    row[1].y = 1.0;
    row[2].z = 1.0;
    row[3].w = 1.0;
}

void VIMatrix44D::Zero()
{
    double z = 0.0;
    VIVect4D *r3 = &row[3], *r1 = &row[1], *r2 = &row[2];
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    row[0].x = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
}

int VIMatrix44D::Debug()
{
    return 0;
}

// Retail inlines the zeroing fully unrolled: the body of Zero (zero local, rotated store order) is repeated here, then the
// identity diagonal. The translation goes in the last row.
NOMOVE
void VIMatrix44D::Translate(const VIVect3D &v)
{
    double z = 0.0;
    VIVect4D *r3 = &row[3], *r1 = &row[1], *r2 = &row[2];
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    row[0].x = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    row[0].x = 1.0;
    row[1].y = 1.0;
    row[2].z = 1.0;
    row[3].w = 1.0;
    row[3].x = v.x;
    row[3].y = v.y;
    row[3].z = v.z;
}

// Retail keeps all 23 stores (zeroing, the four 1.0 diagonal stores, then the three scale stores over them). Taking &row[1].y and
// &row[2].z as pointers up front stops GCC folding the overwritten stores. The uniform scale is on the diagonal, w stays 1.
NOMOVE
void VIMatrix44D::Scale(double s)
{
    double z = 0.0;
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    row[0].x = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    double *p1 = &row[1].y, *p2 = &row[2].z;
    row[0].x = 1.0;
    *p1 = 1.0;
    *p2 = 1.0;
    row[3].w = 1.0;
    row[0].x = s;
    *p1 = s;
    *p2 = s;
}

// The per-axis scale is on the diagonal; same prologue as Scale(double).
NOMOVE
void VIMatrix44D::Scale(const VIVect3D &s)
{
    double z = 0.0;
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    row[0].x = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    double *p1 = &row[1].y, *p2 = &row[2].z;
    row[0].x = 1.0;
    *p1 = 1.0;
    *p2 = 1.0;
    row[3].w = 1.0;
    row[0].x = s.x;
    *p1 = s.y;
    *p2 = s.z;
}

// The three axis rotations: the same zero/identity prologue as Scale, then the sin/cos terms (sin is taken before cos). The row
// pointers that retail keeps in saved registers across the trig calls (&row[2].z/&row[2].y, &row[2]/&row[2].z, &row[1]/&row[1].y)
// are hoisted above sin(); the ones it computes after cos() (row 1/3 bases, &row[1].y, &row[0].z) are declared after it.
NOMOVE
void VIMatrix44D::RotateX(double a)
{
    double *p2 = &row[2].z, *p3 = &row[2].y;
    double s = sin(a);
    double c = cos(a);
    double z = 0.0;
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    double *p1 = &row[1].y;
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    row[0].x = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    row[0].x = 1.0;
    *p1 = 1.0;
    *p2 = 1.0;
    row[3].w = 1.0;
    *p1 = c;
    row[1].z = s;
    *p3 = -s;
    *p2 = c;
}

NOMOVE
void VIMatrix44D::RotateY(double a)
{
    VIVect4D *r2 = &row[2];
    double *p2z = &row[2].z;
    double s = sin(a);
    double c = cos(a);
    double z = 0.0;
    VIVect4D *r1 = &row[1], *r3 = &row[3];
    row[0].x = z;
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    double *p0z = &row[0].z;
    row[0].x = 1.0;
    row[1].y = 1.0;
    *p2z = 1.0;
    row[3].w = 1.0;
    row[0].x = c;
    *p0z = -s;
    r2->x = s;
    *p2z = c;
}

NOMOVE
void VIMatrix44D::RotateZ(double a)
{
    VIVect4D *r1 = &row[1];
    double *p1y = &row[1].y;
    double s = sin(a);
    double c = cos(a);
    double z = 0.0;
    VIVect4D *r2 = &row[2], *r3 = &row[3];
    row[0].x = z;
    row[0].y = z;
    row[0].z = z;
    row[0].w = z;
    r1->x = z;
    r1->y = z;
    r1->z = z;
    r1->w = z;
    r2->x = z;
    r2->y = z;
    r2->z = z;
    r2->w = z;
    r3->x = z;
    r3->y = z;
    r3->z = z;
    r3->w = z;
    row[0].x = 1.0;
    *p1y = 1.0;
    row[2].z = 1.0;
    row[3].w = 1.0;
    row[0].x = c;
    row[0].y = s;
    r1->x = -s;
    *p1y = c;
}

static inline double AbsD(double v)
{
    return v >= 0.0 ? v : 0.0 - v;
}

#ifdef NONMATCHING
// Inverse of an affine matrix: the 3x3 part by its adjugate and determinant (left alone when singular), then the translation
// as minus the translation times the inverted 3x3.
NOMOVE
void VIMatrix44D::InvertAffine(const VIMatrix44D &m)
{
    const double *pd = &m.row[1].x, *pe = &m.row[1].y, *pi = &m.row[2].z, *pb = &m.row[0].y;
    const double *pf = &m.row[1].z, *pc = &m.row[0].z, *ph = &m.row[2].y, *pg = &m.row[2].x;
    double det = m.row[0].x * *pe * *pi + *pb * *pf * *pg + *pc * *pd * *ph - *pc * *pe * *pg - *pb * *pd * *pi - m.row[0].x * *pf * *ph;
    if (det != 0.0) {
        double inv = 1.0 / det;
        double *o10 = &row[1].x, *o20 = &row[2].x, *o01 = &row[0].y, *o11 = &row[1].y;
        double *o21 = &row[2].y, *o02 = &row[0].z, *o12 = &row[1].z, *o22 = &row[2].z;
        double *o30 = &row[3].x;
        const double *t0 = &m.row[3].x, *t1 = &m.row[3].y, *t2 = &m.row[3].z;
        double *o31 = &row[3].y, *o32 = &row[3].z;
        row[0].x = (*pe * *pi - *pf * *ph) * inv;
        *o10 = (*pf * *pg - *pd * *pi) * inv;
        *o20 = (*pd * *ph - *pe * *pg) * inv;
        *o01 = (*pc * *ph - *pb * *pi) * inv;
        *o11 = (m.row[0].x * *pi - *pc * *pg) * inv;
        *o21 = (*pb * *pg - m.row[0].x * *ph) * inv;
        *o02 = (*pb * *pf - *pc * *pe) * inv;
        *o12 = (*pc * *pd - m.row[0].x * *pf) * inv;
        *o22 = (m.row[0].x * *pe - *pb * *pd) * inv;
        *o30 = 0.0 - (row[0].x * *t0 + *o10 * *t1 + *o20 * *t2);
        *o31 = 0.0 - (*o01 * *t0 + *o11 * *t1 + *o21 * *t2);
        *o32 = 0.0 - (*o02 * *t0 + *o12 * *t1 + *o22 * *t2);
        row[2].w = 0.0;
        row[1].w = 0.0;
        row[0].w = 0.0;
        row[3].w = 1.0;
    }
}

#endif

#ifdef NONMATCHING
// Gauss-Jordan with row pivoting (the 4x4 double version of VIMatrix33::Invert): `a` is the copy being reduced to the identity
// while this becomes the inverse; -1 when a column has no pivot.
// Rough draft, 97/269 aligned, 0x374 vs 0x434: retail inlines Identity, keeps `c` in memory (0x80(sp)) with `this` in s7, and
// swaps rows unconditionally.
int VIMatrix44D::Invert(const VIMatrix44D &m)
{
    VIMatrix44D a(m);
    Identity();
    for (int c = 0; c < 4; c++) {
        int pivot = c;
        double best = a.row[c][c];
        double bestAbs = AbsD(best);
        for (int r = c + 1; r < 4; r++) {
            double v = a.row[r][c];
            double av = AbsD(v);
            if (av > bestAbs) {
                bestAbs = av;
                best = v;
                pivot = r;
            }
        }
        if (best == 0.0)
            return -1;
        a.SwapRows(c, pivot);
        SwapRows(c, pivot);
        double inv = 1.0 / best;
        VIVect4D *ac = &a.row[c];
        VIVect4D *tc = &row[c];
        ac->x *= inv;
        ac->y *= inv;
        ac->z *= inv;
        ac->w *= inv;
        tc->x *= inv;
        tc->y *= inv;
        tc->z *= inv;
        tc->w *= inv;
        for (int r = 0; r < 4; r++) {
            if (r == c)
                continue;
            double f = 0.0 - a.row[r][c];
            VIVect4D *ar = &a.row[r];
            VIVect4D *tr = &row[r];
            ar->x += ac->x * f;
            ar->y += ac->y * f;
            ar->z += ac->z * f;
            ar->w += ac->w * f;
            tr->x += tc->x * f;
            tr->y += tc->y * f;
            tr->z += tc->z * f;
            tr->w += tc->w * f;
        }
    }
    return 0;
}

#endif

#ifdef NONMATCHING
// The rotation as a quaternion (double version of VIMatrix44::ConvertTo(VIQuat &)).
// 190/210 aligned, same size: only the saved-register choice differs (retail keeps row[1].y in s2 and row[2].z in s1).
NOMOVE
void VIMatrix44D::ConvertTo(VIQuatD &q) const
{
    int nxt[3] = { 1, 2, 0 };
    double *qa = &q.x;
    const double *p20 = &row[2].x, *p10 = &row[1].x;
    double tr = row[0].x + row[1].y + row[2].z;
    double s;
    if (tr > 0.0) {
        s = sqrt(tr + 1.0);
        q.w = s * 0.5;
        s = 0.5 / s;
        q.x = (row[1].z - row[2].y) * s;
        q.y = (*p20 - row[0].z) * s;
        q.z = (row[0].y - *p10) * s;
    } else {
        int i = 0;
        if (row[1].y > row[0].x)
            i = 1;
        if (row[2].z > row[i][i])
            i = 2;
        int j = nxt[i];
        int k = nxt[j];
        s = sqrt((row[i][i] - (row[j][j] + row[k][k])) + 1.0);
        qa[i] = s * 0.5;
        if (s != 0.0)
            s = 0.5 / s;
        q.w = (row[j][k] - row[k][j]) * s;
        qa[j] = (row[i][j] + row[j][i]) * s;
        qa[k] = (row[i][k] + row[k][i]) * s;
    }
}

#endif

#ifdef NONMATCHING
// The rotation as a quaternion with the scale of each axis (each row's length) and the translation (double version of the VIMatrix44 one).
// Rough draft, 169/402 aligned, 0x574 vs 0x648: retail's per-axis loop and scaled products are scheduled differently (same as the float one).
void VIMatrix44D::ConvertTo(VIQuatD &q, VIVect3D &scale, VIVect3D &t) const
{
    int nxt[3] = { 1, 2, 0 };
    VIVect3D inv;
    double *qa = &q.x;
    double *sc = &scale.x;
    double *iv = &inv.x;
    double s;

    t.x = row[3].x;
    t.y = row[3].y;
    t.z = row[3].z;
    inv.x = 1.0;
    inv.y = 1.0;
    inv.z = 1.0;
    for (int n = 0; n < 3; n++) {
        sc[n] = row[n].x * row[n].x + row[n].y * row[n].y + row[n].z * row[n].z;
        if (sc[n] > 0.0) {
            sc[n] = sc[n] * (1.0 / sqrt(sc[n]));
            iv[n] = 1.0 / sc[n];
        }
    }
    double tr = row[0].x * iv[0] + row[1].y * iv[1] + row[2].z * iv[2];
    if (tr > 0.0) {
        s = sqrt(tr + 1.0);
        q.w = s * 0.5;
        s = 0.5 / s;
        q.x = (row[1].z * iv[1] - row[2].y * iv[2]) * s;
        q.y = (row[2].x * iv[2] - row[0].z * iv[0]) * s;
        q.z = (row[0].y * iv[0] - row[1].x * iv[1]) * s;
    } else {
        int i = 0;
        if (row[1].y * iv[1] > row[0].x * iv[0])
            i = 1;
        if (row[2].z * iv[2] > row[i][i] * iv[i])
            i = 2;
        int j = nxt[i];
        int k = nxt[j];
        s = sqrt((row[i][i] * iv[i] - (row[j][j] * iv[j] + row[k][k] * iv[k])) + 1.0);
        qa[i] = s * 0.5;
        if (s != 0.0)
            s = 0.5 / s;
        q.w = (row[j][k] * iv[j] - row[k][j] * iv[k]) * s;
        qa[j] = (row[i][j] * iv[i] + row[j][i] * iv[j]) * s;
        qa[k] = (row[i][k] * iv[i] + row[k][i] * iv[k]) * s;
    }
}

#endif

#ifdef NONMATCHING
// The rotation as a quaternion with the uniform scale (row 0's length) and the translation (double version of the VIMatrix44 one).
// 284/304 aligned, same size: retail keeps row[1].y in s2 and row[2].z in s1 (swapped here), and orders a few address adds differently.
NOMOVE
void VIMatrix44D::ConvertTo(VIQuatD &q, double &scale, VIVect3D &t) const
{
    int nxt[3] = { 1, 2, 0 };
    double inv = 1.0;
    double *qa = &q.x;
    double s;
    const double *p01 = &row[0].y, *p02 = &row[0].z;

    t.x = row[3].x;
    t.y = row[3].y;
    t.z = row[3].z;
    scale = row[0].x * row[0].x + *p01 * *p01 + *p02 * *p02;
    if (scale > 0.0) {
        scale = scale * (1.0 / sqrt(scale));
        inv = 1.0 / scale;
    }
    const double *p10 = &row[1].x, *p20 = &row[2].x;
    double tr = (row[0].x + row[1].y + row[2].z) * inv;
    if (tr > 0.0) {
        s = sqrt(tr + 1.0);
        q.w = s * 0.5;
        s = 0.5 / s;
        q.x = (row[1].z - row[2].y) * s * inv;
        q.y = (*p20 - row[0].z) * s * inv;
        q.z = (row[0].y - *p10) * s * inv;
    } else {
        int i = 0;
        if (row[1].y > row[0].x)
            i = 1;
        if (row[2].z > row[i][i])
            i = 2;
        int j = nxt[i];
        int k = nxt[j];
        s = sqrt((row[i][i] - (row[j][j] + row[k][k])) * inv + 1.0);
        qa[i] = s * 0.5;
        if (s != 0.0)
            s = 0.5 / s;
        q.w = (row[j][k] - row[k][j]) * s * inv;
        qa[j] = (row[i][j] + row[j][i]) * s * inv;
        qa[k] = (row[i][k] + row[k][i]) * s * inv;
    }
}

#endif

// Euler angles, Z then X then Y (the same arrangement as VIMatrix44::ConvertToEulerZXY, in doubles). Hoisting &row[2].z/&row[2].x
// reproduces retail's two saved pointer registers.
// Draft, 45/85 aligned (0x108 vs 0x154): retail leaves a nop after every soft-float call and keeps the results in other registers.
NOMOVE
void VIMatrix44D::ConvertToEulerZXY(VIVect3D &e) const
{
    const double *p2z = &row[2].z, *p2x = &row[2].x;
    double cx = sqrt(*p2z * *p2z + *p2x * *p2x);
    if (cx > 0.0) {
        e.z = atan2(row[0].y, row[1].y);
        e.y = atan2(-row[2].y, cx);
        e.x = atan2(*p2x, *p2z);
    } else {
        e.z = atan2(-row[1].x, row[0].x);
        e.y = atan2(-row[2].y, cx);
        e.x = 0.0;
    }
}

// Euler angles, X then Y then Z (the double version of VIMatrix44::ConvertToEulerXYZ); &row[0].y is hoisted into a saved register.
NOMOVE
void VIMatrix44D::ConvertToEulerXYZ(VIVect3D &e) const
{
    const double *p0y = &row[0].y;
    double cy = sqrt(row[0].x * row[0].x + *p0y * *p0y);
    if (cy > 0.0) {
        e.z = atan2(row[1].z, row[2].z);
        e.y = atan2(-row[0].z, cy);
        e.x = atan2(*p0y, row[0].x);
    } else {
        e.z = atan2(-row[2].y, row[1].y);
        e.y = atan2(-row[0].z, cy);
        e.x = 0.0;
    }
}

#ifdef NONMATCHING
// Draft, 27/99 aligned (0x148 vs 0x18c): the vector times the upper-left 3x3 (no translation), accumulated in the output one row at
// a time. Retail reloads the output from memory before every accumulate and addresses the elements through offset registers
// (8, 16); no spelling tried (fields, indexed pointers, loops) gets GCC to do the same, and it adds the usual nop after each call.
NOMOVE
void VIMatrix44D::SubMatrixMul(const VIVect3D &v, VIVect3D &out) const
{
    const double *in = &v.x;
    double *o = &out.x;
    const VIVect4D *r1 = &row[1], *r2 = &row[2];
    o[0] = row[0][0] * in[0];
    o[1] = row[0][1] * in[0];
    o[2] = row[0][2] * in[0];
    o[0] = o[0] + r1->x * in[1];
    o[1] = o[1] + r1->y * in[1];
    o[2] = o[2] + r1->z * in[1];
    o[0] = o[0] + r2->x * in[2];
    o[1] = o[1] + r2->y * in[2];
    o[2] = o[2] + r2->z * in[2];
}

// Draft, 97/151 aligned (0x25c vs 0x258; hoisting &row[1]/&row[2] took it from 36): the same 3x3 product as SubMatrixMul, scaled by w and added to the output instead of
// replacing it. Same retail difference as SubMatrixMul (offset registers 8/16, output reloaded before each accumulate, nop after calls).
NOMOVE
void VIMatrix44D::SubMatrixBlendAccum(const VIVect3D &v, double w, VIVect3D &out) const
{
    const VIVect4D *r1 = &row[1], *r2 = &row[2];
    out.x = out.x + row[0].x * v.x * w;
    out.y = out.y + row[0].y * v.x * w;
    out.z = out.z + row[0].z * v.x * w;
    out.x = out.x + r1->x * v.y * w;
    out.y = out.y + r1->y * v.y * w;
    out.z = out.z + r1->z * v.y * w;
    out.x = out.x + r2->x * v.z * w;
    out.y = out.y + r2->y * v.z * w;
    out.z = out.z + r2->z * v.z * w;
}

// Draft, 109/162 aligned, 107 identical (0x288 vs 0x274; hoisting &m.row[1..3] took it from 18; the `return r` named-return form is
// worse, 102/168): the point (x, y, z, 1) times the matrix, as a new vector. Retail builds the result
// straight in the return slot with three more spills; ours goes through a stack temporary (VIVect4D has a constructor) and has no
// nop after the soft-float calls.
NOMOVE
VIVect4D operator*(const VIVect3D &v, const VIMatrix44D &m)
{
    const VIVect4D *r1 = &m.row[1], *r2 = &m.row[2], *r3 = &m.row[3];
    double x = m.row[0].x * v.x;
    double y = m.row[0].y * v.x;
    double z = m.row[0].z * v.x;
    double w = m.row[0].w * v.x;
    x = x + r1->x * v.y;
    y = y + r1->y * v.y;
    z = z + r1->z * v.y;
    w = w + r1->w * v.y;
    x = x + r2->x * v.z;
    y = y + r2->y * v.z;
    z = z + r2->z * v.z;
    w = w + r2->w * v.z;
    return VIVect4D(x + r3->x, y + r3->y, z + r3->z, w + r3->w);
}

// Draft, 108/177 aligned (0x2c0 vs 0x2c4; hoisting the v and row pointers before the first sin got it from 79), of the rotation from heading/pitch/roll (the angles are v.x, v.y, v.z): the sin/cos pairs
// are taken x, y, z, then row by row. Rotation only, w stays 1. Retail leaves a nop after each soft-float call, addresses the
// row elements through precomputed pointers (spilled) and reaches v.y/v.z and row[0].y/z through offset registers (li 8, li 16 then
// addu) where we use addiu; interleaving the declarations py, p0y, pz, p0z made it worse (110/179, 0x2cc).
NOMOVE
void VIMatrix44D::RotateHPR(const VIVect3D &v)
{
    const double *py = &v.y, *pz = &v.z;
    double *p0y = &row[0].y, *p0z = &row[0].z;
    double *p1x = &row[1].x, *p1y = &row[1].y, *p1z = &row[1].z;
    double *p2x = &row[2].x, *p2z = &row[2].z;
    double sx = sin(v.x);
    double cx = cos(v.x);
    double sy = sin(*py);
    double cy = cos(*py);
    double sz = sin(*pz);
    double cz = cos(*pz);
    row[0].x = cz * cx + sz * sy * sx;
    *p0y = sz * cy;
    *p0z = -cz * sx + sz * sy * cx;
    row[0].w = 0.0;
    *p1x = -sz * cx + cz * sy * sx;
    *p1y = cz * cy;
    *p1z = sz * sx + cz * sy * cx;
    row[1].w = 0.0;
    *p2x = cy * sx;
    row[2].y = -sy;
    *p2z = cy * cx;
    row[2].w = 0.0;
    row[3].x = 0.0;
    row[3].y = 0.0;
    row[3].z = 0.0;
    row[3].w = 1.0;
}

// Draft, 138/172 aligned, same size, with `return VIVect4D(x, y, z, w)` (4-argument constructor; same for the VIVect3D one above):
// only the frame differs, retail has a dead 32-byte local below the spills (-128 vs -96) and ours doesn't. `VIVect4D r(...); return r;`
// copies through the stack (0x2d0). Older note: (0x2b8 vs 0x2b0; hoisting &m.row[1..3] took it from 25): the row vector times the matrix, the same shape as the
// VIVect3D version above. Retail spills v to the stack instead of keeping it in a saved register; hoisting &v.w made it worse.
NOMOVE
VIVect4D operator*(const VIVect4D &v, const VIMatrix44D &m)
{
    const VIVect4D *r1 = &m.row[1], *r2 = &m.row[2], *r3 = &m.row[3];
    double x = m.row[0].x * v.x;
    double y = m.row[0].y * v.x;
    double z = m.row[0].z * v.x;
    double w = m.row[0].w * v.x;
    x = x + r1->x * v.y;
    y = y + r1->y * v.y;
    z = z + r1->z * v.y;
    w = w + r1->w * v.y;
    x = x + r2->x * v.z;
    y = y + r2->y * v.z;
    z = z + r2->z * v.z;
    w = w + r2->w * v.z;
    return VIVect4D(x + r3->x * v.w, y + r3->y * v.w, z + r3->z * v.w, w + r3->w * v.w);
}

#endif

// Element-wise matrix op scalar: row pointers taken up front reproduce retail's saved-register bases.
NOMOVE
void VIMatrix44D::Add(const VIMatrix44D &m, double s)
{
    const VIVect4D *a1 = &m.row[1], *a2 = &m.row[2], *a3 = &m.row[3];
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    row[0].x = m.row[0].x + s;
    row[0].y = m.row[0].y + s;
    row[0].z = m.row[0].z + s;
    row[0].w = m.row[0].w + s;
    r1->x = a1->x + s;
    r1->y = a1->y + s;
    r1->z = a1->z + s;
    r1->w = a1->w + s;
    r2->x = a2->x + s;
    r2->y = a2->y + s;
    r2->z = a2->z + s;
    r2->w = a2->w + s;
    r3->x = a3->x + s;
    r3->y = a3->y + s;
    r3->z = a3->z + s;
    r3->w = a3->w + s;
}

// The matrix sum: row pointers taken up front (destination first, for the spill-slot order) reproduce retail's hoisted bases.
NOMOVE
void VIMatrix44D::Add(const VIMatrix44D &a, const VIMatrix44D &b)
{
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    const VIVect4D *a1 = &a.row[1], *a2 = &a.row[2], *a3 = &a.row[3];
    const VIVect4D *b1 = &b.row[1], *b2 = &b.row[2], *b3 = &b.row[3];
    row[0].x = a.row[0].x + b.row[0].x;
    row[0].y = a.row[0].y + b.row[0].y;
    row[0].z = a.row[0].z + b.row[0].z;
    row[0].w = a.row[0].w + b.row[0].w;
    r1->x = a1->x + b1->x;
    r1->y = a1->y + b1->y;
    r1->z = a1->z + b1->z;
    r1->w = a1->w + b1->w;
    r2->x = a2->x + b2->x;
    r2->y = a2->y + b2->y;
    r2->z = a2->z + b2->z;
    r2->w = a2->w + b2->w;
    r3->x = a3->x + b3->x;
    r3->y = a3->y + b3->y;
    r3->z = a3->z + b3->z;
    r3->w = a3->w + b3->w;
}

NOMOVE
void VIMatrix44D::Mul(const VIMatrix44D &m, double s)
{
    const VIVect4D *a1 = &m.row[1], *a2 = &m.row[2], *a3 = &m.row[3];
    VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    row[0].x = m.row[0].x * s;
    row[0].y = m.row[0].y * s;
    row[0].z = m.row[0].z * s;
    row[0].w = m.row[0].w * s;
    r1->x = a1->x * s;
    r1->y = a1->y * s;
    r1->z = a1->z * s;
    r1->w = a1->w * s;
    r2->x = a2->x * s;
    r2->y = a2->y * s;
    r2->z = a2->z * s;
    r2->w = a2->w * s;
    r3->x = a3->x * s;
    r3->y = a3->y * s;
    r3->z = a3->z * s;
    r3->w = a3->w * s;
}

NOMOVE
void VIMatrix44D::BlendAccum(const VIVect4D &v, double w, VIVect4D &out) const
{
    const VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    double a = v.x * w;
    out.x = out.x + row[0].x * a;
    out.y = out.y + row[0].y * a;
    out.z = out.z + row[0].z * a;
    out.w = out.w + row[0].w * a;
    a = v.y * w;
    out.x = out.x + r1->x * a;
    out.y = out.y + r1->y * a;
    out.z = out.z + r1->z * a;
    out.w = out.w + r1->w * a;
    a = v.z * w;
    out.x = out.x + r2->x * a;
    out.y = out.y + r2->y * a;
    out.z = out.z + r2->z * a;
    out.w = out.w + r2->w * a;
    a = v.w * w;
    out.x = out.x + r3->x * a;
    out.y = out.y + r3->y * a;
    out.z = out.z + r3->z * a;
    out.w = out.w + r3->w * a;
}

#ifdef NONMATCHING
// Draft, 181/215 aligned (same size 0x35c): the Vect4D version with the translation row added scaled by w alone. Retail's frame is
// 144 bytes (r2/r3 spilled to 32/48(sp) around doubles at 24/40) against our 128 (pointers at 20/24); declaration order tried.
NOMOVE
void VIMatrix44D::BlendAccum(const VIVect3D &v, double w, VIVect4D &out) const
{
    const VIVect4D *r1 = &row[1], *r2 = &row[2], *r3 = &row[3];
    double a = v.x * w;
    out.x = out.x + row[0].x * a;
    out.y = out.y + row[0].y * a;
    out.z = out.z + row[0].z * a;
    out.w = out.w + row[0].w * a;
    a = v.y * w;
    out.x = out.x + r1->x * a;
    out.y = out.y + r1->y * a;
    out.z = out.z + r1->z * a;
    out.w = out.w + r1->w * a;
    a = v.z * w;
    out.x = out.x + r2->x * a;
    out.y = out.y + r2->y * a;
    out.z = out.z + r2->z * a;
    out.w = out.w + r2->w * a;
    out.x = out.x + r3->x * w;
    out.y = out.y + r3->y * w;
    out.z = out.z + r3->z * w;
    out.w = out.w + r3->w * w;
}

#endif

NOMOVE
void VIMatrix44D::Rotate(const VIQuatD &q)
{
    double s = 2.0 / (q.w * q.w + q.x * q.x + q.y * q.y + q.z * q.z);
    double xs = q.x * s, ys = q.y * s, zs = q.z * s;
    double wx = q.w * xs, wy = q.w * ys, wz = q.w * zs;
    double xx = q.x * xs, xy = q.x * ys, xz = q.x * zs;
    double yy = q.y * ys, yz = q.y * zs, zz = q.z * zs;
    double *r01 = &row[0].y, *r02 = &row[0].z, *r10 = &row[1].x, *r11 = &row[1].y;
    double *r12 = &row[1].z, *r20 = &row[2].x, *r21 = &row[2].y, *r22 = &row[2].z;

    row[0].x = 1.0 - (yy + zz);
    *r01 = xy + wz;
    *r02 = xz - wy;
    row[0].w = 0.0;
    *r10 = xy - wz;
    *r11 = 1.0 - (xx + zz);
    *r12 = yz + wx;
    row[1].w = 0.0;
    *r20 = xz + wy;
    *r21 = yz - wx;
    *r22 = 1.0 - (xx + yy);
    row[2].w = 0.0;
    row[3].x = 0.0;
    row[3].y = 0.0;
    row[3].z = 0.0;
    row[3].w = 1.0;
}

#ifdef NONMATCHING
// 165/223 aligned, 0x37c vs 0x378: retail interleaves the row-pointer addiu/sw spills between the sin/cos calls.
NOMOVE
void VIMatrix44D::Transform(const VIVect3D &hpr, double s, const VIVect3D &t)
{
    const double *py = &hpr.y, *pz = &hpr.z;
    double *r01 = &row[0].y, *r02 = &row[0].z, *r10 = &row[1].x, *r11 = &row[1].y;
    double *r12 = &row[1].z, *r20 = &row[2].x, *r21 = &row[2].y, *r22 = &row[2].z;
    double sx = sin(hpr.x);
    double cx = cos(hpr.x);
    double sy = sin(*py);
    double cy = cos(*py);
    double sz = sin(*pz);
    double cz = cos(*pz);

    row[0].x = (cz * cx + sz * sy * sx) * s;
    *r01 = (sz * cy) * s;
    *r02 = (-cz * sx + sz * sy * cx) * s;
    row[0].w = 0.0;
    *r10 = (-sz * cx + cz * sy * sx) * s;
    *r11 = (cz * cy) * s;
    *r12 = (sz * sx + cz * sy * cx) * s;
    row[1].w = 0.0;
    *r20 = (cy * sx) * s;
    *r21 = -sy * s;
    *r22 = (cy * cx) * s;
    row[2].w = 0.0;
    row[3].x = t.x;
    row[3].y = t.y;
    row[3].z = t.z;
    row[3].w = 1.0;
}

#endif

NOMOVE
void VIMatrix44D::UnitRotate(const VIQuatD &q)
{
    double w2 = q.w + q.w;
    double wx = w2 * q.x, wy = w2 * q.y, wz = w2 * q.z;
    double *r01 = &row[0].y, *r02 = &row[0].z, *r10 = &row[1].x, *r11 = &row[1].y;
    double *r12 = &row[1].z, *r20 = &row[2].x, *r21 = &row[2].y, *r22 = &row[2].z;
    double x2 = q.x + q.x;
    double xx = x2 * q.x, xy = x2 * q.y, xz = x2 * q.z;
    double y2 = q.y + q.y;
    double yy = y2 * q.y, yz = y2 * q.z;
    double zz = (q.z + q.z) * q.z;

    row[0].x = 1.0 - (yy + zz);
    *r01 = xy + wz;
    *r02 = xz - wy;
    row[0].w = 0.0;
    *r10 = xy - wz;
    *r11 = 1.0 - (xx + zz);
    *r12 = yz + wx;
    row[1].w = 0.0;
    *r20 = xz + wy;
    *r21 = yz - wx;
    *r22 = 1.0 - (xx + yy);
    row[2].w = 0.0;
    row[3].x = 0.0;
    row[3].y = 0.0;
    row[3].z = 0.0;
    row[3].w = 1.0;
}
