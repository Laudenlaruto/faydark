// srs/VIHSprite: the animations being played, and the root node. The classes are partial.

class VIScene;
class VIQuat {
public:
    float x, y, z, w;
};
class VIVect3 {
public:
    float x, y, z;
};
enum VIPlaybackType { VIPlaybackType0 };

template <class T> class VIPool {
public:
    struct Slot { T item; int next, prev; };
    int Begin() const;
    int End() const;
    int Next(int i) const;
    T &operator[](int i) const { return slots[i].item; }

    int count, capacity;
    Slot *slots;
    int freeHead, head, tail;
};

template <class T> class VIVector {
public:
    int Add();
    int Size() const { return size; }
    T &operator[](int i) const { return data[i]; }

    int size, capacity;
    T *data;
};

struct VIHSpritePlay {
    int f0;
    int type;                       // 0x04
    int f8;
    int blending;                   // 0x0C
    long f10;
    long blendTime;                 // 0x18
    char pad20[0x60 - 0x20];
};

class VIMatrix44 {
public:
    void Transform(const VIQuat &rotation, float scale, const VIVect3 &position);

    float m[16];
};

struct VIHSpriteNode {
    char pad0[0x30];
    VIMatrix44 bind;                // 0x30
    char pad70[0x7C - 0x70];
    VIQuat rotation;                // 0x7C
    float scale;                    // 0x8C
    VIVect3 position;               // 0x90
    char pad9C[0x100 - 0x9C];
};

class VIHSprite {
public:
    int AddPlay(int animation, VIPlaybackType type, float speed, VIScene &scene);
    int AddInterpolatedPlay(int animation, VIPlaybackType type, float speed, int time, VIScene &scene);
    int ErasePlay(int play, VIScene &scene);
    int EraseAllPlay(VIScene &scene);
    int ProcessPlayTiming(int play, VIScene &scene);
    int StopPlayback(int play, VIScene &scene);
    int StopPlaybackAtCycle(int play, VIScene &scene);
    int AddRoot();
    int SetBindPose();

    char pad0[0x40];
    VIVector<VIHSpriteNode> nodes;          // 0x40
    VIVector<VIMatrix44> matrices;          // 0x4C
    char pad58[0x78 - 0x58];
    VIPool<VIHSpritePlay> plays;            // 0x78
};

int VIHSprite::AddInterpolatedPlay(int animation, VIPlaybackType type, float speed, int time, VIScene &scene)
{
    int play = AddPlay(animation, type, speed, scene);
    if (play < 0)
        return -1;
    plays[play].blending = 1;
    plays[play].blendTime = time;
    return play;
}

int VIHSprite::EraseAllPlay(VIScene &scene)
{
    for (int play = plays.Begin(); play != plays.End();) {
        int next = plays.Next(play);
        ErasePlay(play, scene);
        play = next;
    }
    return 0;
}

int VIHSprite::StopPlayback(int play, VIScene &scene)
{
    if (ProcessPlayTiming(play, scene) < 0)
        return -1;
    plays[play].type = 3;
    plays[play].blending = 0;
    return 0;
}

int VIHSprite::StopPlaybackAtCycle(int play, VIScene &scene)
{
    if (ProcessPlayTiming(play, scene) < 0)
        return -1;
    plays[play].type = 1;
    plays[play].blending = 0;
    return 0;
}

int VIHSprite::AddRoot()
{
    if (nodes.Size())
        return -1;
    int node = nodes.Add();
    if (node < 0)
        return -1;
    if (matrices.Add() < 0)
        return -1;
    return node;
}

int VIHSprite::SetBindPose()
{
    for (int i = 0; i < nodes.Size(); i++)
        nodes[i].bind.Transform(nodes[i].rotation, nodes[i].scale, nodes[i].position);
    return 0;
}
