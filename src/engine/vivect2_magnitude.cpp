// VIVect2 length.
extern "C" float sqrtf(float x);

class VIVect2 {
public:
    float x, y;
    float Magnitude() const;
};

float VIVect2::Magnitude() const
{
    return sqrtf(x * x + y * y);
}
