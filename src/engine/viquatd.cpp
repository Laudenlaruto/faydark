// srs/VIQuatD: double-precision quaternions (doubles are soft-float here: dpmul, dpsub, sin, cos...).
#include "vimath.h"

// The Euler angles (z, x, y order) of this rotation.
void VIQuatD::ConvertTo(VIVect3D &v) const
{
    VIMatrix44D m;
    m.Rotate(*this);
    m.ConvertToEulerZXY(v);
}

#ifdef NONMATCHING
// Drafts: the operations and their order are retail's (Conjugate 25/31 aligned, RotateX 23/27), but retail leaves a `nop`
// in the delay slot of every call (dpsub, sin, cos) where this compiler fills it with the argument load (`ld a1`,
// `move a0`): 2-3 instructions shorter. Same with -fno-delayed-branch, -fno-builtin and the 2.9-991111 compiler.

// The conjugate of q: the vector part negated.
void VIQuatD::Conjugate(const VIQuatD &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
}

// Normalize 52/78 aligned: same operations and order as retail, but retail's 13 soft-float calls keep a `nop` delay slot.
int VIQuatD::Normalize()
{
    double m = x * x + y * y + z * z + w * w;
    if (m != 0.0) {
        double s = 1.0 / sqrt(m);
        x = x * s;
        y = y * s;
        z = z * s;
        w = w * s;
        return 1;
    }
    return 0;
}

// InvertUnit 25/31 and Invert 26/32 aligned: the same delay-slot `nop` difference as Conjugate.
// The inverse of a unit quaternion: its conjugate.
void VIQuatD::InvertUnit(const VIQuatD &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
}

// The inverse of q: its conjugate, normalized.
int VIQuatD::Invert(const VIQuatD &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
    return Normalize();
}

// The rotation of `angle` radians around the x axis.
void VIQuatD::RotateX(double angle)
{
    double h = angle * 0.5;
    x = sin(h);
    y = 0.0;
    z = 0.0;
    w = cos(h);
}

// The rotation of `angle` radians around the y axis.
void VIQuatD::RotateY(double angle)
{
    double h = angle * 0.5;
    x = 0.0;
    y = sin(h);
    z = 0.0;
    w = cos(h);
}

// The rotation of `angle` radians around the z axis.
void VIQuatD::RotateZ(double angle)
{
    double h = angle * 0.5;
    x = 0.0;
    y = 0.0;
    z = sin(h);
    w = cos(h);
}
#endif
