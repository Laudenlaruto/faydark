// VIHSprite: the animations that play. The classes are partial.
#include "vicontainers.h"

class VIScene;

struct VIHSpritePlayNode {
    int frozen;                 // 0x00
    int unknown4[10];
};

struct VIHSpritePlay {
    int animation;              // 0x00
    int state;                  // 0x04
    int unknown8;
    int fC;
    int unknown10[7];
    int f2C;
    int f30;
    float f34;
    float f38;
    int f3C;
    long f40;
    float f48;
    float f4C;
    int nodeCount;              // 0x50
    int firstNode;              // 0x54
    int unknown58[2];
};

class VIHSpriteAnim {
public:
    int unknown0[4];
    int frames;                 // 0x10
};

class VIScene {
public:
    int ReleaseAnimation(int animation);
    VIHSpriteAnim *Animation(int animation);
};

class VIHSprite {
public:
    int ErasePlay(int index, VIScene &scene);
    int FreezePlayback(int index, VIScene &scene);
    int SyncTiming(int index, int with, VIScene &scene);
    int ProcessPlayList(int index, VIScene &scene);

    char pad0[120];
    VIPool<VIHSpritePlay> plays;        // 0x78
    VIPool<VIHSpritePlayNode> nodes;    // 0x90
};

int VIHSprite::ErasePlay(int index, VIScene &scene)
{
    int count = plays[index].nodeCount;
    int node = plays[index].firstNode;
    while (count) {
        int next = nodes.Next(node);
        if (nodes.Erase(node) < 0)
            return -1;
        node = next;
        count--;
    }
    if (scene.ReleaseAnimation(plays[index].animation) < 0)
        return -1;
    return plays.Erase(index) < 0 ? -1 : 0;
}

int VIHSprite::FreezePlayback(int index, VIScene &scene)
{
    int count = plays[index].nodeCount;
    int node = plays[index].firstNode;
    for (; count > 0; count--) {
        nodes[node].frozen = 1;
        node = nodes.Next(node);
    }
    if (ProcessPlayList(-1, scene) < 0)
        return -1;
    plays[index].state = 3;
    plays[index].fC = 0;
    return 0;
}

int VIHSprite::SyncTiming(int index, int with, VIScene &scene)
{
    VIHSpritePlay &play = plays[index];
    VIHSpritePlay &other = plays[with];
    VIHSpriteAnim *animation = scene.Animation(play.animation);
    VIHSpriteAnim *otherAnimation = scene.Animation(plays[with].animation);
    if (animation->frames != otherAnimation->frames)
        return -1;
    play.f34 = other.f34;
    play.f2C = other.f2C;
    play.f38 = other.f38;
    play.f30 = other.f30;
    play.f40 = other.f40;
    play.f48 = other.f48;
    return 0;
}
