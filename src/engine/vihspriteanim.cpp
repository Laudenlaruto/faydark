// Small accessors of srs/VIHSpriteAnim. The classes are partial: only the members these functions touch.

class VIHSpriteAnim {
public:
    ~VIHSpriteAnim();
    void Clear();
    int GetNumFramesPerNode() const;
    float GetPlayRate() const;
    float GetPlaySpeed() const;
    int GetPlayMode() const;

    char pad0[0x10 - 0x0];
    int f10;
    char pad14[0x18 - 0x14];
    float f18;
    char pad1C[0x20 - 0x1C];
    int f20;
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
