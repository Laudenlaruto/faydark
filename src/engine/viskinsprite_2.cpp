// srs/VISkinSprite.

class VICamera;
class VIScene;

class VIRaster {
public:
    int DrawPrimBuffer(int a, int b, unsigned int c);
};

class VISkinSprite {
public:
    int Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags);
    char unknown0[0x40];
    int f40;
    int f44;
    int f48;
};

int VISkinSprite::Raster(VICamera &camera, VIScene &scene, VIRaster &raster, unsigned int flags)
{
    if (!(f40 & 1))
        return raster.DrawPrimBuffer(f44, f48, flags);
    return 0;
}
