// Unit main/FireBomblet.
#include "gameobject.h"
#include "light.h"
#include "item.h"

extern GameObject::resourceMap bombResMap[];
extern const char D_00477758[]; // "frequency"
extern const char D_004860B8[]; // "skydrop"
extern const char D_004860C0[]; // "fireOK"
void objectAddToRunList(GameObject *o);

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring a FireBomb constructor in gameobject.h changes the
// code of Cyclops::Cyclops (214/228, unrelated file), so the declaration and this definition stay out of the build.
// A fire bomb dropper: "frequency" seconds (60 frames each, default 240 frames) between drops, from a random start.
FireBomb::FireBomb(Point3 pos, short heading, char **tags) : GameObject(pos, bombResMap, tags)
{
    radius = 60.0f;
    this->heading = heading;
    flags = 0x4001;
    f4D = 0;
    objectAddToRunList(this);
    if (findTagString((char *)D_00477758, 0))
        f50 = findTagInt((char *)D_00477758, 0) * 60;
    else
        f50 = 240;
    if (findTagString((char *)D_004860B8, 0))
        f4E = findTagInt((char *)D_004860B8, 0);
    else
        f4E = 0;
    if (findTagString((char *)D_004860C0, 0))
        f4F = findTagInt((char *)D_004860C0, 0);
    else
        f4F = 1;
    f54 = syncRand() % f50;
}
#endif

FireBomblet::~FireBomblet() { lightDeactivate(&light); }

struct Amb4 {
    short s[4];
};
extern Amb4 D_004860D0[];
void matIdent(Matrix34 *m);
void matTrans(Matrix34 *m, float x, float y, float z);
void matRot(Matrix34 *m, int axis, short angle);

// Same as FireBomblet::msg_draw, with the tumble angle at 0x5A and the draw flags in the 64-bit field at 0x68.
extern Amb4 D_004860D8[];
void FireBombletJr::msg_draw()
{
    Matrix34 mat;
    Amb4 amb = D_004860D8[0];
    lightSetAmbientOffset(amb.s);
    lightSetAmbientOnly();
    matIdent(&mat);
    matTrans(&mat, pos.x, pos.y, pos.z);
    matRot(&mat, 2, heading);
    matRot(&mat, 0, f5A);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, f68, 0, 0);
    lightResetOptionalParams();
}

extern char cutMode;
void *blockAlloc(int size);

// Each bounce halves its velocity and keeps it upwards; a lit one (f59) sheds a small fire near itself every 37th frame.
void FireBombletJr::bounce()
{
    Point3 *v = &f4C;
    f58++;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    x *= 0.5f;
    y *= 0.5f;
    z *= 0.5f;
    v->x = x;
    v->y = y;
    v->z = z;
    if (f4C.z < 0.0f)
        f4C.z = -f4C.z;
    Point3 at;
    at.z = pos.z;
    if (f59) {
        if (cutMode || frameNm % 37 == 0) {
            at.x = pos.x + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            at.y = pos.y + ((syncRand() * 0.0000152587890625f - 0.5f) * (syncRand() * 0.0000152587890625f * 40.0f + 10.0f));
            new (blockAlloc(sizeof(StaticFire))) StaticFire(at, 240.0f, (unsigned)syncRand() % 3 * 60 + 120, 0.5f);
        }
    }
}

#ifdef NONMATCHING
// NONMATCHING: matches by itself (tools/match.py OK), but declaring msg_draw in gameobject.h changes the code of
// Cyclops::Cyclops and Player::msg_hurt (unrelated files), so the declaration and this definition stay out of the build.
// Lit by the ambient light alone, turned by its heading and its tumble.
void FireBomblet::msg_draw()
{
    Matrix34 mat;
    Amb4 amb = D_004860D0[0];
    lightSetAmbientOffset(amb.s);
    lightSetAmbientOnly();
    matIdent(&mat);
    matTrans(&mat, pos.x, pos.y, pos.z);
    matRot(&mat, 2, heading);
    matRot(&mat, 0, fA8);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, fB0, 0, 0);
    lightResetOptionalParams();
}
#endif
