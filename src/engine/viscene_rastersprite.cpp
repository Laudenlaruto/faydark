// VIScene::RasterSprite.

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
    int RasterSprite(VICamera &camera, int id, unsigned int color);

    char pad0[0x3EC];
    VISpriteEntry *mSprites;
    char pad3F0[0x4B9C - 0x3F0];
    void *mRaster;

    VISprite *Sprite(int i) { return (i + mSprites)->sprite; }
};

#ifdef NONMATCHING
// not yet matching: addu operand order
int VIScene::RasterSprite(VICamera &camera, int id, unsigned int color)
{
    if (!mRaster) {
        return -1;
    }
    return Sprite(id)->Raster(camera, *this, mRaster, color);
}
#endif
