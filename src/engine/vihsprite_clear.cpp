// VIHSprite: letting go of everything, and its playbacks. The classes are partial.
#include "vicontainers.h"

class VIScene {
public:
    unsigned long GetTime();
};

struct VIHSpriteNode { int unknown; };
struct VIMatrix44 { int unknown; };
struct VIHSpriteTrigger { int unknown; };
struct VIHSpriteAttachment { int unknown; };
struct VIHSpritePlay {
    int anim;                   // 0x00
    int state;                  // 0x04
    int f08;                    // 0x08
    int f0C;                    // 0x0C
    int unknown10[5];
    float rate;                 // 0x24
    float speed;                // 0x28
    int unknown2C[7];
    float duration;             // 0x48
    float step;                 // 0x4C
    int unknown50[4];
};
struct VIHSpritePlayNode { int unknown; };

class VIHSprite {
public:
    int Clear();
    int PrecalcPlayback(int playback);
    int StopAllPlayback(VIScene &scene);
    int Process(int camera, VIScene &scene);
    int ProcessPlayTiming(int playback, VIScene &scene);
    int ProcessPlayList(int camera, VIScene &scene);
    int ProcessHierarchy();
    int SetBindPose();

    char pad0[64];
    VIVector<VIHSpriteNode> nodes;          // 0x040
    VIVector<VIMatrix44> transforms;        // 0x04C
    VIArray<VIHSpriteTrigger> triggers;     // 0x058
    VIPool<VIHSpriteAttachment> attachments;    // 0x060
    VIPool<VIHSpritePlay> plays;            // 0x078
    VIPool<VIHSpritePlayNode> playNodes;    // 0x090
    char padA8[200 - 168];
    unsigned long time;                     // 0x0C8
    float scale;                            // 0x0D0
    char padD4[384 - 212];
    int f180;                               // 0x180
    int f184;                               // 0x184
};

int VIHSprite::Clear()
{
    if (nodes.Clear() < 0)
        return -1;
    if (transforms.Clear() < 0)
        return -1;
    if (triggers.Clear() < 0)
        return -1;
    if (attachments.Clear() < 0)
        return -1;
    if (plays.Clear() < 0)
        return -1;
    if (playNodes.Clear() < 0)
        return -1;
    scale = 1.0f;
    f180 = -1;
    f184 = -1;
    return 0;
}

#ifdef NONMATCHING
// Retail has the multiplication twice, before the constants join.
int VIHSprite::PrecalcPlayback(int playback)
{
    VIHSpritePlay &play = plays[playback];
    if (play.speed == 0.0f) {
        play.duration = 0.0f;
        play.step = 0.0f;
    } else {
        play.duration = play.rate * (play.speed > 0.0f ? play.speed : -play.speed) * 0.001f;
        play.step = 1.0f / play.duration;
    }
    return 0;
}
#endif

int VIHSprite::StopAllPlayback(VIScene &scene)
{
    for (int i = plays.Begin(); i != plays.End();) {
        int next = plays.Next(i);
        if (ProcessPlayTiming(i, scene) >= 0) {
            plays[i].state = 3;
            plays[i].f0C = 0;
        }
        i = next;
    }
    return 0;
}

int VIHSprite::Process(int camera, VIScene &scene)
{
    if (scene.GetTime() != time) {
        if (plays.Size() > 0) {
            if (ProcessPlayList(camera, scene) < 0)
                return -1;
            if (ProcessHierarchy() < 0)
                return -1;
        } else {
            if (SetBindPose() < 0)
                return -1;
        }
    }
    time = scene.GetTime();
    return 0;
}
