// srs/VIWave.
#include "viwave.h"

int VIWave::Deallocate()
{
    if (buffer)
        delete[] buffer;
    if (spuAddress)
        device->FreeSpuMem(spuAddress, size);
    buffer = 0;
    return -1;
}
