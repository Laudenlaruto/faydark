// Small accessors of srs/VINameSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIPickSegment;
class VIRaster;
class VIScene;
class VISceneFilter;

extern "C" char *strncpy(char *, const char *, unsigned int);

#include "viparticle.h"

class VINameSprite {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Pick(VIPickSegment & a0, VISceneFilter & a1, VIScene & a2, VIRaster & a3);
    int SetName(const char *a0);
    int SetColor(const VIColor32F &a0);

    char pad0[0x44 - 0x0];
    char f44;
    char pad45[0x64 - 0x45];
    VIColor32F f64;
};

int VINameSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VINameSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VINameSprite::Pick(VIPickSegment & a0, VISceneFilter & a1, VIScene & a2, VIRaster & a3)
{
    return 0;
}

int VINameSprite::SetName(const char *a0)
{
    strncpy(&f44, a0, 0x1F);
    ((char *)this)[0x63] = 0;
    return 0;
}

int VINameSprite::SetColor(const VIColor32F &a0)
{
    f64 = a0;
    return 0;
}
