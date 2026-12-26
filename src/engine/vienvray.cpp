// Small accessors of srs/VIEnvRay. The classes are partial: only the members these functions touch.

class VIVect3;

class VIEnvRay {
public:
    int Collide(unsigned int a0, float a1, VIVect3 &a2);
    float GetHitTime() const;

    char pad0[0x2C];
    unsigned int f2C;
    char pad30[0x8];
    float f38;
};

float VIEnvRay::GetHitTime() const
{
    return f38;
}

int VIEnvRay::Collide(unsigned int a0, float a1, VIVect3 &a2)
{
    return (a0 & f2C) != 0;
}
