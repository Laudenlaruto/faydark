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
// Draft of the unit rotation (conj(q) * (v, 0) * q); not compared: it carries the same libcall delay-slot `nop` difference
// as Mul and Conjugate (the m2c draft has the same shape: two Mul calls on stack quaternions).
void VIQuatD::UnitRotate(const VIVect3D &v, VIVect3D &out) const
{
    VIQuatD inv;
    VIQuatD p;
    VIQuatD t;
    VIQuatD r;
    inv.x = -x;
    inv.y = -y;
    inv.z = -z;
    inv.w = w;
    p.x = v.x;
    p.y = v.y;
    p.z = v.z;
    p.w = 0.0;
    t.Mul(inv, p);
    r.Mul(t, *this);
    out.x = r.x;
    out.y = r.y;
    out.z = r.z;
}

// Mul 43/144 aligned: same operations and order as retail (dpmul/dpsub/dpadd chain), but retail keeps a `nop` in every
// libcall delay slot (0x240 bytes vs 0x1d0; -fno-delayed-branch does not change it).
// this = a * b (Hamilton product).
void VIQuatD::Mul(const VIQuatD &a, const VIQuatD &b)
{
    x = b.y * a.z - b.z * a.y + b.w * a.x + b.x * a.w;
    y = b.z * a.x - b.x * a.z + b.w * a.y + b.y * a.w;
    z = b.x * a.y - b.y * a.x + b.w * a.z + b.z * a.w;
    w = b.w * a.w - b.x * a.x - b.y * a.y - b.z * a.z;
}

// The Hamilton product this * q, the same arithmetic as Mul (soft-float calls keep a `nop` delay slot in retail).
VIQuatD VIQuatD::operator*(const VIQuatD &q) const
{
    VIQuatD r;
    r.x = q.y * z - q.z * y + q.w * x + q.x * w;
    r.y = q.z * x - q.x * z + q.w * y + q.y * w;
    r.z = q.x * y - q.y * x + q.w * z + q.z * w;
    r.w = q.w * w - q.x * x - q.y * y - q.z * z;
    return r;
}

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
