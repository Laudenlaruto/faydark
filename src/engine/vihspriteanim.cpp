// Small accessors of srs/VIHSpriteAnim. The classes are partial: only the members these functions touch.

enum VIPlaybackType { VIPlaybackType_0 };
struct VIHSpriteAnimKey {
    float time;
    int frame;
};

struct VIHSpriteAnimNode {
    int refID;
    int f4;
};

class VIHSpriteAnim {
public:
    ~VIHSpriteAnim();
    void Clear();
    int Allocate();
    int GetNumFramesPerNode() const;
    float GetPlayRate() const;
    float GetPlaySpeed() const;
    int GetPlayMode() const;
    int SetPlayRate(float a0);
    int SetPlaySpeed(float a0);
    int SetPlaybackType(VIPlaybackType a0);
    int GetNodeRefID(int a0);
    int SetNodeRefID(int a0, int a1);
    int SetKeyframe(int a0, int a1, float a2);

    char pad0[0x10 - 0x0];
    int f10;
    char pad14[0x18 - 0x14];
    float f18;
    float f1C;
    int f20;
    VIHSpriteAnimNode *f24;
    char pad28[0x2C - 0x28];
    VIHSpriteAnimKey *f2C;
    int dataSize;
    char *data;
};

int VIHSpriteAnim::GetNumFramesPerNode() const
{
    return f10;
}

float VIHSpriteAnim::GetPlayRate() const
{
    return f18;
}

float VIHSpriteAnim::GetPlaySpeed() const
{
    return f18;
}

int VIHSpriteAnim::GetPlayMode() const
{
    return f20;
}

VIHSpriteAnim::~VIHSpriteAnim()
{
    Clear();
}

int VIHSpriteAnim::SetPlayRate(float a0)
{
    f18 = a0;
    return 0;
}

int VIHSpriteAnim::SetPlaySpeed(float a0)
{
    f1C = a0;
    return 0;
}

int VIHSpriteAnim::SetPlaybackType(VIPlaybackType a0)
{
    f20 = a0;
    return 0;
}

int VIHSpriteAnim::GetNodeRefID(int a0)
{
    return f24[a0].refID;
}

int VIHSpriteAnim::SetNodeRefID(int a0, int a1)
{
    f24[a0].refID = a1;
    return 0;
}

int VIHSpriteAnim::SetKeyframe(int a0, int a1, float a2)
{
    f2C[a0].time = a2;
    f2C[a0].frame = a1;
    return 0;
}

int VIHSpriteAnim::Allocate()
{
    if (dataSize) {
        data = new char[dataSize];
        if (!data)
            return -1;
    }
    return 0;
}
