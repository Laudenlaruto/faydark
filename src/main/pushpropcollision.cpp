// PushPhysicsProp::msg_collision (main/Prop), on its own.
#define PUSHPROP_BODY           // the body of the prop and the way of the player
#include "body.h"
#include "gameobject.h"
#include "player.h"
#include "vec.h"

inline int larger(int a, int b) { return a > b ? a : b; }

// A player who runs against it pushes it the way he goes, until it is fast enough, and all such blocks that it touches are pushed for 190 frames. Another
// block that is pushed longer hands that on to it.
void PushPhysicsProp::msg_collision(GameObject *other)
{
    if (other->flags & 0x40) {
        Player *player = (Player *)other;
        float len = 1.0f / sqrtf(player->walkX * player->walkX + player->walkY * player->walkY);
        Point3 dir(player->walkX * len, player->walkY * len, 0.0f);
        if (body.vel.x * dir.x + body.vel.y * dir.y < 1.0f) {
            body.vel.x += player->walkX * 0.01f;
            body.vel.y += player->walkY * 0.01f;
        }
        Point3 lo(pos.x - radius, pos.y - radius, -10000.0f);
        Point3 hi(pos.x + radius, pos.y + radius, 10000.0f);
        GameObject *found[16];
        objectFindInBox(lo, hi, found, 16);
        for (int i = 0; found[i]; i++) {
            GameObject *o = found[i];
            if (typeid(*o) == typeid(PushPhysicsProp))
                ((PushPhysicsProp *)o)->pushTime = 190;
        }
    }
    if (typeid(*other) == typeid(PushPhysicsProp)) {
        PushPhysicsProp *o = (PushPhysicsProp *)other;
        pushTime = larger(pushTime, o->pushTime);
    }
}
