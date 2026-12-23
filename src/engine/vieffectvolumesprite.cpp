// Small accessors of srs/VIEffectVolumeSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VIEffectVolumeSprite {
public:
    int GetInstType(VIScene & a0) const;
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
};

int VIEffectVolumeSprite::GetInstType(VIScene & a0) const
{
    return 1;
}

int VIEffectVolumeSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VIEffectVolumeSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}
