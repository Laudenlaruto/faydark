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
