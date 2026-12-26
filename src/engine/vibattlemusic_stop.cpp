// srs/VIBattleMusic: stopping the battle track.

int VIGetFeatureFlags();

class VISoundDevice {
public:
    void StopBgm(int track);
};

class VIStation {
public:
    char pad0[0x4BA0];
    VISoundDevice *sound;           // 0x4BA0
};

class VIBattleMusic {
public:
    void Stop(bool fade);

    VIStation *station;             // 0x00
    int unknown4;
    int state;                      // 0x08
    char padC[0x14 - 0xC];
    bool fadeOut;                   // 0x14
    char pad18[0x1C - 0x18];
    int track;                      // 0x1C
};

void VIBattleMusic::Stop(bool fade)
{
    if (!station)
        return;
    VISoundDevice *sound = station->sound;
    if (!sound)
        return;
    if (VIGetFeatureFlags() & 0x100) {
        state = 0;
        sound->StopBgm(0);
        return;
    }
    fadeOut = fade;
    if (track == -1)
        state = 0;
    else
        state = 2;
}
