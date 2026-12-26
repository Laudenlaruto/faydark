// Small accessors of srs/VIFloraSprite. The classes are partial: only the members these functions touch.
class VICollRay;
class VICollSphere;
class VICollide;
class VIScene;
class VISceneFilter;

class VICamera;
class VIScene;
class VIPickSegment;
class VISceneFilter;
class VIDictionary;
class VIRaster {
public:
    int ReleaseMaterialPal(int index, VIDictionary &dict);
    int ShareMaterialPal(int index);
    int DrawPrimBuffer(int a0, int a1, unsigned int a2);
    int PickPrimBuffer(VIPickSegment &a0, int a1, int a2);
};

class VIFloraSprite {
public:
    int Collide(VICollSphere & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int Collide(VICollRay & a0, VISceneFilter & a1, VIScene & a2, VICollide & a3);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;
    int SetMaterialPal(int pal, VIDictionary &dict, VIRaster &raster);
    int Raster(VICamera &a0, VIScene &a1, VIRaster &a2, unsigned int a3);
    int Pick(VIPickSegment &a0, VISceneFilter &a1, VIScene &a2, VIRaster &a3);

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

int VIFloraSprite::Raster(VICamera &a0, VIScene &a1, VIRaster &a2, unsigned int a3)
{
    return a2.DrawPrimBuffer(f40, f44, a3);
}

int VIFloraSprite::Pick(VIPickSegment &a0, VISceneFilter &a1, VIScene &a2, VIRaster &a3)
{
    return a3.PickPrimBuffer(a0, f40, f44);
}

int VIFloraSprite::SetMaterialPal(int pal, VIDictionary &dict, VIRaster &raster)
{
    raster.ReleaseMaterialPal(f44, dict);
    f44 = pal;
    raster.ShareMaterialPal(pal);
    return 0;
}
