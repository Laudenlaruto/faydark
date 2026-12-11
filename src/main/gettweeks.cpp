// getTweeks (unit main/playerSelectionStart): the per-skin offsets of the selection screen model: two angles and a position, taken
// from a table of ten entries built on the stack.
#include "gameobject.h"
#include "net.h"
#include "math3d.h"

struct Tweek {
    short a, b;
    float x, y, z;
    Tweek() {}
    Tweek(short a_, short b_, float x_, float y_, float z_) : a(a_), b(b_), x(x_), y(y_), z(z_) {}
};

#ifdef NONMATCHING
// NONMATCHING draft, 65/224 aligned (0x380 vs 0x320): written from the asm (each entry is built in its own 16-byte temporary at
// sp+0xA0.. and copied into the table with ldl/ldr/sdl/sdr, which the constructor temporaries reproduce). Retail loads the float
// constants one at a time, ours schedules them earlier; the struct is unit-private.
void getTweeks(int i, short *a, short *b, Point3 *out)
{
    Tweek t[10];

    t[0] = Tweek(0x3DF, -0x3A7, -18.0f, -6.0f, 3.0f);
    t[1] = Tweek(0x29C, -0xFE4, 12.0f, 2.0f, 1.0f);
    t[2] = Tweek(0x4AA, 0, -21.0f, -5.0f, 11.0f);
    t[3] = Tweek(0, 0, -21.0f, 9.0f, 8.0f);
    t[4] = Tweek(0x23A, 0xB0, -29.0f, 3.0f, 0.0f);
    t[5] = Tweek(0, 0, -22.0f, 5.0f, 7.0f);
    t[6] = Tweek(0, 0, -28.0f, 4.0f, -7.0f);
    t[7] = Tweek(0, 0, -24.0f, 4.0f, -1.0f);
    t[8] = Tweek(0x2CC, 0x119, -27.0f, 2.0f, 0.0f);
    t[9] = Tweek(0, 0, -24.0f, 9.0f, 2.0f);
    *a = t[i].b;
    *b = t[i].a;
    matUntransform34Vec(out, &worldCameraMatrix, (Point3 *)&t[i].x);
}
#endif
