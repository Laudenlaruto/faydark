// srs/VIMatrix44: the 4x4 matrix's FPU code (the VU0 code is srs/VIMatrix44_2 and a few methods here,
// all assembly in the original).
#include "vimath.h"

void VIMatrix44::Transpose()
{
    for (int i = 0; i < 4; i++)
        for (int j = i; j < 4; j++) {
            float t = row[i][j];
            row[i][j] = row[j][i];
            row[j][i] = t;
        }
}

VIMatrix44 &VIMatrix44::operator=(const VIMatrix44D &m)
{
    row[0] = m.row[0];
    row[1] = m.row[1];
    row[2] = m.row[2];
    row[3] = m.row[3];
    return *this;
}

VIMatrix44::~VIMatrix44()
{
}

void VIMatrix44::Translate(const VIVect3 &v)
{
    Identity();
    row[3].x = v.x;
    row[3].y = v.y;
    row[3].z = v.z;
}

void VIMatrix44::Scale(float s)
{
    Identity();
    row[0].x = s;
    row[1].y = s;
    row[2].z = s;
}

void VIMatrix44::Scale(const VIVect3 &s)
{
    Identity();
    row[0].x = s.x;
    row[1].y = s.y;
    row[2].z = s.z;
}

void VIMatrix44::RotateX(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    Identity();
    row[1].y = c;
    row[2].z = c;
    row[1].z = s;
    row[2].y = -s;
}

void VIMatrix44::RotateY(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    Identity();
    row[0].x = c;
    row[2].z = c;
    row[2].x = s;
    row[0].z = -s;
}

void VIMatrix44::RotateZ(float a)
{
    float s = sinf(a);
    float c = cosf(a);
    Identity();
    row[0].x = c;
    row[1].y = c;
    row[0].y = s;
    row[1].x = -s;
}

void VIMatrix44::ConvertTo(VIVect3 &hpr, VIVect3 &a, VIVect3 &b) const
{
    VIQuat q;
    ConvertTo(q, a, b);
    q.ConvertTo(hpr);
}

void VIMatrix44::ConvertTo(VIVect3 &hpr, float &f, VIVect3 &v) const
{
    VIQuat q;
    ConvertTo(q, f, v);
    q.ConvertTo(hpr);
}

void VIMatrix44::Transpose(const VIMatrix44 &m)
{
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            row[j][i] = m.row[i][j];
}

void VIMatrix44::SwapRows(int i, int j)
{
    VIVect4 t;
    t = row[i];
    row[i] = row[j];
    row[j] = t;
}

void VIMatrix44::Store(float *p) const
{
    const VIVect4 *r = row;
    for (int i = 0; i < 4; i++, r++) {
        *p++ = r->x;
        *p++ = r->y;
        *p++ = r->z;
        *p++ = r->w;
    }
}

int VIMatrix44::Debug()
{
    return 0;
}
