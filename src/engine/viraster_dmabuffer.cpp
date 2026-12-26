// VIRaster::InitDMADoubleBuffer.

class VIRaster {
public:
    int InitDMADoubleBuffer();
    int ClearDMADoubleBuffer();

    char pad0[0x4C1C];
    char *mBuffer0;
    char *mBuffer1;
    char *mCurrent;
    char *mStart;
};

int VIRaster::InitDMADoubleBuffer()
{
    if (ClearDMADoubleBuffer() < 0)
        return -1;
    mBuffer0 = new char[0x96000];
    if (!mBuffer0)
        return -1;
    mBuffer1 = new char[0x96000];
    if (!mBuffer1)
        return -1;
    mCurrent = mBuffer0;
    mStart = mBuffer0;
    return 0;
}
