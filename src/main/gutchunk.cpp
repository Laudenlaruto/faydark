// Unit main/GutChunk.
#include "creature.h"
#include "gameobject.h"

#include "particle.h"

void fxUpdateDust(int, int, int, int, int, int, int, int);

extern const float D_00480B1C;          // the dust particle's first float parameter

#ifdef NONMATCHING
// Draft, same size (0x80), 15/32 aligned: the calls' arguments are right, only the order of the register shuffle before the call
// differs (retail copies a0 to t4 first and goes through v0/v1; ours picks other temporaries). A 2-minute permuter run reached 475.
// Sets the colours and fading of the dust particle that the fire and ice effects throw (8 colour values).
void fxUpdateDust(int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1)
{
    P_UpdateParticleType(&fxDust, r0, g0, b0, a0, r1, g1, b1, a1, D_00480B1C, 9.5f, -5.0f, 2, 0, 2, 0);
}
#endif

void fxClear()
{
    fxUpdateDust(92, 90, 64, 34, 92, 85, 64, 0);
}

FxCreatureState::~FxCreatureState()
{
}

// Counts the frames of its flicker and the life time that is left; the object deletes itself when that runs out.
void FireEffect::msg_run()
{
    if (++f56 >= 60)
        f56 = 0;
    if (f50) {
        if (--f50 == 0)
            delete this;
    }
}

extern int g_BloodLevel;

// A gut chunk is only drawn with the blood setting on (or in a single player game), and not while its flag 1 is set.
void GutChunk::msg_draw()
{
    if ((g_BloodLevel || !netNetworkMode) && !(f248 & 1))
        PhProp::msg_draw();
}

// Fades the text out over its last frames and removes it when they are used up.
void FlyingText::msg_run()
{
    if (f96 < 31)
        f94 -= 3;
    if (f94 < 0)
        f94 = 0;
    if (--f96 <= 0)
        delete this;
}

// The shaft's life time counts down; at 0 it removes itself.
void GlowingShaft::msg_run()
{
    if (--f4C <= 0)
        delete this;
}

// A loose flame burns until the frame stored when it was lit.
void LooseFire::msg_run()
{
    if (f50 < frameNm)
        delete this;
}

extern const char D_00485098[];         // "fx.lmp"
extern const char D_0046D020[];         // "icechunk.vif"
extern const char D_0046D030[];         // "icechunk.tex"
extern const char D_0046D040[];         // "iceshard.vif"
extern const char D_0046D050[];         // "iceshard.tex"
void objectAddToRunList(GameObject *o);

// A flame: deletable, drawn and run every frame, with its life time of 100 frames.
Fire::Fire(Point3 pos) : GameObject(pos, 0, 0)
{
    c28 = -16;
    flags |= 0x4001;
    objectAddToRunList(this);
    f4C = 100;
}

extern const char D_004850F0[];         // "%d,%d"

extern float D_00480B14;                // the recall effect's starting size

#ifdef NONMATCHING
// Draft, 45/47 aligned, same size: the stores after the cylinder come out as f54, f5C, f58, f50 where retail has f54, f50, f58, f5C
// (retail loads the float first, then stores 1 to f54, 0 to f50 and f58, the float last). Tried the six useful orders of the
// four statements.
// The effect of a recall: a glowing cylinder where the player stands, and the effect's own timers.
RecallEffect::RecallEffect(Point3 at) : GameObject(at, 0, 0)
{
    flags |= 0x4009;
    new (blockAlloc(sizeof(GlowingCylinder))) GlowingCylinder(pos, 70, 86, 126, 250);
    f5C = D_00480B14;
    f54 = 1;
    f50 = 0;
    f58 = 0;
}
#endif

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);

extern const char D_0046D070[];         // "iceSheetBroken"
char scriptGetGameState(char *name);

// A block of ice: not created at all once the ice sheet of the level has been broken.
Ice::Ice(Point3 pos, short h, char *lump, char *model, char *texture, char *a, char *b) : GameObject(pos, 0, 0)
{
    c28 = 0x78;
    if (scriptGetGameState((char *)D_0046D070)) {
        delete this;
        return;
    }
    heading = h;
    flags |= 9;
    f54 = texture;
    f58 = a;
    f5C = b;
    f4C = lump;
    f50 = model;
    f60 = (GameObject *)lumpFindResource(lump, model);
    f64 = (GameObject *)lumpFindResource(f4C, f54);
    radius = 200.0f;
    height = 200.0f;
    objectAddToRunList(this);
}

// Draws the block of ice with its model and texture, turned a quarter around its heading.
void Ice::msg_draw()
{
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    modelDraw((_modelHeader *)f60, (_texture *)f64, 1, pos, &mat, 0, -1, 0, 0);
}

// An ice chunk that is not drawn until its count has been used up once.
IceChunk::IceChunk(Point3 pos, int heading) : GameObject(pos, 0, 0)
{
    f4C = 1;
    this->heading = heading;
    flags = 9;
    objectAddToRunList(this);
}

// A cloud of dust: it lives from now for `delay` frames, with a puff rate of at least 10.
dustCloud::dustCloud(Point3 pos, int delay, int rate, int a, int b) : GameObject(pos, 0, 0)
{
    f4C = pos;
    f58 = frameNm + delay;
    f64 = a;
    f68 = b;
    f5C = rate;
    if (f5C < 10)
        f5C = 10;
    flags |= 3;
    f60 = 10.0f;
    objectAddToRunList(this);
}

// A shaft of light that lives for `life` frames.
GlowingShaft::GlowingShaft(Point3 pos, int life, int a, int b, int c) : GameObject(pos, 0, 0)
{
    f4C = life;
    f50 = life;
    f54 = a;
    f56 = b;
    f58 = c;
    flags |= 0x4009;
    objectAddToRunList(this);
    c28 = 0x30;
}

#ifdef NONMATCHING
// Draft, 42/43 aligned, same size: only the two result loads and the stores of f4C/f4E use the two registers the other way
// round (retail loads a into v1 and b into a0 and stores in that order; ours loads b first). Tried the stores in either order and
// narrowing locals.
// A trap that shoots missiles: its tag holds the two numbers "a,b".
MissileTrap::MissileTrap(Point3 pos, int heading, char **tagList) : GameObject(pos, 0, tagList)
{
    int a = 0;
    int b = 0;
    if (tags[0])
        sscanf(tags[0], D_004850F0, &a, &b);
    flags |= 9;
    this->heading = heading;
    f4C = a;
    f4E = b;
}
#endif

// A flame that burns for `seconds` (without a limit when it is 0), with a random flicker phase and speed.
FireEffect::FireEffect(Point3 pos, float seconds) : GameObject(pos, 0, 0)
{
    flags |= 0x420C;
    f50 = 0;
    f4C.first = 0;
    if (seconds > 0)
        f50 = (int)(seconds * 60.0f);
    f56 = eRand() % 60;
    f54 = eRand() % 6000 + 8000;
    objectAddToRunList(this);
}

// A flame that goes out 120 frames from now; when `owner` is given it is linked to it.
LooseFire::LooseFire(Point3 pos, GameObject *owner) : GameObject(pos, 0, 0)
{
    ListHead *links = &f4C;
    links->first = 0;
    if (owner)
        listOnewayLink(links, (ListHead *)owner, owner);
    f50 = frameNm + 120;
    addEffect(5, this->pos);
    objectAddToRunList(this);
    flags |= 0x420C;
    radius = 10.0f;
}

LooseIceChunk::LooseIceChunk(Point3 pos, int drawFlags)
    : PhProp(pos, (char *)D_00485098, (char *)D_0046D020, (char *)D_0046D030, drawFlags, 0x30A, 0, 1.0f)
{
}

FrostStormIceChunk::FrostStormIceChunk(Point3 pos, int drawFlags)
    : PhProp(pos, (char *)D_00485098, (char *)D_0046D040, (char *)D_0046D050, drawFlags, 0x302, 0, 1.0f)
{
}

PhIce::PhIce(Point3 pos, char *lump, char *model, char *texture, long drawFlags, int c)
    : PhProp(pos, lump, model, texture, drawFlags, c, 0, 1.0f)
{
    f24C = 0;
    f248 = 0;
}

extern const char D_0046D010[];         // "equipmnt.lmp"
extern float D_00480910;                // the chunk's size
void matMakeTrans(Matrix34 *m, Point3 at);
void matRot(Matrix34 *m, int axis, short angle);
void matScale(Matrix34 *m, float x, float y, float z);

// A falling ice chunk: counts its frames down and draws itself spinning around the vertical axis.
void IceChunk::msg_run()
{
    Matrix34 mat;
    f4C--;
    matMakeTrans(&mat, pos);
    matRot(&mat, 2, frameNm * 128);
    matScale(&mat, D_00480910, D_00480910, 1.0f);
    _modelHeader *model = (_modelHeader *)lumpFindResource((char *)D_0046D010, (char *)D_0046D020);
    _texture *tex = (_texture *)lumpFindResource((char *)D_0046D010, (char *)D_0046D030);
    modelDraw(model, tex, 5, pos, &mat, 0, -1, 0, 0);
}

// An ice chunk with nothing left of its count is removed the next time it is drawn.
void IceChunk::msg_draw()
{
    if (f4C == 0)
        delete this;
}
