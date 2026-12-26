// srs/VIColorBuffer.

class VIDictionary;
class VIRaster {
public:
    int ReleasePrimBuffer(int buffer, VIDictionary &dictionary);
};

class VIColorBuffer {
public:
    int Clear(VIRaster &raster, VIDictionary &dictionary);
    int Clear();
    char unknown0[0xC];
    int primBuffer;
};

int VIColorBuffer::Clear(VIRaster &raster, VIDictionary &dictionary)
{
    if (primBuffer != -1) {
        raster.ReleasePrimBuffer(primBuffer, dictionary);
        primBuffer = -1;
    }
    return Clear();
}
