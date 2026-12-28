// srs/VISphere: whether a point lies inside.

class VIVect3 {
public:
    float x, y, z;

    VIVect3() { x = 0.0f; y = 0.0f; z = 0.0f; }
    VIVect3 &operator=(const VIVect3 &v) { x = v.x; y = v.y; z = v.z; return *this; }
    VIVect3 &operator-=(const VIVect3 &v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
};

class VISphere {
public:
    int PointInSolid(const VIVect3 &p) const;

    VIVect3 c;      // 0x00
    float r;        // 0x0C
};

int VISphere::PointInSolid(const VIVect3 &p) const
{
    VIVect3 d;
    d = p;
    d -= c;
    int inside = 0;
    if (d.x * d.x + d.y * d.y + d.z * d.z <= r * r)
        inside = 1;
    return inside;
}
