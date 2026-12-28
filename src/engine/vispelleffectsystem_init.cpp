// VISpellEffectSystem and VISpellEventList: setting up and letting go. The classes are partial.

class VIDictionary;
class VIScene;

class VILNode {
public:
    VILNode *next;              // 0x00
    VILNode *previous;          // 0x04
};

class VILList {
public:
    void Init();
    void AddTail(VILNode *node);

    VILNode *head, *tail, *tailPrevious;
};

class VIParticleSystem {
public:
    int ReleaseParticleDefinition(int definition, VIDictionary &dictionary);

    int unknown;
};

class VIScene {
public:
    int ReleaseSprite(int sprite);

    char pad0[1352];
    VIParticleSystem particles; // 0x0548
    char pad54C[19352 - 1356];
    VIDictionary *dictionary;   // 0x4B98
};

class VISpellEffectDriver {
public:
    ~VISpellEffectDriver();

    int f0;
    int f4;
    int caster;                 // 0x08
};

class VISpellEffectSystem {
public:
    struct VISpellEffectPbi : public VILNode {
        int unknown8[5];
        int id;                 // 0x1C
        VISpellEffectDriver *driver;    // 0x20
        int f24;
    };

    int Init(VIScene *newScene);
    void StopIfThisWasCaster(int sprite);
    VISpellEffectPbi *FirstPlayback();
    VISpellEffectPbi *NextPlayback(VISpellEffectPbi *playback);
    VISpellEffectPbi *Playback(int id);
    void DeletePlayback(VISpellEffectPbi *playback);

    VIScene *scene;             // 0x000
    VISpellEffectPbi *active[24];   // 0x004
    VILList playing;            // 0x064
    VILList unused;             // 0x070
    int f7C;
    VISpellEffectPbi pool[24];  // 0x080
    int f440;                   // 0x440
    int ready;                  // 0x444
    int f448;                   // 0x448
    int f44C;                   // 0x44C
    int f450;                   // 0x450
    int f454;                   // 0x454
};

int VISpellEffectSystem::Init(VIScene *newScene)
{
    scene = newScene;
    playing.Init();
    unused.Init();
    int i;
    for (i = 0; i < 24; i++)
        active[i] = 0;
    for (i = 0; i < 24; i++)
        unused.AddTail(&pool[i]);
    f440 = 0x16062;
    f454 = -1;
    f448 = 0;
    f44C = 0;
    f450 = 0;
    ready = 1;
    return 0;
}

void VISpellEffectSystem::StopIfThisWasCaster(int sprite)
{
    VISpellEffectPbi *playback = FirstPlayback();
    while (playback) {
        if (playback->driver && playback->driver->caster == sprite) {
            VISpellEffectPbi *found = Playback(playback->id);
            if (found) {
                if (found->driver)
                    delete found->driver;
                active[(found->id & 0xff) % 24] = 0;
                DeletePlayback(found);
            }
        }
        playback = NextPlayback(playback);
    }
}

class VISpellEventList {
public:
    struct Event {
        int type;               // 0x00
        int id;                 // 0x04
        int resource;           // 0x08
        int unknownC[8];
    };

    void Destroy();

    VIScene *scene;             // 0x00
    int count;                  // 0x04
    Event *events;              // 0x08
};

void VISpellEventList::Destroy()
{
    if (events) {
        for (int i = 0; i < count; i++) {
            Event *event = &events[i];
            switch (event->type) {
            case 3:
                if (event->resource != -1)
                    scene->particles.ReleaseParticleDefinition(event->resource, *scene->dictionary);
                break;
            case 9:
                if (event->resource != -1)
                    scene->ReleaseSprite(event->resource);
                break;
            }
        }
        if (events)
            delete[] events;
        events = 0;
        count = 0;
    }
    scene = 0;
}
