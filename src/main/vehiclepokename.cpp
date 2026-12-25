// Vehicle::msg_getPokeName (unit main/Vehicle).
#include "vehicle.h"

extern int frameNm;
extern char D_00475F80[];
extern char D_00475F90[];

int Vehicle::msg_getPokeName(unsigned short *out, int key)
{
    lastMsgFrame = frameNm;
    if (hold)
        return 0;
    if (haveRoom() && !isPassenger(key)) {
        if (locked == 0 && driver == -1)
            ustrcpy(out, textGetString(D_00475F80));
        else
            ustrcpy(out, textGetString(D_00475F90));
        return 2;
    }
    return 0;
}
