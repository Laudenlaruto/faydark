// VIHSprite::AddPlay: starts an animation. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"
#include "vimap.h"

enum VIPlaybackType { VIPLAYBACK_ONCE };
enum { BLEND_NONE, BLEND_IN };
enum { NODE_PLAYS, NODE_FREEZE, NODE_FROZEN };

class VIRefMap {
public:
    // The node for a name of the animation; -1: this body has none.
    int Node(int id) const
    {
        int found = map.Find(id);
        return found != map.End() ? map[found] : -1;
    }

    int unknown0[2];
    VIMap<int, int> map;        // 0x08
};

struct VIHSpriteAnimNode {
    int id;                     // 0x00
    int firstFrame;             // 0x04
};

class VIHSpriteAnim {
public:
    int unknown0[3];
    int nodeCount;              // 0x0C
    int unknown10[2];
    float speed;                // 0x18
    int unknown1C[2];
    VIHSpriteAnimNode *nodes;   // 0x24
};

class VIScene {
public:
    VIRefMap *RefMap(int index);
    VIHSpriteAnim *Animation(int index);
    int ShareAnimation(int index);
    long GetTime();
};

struct VIHSpritePlay {
    int animation;              // 0x00
    VIPlaybackType type;        // 0x04
    int interpolates;           // 0x08
    int blend;                  // 0x0C
    long blendStart;            // 0x10
    long blendTime;             // 0x18
    float blendPart;            // 0x20
    float speed;                // 0x24
    float factor;               // 0x28
    int frame;                  // 0x2C
    int nextFrame;              // 0x30
    float elapsed;              // 0x34
    float part;                 // 0x38
    long time;                  // 0x40
    float rate;                 // 0x48
    float step;                 // 0x4C
    int nodeCount;              // 0x50
    int firstNode;              // 0x54
    int lastNode;               // 0x58
    int unknown5C;
};

struct VIHSpritePlayNode {
    int state;                  // 0x00
    int node;                   // 0x04
    int firstFrame;             // 0x08
    int unknownC[8];
};

class VIHSprite {
public:
    int AddPlay(int animation, VIPlaybackType type, float factor, VIScene &scene);
    int PrecalcPlayback(int play);

    int unknown0[30];
    VIPool<VIHSpritePlay> plays;        // 0x078
    VIPool<VIHSpritePlayNode> playNodes;    // 0x090
    int unknownA8[54];
    int refMap;                         // 0x180
};

int VIHSprite::AddPlay(int index, VIPlaybackType type, float factor, VIScene &scene)
{
    VIRefMap *names = scene.RefMap(refMap);
    VIHSpriteAnim *animation = scene.Animation(index);
    int play = plays.Add();
    if (play < 0)
        return -1;
    if (scene.ShareAnimation(index) < 0)
        return -1;
    plays[play].interpolates = 1;
    plays[play].animation = index;
    plays[play].type = type;
    plays[play].blend = BLEND_NONE;
    plays[play].blendStart = scene.GetTime();
    plays[play].blendTime = 0;
    plays[play].blendPart = 0.0f;
    plays[play].speed = animation->speed;
    plays[play].factor = factor;
    plays[play].frame = 0;
    plays[play].nextFrame = 0;
    plays[play].elapsed = 0.0f;
    plays[play].part = 0.0f;
    plays[play].time = scene.GetTime();
    plays[play].rate = 0.0f;
    plays[play].nodeCount = 0;
    plays[play].firstNode = -1;
    plays[play].lastNode = -1;
    for (int i = 0; i < animation->nodeCount; i++) {
        int node = names->Node(animation->nodes[i].id);
        if (node != -1) {
            int playNode = playNodes.Add();
            if (playNode < 0)
                return -1;
            if (plays[play].nodeCount == 0)
                plays[play].firstNode = playNode;
            plays[play].lastNode = playNode;
            playNodes[playNode].node = node;
            playNodes[playNode].state = NODE_PLAYS;
            playNodes[playNode].firstFrame = animation->nodes[i].firstFrame;
            plays[play].nodeCount++;
        }
    }
    return PrecalcPlayback(play) < 0 ? -1 : play;
}
