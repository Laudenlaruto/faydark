// The lava monster's bomb (unit main/LavaMonster); LavaMonster itself is in monsters.h.
#pragma once
#include "gameobject.h"

class LavaBomb : public MissileWeapon {
public:
    short f1C4;                 // 0x1C4: the tumble (roll) of the bomb
    void msg_draw();
#ifdef NONMATCHING
    void msg_collision(GameObject *other);
    void msg_run();
#endif
};
