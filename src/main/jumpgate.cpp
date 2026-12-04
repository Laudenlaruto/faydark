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

void objectAddToRunList(GameObject *obj);

#ifdef NONMATCHING
// 29/36 aligned, same size: retail loads the two bytes with lb (sign-extending) before storing them and computes the light's address
// after the stores; ours narrows the loads to lbu.
// Reads the two state bytes back; a gate that was open starts its idle animation again.
int JumpGate::msg_load(char *buf)
{
    signed char *p = (signed char *)buf;
    buf++;
    ((signed char *)this)[0x4D] = ((signed char *)buf)[-1];
    buf++;
    ((signed char *)this)[0x4E] = ((signed char *)buf)[-1];
    if (((signed char *)buf)[-1] != 0) {
        lightActivate(&light);
        animAdd(&anim, (AnimationHeader *)lumpFindResource((char *)f90, "jumpgate_idle.anm"), 3);
    }
    objectAddToRunList(this);
    return (signed char *)buf - p;
}
#endif
