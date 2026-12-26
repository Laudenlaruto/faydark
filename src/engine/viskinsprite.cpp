// Small accessors of srs/VISkinSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VIPickSegment;

class VIRaster {
public:
    int PickPrimBuffer(VIPickSegment &segment, int first, int second);
};

class VISkinSprite {
public:
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int GetMaterialPal() const;

    char pad0[0x44 - 0x0];
    int f44;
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

int VISkinSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    return raster.PickPrimBuffer(segment, f44, f48);
}
