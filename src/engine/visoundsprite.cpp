// Small accessors of srs/VISoundSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VISoundSprite {
public:
    enum ATTENUATIONMODE {};
    void SetAttenuationMode(ATTENUATIONMODE a0);
    void EnablePan(bool a0);
    int GetInstType(VIScene & a0) const;
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int AttenuationMode() const;
    int IsPanEnabled() const;

    char pad0[0x4C - 0x0];
    int f4C;
    int f50;
};

int VISoundSprite::GetInstType(VIScene & a0) const
{
    return 1;
}

int VISoundSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VISoundSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VISoundSprite::AttenuationMode() const
{
    return f4C;
}

int VISoundSprite::IsPanEnabled() const
{
    return f50;
}

void VISoundSprite::SetAttenuationMode(ATTENUATIONMODE a0)
{
    f4C = a0;
}

void VISoundSprite::EnablePan(bool a0)
{
    f50 = a0;
}
