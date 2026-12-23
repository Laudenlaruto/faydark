// The web strand of unit main/Web. Kept apart from web.h so monsters.h can give BlackWidow one as a member.
#ifndef WEBSTRAND_H
#define WEBSTRAND_H

#include "list.h"
#include "item.h"      // Point3

class Creature;

// A strand of web the spiders spin (the Web array of the unit); only the members decompiled so far.
class Web {
public:
    int active;                 // 0x00: 1 while it is out
    int pad04;
    int life;                   // 0x08: frames it lasts (40 once started)
    int f0C;
    Point3 from;                // 0x10
    ListHead target;            // 0x1C: linked to the creature it was thrown at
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
