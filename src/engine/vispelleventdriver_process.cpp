// VISpellEventDriver: the events of a spell that are going on. The classes are partial.
#define VIMATRIX44_CTOR
#define VIVECT4_PROJECT
#include "vimath.h"

extern "C" int VIHashResourceID(const char *name);
extern "C" double sin(double angle);
extern "C" int rand();
extern "C" float sinf(float angle);
inline void *operator new(unsigned int, void *place) throw() { return place; }

class VILNode {
public:
    VILNode();
    void Remove();

    VILNode *next;              // 0x00
    VILNode *prev;              // 0x04
    int pri;                    // 0x08
    unsigned int id;            // 0x0C
};

class VILList {
public:
    VILList();
    ~VILList();
    void AddTail(VILNode *node);
    VILNode *RemHead();
    int Length() const;

    VILNode *head;              // 0x00
    VILNode *tail;              // 0x04
    VILNode *tailPred;          // 0x08
};

struct VIColor32 {
    unsigned char r, g, b, a;

    VIColor32() { r = 0; g = 0; b = 0; a = 255; }
    VIColor32(int ar, int ag, int ab, int aa) { r = ar; g = ag; b = ab; a = aa; }
};

struct VIColor32F {
    float r, g, b, a;

    VIColor32F(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};

enum VIPlaybackType { VIPLAYBACK_LOOP, VIPLAYBACK_ONCE };
enum VICSpriteAnimID {};
enum VICSpriteNodeID {};
enum VICSpriteAttachSlot { VICSPRITE_SLOT_0, VICSPRITE_SLOT_1 };
enum { VISPRITE_SIMPLE = 1, VISPRITE_HSPRITE = 4, VISPRITE_CSPRITE = 5 };

class VIScene;

class VISprite {
public:
    int unknown0[13];
    int type;                   // 0x34
};

class VIHSprite : public VISprite {
public:
    int FindTrigger(int name, int &trigger);
    int ResetTrigger(int trigger);
    int EraseAllPlay(VIScene &scene);
    int AddPlay(int animation, VIPlaybackType type, VIScene &scene);
    int AddPlay(int animation, VIScene &scene);
    int GetFirstAttach() const;
    int GetAttachSprite(int attach) const;
    int GetAttachNode(int attach) const;
    int Attach(int sprite, int node, VIScene &scene);
    int Detach(int attach, VIScene &scene);

    int unknown38[83];
    int animation;              // 0x184
};

class VICSprite : public VIHSprite {
public:
    int ItemHasProjectile(VICSpriteAttachSlot slot) { return items[slot].projectile != -1; }
    int GetItemProjectile(VICSpriteAttachSlot slot) { return items[slot].projectile; }

    int SetAction(VICSpriteAnimID action, VIScene &scene);
    int SetAttackAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetAttackAltAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetWeaponTrail(int definition, VIColor32F &color);
    int CalcSlotWorldTransform(VICSpriteNodeID node, int actor, VIScene &scene, VIMatrix44 &transform);

    struct Item {
        int attackType;         // 0x00
        int projectile;         // 0x04
        int unknown8;
    };

    int unknown188[994];
    Item items[2];              // 0x1110
};

class VIDictionary;

class VIMaterial {
public:
    VIColor32 GetLayerColor(int layer) const;
    int SetLayerColor(int layer, const VIColor32 &color);
};

class VIRaster {
public:
    int CopyMaterialPal(int from, int hold);
    VIMaterial *GetMaterialPalEntry(int palette, int index);
};

class VISimpleSprite : public VISprite {
public:
    int GetMaterialPal() const;
    int SetMaterialPal(int palette, VIDictionary &dictionary, VIRaster &raster);
};

class VISoundSprite : public VISprite {
public:
    enum ATTENUATIONMODE { ATTENUATE_0, ATTENUATE_1, ATTENUATE_2 };

    int EnablePan(bool enable);
    int SetAttenuationMode(ATTENUATIONMODE mode);
};

class VIParticleDefinition;

class VIParticleSystem {
public:
    VIParticleDefinition *ParticleDefinition(int index);
    float DeltaTime() const;
};

class VIParticleMotif {
public:
    unsigned int NameHash() const;
};

class VIMotifBlender {
public:
    VIMotifBlender();
    ~VIMotifBlender();
    VIParticleMotif *Motif();
    float Factor() const;
    void SetFactor(float factor);

    int unknown0[7];
};

class VIParticleEmitter {
public:
    VIParticleEmitter();
    ~VIParticleEmitter();
    int Create(VIParticleSystem *system, VIParticleDefinition *definition);
    int Update();
    int SetLocation(const VIVect3 &at);
    int SetDirection(const VIMatrix33 &direction);
    int SetDirection(const VIVect3 &direction);
    int SetAttractor(const VIVect3 &at, float strength);
    int ClearAttractor();
    int ParticleCount() const;
    int LinkMotifBlender(unsigned int name, VIMotifBlender &blender);

    int unknown0[248];
};

class VIScene {
public:
    long GetTime();
    VISprite *Sprite(int index);
    int CopySprite(int from, int hold);
    VISprite *GetActorSpritePtr(int actor) const;
    int GetActorTransform(int actor, VIMatrix44 &transform);
    int SetActorLocation(int actor, const VIVect3 &at);
    int SetActorHPR(int actor, const VIVect3 &hpr);
    int SetActorTransform(int actor, const VIMatrix44 &transform);
    int SetActorTransform(int actor, const VIVect3 &hpr, float scale, const VIVect3 &at);
    const VIVect3 &GetActorLocation(int actor) const;
    int CreateActor(const VIVect3 &at, const VIVect3 &rotation, float scale, int sprite);
    int SetActorCollideable(int actor, int collideable);
    int ReleaseActor(int actor);
    int GetActorSprite(int actor) const;
    int SetActorSprite(int actor, int sprite);

    int unknown0[338];
    VIParticleSystem particles; // 0x548
    char unknown549[0x4B98 - 0x54C];
    VIDictionary *dictionary;   // 0x4B98
    VIRaster *raster;           // 0x4B9C
};

class VICameraEffect {
public:
    enum SPEED { SPEED_0, SPEED_1, SPEED_2, SPEED_3 };

    int Reset();
    int Shake(SPEED speed, float amount);
    int ShakeTerp(float from, float to);
};

struct VISpellEvent {
    int type;                   // 0x00
    int id;                     // 0x04: or flags
    int value;                  // 0x08
    int flags;                  // 0x0C
    int f10;
    float scale;                // 0x14
    float f18;
    float f1C;
    float f20;
    float f24;
    int unknown28;
};

class VISpellActiveEvent : public VILNode {
public:
    VISpellActiveEvent(VISpellEvent *event, VIScene *scene);
    ~VISpellActiveEvent()
    {
        if (actor != -1)
            scene->ReleaseActor(actor);
        if (secondActor != -1)
            scene->ReleaseActor(secondActor);
        delete emitter;
        delete secondEmitter;
        delete blender;
    }
    int ParticleCount() const
    {
        int count = 0;
        if (emitter)
            count = emitter->ParticleCount();
        if (secondEmitter)
            count += secondEmitter->ParticleCount();
        return count;
    }

    VIScene *scene;             // 0x10
    VIVect3 f14;
    VIVect3 f20;
    VIVect3 f2C[2];
    VIVect3 f44[2];
    VIVect3 f5C[2];
    VISpellEvent *event;        // 0x74
    VIParticleEmitter *emitter; // 0x78
    VIParticleEmitter *secondEmitter;   // 0x7C
    VIMotifBlender *blender;    // 0x80
    int attractor;              // 0x84
    float attraction;           // 0x88
    int actor;                  // 0x8C: -1 for none
    int secondActor;            // 0x90
    int unknown94[2];
    float fade;                 // 0x9C
    float fA0;
    int unknownA4[3];
    long startTime;             // 0xB0
};

struct VISpellEventList {
    int unknown0;
    int count;                  // 0x04
    VISpellEvent *events;       // 0x08
};

struct VISpellEffect {
    int unknown0[6];
    VISpellEventList targetEvents;      // 0x18
    VISpellEventList otherEvents;       // 0x24
};

class VISpellEffectDriver;

class VILightning {
public:
    VILightning();
    ~VILightning();
    void SetLocation(const VIVect3 &from, const VIVect3 &to);
    void SetColor(const VIColor32F &color);
    void SetCharge(float charge);
    void SetMaxBranchCount(int count);
    void Update(int milliseconds);
    void Render(VIRaster &raster);
    float Charge() const;

    int unknown0[2208];
};

// Every matrix of this file is read by the number of its row: retail compares with the 3 of Row(transform, 3) in a switch.
static inline VIVect4 &Row(VIMatrix44 &m, int i) { return m.row[i]; }

class VISpellEventDriver : public VILNode {
public:
    VISpellEventDriver(VISpellEffectDriver *effect, VISpellEventList *list, int target, VIScene *scene);
    ~VISpellEventDriver();
    int NewSetAction(VISpellEvent *event);
    int NewPlayAttack(VISpellEvent *event);
    int NewFadeSprite(VISpellEvent *event);
    int ProcessFadeSprite(VISpellActiveEvent *active);
    int NewShakeCamera(VISpellEvent *event);
    int NewCreateEmitter(VISpellEvent *event);
    int NewCreateSound(VISpellEvent *event);
    int NewDestroySound(VISpellEvent *event);
    int NewCreateSprite(VISpellEvent *event);
    int NewDestroySprite(VISpellEvent *event);
    int NewSetEmitterMotif(VISpellEvent *event);
    int NewWait(VISpellEvent *event);
    int NewSetEmitterAttractor(VISpellEvent *event);
    int NewDestroyEmitter(VISpellEvent *event);
    int NewPlayTargetProjectile(VISpellEvent *event);
    int NewVibrateController(VISpellEvent *event);
    int NewPlayTargetInstant(VISpellEvent *event);
    int NewPlayTargetLightning(VISpellEvent *event);
    int ProcessCreateEmitter(VISpellActiveEvent *active, bool first);
    int ProcessCreateSound(VISpellActiveEvent *active, bool first);
    int ProcessCreateSprite(VISpellActiveEvent *active, bool first);
    int ProcessSetEmitterMotif(VISpellActiveEvent *active);
    int ProcessInactiveEvents();
    int ProcessProjectileEvent();
    int ProcessLightningEvent();
    int ProcessWaitEvent();
    int Process();
    int ParticleCount() const;
    VISpellActiveEvent *FindCreateEmitter(int id);
    VISpellActiveEvent *FindCreateSound(int id);
    VISpellActiveEvent *FindCreateSprite(int id);
    VISpellActiveEvent *FindSetEmitterMotif(int id, unsigned int name);
    int GetNodeTransform(int actor, VICSpriteNodeID node, VIMatrix44 &transform);

    VISpellEffectDriver *effect;    // 0x10
    VIScene *scene;             // 0x14
    int target;                 // 0x18
    int nextEvent;              // 0x1C
    VISpellActiveEvent *wait;    // 0x20
    VISpellActiveEvent *projectile;   // 0x24
    VILightning *f28;
    VILightning *f2C;
    VISpellActiveEvent *lightning;  // 0x30
    int action;                 // 0x34
    int triggers[4];            // 0x38
    VISpellEventList *events;   // 0x48
    VILList active;             // 0x4C
    VILList inactive;           // 0x58
};

class VISpellEffectDriver {
public:
    void Destroy();
    void NotifyActorWasDestroyed(int actor);
    VISpellEventDriver *AddSpellEventDriver(VISpellEventList *list, int target);

    VISpellEffect *effect;      // 0x00
    VIScene *scene;             // 0x04
    int caster;                 // 0x08
    int target;                 // 0x0C
    int numTargets;             // 0x10
    int targets[8];             // 0x14
    int unknown34[5];
    VILList drivers;            // 0x48
    void (*vibrate)(unsigned char, unsigned char, int, void *); // 0x54
    void *vibrateData;          // 0x58
    VICameraEffect *camera;     // 0x5C
    int player;                 // 0x60
    int shaken;                 // 0x64
};

VISpellActiveEvent::VISpellActiveEvent(VISpellEvent *e, VIScene *s)
{
    event = e;
    scene = s;
    emitter = 0;
    secondEmitter = 0;
    blender = 0;
    attractor = -1;
    actor = -1;
    secondActor = -1;
    f2C[0].Set(0.0f, 0.0f, 0.0f);
    f2C[1].Set(0.0f, 0.0f, 0.0f);
    f44[0].Set(0.0f, 0.0f, 0.0f);
    f44[1].Set(0.0f, 0.0f, 0.0f);
    f5C[0].Set(0.0f, 0.0f, 0.0f);
    f5C[1].Set(0.0f, 0.0f, 0.0f);
}

static inline void CopyRotation(VIMatrix33 &to, const VIMatrix44 &from)
{
    to.row[0][0] = from.row[0][0];
    to.row[0][1] = from.row[0][1];
    to.row[0][2] = from.row[0][2];
    to.row[1][0] = from.row[1][0];
    to.row[1][1] = from.row[1][1];
    to.row[1][2] = from.row[1][2];
    to.row[2][0] = from.row[2][0];
    to.row[2][1] = from.row[2][1];
    to.row[2][2] = from.row[2][2];
}

int VISpellEventDriver::ProcessCreateSprite(VISpellActiveEvent *active, bool first)
{
    VISpellEvent *event = active->event;
    if (target != -1 && first == true) {
        int actor = event->flags & 0x10000 ? effect->caster : target;
        if (event->flags & 0x20000)
            actor = effect->target;
        if (actor != -1) {
            VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(actor);
            if (sprite) {
                VIMatrix44 transform;
                VIVect3 hpr;
                if (sprite->type != VISPRITE_CSPRITE || (event->flags & 0xFFFF) == 0xFFFF)
                    scene->GetActorTransform(actor, transform);
                else
                    sprite->CalcSlotWorldTransform((VICSpriteNodeID)(event->flags & 0xFFFF), actor, *scene, transform);
                transform.ConvertToEulerZXY(hpr);
                scene->SetActorLocation(active->actor, VIVect3(Row(transform, 3).x, Row(transform, 3).y, Row(transform, 3).z));
                scene->SetActorHPR(active->actor, hpr);
            }
        }
    }
    if (first == true && event->f10 && (int)(scene->GetTime() - active->startTime) > event->f10) {
        active->Remove();
        delete active;
    }
    return 0;
}

int VISpellEventDriver::ProcessCreateSound(VISpellActiveEvent *active, bool first)
{
    VISpellEvent *event = active->event;
    if (target != -1 && first == true) {
        int actor = event->flags & 0x10000 ? effect->caster : target;
        if (event->flags & 0x20000)
            actor = effect->target;
        if (actor != -1) {
            VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(actor);
            if (sprite) {
                VIMatrix44 transform;
                VIMatrix33 rotation;
                if (sprite->type != VISPRITE_CSPRITE || (event->flags & 0xFFFF) == 0xFFFF)
                    scene->GetActorTransform(actor, transform);
                else
                    sprite->CalcSlotWorldTransform((VICSpriteNodeID)(event->flags & 0xFFFF), actor, *scene, transform);
                CopyRotation(rotation, transform);
                scene->SetActorLocation(active->actor, VIVect3(Row(transform, 3).x, Row(transform, 3).y, Row(transform, 3).z));
            }
        }
    }
    if (first == true && event->f10 && (int)(scene->GetTime() - active->startTime) > event->f10) {
        active->Remove();
        delete active;
    }
    return 0;
}

#define VI_2PI 6.2831853f

int VISpellEventDriver::ProcessCreateEmitter(VISpellActiveEvent *active, bool first)
{
    VIVect3 position;
    VIVect3 turned;
    VIMatrix44 spin;
    VISpellEvent *event = active->event;
    if (target != -1) {
        int actor;
        VICSprite *sprite;
        if (first == true) {
            actor = event->flags & 0x10000 ? effect->caster : target;
            if (event->flags & 0x20000)
                actor = effect->target;
            if (actor == -1)
                goto done;
            {
                sprite = (VICSprite *)scene->GetActorSpritePtr(actor);
                if (sprite) {
                    VIMatrix44 transform;
                    VIMatrix33 rotation;
                    if (sprite->type != VISPRITE_CSPRITE || (event->flags & 0xFFFF) == 0xFFFF)
                        scene->GetActorTransform(actor, transform);
                    else
                        sprite->CalcSlotWorldTransform((VICSpriteNodeID)(event->flags & 0xFFFF), actor, *scene, transform);
                    int axis = (event->flags >> 20) & 3;
                    if (axis) {
                        VIVect3 offset;
                        float angle = active->fade;
                        float amount = (float)sin(active->fA0) * 0.5f + 0.5f;
                        switch (axis) {
                        case 1:
                            spin.RotateHPR(VIVect3(0.0f, angle, 0.0f));
                            offset = VIVect3(event->scale + (event->f18 - event->scale) * amount, event->f24, 0.0f);
                            break;
                        case 2:
                            spin.RotateHPR(VIVect3(angle, 0.0f, 0.0f));
                            offset = VIVect3(0.0f, event->scale + (event->f18 - event->scale) * amount, event->f24);
                            break;
                        case 3:
                            spin.RotateHPR(VIVect3(0.0f, 0.0f, angle));
                            offset = VIVect3(event->f24, 0.0f, event->scale + (event->f18 - event->scale) * amount);
                            break;
                        }
                        spin.Mul(offset, turned);
                        active->fade += event->f20 * 2.0f * scene->particles.DeltaTime();
                        active->fA0 += event->f1C * scene->particles.DeltaTime();
                        if (active->fade > VI_2PI)
                            active->fade -= VI_2PI;
                        else if (active->fade < -VI_2PI)
                            active->fade += VI_2PI;
                        if (active->fA0 > VI_2PI)
                            active->fA0 -= VI_2PI;
                        else if (active->fA0 < -VI_2PI)
                            active->fA0 += VI_2PI;
                        transform.Mul(turned, position);
                    } else {
                        position = VIVect3(Row(transform, 3).x, Row(transform, 3).y, Row(transform, 3).z);
                    }
                    CopyRotation(rotation, transform);
                    active->emitter->SetLocation(position);
                    active->emitter->SetDirection(rotation);
                    active->emitter->Update();
                }
            }
        }
        if (active->attractor != -1) {
            actor = active->attractor & 0x10000 ? effect->caster : target;
            if (active->attractor & 0x20000)
                actor = effect->target;
            sprite = (VICSprite *)scene->GetActorSpritePtr(actor);
            if (sprite) {
                VIMatrix44 transform;
                if (sprite->type != VISPRITE_CSPRITE || (active->attractor & 0xFFFF) == 0xFFFF)
                    scene->GetActorTransform(actor, transform);
                else
                    sprite->CalcSlotWorldTransform((VICSpriteNodeID)(active->attractor & 0xFFFF), actor, *scene, transform);
                active->emitter->SetAttractor(VIVect3(Row(transform, 3).x, Row(transform, 3).y, Row(transform, 3).z), active->attraction);
            }
        } else {
            active->emitter->ClearAttractor();
        }
    }
done:
    if (first == true && event->f10 && (int)(scene->GetTime() - active->startTime) > event->f10) {
        active->Remove();
        inactive.AddTail(active);
    }
    return 0;
}

int VISpellEventDriver::ProcessLightningEvent()
{
    VIVect3 first;
    VIVect3 second;
    VIMatrix44 transform;
    VIVect3 from[2];
    VIVect3 to;
    int alive[2] = { 1, 1 };
    VIRaster *raster = scene->raster;
    VISpellEvent *event = lightning->event;
    int source = lightning->actor;
    if (target == -1 || source == -1) {
        alive[0] = 0;
        alive[1] = 0;
    } else {
        if (!scene->GetActorSpritePtr(target))
            return -1;
        switch ((unsigned char)event->value) {
        case 0:
            GetNodeTransform(source, (VICSpriteNodeID)0, transform);
            from[0] = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            break;
        case 1:
            GetNodeTransform(source, (VICSpriteNodeID)1, transform);
            from[0] = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            break;
        case 2:
            GetNodeTransform(source, (VICSpriteNodeID)0, transform);
            first = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            GetNodeTransform(source, (VICSpriteNodeID)1, transform);
            second = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            from[0] = first;
            from[0] += second;
            from[0] *= 0.5f;
            break;
        case 3:
            GetNodeTransform(source, (VICSpriteNodeID)0, transform);
            from[0] = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            GetNodeTransform(source, (VICSpriteNodeID)1, transform);
            from[1] = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
            break;
        }
        GetNodeTransform(target, (VICSpriteNodeID)0, transform);
        first = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
        GetNodeTransform(target, (VICSpriteNodeID)1, transform);
        second = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
        to = first;
        to += second;
        to *= 0.5f;
        if (!f28)
            f28 = new VILightning;
        if ((unsigned char)event->value == 3 && !f2C)
            f2C = new VILightning;
        if ((int)(scene->GetTime() - lightning->startTime) <= event->flags) {
            f28->SetCharge(1.0f);
            if (f2C)
                f2C->SetCharge(1.0f);
        }
        f28->SetColor(VIColor32F(event->scale, event->f18, event->f1C, 1.0f));
        f28->SetLocation(from[0], to);
        f28->SetMaxBranchCount(event->f10);
        f28->Update((int)(scene->particles.DeltaTime() * 1000.0f));
        f28->Render(*raster);
        alive[0] = f28->Charge() > 0.0f;
        if (f2C) {
            f2C->SetColor(VIColor32F(event->scale, event->f18, event->f1C, 1.0f));
            f2C->SetLocation(from[1], to);
            f2C->SetMaxBranchCount(event->f10);
            f2C->Update((int)(scene->particles.DeltaTime() * 1000.0f));
            f2C->Render(*raster);
            alive[1] = f2C->Charge() > 0.0f;
        }
    }
    if ((int)(scene->GetTime() - lightning->startTime) > event->flags && (!alive[0] || !alive[1])) {
        lightning->actor = -1;
        delete lightning;
        lightning = 0;
        if (f28) {
            delete f28;
            f28 = 0;
        }
        if (f2C) {
            delete f2C;
            f2C = 0;
        }
    }
    return 0;
}

// from -1 to 1, mostly near 0
static inline float RandomSpread()
{
    int a = rand();
    int b = rand();
    return ((float)a - (float)b) * (1.0f / 2147483648.0f);
}


// The spell that is on its way: where it is, how its particles, lights and models lie round it, and its end.
int VISpellEventDriver::ProcessProjectileEvent()
{
    VIMatrix44 transform;
    VIMatrix44 spin;
    VIVect3 to;
    VIVect3 first;
    VIVect3 second;
    VIVect3 goal;
    VIVect3 direction;
    VIVect3 firstOffset;
    VIVect3 secondOffset;
    float scale = 0.0f;
    VIVect3 side;
    VIVect3 up(0.0f, 1.0f, 0.0f);
    VIVect3 ahead;
    int done = 0;
    float left;
    float now;
    VISpellActiveEvent *active = projectile;
    if (target == -1) {
        done = 1;
    } else {
        if (!scene->GetActorSpritePtr(target))
            return -1;
        GetNodeTransform(target, (VICSpriteNodeID)4, transform);
        first = goal = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
        to = active->f14;
        to -= goal;
        float total = (goal - active->f20).Magnitude();
        left = to.Magnitude();
        direction = goal;
        direction -= active->f14;
        ahead = direction;
        side = up ^ ahead;
        up = ahead ^ side;
        side.Normalize();
        up.Normalize();
        ahead.Normalize();
        Row(transform, 0).Set(side.x, side.y, side.z, 0.0f);
        Row(transform, 1).Set(up.x, up.y, up.z, 0.0f);
        Row(transform, 2).Set(ahead.x, ahead.y, ahead.z, 0.0f);
        scale = left * 0.6f <? 1.0f;
        Row(transform, 3)[0] = active->f14.x;
        Row(transform, 3)[1] = active->f14.y;
        Row(transform, 3)[2] = active->f14.z;
        Row(transform, 3).w = 1.0f;
        switch ((active->event->flags >> 8) & 15) {
        case 0:
            if (!active->secondEmitter && active->secondActor < 0) {
                first = active->f14;
            } else {
                firstOffset = active->f2C[0];
                secondOffset = active->f2C[1];
                firstOffset *= scale;
                secondOffset *= scale;
                transform.Mul(firstOffset, first);
                transform.Mul(secondOffset, second);
            }
            break;
        case 1:
            spin.RotateHPR(VIVect3(0.0f, 0.0f, active->fade));
            active->fade += active->event->f1C * 5.0f * scene->particles.DeltaTime();
            if (active->secondEmitter || active->secondActor >= 0) {
                first = active->f2C[0];
                second = active->f2C[1];
                first *= scale;
                second *= scale;
                spin.Mul(first, firstOffset);
                spin.Mul(second, secondOffset);
                transform.Mul(firstOffset, first);
                transform.Mul(secondOffset, second);
            } else {
                active->fA0 += scene->particles.DeltaTime() * 3.0f;
                active->fA0 = active->event->f18 <? active->fA0;
                first.Set(0.0f, 0.0f, 0.0f);
                first[0] = active->fA0 * scale;
                spin.Mul(first, second);
                transform.Mul(second, first);
            }
            break;
        case 2:
            if (active->secondEmitter || active->secondActor >= 0) {
                if (active->fade >= 1.0f) {
                    active->f44[0] = active->f5C[0];
                    active->f44[1] = active->f5C[1];
                    active->f5C[0].x = active->f2C[0].x + RandomSpread() * 0.2f;
                    active->f5C[0].y = active->f2C[0].y + RandomSpread() * 0.2f;
                    active->f5C[0].z = active->f2C[0].z + RandomSpread() * 0.05f;
                    active->f5C[1].x = active->f2C[1].x + RandomSpread() * 0.2f;
                    active->f5C[1].y = active->f2C[1].y + RandomSpread() * 0.2f;
                    active->f5C[1].z = active->f2C[1].z + RandomSpread() * 0.05f;
                    active->f5C[0] *= active->event->f18;
                    active->f5C[1] *= active->event->f18;
                    active->fade = 0.0f;
                }
                firstOffset = active->f5C[0];
                firstOffset -= active->f44[0];
                firstOffset *= active->fade;
                firstOffset += active->f44[0];
                firstOffset *= scale;
                secondOffset = active->f5C[1];
                secondOffset -= active->f44[1];
                secondOffset *= active->fade;
                secondOffset += active->f44[1];
                secondOffset *= scale;
                active->fade += scene->particles.DeltaTime() * 15.0f;
                transform.Mul(firstOffset, first);
                transform.Mul(secondOffset, second);
            } else {
                if (active->fade >= 1.0f) {
                    active->f44[0] = active->f5C[0];
                    active->f5C[0].x = RandomSpread() * 0.2f;
                    active->f5C[0].y = RandomSpread() * 0.2f;
                    active->f5C[0].z = RandomSpread() * 0.05f;
                    active->f5C[0] *= active->event->f18;
                    active->fade = 0.0f;
                }
                second = active->f5C[0];
                second -= active->f44[0];
                second *= active->fade;
                second += active->f44[0];
                second *= scale;
                active->fade += scene->particles.DeltaTime() * 15.0f;
                transform.Mul(second, first);
            }
            break;
        case 3: {
            if (active->secondEmitter || active->secondActor >= 0) {
                firstOffset = active->f2C[0];
                secondOffset = active->f2C[1];
                firstOffset *= scale;
                secondOffset *= scale;
                transform.Mul(firstOffset, first);
                transform.Mul(secondOffset, second);
            } else {
                first = active->f14;
            }
            float height = sinf((active->f14 - active->f20).Magnitude() / total * 3.1415926f) * total;
            float flat = 1.0f / active->event->scale;
            height *= flat * flat;
            height *= total;
            first.y += height;
            second.y += height;
            break;
        }
        }
        if (active->emitter) {
            active->emitter->SetLocation(first);
            active->emitter->SetDirection(direction);
            active->emitter->Update();
        }
        if (active->secondEmitter) {
            active->secondEmitter->SetLocation(second);
            active->secondEmitter->SetDirection(direction);
            active->secondEmitter->Update();
        }
        {
            VIMatrix44 look;
            VIVect3 hpr;
            if (active->actor != -1 || active->secondActor != -1) {
                VIVect3 side;
                VIVect3 up(0.0f, 1.0f, 0.0f);
                VIVect3 ahead;
                if (((active->event->flags >> 8) & 15) == 3) {
                    VIVect3 next;
                    ahead = direction;
                    ahead.Normalize();
                    ahead *= active->event->scale;
                    ahead *= scene->particles.DeltaTime();
                    ahead *= 2.0f;
                    next = active->f14 + ahead;
                    float height = sinf((next - active->f20).Magnitude() / total * 3.1415926f) * total;
                    float flat = 1.0f / active->event->scale;
                    height *= flat * flat;
                    height *= total;
                    next.y += height;
                    ahead = next - first;
                } else {
                    ahead = direction;
                }
                side = up ^ ahead;
                up = ahead ^ side;
                side.Normalize();
                up.Normalize();
                ahead.Normalize();
                look.Identity();
                Row(look, 0)[0] = side.x;
                Row(look, 0)[1] = side.y;
                Row(look, 0)[2] = side.z;
                Row(look, 1)[0] = up.x;
                Row(look, 1)[1] = up.y;
                Row(look, 1)[2] = up.z;
                Row(look, 2)[0] = ahead.x;
                Row(look, 2)[1] = ahead.y;
                Row(look, 2)[2] = ahead.z;
                look.ConvertToEulerZXY(hpr);
            }
            if (active->actor >= 0)
                scene->SetActorTransform(active->actor, hpr, 1.0f, first);
            if (active->secondActor >= 0)
                scene->SetActorTransform(active->secondActor, hpr, 1.0f, second);
        }
        direction.Normalize();
        direction *= active->event->scale;
        direction *= scene->particles.DeltaTime();
        active->f14 += direction;
        to = active->f14;
        to -= goal;
        now = to.Magnitude();
    }
    if (done == 1 || (now >= left && now < 3.0f)) {
        inactive.AddTail(active);
        projectile = 0;
    }
    return 0;
}

// for a matrix that only turns and moves
static inline void Invert(VIMatrix44 &to, const VIMatrix44 &from)
{
    to.Transpose(from);
    to.row[3][0] = -(to.row[0][3] * to.row[0][0] + to.row[1][3] * to.row[1][0] + to.row[2][3] * to.row[2][0]);
    to.row[3][1] = -(to.row[0][3] * to.row[0][1] + to.row[1][3] * to.row[1][1] + to.row[2][3] * to.row[2][1]);
    to.row[3][2] = -(to.row[0][3] * to.row[0][2] + to.row[1][3] * to.row[1][2] + to.row[2][3] * to.row[2][2]);
    to.row[0][3] = 0.0f;
    to.row[1][3] = 0.0f;
    to.row[2][3] = 0.0f;
}

int VISpellEventDriver::NewPlayTargetProjectile(VISpellEvent *event)
{
    VIMatrix44 transform;
    VIMatrix44 inverse;
    VIVect3 first;
    VIVect3 second;
    VIVect3 middle;
    VISpellEventDriver *driver;
    for (int i = 0; i < effect->numTargets + 1; i++) {
        driver = 0;
        if (event->id & 1 && i == 0)
            driver = effect->AddSpellEventDriver(&effect->effect->targetEvents, effect->target);
        if (event->id & 2 && i != 0)
            driver = effect->AddSpellEventDriver(&effect->effect->otherEvents, effect->targets[i - 1]);
        if (target != -1 && driver) {
            VISpellActiveEvent *created = new VISpellActiveEvent(event, scene);
            created->startTime = scene->GetTime();
            VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(target);
            if (sprite && sprite->type == VISPRITE_CSPRITE && (event->flags >> 12) & 1) {
                VICSprite *holder = (VICSprite *)scene->GetActorSpritePtr(target);
                if (!holder)
                    return -1;
                int held = -1;
                if (holder->ItemHasProjectile(VICSPRITE_SLOT_0))
                    held = holder->GetItemProjectile(VICSPRITE_SLOT_0);
                else if (holder->items[1].projectile != -1)
                    held = holder->items[1].projectile;
                if (held >= 0) {
                    created->actor = scene->CreateActor(VIVect3(0.0f, -8000.0f, 0.0f), VIVect3(0.0f, 0.0f, 0.0f), 1.0f, held);
                    scene->SetActorCollideable(created->actor, 0);
                }
            }
            if (event->value >= 0) {
                created->emitter = new VIParticleEmitter;
                VIParticleSystem *system = &scene->particles;
                created->emitter->Create(system, system->ParticleDefinition(event->value));
            }
            switch ((event->flags >> 8) & 15) {
            case 0:
                break;
            case 1:
                if ((event->flags & 0xFF) == 3)
                    created->fade = 0.0f;
                else
                    created->fade = rand() * 0.00018702075f;
                created->fA0 = 0.0f;
                break;
            case 2:
                created->fade = 1.0f;
                break;
            }
            if (sprite->type != VISPRITE_CSPRITE) {
                created->f14 = scene->GetActorLocation(target);
                created->f5C[0].Set(0.0f, 0.0f, 0.0f);
            } else {
                switch ((unsigned char)event->flags) {
                case 0:
                    GetNodeTransform(target, (VICSpriteNodeID)0, transform);
                    created->f14 = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    created->f5C[0].Set(0.0f, 0.0f, 0.0f);
                    break;
                case 1:
                    GetNodeTransform(target, (VICSpriteNodeID)1, transform);
                    created->f14 = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    created->f5C[0].Set(0.0f, 0.0f, 0.0f);
                    break;
                case 2:
                    GetNodeTransform(target, (VICSpriteNodeID)0, transform);
                    first = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    GetNodeTransform(target, (VICSpriteNodeID)1, transform);
                    second = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    created->f14 = first;
                    created->f14 += second;
                    created->f14 *= 0.5f;
                    created->f5C[0].Set(0.0f, 0.0f, 0.0f);
                    break;
                case 3:
                    GetNodeTransform(target, (VICSpriteNodeID)0, transform);
                    first = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    GetNodeTransform(target, (VICSpriteNodeID)1, transform);
                    second = VIVect3(Row(transform, 3)[0], Row(transform, 3)[1], Row(transform, 3)[2]);
                    created->f14 = first;
                    created->f14 += second;
                    created->f14 *= 0.5f;
                    scene->GetActorTransform(target, transform);
                    Invert(inverse, transform);
                    inverse.Mul(first, created->f2C[0]);
                    inverse.Mul(second, created->f2C[1]);
                    inverse.Mul(created->f14, middle);
                    created->f2C[0] -= middle;
                    created->f2C[1] -= middle;
                    if ((event->flags >> 12) & 1) {
                        VICSprite *holder = (VICSprite *)scene->GetActorSpritePtr(target);
                        if (!holder)
                            return -1;
                        int held = -1;
                        if (holder->ItemHasProjectile(VICSPRITE_SLOT_0))
                            held = holder->GetItemProjectile(VICSPRITE_SLOT_0);
                        else if (holder->items[1].projectile != -1)
                            held = holder->items[1].projectile;
                        if (held >= 0) {
                            created->secondActor = scene->CreateActor(VIVect3(0.0f, -8000.0f, 0.0f), VIVect3(0.0f, 0.0f, 0.0f), 1.0f, held);
                            scene->SetActorCollideable(created->secondActor, 0);
                        }
                    }
                    if (event->value >= 0) {
                        created->secondEmitter = new VIParticleEmitter;
                        VIParticleSystem *system = &scene->particles;
                        created->secondEmitter->Create(system, system->ParticleDefinition(event->value));
                    }
                    created->f5C[0] = created->f2C[0];
                    created->f5C[1] = created->f2C[1];
                    break;
                }
            }
            created->f20 = created->f14;
            driver->projectile = created;
        }
    }
    return 0;
}
