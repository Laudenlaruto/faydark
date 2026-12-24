// Point3 arithmetic used by the physics and world code.
#ifndef VEC_H
#define VEC_H

#include "item.h"

inline Point3 operator-(const Point3 &a, const Point3 &b) { return Point3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline Point3 operator+(const Point3 &a, const Point3 &b) { return Point3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Point3 operator*(const Point3 &a, float s) { return Point3(a.x * s, a.y * s, a.z * s); }
inline Point3 &operator*=(Point3 &a, float s) { a.x *= s; a.y *= s; a.z *= s; return a; }
inline Point3 &operator+=(Point3 &a, const Point3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline float dot(const Point3 &a, const Point3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Point3 &operator-=(Point3 &a, const Point3 &b) { a.x -= b.x; a.y -= b.y; a.z -= b.z; return a; }

#endif
