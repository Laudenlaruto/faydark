// Unit main/CloudGiant: the lightning the cloud giant calls down (the cloud giant itself is declared in creature.h).
#ifndef CLOUDGIANT_H
#define CLOUDGIANT_H

#include "creature.h"
#include "gameobject.h"

struct AnimationHeader;

// A ring of lightning bolts from the giant's cloud to every player within 500 units.
class BoltGoRound : public GameObject {
public:
    short nmBolts;              // 0x4C
    char pad4E[2];
    int endFrame;               // 0x50
    int f54;
    int bolts[4];               // 0x58: the lightning handles
    Point3 targets[4];          // 0x68
    int sound;                  // 0x98: the sequence the thunder plays (-1 when it has none)
    BoltGoRound(Point3 at, short heading, int delay, AnimationHeader *thunder);
    void msg_run();
};

#endif
