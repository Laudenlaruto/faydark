// Unit main/Web: the poison spit of the spiders; only the members decompiled so far.
#ifndef WEB_H
#define WEB_H

#include "gameobject.h"

class SmallSpider : public Creature {
public:
    SmallSpider(Point3 pos, short h, char **tags);
    void msg_run();
    void msg_collision(GameObject *other);
    void msg_draw();
    GameObject *clone();
    void setState(int newState);
};

class PoisonProjectile : public Projectile {
public:
    int modelIndex;             // 0x54: resource of its model
    int textureIndex;           // 0x58: resource of its texture
    int animIndex;              // 0x5C: resource of its animation
    int f60;                    // 0x60
    AnimationState animation;   // 0x64
    Point3 target;              // 0x8C
    int hit;                    // 0x98: set once it touches something that is not on its owner's side
    int expires;                // 0x9C: frame it gives out (300 frames after it starts)
    float scale;               // 0xA0
    float fA4;                  // 0xA4: height it was spat from
    PoisonProjectile(resourceMap *map, int model, int texture, int anim, int unk, Point3 from, Point3 to, int h,
                     float s, Creature *owner);
    void msg_draw();
    void msg_run();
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
    __listNode *target;         // 0x1C: a ListHead's first word, linked to the creature it was thrown at
    Point3 to;                  // 0x20
    int f2C;                    // 0x2C: set at start to f30 plus the delay
    int f30;
    int pad34;
    int f38;
    void start(Point3 from, Point3 to, int delay);
#ifdef NONMATCHING
    Web(int count, int speed);
    void start(Point3 from, Creature *at, float speed, int delay);
    void draw(Point3 p);
    void run(Point3 p, int now);
    void breakWeb();
    void reset();
#endif
};

#endif
