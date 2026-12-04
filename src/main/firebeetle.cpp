// FireBeetle, FireFly and beetleProjectile (main/FireBeetle).
#include "gameobject.h"
#include "monsters.h"

void beetleProjectile::msg_collision(GameObject *other)
{
    if (typeid(*other) == typeid(FireBeetle))
        return;
    MissileWeapon::msg_collision(other);
}
