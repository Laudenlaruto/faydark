// VIScene::RasterUISprite.

class VICamera;
class VIScene;

class VISpriteLayout {
public:
    char pad0[0x3C];
};

class VISprite : public VISpriteLayout {
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual int Raster(VICamera &camera, VIScene &scene, void *raster, unsigned int color);
};

struct VISpriteEntry {
    VISprite *sprite;
    int f4;
    int f8;
};

class VIScene {
public:
    int RasterUISprite(VICamera &camera, int id, unsigned int color);

    char pad0[0x3EC];
    VISpriteEntry *mSprites;
    char pad3F0[0x444 - 0x3F0];
    int mZone;
    char pad448[0x4B9C - 0x448];
    void *mRaster;
};

#ifdef NONMATCHING
// not yet matching: instruction scheduling and return paths differ
int VIScene::RasterUISprite(VICamera &camera, int id, unsigned int color)
{
    int zone = mZone;
    void *raster = mRaster;

    mZone = -1;
    if (!raster || mSprites[id].sprite->Raster(camera, *this, raster, color) < 0) {
        return -1;
    }
    mZone = zone;
    return 0;
}
#endif
