// srs/VIWave.

class VISoundDevice {
public:
    void FreeSpuMem(unsigned int address, int size);
};

class VIWave {
public:
    int Deallocate();
    char unknown0[0x34];
    char *data;
    int spuSize;
    unsigned int spuAddress;
    char unknown40[0x58 - 0x40];
    VISoundDevice *device;
};

int VIWave::Deallocate()
{
    if (data)
        delete[] data;
    if (spuAddress)
        device->FreeSpuMem(spuAddress, spuSize);
    data = 0;
    return -1;
}
