// Destructors the compiler generates for classes that add nothing to destroy: stand-in declarations only.
void blockFree(void *p);
struct ListHead;
void listDestroy(ListHead *list);
struct ListHead {
    void *first;
    ~ListHead() { listDestroy(this); }
};

class GameObject {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~GameObject();
};
class Creature {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~Creature();
};
class AutoProp {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~AutoProp();
};
class Vehicle {
public:
    char pad[0x48];
    void operator delete(void *p) { blockFree(p); }
    virtual ~Vehicle();
};
class ParticleMorphEffect : public GameObject {
public:
    virtual void key();
};
class FrostStormIceShard : public GameObject {
public:
    virtual void key();
};
class BoltGoRound : public GameObject {
public:
    virtual void key();
};
class Spell {
public:
    int f0;
    ListHead list;                                      // 0x04
    char pad8[0x14 - 0x8];
    void operator delete(void *p) { blockFree(p); }
    virtual void key();
};
class GnomeNavigator : public Creature {
public:
    virtual void key();
};
class AntTrap : public AutoProp {
public:
    virtual void key();
};
class LavaTractor : public Vehicle {
public:
    virtual void key();
};
class LavaVehicle : public Vehicle {
public:
    virtual void key();
};
class Boat : public Vehicle {
public:
    virtual void key();
};

void ParticleMorphEffect::key() {}
void FrostStormIceShard::key() {}
void BoltGoRound::key() {}
void Spell::key() {}
void GnomeNavigator::key() {}
void AntTrap::key() {}
void LavaTractor::key() {}
void LavaVehicle::key() {}
void Boat::key() {}
