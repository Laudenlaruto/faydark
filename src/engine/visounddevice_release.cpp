// srs/VISoundDevice: dropping a reference to a sound.

class VIResource {
public:
    int id;                         // 0x00
    int refCount;                   // 0x04
};

class VIDictionary {
public:
    int Remove(VIResource &resource);
};

class VISound : public VIResource {
public:
    int unknown8;                   // 0x08
    virtual ~VISound();
};

class VIPlayback {
public:
    char pad0[0x1C];
    int sound;                      // 0x1C
    int handle;                     // 0x20
};

class VISoundDevice {
public:
    int ReleaseSound(int sound, VIDictionary &dictionary);
    void Stop(int handle);
    VIPlayback *FirstPlayback();
    VIPlayback *NextPlayback(VIPlayback *p);

    char pad0[0xA18];
    VISound *sounds[1];             // 0xA18
};

int VISoundDevice::ReleaseSound(int sound, VIDictionary &dictionary)
{
    VISound *s = sounds[sound];
    if (--s->refCount <= 0) {
        if (s->id && dictionary.Remove(*s) < 0)
            return -1;
        for (VIPlayback *p = FirstPlayback(); p;) {
            VIPlayback *next = NextPlayback(p);
            if (p->sound == sound)
                Stop(p->handle);
            p = next;
        }
        delete s;
        sounds[sound] = 0;
    }
    return 0;
}
