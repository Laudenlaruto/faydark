// The memory card game configuration (MC_GameConfig), as far as the code decompiled so far reads it.
#ifndef MCCONFIG_H
#define MCCONFIG_H

struct ButtonSet {              // the pad buttons one player has bound
    int attack;                 // 0x00
    int spell1;                 // 0x04
    int spell2;                 // 0x08
    int action;                 // 0x0C
    int block;                  // 0x10
    int healthPotion;           // 0x14
    int energyPotion;           // 0x18
    int automap;                // 0x1C
    int weaponToggle;           // 0x20
};

struct MCConfig {
    char pad00[0x34];
    ButtonSet buttons[4];       // 0x34
    char padC4[0xFC - 0xC4];
};

extern MCConfig MC_GameConfig;

#endif
