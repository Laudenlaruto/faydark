// Small accessors of srs/VIHSpriteAnim. The classes are partial: only the members these functions touch.

enum VIPlaybackType { VIPlaybackType_0 };
struct VIHSpriteAnimNode {
    int refID;
    int f4;
};

class VIHSpriteAnim {
public:
    ~VIHSpriteAnim();
    void Clear();
    int GetNumFramesPerNode() const;
    float GetPlayRate() const;
    float GetPlaySpeed() const;
    int GetPlayMode() const;
    int SetPlayRate(float a0);
    int SetPlaySpeed(float a0);
    int SetPlaybackType(VIPlaybackType a0);
    int GetNodeRefID(int a0);

    char pad0[0x10 - 0x0];
    int f10;
    char pad14[0x18 - 0x14];
    float f18;
    float f1C;
    int f20;
    VIHSpriteAnimNode *f24;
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
