// srs/vimath: row vector times matrix.
#include "vimath.h"

VIVect3 operator*(const VIVect3 &v, const VIMatrix33 &m)
{
    return VIVect3(m.row[0].x * v.x + m.row[1].x * v.y + m.row[2].x * v.z,
                   m.row[0].y * v.x + m.row[1].y * v.y + m.row[2].y * v.z,
                   m.row[0].z * v.x + m.row[1].z * v.y + m.row[2].z * v.z);
}
