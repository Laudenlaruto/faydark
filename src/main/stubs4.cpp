// Empty virtual-method defaults and one-field accessors (8-byte functions).
class GameObject;
class Model;
class Creature;

extern char playedStinger;

namespace map {
extern int revealed asm("_3map$revealed");
int isRevealed();
}

int map::isRevealed() { return revealed; }

class RecallEffect {
public:
    void msg_run();
    void msg_draw();
};
void RecallEffect::msg_run() {}
void RecallEffect::msg_draw() {}

class DummyDamager {
public:
    void msg_draw();
};
void DummyDamager::msg_draw() {}

class FireEffect {
public:
    void msg_collision(GameObject *o);
};
void FireEffect::msg_collision(GameObject *o) {}

class poisonGasSpell {
public:
    void msg_draw();
};
void poisonGasSpell::msg_draw() {}

class FrostStormSpell {
public:
    void msg_draw();
};
void FrostStormSpell::msg_draw() {}

class LavaMonster {
public:
    void loseBodyPart(int part);
};
void LavaMonster::loseBodyPart(int part) {}

class Badger {
public:
    void msg_moveCollision(GameObject **o);
};
void Badger::msg_moveCollision(GameObject **o) {}

class Critter {
public:
    int msg_load(char *buf);
    int msg_save(char *buf);
    void msg_hurt(float dmg, GameObject *src, int flags);
    void *getModel();
    char pad000[0x40C];
    void *model;
};
int Critter::msg_load(char *buf) { return 0; }
int Critter::msg_save(char *buf) { return 0; }
void Critter::msg_hurt(float dmg, GameObject *src, int flags) {}

class Generator {
public:
    void msg_draw();
    void *getModel();
};
void Generator::msg_draw() {}
void *Generator::getModel() { return 0; }

class SeaMonster {
public:
    void msg_moveCollision(GameObject **o);
};
void SeaMonster::msg_moveCollision(GameObject **o) {}

class FireFly {
public:
    void setState(int s);
    void msg_moveCollision(GameObject **o);
};
void FireFly::setState(int s) {}
void FireFly::msg_moveCollision(GameObject **o) {}

class beetleProjectile {
public:
    void msg_draw();
};
void beetleProjectile::msg_draw() {}

class DoorSwing {
public:
    void msg_presave();
};
void DoorSwing::msg_presave() {}

class RollDoor {
public:
    void msg_presave();
};
void RollDoor::msg_presave() {}

class WeaponRack {
public:
    void msg_poke(int who);
};
void WeaponRack::msg_poke(int who) {}

class Weather {
public:
    void msg_run();
};
void Weather::msg_run() {}

class Teleporter {
public:
    void msg_draw();
    void setState(int s);
    void setActiveChunks();
};
void Teleporter::msg_draw() {}
void Teleporter::setState(int s) {}
void Teleporter::setActiveChunks() {}

class LostSoul {
public:
    void msg_draw();
};
void LostSoul::msg_draw() {}

class Root {
public:
    void msg_draw();
};
void Root::msg_draw() {}

class OniBall {
public:
    void msg_draw();
};
void OniBall::msg_draw() {}

class UnholyAura {
public:
    void msg_draw();
};
void UnholyAura::msg_draw() {}

class Trap {
public:
    void msg_draw();
};
void Trap::msg_draw() {}

class AutoObject {
public:
    void msg_run();
    int msg_save(char *buf);
    int msg_load(char *buf);
    void *getModel();
    char pad000[0x90];
    void *model;
};
void AutoObject::msg_run() {}
int AutoObject::msg_save(char *buf) { return 0; }
int AutoObject::msg_load(char *buf) { return 0; }

class AddParticle {
public:
    void particleOff();
    void debugReport();
    int bEdit();
    char pad000[0x5C];
    int particle;
};
void AddParticle::particleOff() { particle = 0; }
void AddParticle::debugReport() {}
int AddParticle::bEdit() { return 0; }

class GothTrap {
public:
    void msg_run();
};
void GothTrap::msg_run() {}

class NPC {
public:
    static void specificSetup();
    void msg_hurt(float dmg, GameObject *src, int flags);
    void *getModel();
    char pad000[0x420];
    void *model;
};
void NPC::specificSetup() { playedStinger = 0; }
void NPC::msg_hurt(float dmg, GameObject *src, int flags) {}

class PhProp {
public:
    char pad000[0x23A];
    char onFire;
    void setOnFire(int f);
};
void PhProp::setOnFire(int f) { onFire = f; }

class SpellBash {
public:
    int pad000[6];
    int queueable;
    int canQueue();
};
int SpellBash::canQueue() { return queueable; }

class SpellShieldBash {
public:
    int pad000[6];
    int queueable;
    int canQueue();
};
int SpellShieldBash::canQueue() { return queueable; }

class AnimatedMissile {
public:
    void msg_draw();
    void *getCollisionEffect();
};
void AnimatedMissile::msg_draw() {}
void *AnimatedMissile::getCollisionEffect() { return 0; }

class Spell {
public:
    void draw();
    int canQueue();
};
void Spell::draw() {}
int Spell::canQueue() { return 0; }

void *Critter::getModel() { return model; }
void *NPC::getModel() { return model; }
void *AutoObject::getModel() { return model; }

class Player {
public:
    void setActiveChunks();
    void stun(int t);
    void *getModel();
    char pad000[0x534];
    void *model;
};
void Player::setActiveChunks() {}
void Player::stun(int t) {}
void *Player::getModel() { return model; }

class Creature {
public:
    void setState(int s);
    void root(int t);
    int getSkillRank(int s);
    void *getModel();
    char pad000[0x24];
    struct Res {
        char pad000[0xC];
        void *model;
    } *res;                     // 0x24
    char pad028[0x23C - 0x28];
    short state;
    char pad23E[0x31A - 0x23E];
    short rooted;
};

class GameObject {
public:
    char pad000[0x44];
    unsigned int seed;          // 0x44
    unsigned int eRand();
    void msg_hurt(float dmg, GameObject *src, int flags);
    void msg_trigger(int v);
    void msg_run();
    void msg_draw();
    void msg_collision(GameObject *o);
    void msg_route(int v);
    int msg_load(char *buf);
    int msg_save(char *buf);
    void msg_moveCollision(GameObject **o);
    int msg_getPokeName(unsigned short *buf, int n);
    void msg_poke(int who);
    void *getModel();
};

void Creature::setState(int s) { state = s; }
void Creature::root(int t) { rooted = t; }
int Creature::getSkillRank(int s) { return 0; }
void *Creature::getModel() { return res->model; }

unsigned int GameObject::eRand()
{
    seed = seed * 0x19660D + 0x3C6EF35F;
    return seed >> 16;
}

void GameObject::msg_hurt(float dmg, GameObject *src, int flags) {}
void GameObject::msg_trigger(int v) {}
void GameObject::msg_run() {}
void GameObject::msg_draw() {}
void GameObject::msg_collision(GameObject *o) {}
void GameObject::msg_route(int v) {}
int GameObject::msg_load(char *buf) { return 0; }
int GameObject::msg_save(char *buf) { return 0; }
void GameObject::msg_moveCollision(GameObject **o) {}
int GameObject::msg_getPokeName(unsigned short *buf, int n) { return 0; }
void GameObject::msg_poke(int who) {}
void *GameObject::getModel() { return 0; }

class Skill {
public:
    int canCast(Creature *c);
    int getSkillPointCost(int level);
    int getLevelRequirement(int level);
    int tweekRank(int a, int b);
    float getEnergyCost(int level);
};
float Skill::getEnergyCost(int level) { return 1.0f; }
int Skill::canCast(Creature *c) { return 1; }
int Skill::getSkillPointCost(int level) { return level; }
int Skill::getLevelRequirement(int level) { return 0; }
int Skill::tweekRank(int a, int b) { return a; }
