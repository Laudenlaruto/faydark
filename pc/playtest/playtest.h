#pragma once
#include "../reference/start.h"
#include <stdint.h>
struct PadBytes { uint16_t buttons; uint8_t leftX, leftY, rightX, rightY, pressure0, pressure1; };     // as the controller sends them (padUnprocessedData)
struct CreatureSeen {           // what a creature has besides
    float hitPoints, damageTaken;
    int state, stateTimer, slots;
    float position[8], weight[8];       // of its animations
};
extern "C" {
void newGame(const char *level, int race, unsigned random);     // "goblin1_f0"
void gameFrame(const PadBytes *pad);
int seeCreature(void *object, CreatureSeen *c);                 // 0: it is none
// Where the player goes to fight: beside the nearest living enemy that was not `last` (0: there is none)
struct Spot { float x, y, z, hp; short heading; };
int nextFight(Spot *s, unsigned number);
void movePlayer(const Spot *s);
const unsigned char *playerRecord(int *size);           // player[0], which lies in memory as on the PS2
}
