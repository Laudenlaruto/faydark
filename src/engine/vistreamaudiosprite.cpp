// Small accessors of srs/VIStreamAudioSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VIStreamAudioSprite {
public:
    int GetInstType(VIScene & a0) const;
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int IsLooping() const;
    int GetPriority() const;
    const char *GetRelativePathname() const;

    char pad0[0x40 - 0x0];
    int f40;
    int f44;
    char f48;
};

int VIStreamAudioSprite::GetInstType(VIScene & a0) const
{
    return 1;
}

int VIStreamAudioSprite::Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VIStreamAudioSprite::Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3)
{
    return 0;
}

int VIStreamAudioSprite::IsLooping() const
{
    return f40;
}

int VIStreamAudioSprite::GetPriority() const
{
    return f44;
}

const char *VIStreamAudioSprite::GetRelativePathname() const
{
    return &f48;
}
