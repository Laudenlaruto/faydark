// Vehicle::msg_draw (unit main/Vehicle), on its own: the shared Vehicle header does not declare these fields.
// NONMATCHING draft, 108/153 aligned, size 0x260 vs 0x264: the calls and the matrix copies match; retail keeps the position pointer in
// s4, the seat's turn vector in s2 and the counter in s5 (we put the counter in s4 and reload the position), so the register
// assignment and the float scheduling of the two copies differ.
#ifdef NONMATCHING
#include "math3d.h"

struct _modelHeader;
struct _texture;
struct _drawRecord;
struct AnimationState;

void matRot(Matrix34 *m, int axis, short ang);
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
                       unsigned long flags, _drawRecord *rec, int b);
void modelResetOptionalParams();
extern char modelClippingOn;

// What sits in a seat: its model, and the two angles (degrees) it is turned by.
struct Rider {
    _modelHeader *model;        // 0x000
    _texture *texture;          // 0x004
    char pad008[0x110 - 0x8];
    unsigned long chunks;       // 0x110
    char pad114[0x118 - 0x114];
    float yaw;                  // 0x118
    float pitch;                // 0x11C
};

class Vehicle {
public:
    char pad000[0x10];
    Point3 pos;                 // 0x10
    char pad01C[0x70 - 0x1C];
    _modelHeader *model;        // 0x70
    _texture *texture;          // 0x74
    char pad078[0x188 - 0x78];
    unsigned long drawFlags;    // 0x188
    char pad190[0x45C - 0x190];
    Matrix33 orient;            // 0x45C
    char pad480[0x78C - 0x480];
    Point3 seatOffset[4];       // 0x78C
    char pad7BC[0x828 - 0x7BC];
    Rider *riders[4];           // 0x828
    void msg_draw();
};

// Draws the body, then whoever sits in each seat, turned by their angles and placed at the seat.
void Vehicle::msg_draw()
{
    Matrix34 m;
    Point3 t;
    m.m[0] = orient.m[0];
    m.m[1] = orient.m[1];
    m.m[2] = orient.m[2];
    m.m[3] = orient.m[3];
    m.m[4] = orient.m[4];
    m.m[5] = orient.m[5];
    m.m[6] = orient.m[6];
    m.m[7] = orient.m[7];
    m.m[8] = orient.m[8];
    m.m[9] = pos.x;
    m.m[10] = pos.y;
    m.m[11] = pos.z;
    modelClippingOn = 1;
    modelDraw(model, texture, 1, pos, &m, 0, drawFlags, 0, 0);
    modelResetOptionalParams();
    Rider **r = riders;
    Point3 *so = seatOffset;
    Point3 *p = &pos;
    for (int i = 3; i >= 0; i--, r++, so++) {
        if (*r) {
            m.m[0] = orient.m[0];
            m.m[1] = orient.m[1];
            m.m[2] = orient.m[2];
            m.m[3] = orient.m[3];
            m.m[4] = orient.m[4];
            m.m[5] = orient.m[5];
            m.m[6] = orient.m[6];
            m.m[7] = orient.m[7];
            m.m[8] = orient.m[8];
            matRot(&m, 2, (short)(int)((*r)->yaw * 0.0055555553f * 32767.0f));
            matRot(&m, 0, (short)(int)((*r)->pitch * 0.0055555553f * 32767.0f));
            matTransform(&t, &orient, so);
            t.x = p->x + t.x;
            t.y = p->y + t.y;
            t.z = p->z + t.z;
            m.m[9] = t.x;
            m.m[10] = t.y;
            m.m[11] = t.z;
            modelDraw((*r)->model, (*r)->texture, 1, t, &m, 0, (*r)->chunks, 0, 0);
            modelResetOptionalParams();
        }
    }
}
#endif
