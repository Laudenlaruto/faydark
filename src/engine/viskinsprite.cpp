// Small accessors of srs/VISkinSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VISkinSprite {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int GetMaterialPal() const;

    char pad0[0x48 - 0x0];
    int f48;
};

int VISkinSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VISkinSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VISkinSprite::GetMaterialPal() const
{
    return f48;
}
