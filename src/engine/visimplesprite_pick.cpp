// srs/VISimpleSprite: picking against the sprite's primitive buffer.

class VIPickSegment;
class VISceneFilter;

class VIScene {
public:
    int GetNextColorBuffer();
};

class VIRaster {
public:
    int PickPrimBuffer(VIPickSegment &segment, int buffer, int pal);
    int PickPrimBuffer(VIPickSegment &segment, int buffer, int colors, int pal);
};

class VISimpleSprite {
public:
    int Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster);

    char pad0[0x40];
    int primBuffer;                 // 0x40
    int unknown44;
    int materialPal;                // 0x48
};

int VISimpleSprite::Pick(VIPickSegment &segment, VISceneFilter &filter, VIScene &scene, VIRaster &raster)
{
    int colors = scene.GetNextColorBuffer();
    if (colors >= 0)
        return raster.PickPrimBuffer(segment, primBuffer, colors, materialPal);
    return raster.PickPrimBuffer(segment, primBuffer, materialPal);
}
