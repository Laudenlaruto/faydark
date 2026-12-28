// VIHSprite: CalcTransAboutCenter. The classes are partial.

class VIMatrix44 {
public:
    void Mul(const VIMatrix44 &a, const VIMatrix44 &b);

    float m[4][4];
};

class VIScene {
public:
    unsigned long GetTime();
};

class VIHSprite {
public:
    int CalcTransAboutCenter(const VIMatrix44 &transform, VIScene &scene, VIMatrix44 &result);
    int UpdateCenterTransform(VIScene &scene);

    char pad0[192];
    unsigned long centerTime;       // 0x0C0
    char padC8[320 - 200];
    VIMatrix44 centerTransform;     // 0x140
};

int VIHSprite::CalcTransAboutCenter(const VIMatrix44 &transform, VIScene &scene, VIMatrix44 &result)
{
    if (scene.GetTime() != centerTime)
        UpdateCenterTransform(scene);
    result.Mul(centerTransform, transform);
    return 0;
}
