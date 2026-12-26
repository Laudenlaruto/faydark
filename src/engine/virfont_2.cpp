// srs/VIRFont.

class VIRaster;

class VIRFont {
public:
    int Unlock(VIRaster &raster);
    int ResetCache(VIRaster &raster);
    char unknown0[8];
    int locked;
};

int VIRFont::Unlock(VIRaster &raster)
{
    if (!locked)
        return -1;
    locked = 0;
    return ResetCache(raster) < 0 ? -1 : 0;
}
