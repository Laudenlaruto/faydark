// Small accessors of srs/VISimpleSprite. The classes are partial: only the members these functions touch.

class VICollRay;
class VICollSphere;
class VIScene;
class VISceneFilter;

class VICollide {
public:
    int CollideObj(VICollSphere &sphere, int object);
    int CollideObj(VICollRay &ray, int object);
};

class VIDictionary;
class VIRaster {
public:
    int ReleaseMaterialPal(int index, VIDictionary &dict);
    int ShareMaterialPal(int index);
};

class VISimpleSprite {
public:
    int Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide);
    int GetPrimBuffer() const;
    int GetMaterialPal() const;
    int SetMaterialPal(int pal, VIDictionary &dict, VIRaster &raster);

    char pad0[0x40 - 0x0];
    int f40;
    int f44;
    int f48;
};

int VISimpleSprite::GetPrimBuffer() const
{
    return f40;
}

int VISimpleSprite::GetMaterialPal() const
{
    return f48;
}

int VISimpleSprite::Collide(VICollSphere &sphere, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    return collide.CollideObj(sphere, f44);
}

int VISimpleSprite::Collide(VICollRay &ray, VISceneFilter &filter, VIScene &scene, VICollide &collide)
{
    return collide.CollideObj(ray, f44);
}

int VISimpleSprite::SetMaterialPal(int pal, VIDictionary &dict, VIRaster &raster)
{
    raster.ReleaseMaterialPal(f48, dict);
    f48 = pal;
    raster.ShareMaterialPal(pal);
    return 0;
}
