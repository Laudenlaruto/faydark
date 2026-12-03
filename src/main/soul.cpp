// Unit main/Soul.
#include "soul.h"
#include "demon.h"
#include "math3d.h"

extern char levelName[];
extern const char D_00485240[];     // "airhub"
extern "C" int strcasecmp(const char *a, const char *b);

// Whether a Demon that is not flagged 8 stands within 300 units.
int Soul::demonNear()
{
    GameObject *list[128];
    Point3 lo, hi;
    Point3 *plo = &lo, *phi = &hi;
    float lx = pos.x - 300.0f;
    float ly = pos.y - 300.0f;
    float lz = pos.z - 300.0f;
    plo->x = lx;
    lo.y = ly;
    lo.z = lz;
    float hx = pos.x + 300.0f;
    float hy = pos.y + 300.0f;
    float hz = pos.z + 300.0f;
    phi->x = hx;
    hi.y = hy;
    hi.z = hz;
    objectFindInBox(lo, hi, list, 128);
    for (int i = 0; list[i]; i++) {
        if (typeid(*list[i]) == typeid(Demon) && !(list[i]->flags & 8))
            return 1;
    }
    return 0;
}

_drawRecord *modelGetAttachmentMatrix(_modelHeader *m, AnimationState *a, int index, Matrix34 *out, float scale);
void matRot(Matrix34 *m, int axis, short angle);
// Minion::getSoulAttachMatrix(Matrix34 *): declared as a plain function so creature.h (which every unit includes) stays as is.
void getSoulAttachMatrix(Minion *m, Matrix34 *out) asm("getSoulAttachMatrix__6MinionP8Matrix34");

// Carried by a minion it is drawn on the minion's attachment point; in state 0x11 it is drawn turned over.
void Soul::msg_draw()
{
    if (owner) {
        Matrix34 m1, m2;
        getSoulAttachMatrix(owner->minion, &m1);
        modelGetAttachmentMatrix((_modelHeader *)resources[3].anim, &animation, 0, &m2, 1.0f);
        matInvert(&m2, &m2);
        matMul(&m1, &m2, &m1);
        Point3 at;
        Point3 *pat = &at;
        pat->x = pos.x;
        at.y = pos.y;
        at.z = pos.z + height * 0.5f;
        _drawRecord *rec = modelDrawShadow((_modelHeader *)resources[3].anim, 1, &m1, &animation, 0);
        modelDraw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 1, at, &m1, &animation,
                  activeChunks, rec, 0);
    } else if (state == 0x11) {
        Point3 at;
        Matrix34 m3;
        Point3 *pat = &at;
        pat->x = pos.x;
        at.y = pos.y;
        at.z = pos.z + height * 0.5f;
        matMakeTransYawScale(&m3, pos, (short)(heading + 0x5F40), speedScale);
        matRot(&m3, 0, 0x4FA0);
        _drawRecord *rec = modelDrawShadow((_modelHeader *)resources[3].anim, 1, &m3, &animation, 0);
        modelDraw((_modelHeader *)resources[3].anim, (_texture *)resources[4].anim, 1, at, &m3, &animation,
                  activeChunks, rec, 0);
    } else {
        draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    }
}

// On trigger 0 it goes to state 10 with its processing flag cleared for the change.
void Soul::msg_trigger(int id)
{
    if (id != 0)
        return;
    char saved = processing;
    processing = 0;
    setState(10);
    processing = saved;
}

// Nothing is saved (or loaded, below) in the "airhub" level; returns the number of bytes used.
int Soul::msg_save(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_save(buf);
    return buf - start;
}

int Soul::msg_load(char *buf)
{
    char *start = buf;
    if (strcasecmp(levelName + 0x51, D_00485240) != 0)
        buf += Creature::msg_load(buf);
    return buf - start;
}
