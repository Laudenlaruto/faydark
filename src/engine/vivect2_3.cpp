// srs/VIVect2.

class VIVect2 {
public:
    float x, y;
    VIVect2() {}
    VIVect2(float ax, float ay) { x = ax; y = ay; }
    VIVect2 operator-(const VIVect2 &v) const { return VIVect2(x - v.x, y - v.y); }
    float DistanceSquared(const VIVect2 &v) const;
};

float VIVect2::DistanceSquared(const VIVect2 &v) const
{
    VIVect2 d = *this - v;
    return d.x * d.x + d.y * d.y;
}
