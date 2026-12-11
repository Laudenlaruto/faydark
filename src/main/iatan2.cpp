// iatan2 (unit main/evalHermite3D), on its own. NONMATCHING 9/13 aligned, same size 0x34, only the frame differs: the retail frame is 0x20 (ra at 0x10) with nothing in the
// other 16 bytes, as in matMakeTransYaw; plain code gives a 0x10 frame. The upstream source gets the slot with a volatile
// pad, which steers the compiler and is not used here.
#ifdef NONMATCHING
#include "../engine/vimath.h"

extern const float D_0047FF1C;

short iatan2(float y, float x) { return (short)(atan2f(y, x) * D_0047FF1C); }
#endif
