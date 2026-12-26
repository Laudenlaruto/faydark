// VIRaster::Store2D: save the 2D state kept in the scratchpad.

extern "C" void sceVu0CopyMatrix(void *out, void *in);

class VIRaster {
public:
    int Store2D();

    char pad0[0x44B0];
    float mScreen[16];
    float mView[16];
    unsigned char mFlag0;
    unsigned char mFlag1;
    char pad4532[0x45E0 - 0x4532];
    int mStored;
};

int VIRaster::Store2D()
{
    sceVu0CopyMatrix(mScreen, (void *)0x70000000);
    sceVu0CopyMatrix(mView, (void *)0x70000040);
    mFlag0 = *(unsigned char *)0x70000220;
    mFlag1 = *(unsigned char *)0x70000221;
    *(unsigned char *)0x70000220 = 0;
    *(unsigned char *)0x70000221 = 0;
    mStored = 1;
    return 0;
}
