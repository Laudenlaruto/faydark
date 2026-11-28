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
