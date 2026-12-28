// srs/VIStaticLighting: one more user for each of its color buffers.

class VIRaster {
public:
    int ShareColorBuffer(int buffer);
};

template <class T> struct VIArray {
    T &operator[](int i) const { return data[i]; }

    int Size() const { return size; }

    int size;
    T *data;
};

class VIStaticLighting {
public:
    int ShareResources(VIRaster &raster);

    char pad0[8];
    VIArray<int> buffers;           // 0x08
};

int VIStaticLighting::ShareResources(VIRaster &raster)
{
    for (int i = 0; i < buffers.Size(); i++)
        raster.ShareColorBuffer(buffers[i]);
    return 0;
}
