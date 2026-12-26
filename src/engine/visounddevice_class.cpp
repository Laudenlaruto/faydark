// srs/VISoundDevice: the volume of one sound class.

enum VISOUNDCLASS { VISOUNDCLASS_NONE };

class VIPlayback {
public:
    char pad0[0x20];
    int handle;                     // 0x20
    int pitch;                      // 0x24
    float volume;                   // 0x28
    float pan;                      // 0x2C
    int unknown30;
    VISOUNDCLASS soundClass;        // 0x34
};

class VISoundDevice {
public:
    void SetSoundClassVolume(VISOUNDCLASS soundClass, float volume);
    void SetVolume(int handle, float volume);
    VIPlayback *FirstPlayback();
    VIPlayback *NextPlayback(VIPlayback *p);

    char pad0[0xD60];
    float classVolume[1];           // 0xD60
};

void VISoundDevice::SetSoundClassVolume(VISOUNDCLASS soundClass, float volume)
{
    classVolume[soundClass] = volume;
    for (VIPlayback *p = FirstPlayback(); p; p = NextPlayback(p)) {
        if (p->soundClass == soundClass)
            SetVolume(p->handle, p->volume);
    }
}
