// VIHSprite: the animations that play, its nodes and its middle. The classes are partial.
#include "vicontainers.h"
#include "vimath.h"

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
    int unknown10[2];
    long blendTime;             // 0x18
    int unknown20[2];
    float f28;
    int f2C;                    // the frame
    int f30;                    // the next frame
    float f34;                  // how far it is to the next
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

enum VIPlaybackType { VIPLAYBACK_0, VIPLAYBACK_ONCE };

class VIScene {
public:
    long GetTime();
    int ReleaseAnimation(int animation);
    VIHSpriteAnim *Animation(int animation);
};

struct VIHSpriteNode {
    int parent;                 // 0x00
    int child;                  // 0x04
    int next;                   // 0x08
    char padC[256 - 12];
};

struct VIHSpriteFrame {
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

class VIHSprite {
public:
    int SetPlayFrame(int index, float frame, VIScene &scene);
    int AddPlay(int animation, VIPlaybackType type, float speed, VIScene &scene);
    int AddInterpolatedPlayWithSync(int animation, int with, int time, VIScene &scene);
    int SetCenterTransform(VIVect3 &newCenter, const VIVect3 &rotation, float scale, const VIVect3 &position, VIScene &scene);
    int StopCenterTransformBlend(VIScene &scene);
    int InterpTransAboutCenter(VIScene &scene, VIVect3 &atCenter, VIHSpriteFrame &frame);
    int Add(int parent);
    int ErasePlay(int index, VIScene &scene);
    int FreezePlayback(int index, VIScene &scene);
    int SyncTiming(int index, int with, VIScene &scene);
    int ProcessPlayList(int index, VIScene &scene);

    char pad0[64];
    VIVector<VIHSpriteNode> tree;       // 0x40
    VIVector<VIMatrix44> matrices;      // 0x4C
    char pad58[120 - 88];
    VIPool<VIHSpritePlay> plays;        // 0x78
    VIPool<VIHSpritePlayNode> nodes;    // 0x90
    char padA8[224 - 168];
    VIVect3 center;                     // 0x0E0
    char padEC[268 - 236];
    VIHSpriteFrame transform;           // 0x10C
    int blending;                       // 0x12C: how long
    long blendStart;                    // 0x130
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

int VIHSprite::AddInterpolatedPlayWithSync(int animation, int with, int time, VIScene &scene)
{
    int index = AddPlay(animation, (VIPlaybackType)plays[with].state, plays[with].f28, scene);
    if (index < 0)
        return -1;
    plays[index].fC = 1;
    plays[index].blendTime = time;
    return SyncTiming(index, with, scene) < 0 ? -1 : index;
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

int VIHSprite::SetPlayFrame(int index, float frame, VIScene &scene)
{
    VIHSpriteAnim *animation = scene.Animation(plays[index].animation);
    VIHSpritePlay &play = plays[index];
    int whole = (int)frame;
    play.f2C = whole;
    play.f34 = (frame - whole) * play.f4C;
    if (play.state == VIPLAYBACK_ONCE) {
        if (play.f2C > animation->frames - 1)
            play.f2C = animation->frames - 1;
        play.f30 = play.f2C + 1;
        if (play.f30 > animation->frames - 1) {
            play.f30 = play.f2C;
            play.f34 = 0.0f;
        }
    } else {
        play.f2C = whole % animation->frames;
        play.f30 = play.f2C + 1;
        if (play.f30 > animation->frames - 1)
            play.f30 = 0;
    }
    play.f38 = play.f34 * play.f48;
    play.f40 = scene.GetTime();
    return 0;
}

// Not while it is on its way.
int VIHSprite::SetCenterTransform(VIVect3 &newCenter, const VIVect3 &rotation, float scale, const VIVect3 &position, VIScene &scene)
{
    if (!blending || scene.GetTime() - blendStart > blending) {
        center = newCenter;
        transform.rotation.ConvertFrom(rotation);
        transform.scale = scale;
        transform.position = position;
    }
    return 0;
}

int VIHSprite::StopCenterTransformBlend(VIScene &scene)
{
    VIHSpriteFrame frame;
    VIVect3 at;
    if (InterpTransAboutCenter(scene, at, frame) < 0)
        return -1;
    center = at;
    transform = frame;
    blending = 0;
    return 0;
}

int VIHSprite::Add(int parent)
{
    VIVector<VIHSpriteNode> &nodes = tree;
    if (nodes.size == 0)
        return -1;
    int index = nodes.Add();
    if (index < 0)
        return -1;
    if (matrices.Add() < 0)
        return -1;
    nodes[index].parent = parent;
    if (nodes[parent].child == -1) {
        nodes[parent].child = index;
    } else {
        int next = nodes[parent].child;
        int last;
        do {
            last = next;
            next = nodes[last].next;
        } while (next != -1);
        nodes[last].next = index;
    }
    return index;
}
