// The events of a spell's effects: what is active, and the driver. The classes are partial.
#include "vicontainers.h"

void *operator new(unsigned int size) throw();

class VIScene {
public:
    unsigned long GetTime();
};

class VIParticleEmitter {
public:
    int ParticleCount() const;

    char pad0[132];
    int attractor;              // 0x84
    float attraction;           // 0x88
};

class VISpellEvent {
public:
    int type;                   // 0x00
    int id;                     // 0x04
    int a;                      // 0x08
    int b, c;
    float amount;               // 0x14
};

class VISpellActiveEvent {
public:
    VISpellActiveEvent(VISpellEvent *event, VIScene *scene);
    int ParticleCount() const;

    VISpellActiveEvent *next;   // 0x00
    char pad4[116 - 4];
    VISpellEvent *event;        // 0x74
    VIParticleEmitter *first;   // 0x78
    VIParticleEmitter *second;  // 0x7C
    int f80;
    int attractor;              // 0x84
    float attraction;           // 0x88
    char pad8C[176 - 140];
    unsigned long time;         // 0xB0
};

int VISpellActiveEvent::ParticleCount() const
{
    int count = 0;
    if (first)
        count = first->ParticleCount();
    if (second)
        count += second->ParticleCount();
    return count;
}

class VISpellEventDriver {
public:
    int NewWait(VISpellEvent *event);
    int NewSetEmitterAttractor(VISpellEvent *event);

    char pad0[20];
    VIScene *scene;             // 0x14
    char pad18[32 - 24];
    VISpellActiveEvent *wait;   // 0x20
    char pad24[76 - 36];
    VISpellActiveEvent *active; // 0x4C
};

int VISpellEventDriver::NewWait(VISpellEvent *event)
{
    wait = new VISpellActiveEvent(event, scene);
    wait->time = scene->GetTime();
    return 0;
}

static VISpellActiveEvent *FindEmitter(VISpellActiveEvent *list, int id)
{
    for (VISpellActiveEvent *i = list; i->next; i = i->next) {
        if (i->event->id == id && i->event->type == 3)
            return i;
    }
    return 0;
}

int VISpellEventDriver::NewSetEmitterAttractor(VISpellEvent *event)
{
    VISpellActiveEvent *emitter = FindEmitter(active, event->id);
    if (!emitter)
        return -1;
    emitter->attractor = event->a;
    emitter->attraction = event->amount;
    return 0;
}

class VISpellEventList;

class VISpellEffect {
public:
    char pad0[12];
    char events[4];             // 0x0C
};

class VISpellEffectDriver {
public:
    int Trigger(int source, int target);
    int AddSpellEventDriver(VISpellEventList *events, int sprite);

    VISpellEffect *effect;      // 0x00
    VIScene *scene;             // 0x04
    int sprite;                 // 0x08
    char padC[56 - 12];
    unsigned long time;         // 0x38
    int source;                 // 0x40
    int target;                 // 0x44
    VISpellActiveEvent *active; // 0x48
};

int VISpellEffectDriver::Trigger(int newSource, int newTarget)
{
    if (active->next)
        return -1;
    if (sprite == -1)
        return -1;
    time = scene->GetTime();
    source = newSource;
    target = newTarget;
    AddSpellEventDriver((VISpellEventList *)effect->events, sprite);
    return 0;
}
