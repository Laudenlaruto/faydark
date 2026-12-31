// What the PS2 has at addresses outside of its memory: the scratchpad, the registers of the devices, the memory of the vector units and the registers of the graphics chip. Nobody is behind
// them here; the game's code writes and reads them as it is used to (DEVICE in src/ptrint.h), and a renderer finds what was meant for the hardware. pc/ee has the same places.
#include "platform.h"

#include <cstdint>

alignas(64) static unsigned char scratchpad[0x4000], devices[0x10000], vectorUnits[0x10000], graphics[0x2000];

intptr_t devicePlace(unsigned int address)
{
    if (address >> 28 == 7)
        return intptr_t(scratchpad + (address & 0x3FFF));
    if (address >> 24 == 0x11)
        return intptr_t(vectorUnits + (address & 0xFFFF));
    if (address >> 24 == 0x12)
        return intptr_t(graphics + (address & 0x1FFF));
    return intptr_t(devices + (address & 0xFFFF));
}

// For ADDRESS_SEED: a number that differs from object to object. A test gives the addresses that the objects have on the PS2.
int (*seedOfAddress)(const void *);
int addressSeed(const void *p) { return seedOfAddress ? seedOfAddress(p) : int(intptr_t(p)); }
