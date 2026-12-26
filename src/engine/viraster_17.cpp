// srs/VIRaster.

class VIRaster {
public:
    int InitSPRDoubleBuffer();
    int SwapSPRBuffer();
    int spr;
    int spr0;
    int spr1;
};

int VIRaster::InitSPRDoubleBuffer()
{
    spr0 = 0x70000000;
    spr1 = 0x70002000;
    spr = 0x70002000;
    return 0;
}

int VIRaster::SwapSPRBuffer()
{
    if (spr == spr0)
        spr = spr1;
    else
        spr = spr0;
    return spr;
}
