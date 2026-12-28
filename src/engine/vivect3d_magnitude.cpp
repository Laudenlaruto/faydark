// VIVect3D: its length.

extern "C" double sqrt(double x);

class VIVect3D {
public:
    double Magnitude() const;

    double x, y, z;
};

double VIVect3D::Magnitude() const
{
    return sqrt(x * x + y * y + z * z);
}
