// Unit main/Mummy.
#include "monsters.h"

// Picks the weapon of its type (types 0 and 2: 0x2C, 1 and 3: 0x30, 4: 0x2E, 5: 0x32).
void Mummy::setWeapon()
{
    switch (type) {
    case 0:
    case 2:
        weapon = 0x2C;
        break;
    case 1:
    case 3:
        weapon = 0x30;
        break;
    case 4:
        weapon = 0x2E;
        break;
    case 5:
        weapon = 0x32;
        break;
    }
}
