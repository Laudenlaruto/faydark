// srs/VISoundDevice: dropping a queued background music track.
extern "C" int strcmp(const char *a, const char *b);

class VISoundDevice {
public:
    void StopBgm(int track);

    char pad0[0xD6C];
    char bgmName[2][0x100];         // 0xD6C
    char currentBgm[0x100];         // 0xF6C
    char padF6C[0x116C - 0x106C];
    int currentTrack;               // 0x116C
};

void VISoundDevice::StopBgm(int track)
{
    if (bgmName[track][0] && !strcmp(currentBgm, bgmName[track]))
        currentTrack = -1;
    bgmName[track][0] = 0;
}
