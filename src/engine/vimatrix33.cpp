// srs/VIMatrix33: the 3x3 matrix (2-D transform, the translation is row 2).
#include "vimath.h"

int VIMatrix33::Debug()
{
    return 0;
}

VIMatrix33::~VIMatrix33()
{
}

static inline void ZeroRow(VIVect3 &d)
{
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = 0.0f;
}

void VIMatrix33::Zero()
{
    ZeroRow(row[0]);
    ZeroRow(row[1]);
    ZeroRow(row[2]);
}

void VIMatrix33::Identity()
{
    Zero();
    row[0].x = 1.0f;
    row[1].y = 1.0f;
    row[2].z = 1.0f;
}

static inline void MulRow(VIVect3 &d, const VIVect3 &s, float f)
{
    d.x = s.x * f;
    d.y = s.y * f;
    d.z = s.z * f;
}

void VIMatrix33::Mul(const VIMatrix33 &a, float f)
{
    MulRow(row[0], a.row[0], f);
    MulRow(row[1], a.row[1], f);
    MulRow(row[2], a.row[2], f);
}

static inline void AddRow(VIVect3 &d, const VIVect3 &s, float f)
{
    d.x = s.x + f;
    d.y = s.y + f;
    d.z = s.z + f;
}

static inline void AddRow(VIVect3 &d, const VIVect3 &a, const VIVect3 &b)
{
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
}

void VIMatrix33::Add(const VIMatrix33 &a, float f)
{
    AddRow(row[0], a.row[0], f);
    AddRow(row[1], a.row[1], f);
    AddRow(row[2], a.row[2], f);
}

void VIMatrix33::Add(const VIMatrix33 &a, const VIMatrix33 &b)
{
    AddRow(row[0], a.row[0], b.row[0]);
    AddRow(row[1], a.row[1], b.row[1]);
    AddRow(row[2], a.row[2], b.row[2]);
}

#ifdef NONMATCHING
// 66/113 identical, same size (0x1c4): retail hoists b+12/b+24 then d+12/d+24 up front and reads a's coefficients at constant
// offsets from a1; ours differs only in register allocation and pointer set-up.
// d = a * b, one row: a is the row of the left matrix, b the right one.
static inline void MulRowMat(VIVect3 &d, const VIVect3 &a, const VIMatrix33 &b)
{
    float c = a.x;
    d.x = b.row[0].x * c;
    d.y = b.row[0].y * c;
    d.z = b.row[0].z * c;
    c = a.y;
    d.x += b.row[1].x * c;
    d.y += b.row[1].y * c;
    d.z += b.row[1].z * c;
    c = a.z;
    d.x += b.row[2].x * c;
    d.y += b.row[2].y * c;
    d.z += b.row[2].z * c;
}

void VIMatrix33::Mul(const VIMatrix33 &a, const VIMatrix33 &b)
{
    MulRowMat(row[0], a.row[0], b);
    MulRowMat(row[1], a.row[1], b);
    MulRowMat(row[2], a.row[2], b);
}
#endif

VIMatrix33::VIMatrix33()
{
    Zero();
}

VIMatrix33::VIMatrix33(const VIMatrix33 &m)
{
    row[0] = m.row[0];
    row[1] = m.row[1];
    row[2] = m.row[2];
}

VIMatrix33 &VIMatrix33::operator=(const VIMatrix33 &m)
{
    row[0] = m.row[0];
    row[1] = m.row[1];
    row[2] = m.row[2];
    return *this;
}

#ifdef NONMATCHING
// 19/23 aligned: retail also reserves 16 bytes of stack (a dead VIVect3 temp) and stores b.x before b.y in its own order.
void VIMatrix33::SwapRows(int i, int j)
{
    VIVect3 &a = row[i];
    VIVect3 &b = row[j];
    float x = a.x;
    float y = a.y;
    float z = a.z;
    a.x = b.x;
    a.y = b.y;
    a.z = b.z;
    b.z = z;
    b.x = x;
    b.y = y;
}
#endif

void VIMatrix33::Store(float *p) const
{
    for (int i = 0; i < 3; i++) {
        *p++ = row[i].x;
        *p++ = row[i].y;
        *p++ = row[i].z;
    }
}

#ifdef NONMATCHING
// Both ~8/36 aligned: retail loads row pointers up front, keeps a dead 16-byte frame and stores straight into the result;
// the order of its multiplies differs from this expression order (not found with inline VIVect3 operators either).
VIVect3 operator*(const VIVect3 &v, const VIMatrix33 &m)
{
    return VIVect3(v.x * m.row[0].x + v.y * m.row[1].x + v.z * m.row[2].x,
                   v.x * m.row[0].y + v.y * m.row[1].y + v.z * m.row[2].y,
                   v.x * m.row[0].z + v.y * m.row[1].z + v.z * m.row[2].z);
}

VIVect3 operator*(const VIVect2 &v, const VIMatrix33 &m)
{
    return VIVect3(v.x * m.row[0].x + v.y * m.row[1].x + m.row[2].x,
                   v.x * m.row[0].y + v.y * m.row[1].y + m.row[2].y,
                   v.x * m.row[0].z + v.y * m.row[1].z + m.row[2].z);
}
#endif

#ifdef NONMATCHING
// 17/22 aligned: retail keeps addressing row 2 off `this` (36(a0)) after zeroing it through a pointer, and sets up its row
// pointers in the other order; ours reuses the row-2 pointer.
void VIMatrix33::Translate(const VIVect2 &v)
{
    ZeroRow(row[0]);
    ZeroRow(row[1]);
    ZeroRow(row[2]);
    row[0].x = 1.0f;
    row[1].y = 1.0f;
    row[2].z = 1.0f;
    row[2].x = v.x;
    row[2].y = v.y;
}

// 16/21 aligned: the same Identity-inlined prologue as Translate, retail has a different pointer set-up and store order.
void VIMatrix33::Scale(float s)
{
    ZeroRow(row[0]);
    ZeroRow(row[1]);
    ZeroRow(row[2]);
    row[0].x = 1.0f;
    row[1].y = 1.0f;
    row[2].z = 1.0f;
    row[0].x = s;
    row[1].y = s;
}
#endif
