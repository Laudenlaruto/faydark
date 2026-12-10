// FireBeetle, FireFly and beetleProjectile (main/FireBeetle).
#include "gameobject.h"
#include "monsters.h"

void beetleProjectile::msg_collision(GameObject *other)
{
    if (typeid(*other) == typeid(FireBeetle))
        return;
    MissileWeapon::msg_collision(other);
}

extern _texture *haloTexture4;
extern const float D_00481548;

// Hovers the beetle model on a bobbing path, draws a glow sprite at each wing and restores the position.
void FireFly::msg_draw()
{
    Point3 *pp = &pos;
    Point3 saved = *pp;
    pp->x += icos(stunStart * 1000) * 10.0f;
    pos.y += isin(stunStart * 1000) * 10.0f;
    pos.z += icos(stunStart * 1000) * 10.0f + 20.0f;
    {
        Point3 a;
        Point3 *ap = &a;
        float ax = icos(heading) * -5.0f;
        float ay = isin(heading) * -5.0f;
        ap->x = ax;
        ap->z = 30.0f;
        ap->y = ay;
        pp->x += ap->x;
        pp->y += ap->y;
        pp->z += ap->z;
    }
    P_FaceSprite(*pp, 5.0f, isin(frameNm << 14) * 1000.0f + D_00481548, 250, 150, 0, 40, haloTexture4, 0, 2);
    {
        Point3 b;
        Point3 *bp = &b;
        float bx = icos(heading) * -5.0f;
        float by = isin(heading) * -5.0f;
        bp->x = bx;
        bp->z = 30.0f;
        bp->y = by;
        pp->x -= bp->x;
        pp->y -= bp->y;
        pp->z -= bp->z;
    }
    ((FireBeetle *)this)->FireBeetle::msg_draw();
    *pp = saved;
}
