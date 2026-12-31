// VIVect4D: length in double precision.

extern "C" double sqrt(double x);

class VIVect4D {
public:
    VIVect4D(const VIVect4D &v) { x = v.x; y = v.y; z = v.z; w = v.w; }
    VIVect4D &operator-=(const VIVect4D &v) { x -= v.x; y -= v.y; z -= v.z; w -= v.w; return *this; }

    int Normalize();
    double NormalizeMagn();
    double Distance(const VIVect4D &v) const;
    double DistanceSquared(const VIVect4D &v) const;
    double Magnitude() const;

    double x, y, z, w;
};

int VIVect4D::Normalize()
{
    double magnitude = x * x + y * y + z * z + w * w;
    if (magnitude != 0.0) {
        double scale = 1.0 / sqrt(magnitude);
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return 1;
    }
    return 0;
}

double VIVect4D::Distance(const VIVect4D &v) const
{
    VIVect4D d(*this);
    d -= v;
    return sqrt(d.x * d.x + d.y * d.y + d.z * d.z + d.w * d.w);
}

double VIVect4D::DistanceSquared(const VIVect4D &v) const
{
    VIVect4D d(*this);
    d -= v;
    return d.x * d.x + d.y * d.y + d.z * d.z + d.w * d.w;
}

double VIVect4D::Magnitude() const
{
    return sqrt(x * x + y * y + z * z + w * w);
}

// Scales the vector to length 1, but not the zero vector. The length it had.
#ifndef FAYDARK_PC
__asm__(".set nomove");
#endif
double VIVect4D::NormalizeMagn()
{
    double length = x * x + y * y + z * z + w * w;
    if (length != 0.0) {
        length = sqrt(length);
        double scale = 1.0 / length;
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
    }
    return length;
}
