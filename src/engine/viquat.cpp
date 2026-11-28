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
int VIQuat::Invert(const VIQuat &q)
{
    x = -q.x;
    y = -q.y;
    z = -q.z;
    w = q.w;
    return Normalize();
}

// Scales the quaternion to length 1; 0 (and no change) when its length is 0.
int VIQuat::Normalize()
{
    float len2 = x * x + y * y + z * z + w * w;
    if (len2 != 0.0f) {
        float r = 1.0f / sqrtf(len2);
        x *= r;
        y *= r;
        z *= r;
        w *= r;
        return 1;
    }
    return 0;
}

// The quaternion of the three half angles of `hpr`, combined as sines and cosines.
void VIQuat::ConvertFrom(const VIVect3 &hpr)
{
    float sa = sinf(hpr[0] * 0.5f);
    float ca = cosf(hpr[0] * 0.5f);
    float sb = sinf(hpr[1] * 0.5f);
    float cb = cosf(hpr[1] * 0.5f);
    float sc = sinf(hpr[2] * 0.5f);
    float cc = cosf(hpr[2] * 0.5f);
    x = sa * cb * sc + ca * sb * cc;
    y = -ca * sb * sc + sa * cb * cc;
    z = -sa * sb * cc + ca * cb * sc;
    w = ca * cb * cc + sa * sb * sc;
}

#ifdef NONMATCHING
// Draft, 32/119 identical, 0x1dc vs 0x1ec: the structure is retail's (both signs, the nearly-parallel fallback, the same calls) but
// retail builds the 1e-4 limit with `lui/ori/mtc1` (0x38D1B717) inside each branch, while ours loads it from the literal pool
// (`lwc1 ..(gp)`) once; the rest follows from that.
// Spherical interpolation from a (t = 0) to b (t = 1), taking the short way round (a negative dot product flips b); nearly equal
// quaternions are interpolated linearly.
void VIQuat::Slerp(const VIQuat &a, const VIQuat &b, float t)
{
    float cosom = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    float k0;
    float k1;
    if (cosom > 0.0f) {
        if (1.0f - cosom > 0.0001f) {
            float omega = acosf(cosom);
            float s = 1.0f / sinf(omega);
            k0 = sinf((1.0f - t) * omega) * s;
            k1 = sinf(t * omega) * s;
        } else {
            k0 = 1.0f - t;
            k1 = t;
        }
    } else {
        cosom = -cosom;
        if (1.0f - cosom > 0.0001f) {
            float omega = acosf(cosom);
            float s = 1.0f / sinf(omega);
            k0 = sinf((1.0f - t) * omega) * s;
            k1 = -(sinf(t * omega) * s);
        } else {
            k0 = 1.0f - t;
            k1 = -t;
        }
    }
    x = a.x * k0 + b.x * k1;
    y = a.y * k0 + b.y * k1;
    z = a.z * k0 + b.z * k1;
    w = a.w * k0 + b.w * k1;
}
#endif

// The product a * b.
void VIQuat::Mul(const VIQuat &a, const VIQuat &b)
{
    x = b.y * a.z - b.z * a.y + b.w * a.x + b.x * a.w;
    y = b.z * a.x - b.x * a.z + b.w * a.y + b.y * a.w;
    z = b.x * a.y - b.y * a.x + b.w * a.z + b.z * a.w;
    w = b.w * a.w - b.x * a.x - b.y * a.y - b.z * a.z;
}

#ifdef NONMATCHING
// Draft, 34/52 aligned, 0xd0 vs 0xa8: retail computes the sixteen products first (f0..f16 all live, no zero stores) and writes
// x, y, w, z straight into the return slot; the default constructor's zeroing of `r` and a sequential schedule make ours longer.
// The product of this and o.
VIQuat VIQuat::operator*(const VIQuat &o) const
{
    VIQuat r;
    r.x = o.y * z - o.z * y + o.w * x + o.x * w;
    r.y = o.z * x - o.x * z + o.w * y + o.y * w;
    r.z = o.x * y - o.y * x + o.w * z + o.z * w;
    r.w = o.w * w - o.x * x - o.y * y - o.z * z;
    return r;
}
#endif

// The rotation of `angle` radians around the x axis.
void VIQuat::RotateX(float angle)
{
    float h = angle * 0.5f;
    x = sinf(h);
    y = 0.0f;
    z = 0.0f;
    w = cosf(h);
}

// The rotation of `angle` radians around the y axis.
void VIQuat::RotateY(float angle)
{
    float h = angle * 0.5f;
    x = 0.0f;
    y = sinf(h);
    z = 0.0f;
    w = cosf(h);
}

// The rotation of `angle` radians around the z axis.
void VIQuat::RotateZ(float angle)
{
    float h = angle * 0.5f;
    x = 0.0f;
    y = 0.0f;
    z = sinf(h);
    w = cosf(h);
}
