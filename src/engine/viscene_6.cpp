// srs/VIScene.

#include "vicontainers.h"

struct VIShared {
    int unknown0;
    int refCount;
};

struct VIShareEntry {
    VIShared *object;
    int unknown4;
    int unknown8;
};

class VIScene {
public:
    int ShareSprite(int index);
    int ShareAnimation(int index);
    int ShareRefMap(int index);
    int ShareStaticLighting(int index);
    char pad0[0x3E8 - 0x0];
    VIArray<VIShareEntry> spriteEntries;
    char pad3F0[0x400 - 0x3F0];
    VIArray<VIShareEntry> animationEntries;
    char pad408[0x418 - 0x408];
    VIArray<VIShareEntry> refMapEntries;
    char pad420[0x430 - 0x420];
    VIArray<VIShareEntry> staticLightingEntries;
};

int VIScene::ShareSprite(int index)
{
    spriteEntries[index].object->refCount++;
    return 0;
}

int VIScene::ShareAnimation(int index)
{
    animationEntries[index].object->refCount++;
    return 0;
}

int VIScene::ShareRefMap(int index)
{
    refMapEntries[index].object->refCount++;
    return 0;
}

int VIScene::ShareStaticLighting(int index)
{
    staticLightingEntries[index].object->refCount++;
    return 0;
}
