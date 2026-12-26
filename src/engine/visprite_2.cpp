// Small accessors of srs/VISprite_2. The classes are partial: only the members these functions touch.

class VISprite {
public:
    int GetType();
    char *GetBBox();
    char *GetBSphere();
    float GetOffDist();

    char pad0[0x8 - 0x0];
    char f8;
    char pad9[0x20 - 0x9];
    char f20;
    char pad21[0x30 - 0x21];
    float f30;
    int f34;
};

int VISprite::GetType()
{
    return f34;
}

char *VISprite::GetBBox()
{
    return &f8;
}

char *VISprite::GetBSphere()
{
    return &f20;
}

float VISprite::GetOffDist()
{
    return f30;
}

#include "vielements.h"
#include "vimap.h"


template int VIMultiMap<float, VIEmitterEntry>::End() const;

#include "vielements.h"
#include "vimap.h"

template int VIArray<int>::Init(int);


template int VIArray<int>::DestroyPool();
