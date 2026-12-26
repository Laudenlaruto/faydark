// srs/vimath: row vector times matrix.
#include "vimath.h"

#ifdef NONMATCHING
// Right logic, not matched (0x80 vs 0x90): retail keeps a pointer to each row (addiu a2,12 / a2,24) and a 16-byte frame.
VIVect3 operator*(const VIVect3 &v, const VIMatrix33 &m)
{
    return VIVect3(m.row[0].x * v.x + m.row[1].x * v.y + m.row[2].x * v.z,
                   m.row[0].y * v.x + m.row[1].y * v.y + m.row[2].y * v.z,
                   m.row[0].z * v.x + m.row[1].z * v.y + m.row[2].z * v.z);
}
#endif
