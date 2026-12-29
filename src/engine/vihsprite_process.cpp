// VIHSprite::ProcessPlayList: puts the frames of all animations that play into the nodes. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"

enum { BLEND_NONE, BLEND_IN };
enum { NODE_PLAYS, NODE_FREEZE, NODE_FROZEN };

// A frame in 16 bytes.
struct VIPackedQuat {
    short x, y, z, w;
};

struct VIHSpritePackFrame {
    VIPackedQuat rotation;      // 0x00: in 1/32767
    VIPackedQuat location;      // 0x08: the scale and the position, in 1/512
};

class VIHSpriteFrame {
public:
    VIHSpriteFrame() { rotation.x = 0.0f; rotation.y = 0.0f; rotation.z = 0.0f; rotation.w = 1.0f; scale = 1.0f; position.Set(0.0f, 0.0f, 0.0f); }

    void UnpackPlace(const VIPackedQuat &place)
    {
        scale = place.x * (1.0f / 512.0f);
        position.x = place.y * (1.0f / 512.0f);
        position.y = place.z * (1.0f / 512.0f);
        position.z = place.w * (1.0f / 512.0f);
    }
    void Unpack(const VIHSpritePackFrame &pack)
    {
        rotation.x = pack.rotation.x * (1.0f / 32767.0f);
        rotation.y = pack.rotation.y * (1.0f / 32767.0f);
        rotation.z = pack.rotation.z * (1.0f / 32767.0f);
        rotation.w = pack.rotation.w * (1.0f / 32767.0f);
        UnpackPlace(pack.location);
    }
    void Move(const VIVect3 &a, const VIVect3 &b, float t)
    {
        position = b;
        position -= a;
        position *= t;
        position += a;
    }
    static float Lerp(float a, float b, float t) { return a + (b - a) * t; }
    void Interpolate(const VIHSpriteFrame &a, const VIHSpriteFrame &b, float t)
    {
        rotation.Slerp(a.rotation, b.rotation, t);
        scale = Lerp(a.scale, b.scale, t);
        position = b.position;
        position -= a.position;
        position *= t;
        position += a.position;
    }

    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

class VIHSpriteAnim {
public:
    int unknown0[2];
    int packed;                 // 0x08
    int unknownC[7];
    void *frames;               // 0x28: VIHSpriteFrame or VIHSpritePackFrame
};

class VIScene {
public:
    VIHSpriteAnim *Animation(int index);
    long GetTime();

    int unknown;
};

struct VIHSpriteNode {
    int unknown0[3];
    int level;                  // 0x0C: the node moves on the levels of detail below this one
    VIHSpriteFrame frame;       // 0x10
    int unknown30[44];
    VIHSpriteFrame bind;        // 0xE0
};

struct VIHSpritePlay {
    int animation;              // 0x00
    int type;                   // 0x04
    int interpolates;           // 0x08
    int blend;                  // 0x0C
    long blendStart;            // 0x10
    long blendTime;             // 0x18
    float blendPart;            // 0x20
    int unknown24;
    float speed;                // 0x28
    int frame;                  // 0x2C
    int nextFrame;              // 0x30
    float elapsed;              // 0x34
    float part;                 // 0x38: of the way to the next frame
    long time;                  // 0x40
    float rate;                 // 0x48
    float step;                 // 0x4C
    int nodeCount;              // 0x50
    int firstNode;              // 0x54
    int unknown58[2];
};

struct VIHSpritePlayNode {
    int state;                  // 0x00
    int node;                   // 0x04
    int firstFrame;             // 0x08
    VIHSpriteFrame frozen;      // 0x0C
};

class VIHSprite {
public:
    int ProcessPlayList(int level, VIScene &scene);
    int ProcessPlayTiming(int index, VIScene &scene);

    int unknown0[16];
    VIVector<VIHSpriteNode> nodes;      // 0x040
    int unknown4C[11];
    VIPool<VIHSpritePlay> plays;        // 0x078
    VIPool<VIHSpritePlayNode> playNodes;    // 0x090
    int unknownA8[4];
    long time;                          // 0x0B8
};

int VIHSprite::ProcessPlayList(int level, VIScene &scene)
{
    VIHSpriteFrame from;
    VIHSpriteFrame to;
    VIHSpriteFrame out;
    int frame;
    int nextFrame;
    VIHSpriteAnim *animation;
    float part;
    float blendPart;
    int count;
    int index;

    if (scene.GetTime() == time)
        return 0;
    time = scene.GetTime();
    for (int i = plays.Begin(); i != plays.End(); i = plays.Next(i)) {
        animation = scene.Animation(plays[i].animation);
        if (ProcessPlayTiming(i, scene) < 0)
            return -1;
        count = plays[i].nodeCount;
        index = plays[i].firstNode;
        frame = plays[i].frame;
        nextFrame = plays[i].nextFrame;
        part = plays[i].part;
        blendPart = plays[i].blendPart;
        for (; count > 0; count--) {
            int first = playNodes[index].firstFrame;
            VIHSpriteNode &node = nodes[playNodes[index].node];
            if (level < node.level) {
                if (playNodes[index].state != NODE_FROZEN) {
                    if (!animation->packed) {
                        VIHSpriteFrame *a = &((VIHSpriteFrame *)animation->frames)[first + frame];
                        VIHSpriteFrame *b = &((VIHSpriteFrame *)animation->frames)[first + nextFrame];
                        from = *a;
                        to = *b;
                    } else {
                        VIHSpritePackFrame *a = &((VIHSpritePackFrame *)animation->frames)[first + frame];
                        VIHSpritePackFrame *b = &((VIHSpritePackFrame *)animation->frames)[first + nextFrame];
                        from.Unpack(*a);
                        to.Unpack(*b);
                    }
                    if (playNodes[index].state == NODE_FREEZE) {
                        playNodes[index].state = NODE_FROZEN;
                        playNodes[index].frozen = from;
                    }
                } else {
                    from = playNodes[index].frozen;
                    to = playNodes[index].frozen;
                }
                if (!plays[i].interpolates)
                    out = from;
                else
                    out.Interpolate(from, to, part);
                switch (plays[i].blend) {
                case BLEND_NONE:
                    node.frame = out;
                    break;
                case BLEND_IN:
                    out.rotation.Slerp(node.frame.rotation, out.rotation, blendPart);
                    out.scale = VIHSpriteFrame::Lerp(node.frame.scale, out.scale, blendPart);
                    out.Move(node.frame.position, out.position, blendPart);
                    node.frame = out;
                    break;
                }
            } else {
                node.frame = node.bind;
            }
            index = playNodes.Next(index);
        }
    }
    return 0;
}
