// Unit main/GutChunk.
#include "creature.h"
#include "gameobject.h"

void fxUpdateDust(int, int, int, int, int, int, int, int);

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

// A loose flame burns until the frame stored when it was lit.
void LooseFire::msg_run()
{
    if (f50 < frameNm)
        delete this;
}

// An ice chunk with nothing left of its count is removed the next time it is drawn.
void IceChunk::msg_draw()
{
    if (f4C == 0)
        delete this;
}
