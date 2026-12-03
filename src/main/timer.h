// Unit main/Container: the Timer object (kept out of gameobject.h, whose edits disturb other units).
#ifndef TIMER_H
#define TIMER_H

#include "gameobject.h"

class Timer : public GameObject {
public:
    int f4C;                    // 0x4C: frames left
    int f50;                    // 0x50: the id whose actions it does
    Timer(Point3 pos, char **tags);
    GameObject *clone();
    void msg_run();
    void msg_trigger(int id);
};

#endif
