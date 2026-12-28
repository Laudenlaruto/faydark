// VICSprite: CalcLODOffDist. The classes are partial.

class VISprite {
public:
    char pad0[48];
    float lodOffDistance;       // 0x30
};

class VIScene {
public:
    int GetSpriteType(int index);
    VISprite *Sprite(int index);
};

class VICSprite : public VISprite {
public:
    int CalcLODOffDist(VIScene &scene);

    char pad34[3856 - 52];
    int body;                   // 0xF10
};

#ifdef NONMATCHING
// 24/32: retail sets a0 again before the second call, and has bne for our bnel.
int VICSprite::CalcLODOffDist(VIScene &scene)
{
    if (body != -1) {
        if (scene.GetSpriteType(body) == 7 || scene.GetSpriteType(body) == 3)
            lodOffDistance = scene.Sprite(body)->lodOffDistance;
    }
    return 0;
}
#endif
