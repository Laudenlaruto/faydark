// Small accessors of srs/VIFloraSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VIFloraSprite {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;

    char pad0[0x40 - 0x0];
    int f40;
    int f44;
};

int VIFloraSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VIFloraSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VIFloraSprite::GetPrimBuffer() const
{
    return f40;
}

int VIFloraSprite::GetMaterialPal() const
{
    return f44;
}
