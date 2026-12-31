// Destructors the compiler generates from the members of a class: stand-in declarations only.
// PC64: they lay the members out as the PS2 does, so here they would destroy the wrong places; the port needs the real classes.
void blockFree(void *p);
struct ListHead;
void listDestroy(ListHead *list);
struct ListHead {
    void *first;
    ~ListHead() { listDestroy(this); }
};
struct Light {
    char d[4];
    ~Light();
};
struct AnimationState {
    char d[4];
    ~AnimationState();
};

class GameObject {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~GameObject();                              // vtable pointer at 0x48
};
class Creature {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~Creature();
};
class Vehicle {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~Vehicle();
};
class Spell {
public:
    int f0;
    ListHead list;                                      // 0x04
    char pad8[0x14 - 0x8];
    void operator delete(void *p) { blockFree(p); }
    virtual void key();                                 // vtable pointer at 0x14
    virtual ~Spell() {}
};
class Projectile : public GameObject {
public:
    ListHead list;                                      // 0x4C
    virtual void key();
};
class AutoObject : public GameObject {
public:
    char pad4C[0x98 - 0x4C];
    AnimationState anim;                                // 0x98
    virtual void key();
};
class LavaVehicle : public Vehicle {
public:
    virtual void key();
};
class RainOfFireSpell : public GameObject {
public:
    char pad4C[0x6C - 0x4C];
    ListHead list6C;                                 // 0x6C
    Light light70;                                   // 0x70
    virtual void key();
};
class Soul : public Creature {
public:
    char pad4C[0x3C0 - 0x4C];
    ListHead list3C0;                                // 0x3C0
    ListHead list3C4;                                // 0x3C4
    virtual void key();
};
class SpellHateEffect : public Spell {
public:
    ListHead list18;                                 // 0x18
    ListHead list1C;                                 // 0x1C
    virtual void key();
};
class HateSoul : public Projectile {
public:
    char pad50[0x64 - 0x50];
    Light light64;                                   // 0x64
    virtual void key();
};
class AutoChest : public AutoObject {
public:
    virtual void key();
};
class AddParticle : public GameObject {
public:
    char pad4C[0x100 - 0x4C];
    Light light100;                                  // 0x100
    virtual void key();
};
class MummySnake : public GameObject {
public:
    ListHead list4C;                                 // 0x4C
    ListHead list50;                                 // 0x50
    virtual void key();
};
class UndeadKnightClone : public Creature {
public:
    char pad4C[0x9C0 - 0x4C];
    Light light9C0;                                  // 0x9C0
    virtual void key();
};
class LavaTractor : public LavaVehicle {
public:
    virtual void key();
};
class SpellDiseaseTrail : public Spell {
public:
    ListHead list18;                                 // 0x18
    virtual void key();
};
class DiseaseTrail : public GameObject {
public:
    char pad4C[0x5C - 0x4C];
    ListHead list5C;                                 // 0x5C
    virtual void key();
};
class DiseaseCloud : public GameObject {
public:
    ListHead list4C;                                 // 0x4C
    virtual void key();
};
class DarknessProjectile : public GameObject {
public:
    char pad4C[0x58 - 0x4C];
    Light light58;                                   // 0x58
    char pad5C[0xA4 - 0x5C];
    ListHead listA4;                                 // 0xA4
    ListHead listA8;                                 // 0xA8
    virtual void key();
};
class SpellConvertEnemy : public Spell {
public:
    ListHead list18;                                 // 0x18
    virtual void key();
};
class SpellConvertUndead : public Spell {
public:
    ListHead list18;                                 // 0x18
    virtual void key();
};
class SpellCyclone : public Spell {
public:
    ListHead list18;                                 // 0x18
    Light light1C;                                   // 0x1C
    virtual void key();
};
class SpellDiseaseEffect : public Spell {
public:
    ListHead list18;                                 // 0x18
    virtual void key();
};
class FireArrowProjectile : public Projectile {
public:
    char pad50[0x70 - 0x50];
    Light light70;                                   // 0x70
    virtual void key();
};
class ColdArrowProjectile : public Projectile {
public:
    char pad50[0x70 - 0x50];
    Light light70;                                   // 0x70
    virtual void key();
};
class PoisonArrowProjectile : public Projectile {
public:
    char pad50[0x70 - 0x50];
    Light light70;                                   // 0x70
    virtual void key();
};
class ExplodeArrowProjectile : public Projectile {
public:
    virtual void key();
};
class SpellCriticalHit : public Spell {
public:
    char pad18[0x1C - 0x18];
    Light light1C;                                   // 0x1C
    virtual void key();
};
class HolyStrike : public Projectile {
public:
    char pad50[0x54 - 0x50];
    ListHead list54;                                 // 0x54
    ListHead list58;                                 // 0x58
    virtual void key();
};
class PoisonRain : public GameObject {
public:
    char pad4C[0x64 - 0x4C];
    ListHead list64;                                 // 0x64
    virtual void key();
};
class SpellRangerCriticalHit : public Spell {
public:
    char pad18[0x1C - 0x18];
    Light light1C;                                   // 0x1C
    virtual void key();
};

void Spell::key() {}
void AutoObject::key() {}
void RainOfFireSpell::key() {}
void Soul::key() {}
void SpellHateEffect::key() {}
void HateSoul::key() {}
void AutoChest::key() {}
void AddParticle::key() {}
void MummySnake::key() {}
void UndeadKnightClone::key() {}
void LavaTractor::key() {}
void SpellDiseaseTrail::key() {}
void DiseaseTrail::key() {}
void DiseaseCloud::key() {}
void DarknessProjectile::key() {}
void SpellConvertEnemy::key() {}
void SpellConvertUndead::key() {}
void SpellCyclone::key() {}
void SpellDiseaseEffect::key() {}
void FireArrowProjectile::key() {}
void ColdArrowProjectile::key() {}
void PoisonArrowProjectile::key() {}
void ExplodeArrowProjectile::key() {}
void SpellCriticalHit::key() {}
void HolyStrike::key() {}
void PoisonRain::key() {}
void SpellRangerCriticalHit::key() {}
