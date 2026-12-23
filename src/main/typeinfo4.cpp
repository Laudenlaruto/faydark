// type_info functions that inline their bases' (stand-in declarations only). Retail's bytes need
// -finline-functions -fkeep-inline-functions, which config/cflags.txt does not give this file yet.
class type_info {
public:
    const char *name;
    virtual ~type_info();
};
class GameObject {
public:
    virtual void key();
};
class Skill {
public:
    virtual void key();
};
class Spell {
public:
    virtual void key();
};
class SpellConeOfFrost : public Spell {
public:
    virtual void key();
};
class Prop : public GameObject {};
class SpellDiseaseShield : public Spell {
public:
    virtual void key();
};
class SpellSummonSkeleton : public Spell {
public:
    virtual void key();
};
class SkillBlunt : public Skill {
public:
    virtual void key();
};
class SpellConvertEnemy : public Spell {
public:
    virtual void key();
};
class SpellColdWeapons : public Spell {
public:
    virtual void key();
};
class SpellConeOfFire : public Spell {
public:
    virtual void key();
};
class SpellSecondaryUndeadShield : public Spell {
public:
    virtual void key();
};
class SpellLightningWeapons : public Spell {
public:
    virtual void key();
};
class SkillResistPoison : public Skill {
public:
    virtual void key();
};
class SpellHolyShield : public Spell {
public:
    virtual void key();
};
class Creature : public GameObject {
public:
    virtual void key();
};
class SpellUndeadShield : public Spell {
public:
    virtual void key();
};
class SpellHammerOfWrath : public Spell {
public:
    virtual void key();
};
class SpellRangerCriticalHit : public Spell {
public:
    virtual void key();
};
class SpellCriticalHit : public Spell {
public:
    virtual void key();
};
class SpellFireWeapons : public Spell {
public:
    virtual void key();
};
class SpellHealing : public Spell {
public:
    virtual void key();
};
class SpellPlanarSteelEffect : public Spell {
public:
    virtual void key();
};
class SpellConvertUndead : public Spell {
public:
    virtual void key();
};
class SpellDiseaseEffect : public Spell {
public:
    virtual void key();
};
class SpellBlessed : public Spell {
public:
    virtual void key();
};
class SpellCyclone : public Spell {
public:
    virtual void key();
};
class DustDevil : public GameObject {};
class SpellAncestralCall : public Spell {
public:
    virtual void key();
};
class SpellShieldBash : public Spell {
public:
    virtual void key();
};
class Projectile : public GameObject {};
class WorldPart : public GameObject {};
class SpellFireFlares : public Spell {
public:
    virtual void key();
};
class AutoObject : public GameObject {};
class SpellCharge : public Spell {
public:
    virtual void key();
};
class SkillSlashing : public Skill {
public:
    virtual void key();
};
class SpellMinorHealing : public Spell {
public:
    virtual void key();
};
class SpellWizardBeam : public Spell {
public:
    virtual void key();
};
class SpellDiseaseTrail : public Spell {
public:
    virtual void key();
};
class SpellBash : public Spell {
public:
    virtual void key();
};
class LostSoul : public Projectile {
public:
    virtual void key();
};
class ParticleProp : public Prop {
public:
    virtual void key();
};
class Root : public Projectile {
public:
    virtual void key();
};
class MissileWeapon : public Projectile {
public:
    virtual void key();
};
class DoorSecret : public WorldPart {
public:
    virtual void key();
};
class AutoChest : public AutoObject {
public:
    virtual void key();
};
class AnimatedMissile : public Projectile {
public:
    virtual void key();
};
class DoorSwing : public WorldPart {
public:
    virtual void key();
};
class AutoProp : public AutoObject {
public:
    virtual void key();
};
class PhProp : public Prop {
public:
    virtual void key();
};
class SpawnMummy : public DustDevil {
public:
    virtual void key();
};
class ItemProp : public Prop {
public:
    virtual void key();
};
class AutoContainer : public AutoObject {
public:
    virtual void key();
};
class FireBeetle : public Creature {};
class RollDoor : public WorldPart {
public:
    virtual void key();
};
class OniBall : public Projectile {
public:
    virtual void key();
};
class Switch : public WorldPart {
public:
    virtual void key();
};
class DummyDamager : public Projectile {
public:
    virtual void key();
};
class FloorSwitch : public WorldPart {
public:
    virtual void key();
};
class Sparks : public Projectile {
public:
    virtual void key();
};
class FallPlatform : public WorldPart {
public:
    virtual void key();
};
class IceBall : public Projectile {
public:
    virtual void key();
};
class HolyBolt : public Projectile {
public:
    virtual void key();
};
class FireFly : public FireBeetle {
public:
    virtual void key();
};

const type_info &typeOfProp() { return typeid(Prop); }
const type_info &typeOfDustDevil() { return typeid(DustDevil); }
const type_info &typeOfProjectile() { return typeid(Projectile); }
const type_info &typeOfWorldPart() { return typeid(WorldPart); }
const type_info &typeOfAutoObject() { return typeid(AutoObject); }
const type_info &typeOfFireBeetle() { return typeid(FireBeetle); }
void Skill::key() {}
void Spell::key() {}
void SpellConeOfFrost::key() {}
void SpellDiseaseShield::key() {}
void SpellSummonSkeleton::key() {}
void SkillBlunt::key() {}
void SpellConvertEnemy::key() {}
void SpellColdWeapons::key() {}
void SpellConeOfFire::key() {}
void SpellSecondaryUndeadShield::key() {}
void SpellLightningWeapons::key() {}
void SkillResistPoison::key() {}
void SpellHolyShield::key() {}
void SpellUndeadShield::key() {}
void SpellHammerOfWrath::key() {}
void SpellRangerCriticalHit::key() {}
void SpellCriticalHit::key() {}
void SpellFireWeapons::key() {}
void SpellHealing::key() {}
void SpellPlanarSteelEffect::key() {}
void SpellConvertUndead::key() {}
void SpellDiseaseEffect::key() {}
void SpellBlessed::key() {}
void SpellCyclone::key() {}
void SpellAncestralCall::key() {}
void SpellShieldBash::key() {}
void SpellFireFlares::key() {}
void SpellCharge::key() {}
void SkillSlashing::key() {}
void SpellMinorHealing::key() {}
void SpellWizardBeam::key() {}
void SpellDiseaseTrail::key() {}
void SpellBash::key() {}
void LostSoul::key() {}
void ParticleProp::key() {}
void Root::key() {}
void MissileWeapon::key() {}
void DoorSecret::key() {}
void AutoChest::key() {}
void AnimatedMissile::key() {}
void DoorSwing::key() {}
void AutoProp::key() {}
void PhProp::key() {}
void SpawnMummy::key() {}
void ItemProp::key() {}
void AutoContainer::key() {}
void RollDoor::key() {}
void OniBall::key() {}
void Switch::key() {}
void DummyDamager::key() {}
void FloorSwitch::key() {}
void Sparks::key() {}
void FallPlatform::key() {}
void IceBall::key() {}
void HolyBolt::key() {}
void FireFly::key() {}
