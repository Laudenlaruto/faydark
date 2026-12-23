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
class Prop : public GameObject {};
class Projectile : public GameObject {};
class AutoObject : public GameObject {};
class AutoContainer : public AutoObject {};
class AutoProp : public AutoObject {};
class PhProp : public Prop {};
class MissileWeapon : public Projectile {};
class AutoChest : public AutoObject {};
class LooseIceChunk : public PhProp {
public:
    virtual void key();
};
class PhIce : public PhProp {
public:
    virtual void key();
};
class AutoPropLP : public AutoProp {
public:
    virtual void key();
};
class FrostStormIceChunk : public PhProp {
public:
    virtual void key();
};
class beetleProjectile : public MissileWeapon {
public:
    virtual void key();
};
class AutoContainerLP : public AutoContainer {
public:
    virtual void key();
};
class GutChunk : public PhProp {
public:
    virtual void key();
};
class AutoChestLP : public AutoChest {
public:
    virtual void key();
};
class playerProjectile : public MissileWeapon {
public:
    virtual void key();
};

const type_info &typeOfProp() { return typeid(Prop); }
const type_info &typeOfProjectile() { return typeid(Projectile); }
const type_info &typeOfAutoObject() { return typeid(AutoObject); }
const type_info &typeOfAutoContainer() { return typeid(AutoContainer); }
const type_info &typeOfAutoProp() { return typeid(AutoProp); }
const type_info &typeOfPhProp() { return typeid(PhProp); }
const type_info &typeOfMissileWeapon() { return typeid(MissileWeapon); }
const type_info &typeOfAutoChest() { return typeid(AutoChest); }
void LooseIceChunk::key() {}
void PhIce::key() {}
void AutoPropLP::key() {}
void FrostStormIceChunk::key() {}
void beetleProjectile::key() {}
void AutoContainerLP::key() {}
void GutChunk::key() {}
void AutoChestLP::key() {}
void playerProjectile::key() {}
