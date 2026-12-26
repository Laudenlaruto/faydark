// VIZone and VIWorld collision entry points.

class VIVect3 {
public:
    float x;
    float y;
    float z;
};

class VIEnvRay {
public:
    VIVect3 mStart;
    VIVect3 mEnd;
};

class VIZone {
public:
    int Collide(VIEnvRay &ray, VIVect3 &hit, VIVect3 &normal);
    int Collide(int flags, VIEnvRay &ray, VIVect3 &hit, VIVect3 &normal);

    char pad0[0x44];
    int f44;
};

class VIWorld {
public:
    int Collide(VIEnvRay &ray);
    int Collide(int flags, VIEnvRay &ray, VIVect3 &start, VIVect3 &end);

    char pad0[0x34];
    int f34;
};

int VIZone::Collide(VIEnvRay &ray, VIVect3 &hit, VIVect3 &normal)
{
    int result = 0;
    if (f44) {
        if (Collide(0, ray, hit, normal))
            result = 1;
    } else {
        result = Collide(0x40000000, ray, hit, normal) != 0;
    }
    return result;
}

int VIWorld::Collide(VIEnvRay &ray)
{
    int result = 0;
    if (f34) {
        if (Collide(0, ray, ray.mStart, ray.mEnd))
            result = 1;
    } else {
        result = Collide(0x40000000, ray, ray.mStart, ray.mEnd) != 0;
    }
    return result;
}
