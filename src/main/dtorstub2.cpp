// Destructors the compiler generates for classes that add nothing to destroy: stand-in declarations only.
// PC64: they lay the members out as the PS2 does, so here they would destroy the wrong places; the port needs the real classes.
void blockFree(void *p);
struct ListHead;
void listDestroy(ListHead *list);
struct ListHead {
    void *first;
    ~ListHead() { listDestroy(this); }
};

class Spell {
public:
    int f0;
    ListHead list;                                      // 0x04
    char pad8[0x14 - 0x8];
    void operator delete(void *p) { blockFree(p); }
    virtual ~Spell() {}
};
class SpellDiseaseShield : public Spell {
public:
    virtual void key();
};
class SpellHarmTouch : public Spell {
public:
    virtual void key();
};
class SpellBash : public Spell {
public:
    virtual void key();
};
class SpellMinorHealing : public Spell {
public:
    virtual void key();
};
class SpellAncestralCall : public Spell {
public:
    virtual void key();
};
class SpellLightningWeapons : public Spell {
public:
    virtual void key();
};
class SpellColdWeapons : public Spell {
public:
    virtual void key();
};
class SpellHolyShield : public Spell {
public:
    virtual void key();
};
class SpellHealing : public Spell {
public:
    virtual void key();
};
class SpellBlindingLight : public Spell {
public:
    virtual void key();
};
class SpellShieldBash : public Spell {
public:
    virtual void key();
};

void SpellDiseaseShield::key() {}
void SpellHarmTouch::key() {}
void SpellBash::key() {}
void SpellMinorHealing::key() {}
void SpellAncestralCall::key() {}
void SpellLightningWeapons::key() {}
void SpellColdWeapons::key() {}
void SpellHolyShield::key() {}
void SpellHealing::key() {}
void SpellBlindingLight::key() {}
void SpellShieldBash::key() {}
