// srs/VIHSprite: node bind pose and blend state. Only the members these functions touch.
#include "vimath.h"
#include "vicontainers.h"
#include "vielements.h"

class VIScene {
public:
    long GetTime();
};

struct VIHSpritePlaybackSlot {
    char unknown0[0x10];
    long blendStart;                // 0x10
    long blendTime;                 // 0x18
    char unknown20[0x68 - 0x20];
};

class VIHSprite {
public:
    int GetNodeBindPose(int i, VIQuat &rotation, float &scale, VIVect3 &position);
    int IsBlendComplete(int i, VIScene &scene);

    char pad0[0x40];
    VIVector<VIHSpriteNode> nodes;  // 0x40
    char pad4C[0x80 - 0x4C];
    VIHSpritePlaybackSlot *playbacks; // 0x80
};

struct VIHSpriteBindPose {
    VIQuat rotation;
    float scale;
    VIVect3 position;
};

int VIHSprite::GetNodeBindPose(int i, VIQuat &rotation, float &scale, VIVect3 &position)
{
    rotation = ((VIHSpriteBindPose *)nodes[i].unknown7C)->rotation;
    scale = ((VIHSpriteBindPose *)nodes[i].unknown7C)->scale;
    position = ((VIHSpriteBindPose *)nodes[i].unknown7C)->position;
    return 0;
}

int VIHSprite::IsBlendComplete(int i, VIScene &scene)
{
    long now = scene.GetTime();
    return playbacks[i].blendTime < now - playbacks[i].blendStart;
}
