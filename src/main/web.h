// Unit main/Web: the poison spit of the spiders; only the members decompiled so far.
#ifndef WEB_H
#define WEB_H

#include "gameobject.h"

class SmallSpider : public Creature {
public:
    void msg_run();
    void msg_collision(GameObject *other);
    void msg_draw();
    GameObject *clone();
};

class PoisonProjectile : public Projectile {
public:
    int modelIndex;             // 0x54: resource of its model
    int textureIndex;           // 0x58: resource of its texture
    char pad5C[0x64 - 0x5C];
    AnimationState animation;   // 0x64
    char pad8C[0x98 - 0x8C];
    int hit;                    // 0x98: set once it touches something that is not on its owner's side
    char pad9C[0xA0 - 0x9C];
    float scale;               // 0xA0
    void msg_draw();
    void msg_collision(GameObject *other);
};

// A strand of web the spiders spin (the Web array of the unit); only the members decompiled so far.
class Web {
public:
    int active;                 // 0x00: 1 while it is out
    int pad04;
    int life;                   // 0x08: frames it lasts (40 once started)
    int f0C;
    Point3 from;                // 0x10
    char pad1C[4];
    Point3 to;                  // 0x20
    int f2C;                    // 0x2C: set at start to f30 plus the delay
    int f30;
    int pad34;
    int f38;
    void start(Point3 from, Point3 to, int delay);
};

#endif
