// VISpellEventDriver and VISpellEffectDriver: what a spell's events start and stop. The classes are partial.
#include "vimath.h"

extern "C" int VIHashResourceID(const char *name);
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

    int HasTripped(int trigger);
};

class VICSprite : public VIHSprite {
public:
    int IsActionComplete(int action);
    int SetAction(VICSpriteAnimID action, VIScene &scene);
    int SetAttackAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetAttackAltAction(VICSpriteAttachSlot slot, VIScene &scene);
    int SetWeaponTrail(int definition, VIColor32F &color);
    int CalcSlotWorldTransform(VICSpriteNodeID node, int actor, VIScene &scene, VIMatrix44 &transform);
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
    int unknown20[3];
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
    ~VILightning();
};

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
    int unknown34;
    long startTime;             // 0x38
    int castTime;               // 0x40
    int hitTime;                // 0x44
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

int VISpellEventDriver::NewSetAction(VISpellEvent *event)
{
    if (target == -1)
        return 0;
    VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(target);
    if (sprite) {
    if (sprite->type != VISPRITE_CSPRITE) {
        action = -1;
        triggers[0] = -1;
        triggers[1] = -1;
        triggers[2] = -1;
        triggers[3] = -1;
        return -1;
    }
    action = sprite->SetAction((VICSpriteAnimID)event->id, *scene);
    triggers[0] = -1;
    triggers[1] = -1;
    triggers[2] = -1;
    triggers[3] = -1;
    sprite->FindTrigger(VIHashResourceID("Spell FX 1"), triggers[0]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 2"), triggers[1]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 3"), triggers[2]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 4"), triggers[3]);
    if (triggers[0] != -1)
        sprite->ResetTrigger(triggers[0]);
    if (triggers[1] != -1)
        sprite->ResetTrigger(triggers[1]);
    if (triggers[2] != -1)
        sprite->ResetTrigger(triggers[2]);
    if (triggers[3] != -1)
        sprite->ResetTrigger(triggers[3]);
    }
    return 0;
}

int VISpellEventDriver::NewPlayAttack(VISpellEvent *event)
{
    if (target == -1)
        return 0;
    VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(target);
    if (sprite) {
        if (sprite->type != VISPRITE_CSPRITE) {
            action = -1;
            triggers[0] = -1;
            triggers[1] = -1;
            triggers[2] = -1;
            triggers[3] = -1;
            return -1;
        }
        switch (event->id) {
        case 0:
            action = sprite->SetAttackAction(VICSPRITE_SLOT_0, *scene);
            break;
        case 1:
            action = sprite->SetAttackAction(VICSPRITE_SLOT_1, *scene);
            break;
        case 2:
            action = sprite->SetAttackAltAction(VICSPRITE_SLOT_0, *scene);
            break;
        case 3:
            action = sprite->SetAttackAltAction(VICSPRITE_SLOT_1, *scene);
            break;
        }
        VIColor32F color(event->scale, event->f18, event->f1C, 1.0f);
        sprite->SetWeaponTrail(event->value, color);
        triggers[0] = -1;
        triggers[1] = -1;
        triggers[2] = -1;
        triggers[3] = -1;
    sprite->FindTrigger(VIHashResourceID("Spell FX 1"), triggers[0]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 2"), triggers[1]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 3"), triggers[2]);
    sprite->FindTrigger(VIHashResourceID("Spell FX 4"), triggers[3]);
    if (triggers[0] != -1)
        sprite->ResetTrigger(triggers[0]);
    if (triggers[1] != -1)
        sprite->ResetTrigger(triggers[1]);
    if (triggers[2] != -1)
        sprite->ResetTrigger(triggers[2]);
    if (triggers[3] != -1)
        sprite->ResetTrigger(triggers[3]);
    }
    return 0;
}

int VISpellEventDriver::NewShakeCamera(VISpellEvent *event)
{
    if (effect->player != target)
        return 0;
    VICameraEffect *camera = effect->camera;
    if (!camera)
        return 0;
    effect->shaken = 1;
    unsigned char speed = event->value;
    unsigned int shake = event->id & 0x10000;
    unsigned int terp = (event->id & 0x20000) > 0;
    float amount = event->scale;
    float from = event->f18;
    float to = event->f1C;
    if (shake) {
        switch (speed) {
        case 0:
            camera->Shake(VICameraEffect::SPEED_0, 0.0f);
            break;
        case 1:
            camera->Shake(VICameraEffect::SPEED_1, amount);
            break;
        case 2:
            camera->Shake(VICameraEffect::SPEED_2, amount);
            break;
        case 3:
            camera->Shake(VICameraEffect::SPEED_3, amount);
            break;
        }
    }
    if (terp)
        camera->ShakeTerp(from, to);
    return 0;
}

int VISpellEventDriver::NewCreateEmitter(VISpellEvent *event)
{
    VISpellActiveEvent *created = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    created->startTime = scene->GetTime();
    created->emitter = new (operator new(sizeof(VIParticleEmitter))) VIParticleEmitter;
    VIParticleSystem *system = &scene->particles;
    created->emitter->Create(system, system->ParticleDefinition(event->value));
    active.AddTail(created);
    created->fade = created->fA0 = 0.0f;
    return 0;
}

int VISpellEventDriver::NewCreateSound(VISpellEvent *event)
{
    if (target == -1)
        return 0;
    VISpellActiveEvent *created = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    created->startTime = scene->GetTime();
    created->actor = scene->CreateActor(VIVect3(0.0f, 0.0f, 0.0f), VIVect3(0.0f, 0.0f, 0.0f), event->scale, event->value);
    VISoundSprite *sprite = (VISoundSprite *)scene->GetActorSpritePtr(created->actor);
    sprite->EnablePan((event->flags >> 18) & 1);
    if (event->flags & 0x80000)
        sprite->SetAttenuationMode(VISoundSprite::ATTENUATE_1);
    else if (event->flags & 0x100000)
        sprite->SetAttenuationMode(VISoundSprite::ATTENUATE_2);
    else
        sprite->SetAttenuationMode(VISoundSprite::ATTENUATE_0);
    active.AddTail(created);
    ProcessCreateSound(created, true);
    return 0;
}

VISpellActiveEvent *VISpellEventDriver::FindCreateEmitter(int id)
{
    for (VISpellActiveEvent *node = (VISpellActiveEvent *)active.head; node->next; node = (VISpellActiveEvent *)node->next) {
        if (node->event->id == id && node->event->type == 3)
            return node;
    }
    return 0;
}

VISpellActiveEvent *VISpellEventDriver::FindCreateSound(int id)
{
    for (VISpellActiveEvent *node = (VISpellActiveEvent *)active.head; node->next; node = (VISpellActiveEvent *)node->next) {
        if (node->event->id == id && node->event->type == 11)
            return node;
    }
    return 0;
}

VISpellActiveEvent *VISpellEventDriver::FindCreateSprite(int id)
{
    for (VISpellActiveEvent *node = (VISpellActiveEvent *)active.head; node->next; node = (VISpellActiveEvent *)node->next) {
        if (node->event->id == id && node->event->type == 9)
            return node;
    }
    return 0;
}

#ifdef NONMATCHING
// 134/173: retail tests the material in v0 before it copies it, and goes to the first return -1.
int VISpellEventDriver::NewFadeSprite(VISpellEvent *event)
{
    int index;
    int palette;
    VIRaster *raster = scene->raster;
    VISpellActiveEvent *found = FindCreateSprite(event->id);
    if (!found) {
        return -1;
    }
    VISpellActiveEvent *created = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    created->startTime = scene->GetTime();
    index = scene->GetActorSprite(found->actor);
    VISprite *sprite = scene->Sprite(index);
    if (sprite->type == VISPRITE_SIMPLE) {
        scene->SetActorSprite(found->actor, scene->CopySprite(index, 0));
        sprite = scene->GetActorSpritePtr(found->actor);
        palette = raster->CopyMaterialPal(((VISimpleSprite *)sprite)->GetMaterialPal(), 0);
        ((VISimpleSprite *)sprite)->SetMaterialPal(palette, *scene->dictionary, *raster);
    } else {
        int attach = ((VIHSprite *)sprite)->GetFirstAttach();
        if (attach < 0)
            return -1;
        int part = ((VIHSprite *)sprite)->GetAttachSprite(attach);
        int node = ((VIHSprite *)sprite)->GetAttachNode(attach);
        if (part < 0 || node < 0)
            return -1;
        part = scene->CopySprite(part, 0);
        ((VIHSprite *)sprite)->Detach(attach, *scene);
        ((VIHSprite *)sprite)->Attach(part, node, *scene);
        sprite = scene->Sprite(part);
        palette = raster->CopyMaterialPal(((VISimpleSprite *)sprite)->GetMaterialPal(), 0);
        ((VISimpleSprite *)sprite)->SetMaterialPal(palette, *scene->dictionary, *raster);
    }
    VIMaterial *material = scene->raster->GetMaterialPalEntry(palette, 0);
    if (!material)
        return -1;
    VIColor32 color;
    color = material->GetLayerColor(0);
    created->fade = color.a * (1.0f / 255.0f);
    active.AddTail(created);
    return 0;
}
#endif

int VISpellEventDriver::ProcessFadeSprite(VISpellActiveEvent *active)
{
    VISpellEvent *event = active->event;
    VIRaster *raster = scene->raster;
    float alpha;
    if ((int)(scene->GetTime() - active->startTime) > event->value) {
        alpha = event->scale;
    } else {
        alpha = (float)(scene->GetTime() - active->startTime) / event->value;
        float from = active->fade;
        alpha = from + (event->scale - from) * alpha;
        alpha = alpha >? 0.0f;
        alpha = alpha <? 1.0f;
    }
    VISpellActiveEvent *found = FindCreateSprite(event->id);
    if (found) {
        VISprite *sprite = scene->Sprite(scene->GetActorSprite(found->actor));
        int palette;
        if (sprite->type == VISPRITE_SIMPLE) {
            palette = ((VISimpleSprite *)sprite)->GetMaterialPal();
        } else {
            VIHSprite *whole = (VIHSprite *)sprite;
            palette = ((VISimpleSprite *)scene->Sprite(whole->GetAttachSprite(whole->GetFirstAttach())))->GetMaterialPal();
        }
        VIMaterial *material = raster->GetMaterialPalEntry(palette, 0);
        if (material) {
            VIColor32 color;
            color = material->GetLayerColor(0);
            color.a = (unsigned char)(alpha * 255.0f);
            material->SetLayerColor(0, color);
        }
    }
    if ((int)(scene->GetTime() - active->startTime) > event->value) {
        active->Remove();
        delete active;
    }
    return 0;
}

VISpellActiveEvent *VISpellEventDriver::FindSetEmitterMotif(int id, unsigned int name)
{
    for (VISpellActiveEvent *node = (VISpellActiveEvent *)active.head; node->next; node = (VISpellActiveEvent *)node->next) {
        if (node->event->type == 6 && node->event->id == id && node->blender->Motif()->NameHash() == name)
            return node;
    }
    return 0;
}

int VISpellEventDriver::NewDestroySound(VISpellEvent *event)
{
    VISpellActiveEvent *found = FindCreateSound(event->id);
    if (found) {
        found->Remove();
        delete found;
    }
    return 0;
}

int VISpellEventDriver::NewDestroySprite(VISpellEvent *event)
{
    VISpellActiveEvent *found = FindCreateSprite(event->id);
    if (found) {
        found->Remove();
        delete found;
    }
    return 0;
}

int VISpellEventDriver::NewCreateSprite(VISpellEvent *event)
{
    if (target == -1)
        return 0;
    VISpellActiveEvent *created = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    created->startTime = scene->GetTime();
    int index;
    if (scene->Sprite(event->value)->type == VISPRITE_HSPRITE) {
        index = scene->CopySprite(event->value, 0);
        if (index < 0)
            return -1;
    } else {
        index = event->value;
    }
    VIHSprite *sprite = (VIHSprite *)scene->Sprite(index);
    if (sprite->type == VISPRITE_HSPRITE) {
        sprite->EraseAllPlay(*scene);
        if (event->flags & 0x40000)
            sprite->AddPlay(sprite->animation, VIPLAYBACK_ONCE, *scene);
        else if (event->flags & 0x80000)
            sprite->AddPlay(sprite->animation, VIPLAYBACK_LOOP, *scene);
        else
            sprite->AddPlay(sprite->animation, *scene);
    }
    created->actor = scene->CreateActor(VIVect3(0.0f, 0.0f, 0.0f), VIVect3(0.0f, 0.0f, 0.0f), 1.0f, index);
    scene->SetActorCollideable(created->actor, 0);
    scene->GetActorSpritePtr(created->actor);
    active.AddTail(created);
    ProcessCreateSprite(created, true);
    return 0;
}

int VISpellEventDriver::NewSetEmitterMotif(VISpellEvent *event)
{
    VISpellActiveEvent *creator = FindCreateEmitter(event->id);
    if (!creator)
        return -1;
    VISpellActiveEvent *created = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    created->startTime = scene->GetTime();
    VISpellActiveEvent *old = FindSetEmitterMotif(event->id, event->value);
    if (old) {
        created->blender = old->blender;
        created->fade = created->blender->Factor();
        old->blender = 0;
        old->Remove();
        inactive.AddTail(old);
    } else {
        created->blender = new (operator new(sizeof(VIMotifBlender))) VIMotifBlender;
        creator->emitter->LinkMotifBlender(event->value, *created->blender);
        created->fade = 0.0f;
    }
    active.AddTail(created);
    return 0;
}

int VISpellEventDriver::NewVibrateController(VISpellEvent *event)
{
    if (effect->player != target)
        return 0;
    if (effect->vibrate) {
        unsigned char left = 100;
        unsigned char right = 1;
        int time = 0;
        switch (event->id) {
        case 0:
            right = event->value;
            left = event->flags;
            time = event->f10;
            break;
        case 1:
            left = 80;
            time = 200;
            break;
        case 2:
            left = 220;
            time = 140;
            break;
        }
        effect->vibrate(right, left, time, effect->vibrateData);
    }
    return 0;
}

int VISpellEventDriver::NewPlayTargetInstant(VISpellEvent *event)
{
    if (event->id & 1)
        effect->AddSpellEventDriver(&effect->effect->targetEvents, effect->target);
    if (event->id & 2) {
        for (int i = 0; i < effect->numTargets; i++)
            effect->AddSpellEventDriver(&effect->effect->otherEvents, effect->targets[i]);
    }
    return 0;
}

#ifdef NONMATCHING
// 93/95: two constants are set in the other order before the loop.
int VISpellEventDriver::NewPlayTargetLightning(VISpellEvent *event)
{
    VIVect3 from(0.0f, 0.0f, 0.0f);
    VIVect3 to(0.0f, 0.0f, 0.0f);
    VIVect3 unused(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < effect->numTargets + 1; i++) {
        VISpellEventDriver *driver = 0;
        if (event->id & 1 && i == 0)
            driver = effect->AddSpellEventDriver(&effect->effect->targetEvents, effect->target);
        if (event->id & 2 && i != 0)
            driver = effect->AddSpellEventDriver(&effect->effect->otherEvents, effect->targets[i - 1]);
        if (target != -1 && driver && !driver->lightning) {
            driver->lightning = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
            driver->lightning->actor = target;
            driver->lightning->startTime = scene->GetTime();
        }
    }
    return 0;
}
#endif

int VISpellEventDriver::ProcessSetEmitterMotif(VISpellActiveEvent *active)
{
    VISpellEvent *event = active->event;
    if ((int)(scene->GetTime() - active->startTime) > event->flags) {
        if (active->blender->Factor() != event->scale)
            active->blender->SetFactor(event->scale);
    } else {
        float factor = (float)(scene->GetTime() - active->startTime) / event->flags;
        float from = active->fade;
        factor = from + (event->scale - from) * factor;
        factor = factor >? 0.0f;
        factor = factor <? 1.0f;
        active->blender->SetFactor(factor);
    }
    if (!active->blender->Motif()) {
        active->Remove();
        delete active;
    }
    return 0;
}

int VISpellEventDriver::ProcessInactiveEvents()
{
    VILNode *next;
    for (VILNode *node = inactive.head; node->next; node = next) {
        next = node->next;
        VISpellActiveEvent *event = (VISpellActiveEvent *)node;
        if (event->emitter && event->emitter->ParticleCount() > 0) {
            if (event->event->type == 3)
                ProcessCreateEmitter(event, false);
        } else {
            event->Remove();
            delete event;
        }
    }
    return 0;
}

int VISpellEventDriver::ParticleCount() const
{
    int count = 0;
    VISpellActiveEvent *node;
    for (node = (VISpellActiveEvent *)active.head; node->next; node = (VISpellActiveEvent *)node->next)
        count += node->ParticleCount();
    for (node = (VISpellActiveEvent *)inactive.head; node->next; node = (VISpellActiveEvent *)node->next)
        count += node->ParticleCount();
    if (projectile)
        count += projectile->ParticleCount();
    return count;
}

VISpellEventDriver::VISpellEventDriver(VISpellEffectDriver *owner, VISpellEventList *list, int actor, VIScene *place)
{
    effect = owner;
    events = list;
    scene = place;
    target = actor;
    nextEvent = 0;
    wait = 0;
    projectile = 0;
    f28 = 0;
    f2C = 0;
    lightning = 0;
    action = -1;
    triggers[0] = -1;
    triggers[1] = -1;
    triggers[2] = -1;
    triggers[3] = -1;
}

int VISpellEventDriver::GetNodeTransform(int actor, VICSpriteNodeID node, VIMatrix44 &transform)
{
    if (actor == -1)
        return -1;
    VICSprite *sprite = (VICSprite *)scene->GetActorSpritePtr(actor);
    if (!sprite)
        return -1;
    if (sprite->type != VISPRITE_CSPRITE)
        scene->GetActorTransform(actor, transform);
    else
        sprite->CalcSlotWorldTransform(node, actor, *scene, transform);
    return 0;
}

void VISpellEffectDriver::Destroy()
{
    if (scene) {
        if (drivers.Length() && shaken)
            camera->Reset();
        shaken = 0;
        VISpellEventDriver *driver;
        while ((driver = (VISpellEventDriver *)drivers.RemHead()) != 0)
            delete driver;
        effect = 0;
        scene = 0;
        camera = 0;
        caster = -1;
        target = -1;
        numTargets = 0;
        for (int i = 0; i < 8; i++)
            targets[i] = -1;
    }
}

void VISpellEffectDriver::NotifyActorWasDestroyed(int actor)
{
    if (actor == player && camera)
        camera->Reset();
    if (caster == actor)
        caster = -1;
    if (target == actor)
        target = -1;
    for (int i = 0; i < numTargets; i++) {
        if (targets[i] == actor)
            targets[i] = -1;
    }
    for (VISpellEventDriver *driver = (VISpellEventDriver *)drivers.head; driver->next; driver = (VISpellEventDriver *)driver->next) {
        if (driver->target == actor)
            driver->target = -1;
    }
}

VISpellEventDriver *VISpellEffectDriver::AddSpellEventDriver(VISpellEventList *list, int actor)
{
    VISpellEventDriver *driver = new (operator new(sizeof(VISpellEventDriver))) VISpellEventDriver(this, list, actor, scene);
    drivers.AddTail(driver);
    return driver;
}

VISpellEventDriver::~VISpellEventDriver()
{
    VISpellActiveEvent *node;
    while ((node = (VISpellActiveEvent *)active.RemHead()) != 0)
        delete node;
    while ((node = (VISpellActiveEvent *)inactive.RemHead()) != 0)
        delete node;
    delete wait;
    delete projectile;
    delete f28;
    delete f2C;
}

// The next three are second copies (vispell_events.cpp, vispelleventdriver_destroy.cpp); retail expands them in Process.
int VISpellEventDriver::NewWait(VISpellEvent *event)
{
    wait = new (operator new(sizeof(VISpellActiveEvent))) VISpellActiveEvent(event, scene);
    wait->startTime = scene->GetTime();
    return 0;
}

int VISpellEventDriver::NewSetEmitterAttractor(VISpellEvent *event)
{
    VISpellActiveEvent *found = FindCreateEmitter(event->id);
    if (!found)
        return -1;
    found->attractor = event->value;
    found->attraction = event->scale;
    return 0;
}

int VISpellEventDriver::NewDestroyEmitter(VISpellEvent *event)
{
    VISpellActiveEvent *found = FindCreateEmitter(event->id);
    if (found) {
        found->Remove();
        inactive.AddTail(found);
    }
    return 0;
}

// Returns 0 when there is nothing left to do.
int VISpellEventDriver::Process()
{
    if (projectile) {
        ProcessProjectileEvent();
        if (projectile)
            return 1;
    }
    if (lightning)
        ProcessLightningEvent();
    if (wait)
        ProcessWaitEvent();
    ProcessInactiveEvents();
    VISpellActiveEvent *node = (VISpellActiveEvent *)active.head;
    while (node->next) {
        VISpellActiveEvent *following = (VISpellActiveEvent *)node->next;
        switch (node->event->type) {
        case 3:
            ProcessCreateEmitter(node, true);
            break;
        case 11:
            ProcessCreateSound(node, true);
            break;
        case 9:
            ProcessCreateSprite(node, true);
            break;
        case 6:
            ProcessSetEmitterMotif(node);
            break;
        case 14:
            ProcessFadeSprite(node);
            break;
        }
        node = following;
    }
    if (!wait && nextEvent < events->count) {
        VISpellEvent *event = &events->events[nextEvent];
        switch (event->type) {
        case 1:
            NewWait(event);
            break;
        case 2:
            NewSetAction(event);
            break;
        case 3:
            NewCreateEmitter(event);
            break;
        case 6:
            NewSetEmitterMotif(event);
            break;
        case 5:
            NewSetEmitterAttractor(event);
            break;
        case 4:
            NewDestroyEmitter(event);
            break;
        case 7:
            NewPlayTargetInstant(event);
            break;
        case 8:
            NewPlayTargetProjectile(event);
            break;
        case 11:
            NewCreateSound(event);
            break;
        case 12:
            NewDestroySound(event);
            break;
        case 9:
            NewCreateSprite(event);
            break;
        case 10:
            NewDestroySprite(event);
            break;
        case 13:
            NewPlayTargetLightning(event);
            break;
        case 14:
            NewFadeSprite(event);
            break;
        case 15:
            NewPlayAttack(event);
            break;
        case 16:
            NewVibrateController(event);
            break;
        case 17:
            NewShakeCamera(event);
            break;
        }
        nextEvent++;
    }
    if (nextEvent == events->count && !active.head->next && !inactive.head->next && !wait && !lightning)
        return 0;
    return 1;
}

int VISpellEventDriver::ProcessWaitEvent()
{
    if (wait) {
        switch (wait->event->id) {
        case 0:
            if (target == -1) {
                delete wait;
                wait = 0;
            } else {
                VISprite *sprite = scene->GetActorSpritePtr(target);
                if (sprite) {
                    if (sprite->type != VISPRITE_CSPRITE) {
                        delete wait;
                        wait = 0;
                    } else if (action == -1 || ((VICSprite *)sprite)->IsActionComplete(action)) {
                        delete wait;
                        wait = 0;
                    }
                } else {
                    delete wait;
                    wait = 0;
                }
            }
            break;
        case 1:
            if ((int)(scene->GetTime() - wait->startTime) > wait->event->value) {
                delete wait;
                wait = 0;
            }
            break;
        case 2:
            if ((int)(scene->GetTime() - effect->startTime) > effect->castTime) {
                delete wait;
                wait = 0;
            }
            break;
        case 3:
            if (target == -1) {
                delete wait;
                wait = 0;
            } else {
                VISprite *sprite = scene->GetActorSpritePtr(target);
                if (sprite) {
                    if (sprite->type != VISPRITE_CSPRITE) {
                        delete wait;
                        wait = 0;
                    } else {
                        int trigger = triggers[wait->event->value];
                        if (trigger != -1 && ((VIHSprite *)sprite)->HasTripped(trigger)) {
                            delete wait;
                            wait = 0;
                        }
                    }
                    if (wait && (int)(scene->GetTime() - wait->startTime) > wait->event->flags) {
                        delete wait;
                        wait = 0;
                    }
                } else {
                    delete wait;
                    wait = 0;
                }
            }
            break;
        case 4:
            if ((int)(scene->GetTime() - effect->startTime) > effect->hitTime) {
                delete wait;
                wait = 0;
            }
            break;
        }
        return 0;
    }
    return -1;
}
