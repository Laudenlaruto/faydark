// type_info functions for classes whose bases retail saw without a key function: stand-in declarations only.
class type_info {
public:
    const char *name;
    virtual ~type_info();
};

class GameObject {
    virtual void key();
};
class Creature : public GameObject {
    virtual void key();
};
class Prop : public GameObject {};
class ParticleProp : public Prop {
    virtual void key();
};
class ItemProp : public Prop {
    virtual void key();
};
class PhProp : public Prop {
    virtual void key();
};
class Player : public Creature {
    virtual void key();
};
class FireBeetle : public Creature {};
class FireFly : public FireBeetle {
    virtual void key();
};
class Projectile : public GameObject {};
class DummyDamager : public Projectile {
    virtual void key();
};
class Sparks : public Projectile {
    virtual void key();
};
class HolyBolt : public Projectile {
    virtual void key();
};
class OniBall : public Projectile {
    virtual void key();
};
class LostSoul : public Projectile {
    virtual void key();
};
class Root : public Projectile {
    virtual void key();
};
class IceBall : public Projectile {
    virtual void key();
};
class MissileWeapon : public Projectile {
    virtual void key();
};
class AnimatedMissile : public Projectile {
    virtual void key();
};
class WorldPart : public GameObject {};
class DoorSwing : public WorldPart {
    virtual void key();
};
class RollDoor : public WorldPart {
    virtual void key();
};
class DoorSecret : public WorldPart {
    virtual void key();
};
class Switch : public WorldPart {
    virtual void key();
};
class FloorSwitch : public WorldPart {
    virtual void key();
};
class FallPlatform : public WorldPart {
    virtual void key();
};
class ParticleMorphEffect : public GameObject {
    virtual void key();
};
class Skill {
    virtual void key();
};
class FrostStormIceShard : public GameObject {
    virtual void key();
};
class RainOfFireSpell : public GameObject {
    virtual void key();
};
class BoltGoRound : public GameObject {
    virtual void key();
};
class Soul : public Creature {
    virtual void key();
};
class Spell {
    virtual void key();
};
class SpellHateEffect : public Spell {
    virtual void key();
};
class GnomeNavigator : public Creature {
    virtual void key();
};
class AutoObject : public GameObject {
    virtual void key();
};
class AddParticle : public GameObject {
    virtual void key();
};
class AutoProp : public AutoObject {
    virtual void key();
};
class AntTrap : public AutoProp {
    virtual void key();
};
class DustDevil : public GameObject {};
class SpawnMummy : public DustDevil {
    virtual void key();
};
class MummySnake : public GameObject {
    virtual void key();
};
class UndeadKnightClone : public Creature {
    virtual void key();
};
class Vehicle {
    virtual void key();
};
class LavaVehicle : public Vehicle {
    virtual void key();
};
class LavaTractor : public LavaVehicle {
    virtual void key();
};
class DiseaseTrail : public GameObject {
    virtual void key();
};
class DiseaseCloud : public GameObject {
    virtual void key();
};
class DarknessProjectile : public GameObject {
    virtual void key();
};
class SpellHarmTouch : public Spell {
    virtual void key();
};
class SpellBlindingLight : public Spell {
    virtual void key();
};
class PoisonRain : public GameObject {
    virtual void key();
};

void Creature::key() {}
void Player::key() {}
const std::type_info &pointerTypePhProp() { return typeid(PhProp *); }
const std::type_info &pointerTypeItemProp() { return typeid(ItemProp *); }
void ParticleMorphEffect::key() {}
void FrostStormIceShard::key() {}
void RainOfFireSpell::key() {}
void BoltGoRound::key() {}
void Soul::key() {}
void SpellHateEffect::key() {}
void GnomeNavigator::key() {}
void AutoObject::key() {}
void AddParticle::key() {}
void AntTrap::key() {}
void MummySnake::key() {}
void UndeadKnightClone::key() {}
void LavaTractor::key() {}
void DiseaseTrail::key() {}
void DiseaseCloud::key() {}
void DarknessProjectile::key() {}
void SpellHarmTouch::key() {}
void SpellBlindingLight::key() {}
void PoisonRain::key() {}
