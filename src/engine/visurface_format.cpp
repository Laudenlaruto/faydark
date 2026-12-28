// VISurface: Deallocate and CalcMipLevelStride. The class is partial.

class VISurface {
public:
    int Deallocate();
    int CalcMipLevelStride(int width);

    int unknown[2];
    int width;                  // 0x008
    int height;                 // 0x00C
    int format;                 // 0x010
    int f14;                    // 0x014
    int f18;                    // 0x018
    int f1C;                    // 0x01C
    int levels;                 // 0x020
    char pad24[64 - 36];
    int f40;                    // 0x040
    char pad44[308 - 68];
    int size;                   // 0x134
    char *data;                 // 0x138
};

int VISurface::Deallocate()
{
    if (data) {
        delete[] data;
        width = 0;
        height = 0;
        format = 2;
        f14 = -1;
        f18 = -1;
        f1C = -1;
        levels = 1;
        f40 = 0;
        data = 0;
        size = 0;
    }
    return 0;
}

// Bytes in a row.
int VISurface::CalcMipLevelStride(int width)
{
    switch (format) {
    case 0:
        if (width & 1)
            return (width >> 1) + 1;
        return width >> 1;
    case 1:
        return width;
    case 2:
    case 3:
        return width * 4;
    case 4:
        return width * 3;
    case 5:
        return width * 2;
    }
    return -1;
}
