// srs/VIStaticLighting: releasing the color buffers.

class VIDictionary;

class VIRaster {
public:
    int ReleaseColorBuffer(int buffer, VIDictionary &dictionary);
};

template <class T> struct VIArray {
    T &operator[](int i) const { return data[i]; }

    int Size() const { return size; }

    int size;
    T *data;
};

class VIStaticLighting {
public:
    int ReleaseResources(VIRaster &raster, VIDictionary &dictionary);

    char pad0[8];
    VIArray<int> buffers;           // 0x08
};

int VIStaticLighting::ReleaseResources(VIRaster &raster, VIDictionary &dictionary)
{
    for (int i = 0; i < buffers.Size(); i++)
        raster.ReleaseColorBuffer(buffers[i], dictionary);
    return 0;
}
