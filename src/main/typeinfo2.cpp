// type_info functions for classes whose bases retail saw without a key function: stand-in declarations only.
#ifdef FAYDARK_PC
#include <typeinfo>
using std::type_info;
#else
class type_info {
public:
    const char *name;
    virtual ~type_info();
};
#endif

class GameObject {
    virtual void key();
};
class Prop : public GameObject {
    virtual void key();
};
class Projectile : public GameObject {
    virtual void key();
};
class HateSoul : public Projectile {
    virtual void key();
};
class Spell {
    virtual void v() {}
};
class SpellCharge : public Spell {
    virtual void key();
};
class SpellDiseaseTrail : public Spell {
    virtual void key();
};
class SpellDiseaseShield : public Spell {
    virtual void key();
};
class SpellConvertEnemy : public Spell {
    virtual void key();
};
class SpellConvertUndead : public Spell {
    virtual void key();
};
class SpellCyclone : public Spell {
    virtual void key();
};
class Skill {
    virtual void key();
};
class SkillHarmTouch : public Skill {
    virtual void key();
};
class SpellDiseaseEffect : public Spell {
    virtual void key();
};
class FireArrowProjectile : public Projectile {
    virtual void key();
};
class ColdArrowProjectile : public Projectile {
    virtual void key();
};
class PoisonArrowProjectile : public Projectile {
    virtual void key();
};
class ExplodeArrowProjectile : public Projectile {
    virtual void key();
};
class SpellFireFlares : public Spell {
    virtual void key();
};
class SpellBash : public Spell {
    virtual void key();
};
class SpellBlessed : public Spell {
    virtual void key();
};
class SpellMinorHealing : public Spell {
    virtual void key();
};
class SpellAncestralCall : public Spell {
    virtual void key();
};
class SpellSummonSkeleton : public Spell {
    virtual void key();
};
class SpellLightningWeapons : public Spell {
    virtual void key();
};
class SpellFireWeapons : public Spell {
    virtual void key();
};
class SpellColdWeapons : public Spell {
    virtual void key();
};
class SpellCriticalHit : public Spell {
    virtual void key();
};
class SpellHolyShield : public Spell {
    virtual void key();
};
class SpellHealing : public Spell {
    virtual void key();
};
class SpellConeOfFrost : public Spell {
    virtual void key();
};
class SpellUndeadShield : public Spell {
    virtual void key();
};
class SpellSecondaryUndeadShield : public Spell {
    virtual void key();
};
class HolyStrike : public Projectile {
    virtual void key();
};
class SpellHammerOfWrath : public Spell {
    virtual void key();
};
class SpellConeOfFire : public Spell {
    virtual void key();
};
class SpellWizardBeam : public Spell {
    virtual void key();
};
class SpellRangerCriticalHit : public Spell {
    virtual void key();
};
class SpellShieldBash : public Spell {
    virtual void key();
};
class SpellPlanarSteelEffect : public Spell {
    virtual void key();
};

const std::type_info &pointerTypeProp() { return typeid(Prop *); }
void HateSoul::key() {}
void SkillHarmTouch::key() {}
void FireArrowProjectile::key() {}
void ColdArrowProjectile::key() {}
void PoisonArrowProjectile::key() {}
void ExplodeArrowProjectile::key() {}
void HolyStrike::key() {}
void GameObject::key() {}
