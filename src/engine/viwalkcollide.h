// What walking asks of the scene: the classes are partial.
#ifndef VIWALKCOLLIDE_H
#define VIWALKCOLLIDE_H

#include "vimath.h"

class VICollRay {
public:
    VICollRay();
    int Init(const VIVect3 &from, const VIVect3 &to);
    int Skitter(VIVect3 &up);
    float GetHitTime();
    float GetHitDistance();
    VIVect3 &GetHitNormal();
    VIVect3 GetHitPoint();

    VIVect3 start;
    VIVect3 end;
    int unknown18[18];
};

class VICollSphere : public VICollRay {
public:
    VICollSphere();
    int Init(VIVect3 &from, VIVect3 &to, float radius);
};

class VIEnvRay {
public:
    VIEnvRay();
    int Init(const VIVect3 &from, const VIVect3 &to, unsigned int what);
    float GetHitTime() const;
    VIVect3 GetHitPoint() const;

    int unknown0[15];
    virtual int Collide(unsigned int what, float time, VIVect3 &normal);
};

class VITransEnvRay : public VIEnvRay {
public:
    virtual int Collide(unsigned int what, float time, VIVect3 &normal);
};

class VISceneFilter {
public:
    VISceneFilter();
    int Init(int mask);

    int unknown0[4];
    virtual int Accept(int what);
};

#ifndef VIATMOSPHERE_H
class VIScene {
public:
    int Collide(VIEnvRay &ray);
    int Collide(VICollSphere &sphere, VISceneFilter &filter);
    int GetEnvFlags(const VIVect3 &place);
};
#endif

#endif
