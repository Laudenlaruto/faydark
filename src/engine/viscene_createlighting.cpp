// srs/VIScene: adding an empty static lighting.
#include "vidictionary.h"

class VIStaticLighting : public VIResource {
public:
    VIArray<int> buffers;           // 0x08
};

class VIScene {
public:
    int CreateStaticLighting(int reference);

    char pad0[0x42C];
    VIPool<VIStaticLighting *> lightings; // 0x42C
};

int VIScene::CreateStaticLighting(int reference)
{
    VIStaticLighting *s = new (operator new(sizeof(VIStaticLighting))) VIStaticLighting;
    int index = lightings.Add(s);
    if (index < 0)
        return -1;
    if (reference)
        s->users++;
    return index;
}
