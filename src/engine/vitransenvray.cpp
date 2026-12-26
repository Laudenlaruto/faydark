// srs/VITransEnvRay.

class VIVect3;

class VITransEnvRay {
public:
    int Collide(unsigned int mask, float t, VIVect3 &out);
    char unknown0[0x34];
    int f34;
};

int VITransEnvRay::Collide(unsigned int mask, float t, VIVect3 &out)
{
    return f34 == 0;
}
