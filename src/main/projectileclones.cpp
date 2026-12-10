// MissileWeapon, playerProjectile, beetleProjectile and Teleporter clone (unit main/GameObject), on their own so the build names them
// if a header declaration moves them.
// NONMATCHING drafts, same sizes: MissileWeapon 235/245, playerProjectile 245/255, beetleProjectile 242/252, Teleporter 306/337 aligned;
// the gaps are the scheduling of the member word copies (the copy order differs from declaration order in places).
#ifdef NONMATCHING
#include "gameobject.h"
#include "trigger.h"
#include "monsters.h"

GameObject *MissileWeapon::clone() { return new (blockAlloc(sizeof(MissileWeapon))) MissileWeapon(*this); }
GameObject *playerProjectile::clone() { return new (blockAlloc(sizeof(playerProjectile))) playerProjectile(*this); }
GameObject *beetleProjectile::clone() { return new (blockAlloc(sizeof(beetleProjectile))) beetleProjectile(*this); }
GameObject *Teleporter::clone() { return new (blockAlloc(sizeof(Teleporter))) Teleporter(*this); }
#endif
