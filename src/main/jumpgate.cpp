// Unit main/JumpGate.
#include "gameobject.h"

// Writes the two state bytes; returns the number of bytes written.
int JumpGate::msg_save(char *buf)
{
    unsigned char *start = (unsigned char *)buf;
    *(unsigned char *)buf++ = f4D;
    *(unsigned char *)buf++ = f4E;
    return (unsigned char *)buf - start;
}

extern signed char jumpGateDestCount;
extern unsigned char jumpGateEntries[];

// jumpGateLoad is in jumpgateload.cpp: it needs a memcpy prototype this file's headers conflict with.

void objectAddToRunList(GameObject *obj);

// Reads the two state bytes back; a gate that was open starts its idle animation again.
int JumpGate::msg_load(char *buf)
{
    signed char *p = (signed char *)buf;
    int a, b;
    buf++;
    a = ((signed char *)buf)[-1];
    buf++;
    ((signed char *)this)[0x4D] = a;
    b = ((signed char *)buf)[-1];
    ((signed char *)this)[0x4E] = b;
    if (b != 0) {
        lightActivate(&light);
        animAdd(&anim, (AnimationHeader *)lumpFindResource((char *)f90, "jumpgate_idle.anm"), 3);
    }
    objectAddToRunList(this);
    return (signed char *)buf - p;
}
