// Snowblind engine math types (VIVect3, VIBBox...). Layouts and methods as retail uses them; inline methods are
// the ones retail shows inlined (an inline operator[] gives the unfolded `addiu v0,zero,4; addu` indexing).
#ifndef VIMATH_H
#define VIMATH_H

class VIMatrix44;
class VIVect3D;

extern "C" {
float sqrtf(float);
float sinf(float);
float cosf(float);
float atan2f(float, float);
}

class VIVect3 {
public:
    float x, y, z;

    VIVect3() {}
    VIVect3(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }
    VIVect3 &operator=(const VIVect3D &v);
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }

    VIVect3 operator+(const VIVect3 &v) const { return VIVect3(x + v.x, y + v.y, z + v.z); }
    VIVect3 operator-(const VIVect3 &v) const { return VIVect3(x - v.x, y - v.y, z - v.z); }
    VIVect3 operator*(float s) const { return VIVect3(x * s, y * s, z * s); }
    VIVect3 &operator+=(const VIVect3 &v) { x += v.x; y += v.y; z += v.z; return *this; }
    VIVect3 &operator-=(const VIVect3 &v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    VIVect3 &operator*=(const VIVect3 &v) { x *= v.x; y *= v.y; z *= v.z; return *this; }

    float Magnitude() const;
    int Normalize();
    float NormalizeMagn();
    float Distance(const VIVect3 &v) const;
    void HPR(float h, float p, float r);
    void HPR(float *h, float *p, float *r) const;

    // componentwise minimum / maximum with v
    void Min(const VIVect3 &v) { x = v.x < x ? v.x : x; y = v.y < y ? v.y : y; z = v.z < z ? v.z : z; }
    void Max(const VIVect3 &v) { x = x > v.x ? x : v.x; y = y > v.y ? y : v.y; z = z > v.z ? z : v.z; }
};

// Double-precision vector.
class VIVect3D {
public:
    double x, y, z;
};

// A plane: n.p + d = 0.
class VIPlane {
public:
    VIVect3 n;      // 0x00
    float d;        // 0x0C
};

class VISphere {
public:
    VIVect3 c;      // 0x00
    float r;        // 0x0C
};

// An axis-aligned box: min corner, max corner.
class VIBBox {
public:
    VIVect3 min;    // 0x00
    VIVect3 max;    // 0x0C

    void Scale(float s);
    void Scale(const VIVect3 &s);
    void Union(const VIBBox &b);
    void Union(const VIBBox &a, const VIBBox &b);
    int Intersect(const VIBBox &a, const VIBBox &b);
    int Contains(const VIVect3 &p) const;
    int Intersects(const VIBBox &b) const;
    int Intersects(const VIVect3 &p, const VIVect3 &q) const;
    int Intersects(const VISphere &s) const;
    int CullIntersect(const VISphere &s) const;
    int Store(VIVect3 *corners) const;
    int StoreOutward(VIPlane *planes) const;
    int StoreInward(VIPlane *planes) const;
    void Transform(const VIMatrix44 &m, VIVect3 *corners) const;
    void Transform(const VIMatrix44 &m, VIBBox &out) const;
    VIVect3 Size() const;
    VIVect3 Center() const;
    float DistanceSquared(const VIVect3 &p) const;
    int Init(int n, VIVect3 *points);
    void Bound(int first, const VIVect3 &p);
};

#endif
