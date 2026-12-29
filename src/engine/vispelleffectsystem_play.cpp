// srs/VISpellEffectSystem: starting an effect, and keeping them all going. The classes are partial.

void *operator new(unsigned int size) throw();

class VICameraEffect;
class VISpellEffect;
typedef void (*VIVibrateCallback)(unsigned char, unsigned char, int, void *);

class VIScene {
public:
    long GetTime();
    void *Raster() const { return raster; }

    int unknown0[4839];
    void *raster;               // 0x4B9C
};

class VISpellEffectDriver {
public:
    VISpellEffectDriver();
    ~VISpellEffectDriver();
    int Create(VISpellEffect *effect, VIScene *scene);
    void SetCaster(int actor);
    void SetTarget(int actor);
    void AddSecondaryTarget(int actor);
    void SetVibrateCallback(VIVibrateCallback callback, void *context);
    void SetCameraEffect(VICameraEffect *effect);
    void SetPlayerActor(int actor);
    void Trigger(int a, int b);
    int Process();

    int unknown[26];
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi {
        int unknown0[4];
        long start;             // 0x10
        int effect;             // 0x18
        union {
            int id;             // 0x1C
            unsigned char slot; // 0x1C
        };
        VISpellEffectDriver *driver;    // 0x20
    };
    struct Entry {
        VISpellEffect *effect;
        int next, previous;
    };
    struct Pool {
        VISpellEffect *&operator[](int i) const { return data[i].effect; }

        int count, capacity;
        Entry *data;            // 0x08
    };

    int Play(int effect, unsigned int first, int caster, int target, int *targets);
    int Process();
    void Stop(int id)
    {
        VISpellEffectPbi *pb = Playback(id);
        if (pb) {
            if (pb->driver)
                delete pb->driver;
            active[pb->slot % MaxActive()] = 0;
            DeletePlayback(pb);
        }
    }
    static int MaxActive() { return 24; }
    VISpellEffectPbi *Playback(int id);
    VISpellEffectPbi *NewPlayback();
    VISpellEffectPbi *FirstPlayback();
    VISpellEffectPbi *NextPlayback(VISpellEffectPbi *playback);
    void DeletePlayback(VISpellEffectPbi *playback);

    VIScene *scene;             // 0x000
    VISpellEffectPbi *active[24];   // 0x004
    int unknown64[247];
    int serial;                 // 0x440
    int unknown444;
    VIVibrateCallback callback; // 0x448
    void *context;              // 0x44C
    VICameraEffect *camera;     // 0x450
    int player;                 // 0x454
    Pool effects;               // 0x458
};

#ifdef NONMATCHING
// 121/130 aligned: retail returns by itself when there is no target.
int VISpellEffectSystem::Play(int effect, unsigned int first, int caster, int target, int *targets)
{
    int id = -1;
    if (!scene->Raster())
        return -1;
    if (caster == -1)
        return -1;
    if (target == -1)
        return -1;
    VISpellEffect *wanted = effects[effect];
    VISpellEffectPbi *playback;
    int i;
    for (i = 0; i < 24; i++) {
        if (!active[i]) {
            id = i | ((serial++ << 8) & 0x7FFFFF00);
            playback = NewPlayback();
            active[i] = playback;
            break;
        }
    }
    if (id == -1)
        return -1;
    playback->effect = effect;
    playback->id = id;
    playback->driver = new VISpellEffectDriver;
    playback->driver->Create(wanted, scene);
    playback->driver->SetCaster(caster);
    playback->driver->SetTarget(target);
    playback->driver->SetVibrateCallback(callback, context);
    playback->driver->SetCameraEffect(camera);
    playback->driver->SetPlayerActor(player);
    if (targets) {
        for (i = 0; i < 8 && targets[i] != -1; i++)
            playback->driver->AddSecondaryTarget(targets[i]);
    }
    playback->driver->Trigger(first, 10000);
    playback->start = scene->GetTime();
    return id;
}
#endif

int VISpellEffectSystem::Process()
{
    VISpellEffectPbi *playback = FirstPlayback();
    while (playback) {
        VISpellEffectPbi *next = NextPlayback(playback);
        if (playback->driver->Process() == 0)
            Stop(playback->id);
        else if ((int)(scene->GetTime() - playback->start) > 60000)
            Stop(playback->id);
        playback = next;
    }
    return 0;
}
