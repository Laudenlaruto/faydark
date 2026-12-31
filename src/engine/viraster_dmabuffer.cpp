// VIRaster::InitDMADoubleBuffer.

#include "viraster_class.h"

int VIRaster::InitDMADoubleBuffer()
{
    if (ClearDMADoubleBuffer() < 0)
        return -1;
    dmaBuffers[0] = (_sceDmaTag *)new char[0x96000];
    if (!dmaBuffers[0])
        return -1;
    dmaBuffers[1] = (_sceDmaTag *)new char[0x96000];
    if (!dmaBuffers[1])
        return -1;
    dmaTag = dmaBuffers[0];
    dmaStart = dmaBuffers[0];
    return 0;
}
