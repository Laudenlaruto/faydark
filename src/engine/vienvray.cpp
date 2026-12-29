// Small accessors of srs/VIEnvRay. The classes are partial: only the members these functions touch.

class VIVect3;

class VIEnvRay {
public:
    virtual int Collide(unsigned int a0, float a1, VIVect3 &a2);
    float GetHitTime() const;

    char pad0[0x2C];
    unsigned int f2C;
    int f30;
    int f34;
    float f38;
};

class VITransEnvRay : public VIEnvRay {
public:
    virtual int Collide(unsigned int mask, float t, VIVect3 &out);
};

float VIEnvRay::GetHitTime() const
{
    return f38;
}

int VIEnvRay::Collide(unsigned int a0, float a1, VIVect3 &a2)
{
    return (a0 & f2C) != 0;
}

int VITransEnvRay::Collide(unsigned int mask, float t, VIVect3 &out)
{
    return f34 == 0;
}
