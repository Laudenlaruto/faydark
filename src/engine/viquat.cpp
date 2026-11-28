// srs/VIQuat: quaternions.
#include "vimath.h"

// The conjugate of q: the vector part negated.
void VIQuat::Conjugate(const VIQuat &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
}

// The inverse of a unit quaternion is its conjugate.
void VIQuat::InvertUnit(const VIQuat &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
}

// The inverse of q: its conjugate, normalized.
VIQuat &VIQuat::Invert(const VIQuat &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
    return Normalize();
}
