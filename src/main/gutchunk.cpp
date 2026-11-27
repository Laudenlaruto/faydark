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

// An ice chunk with nothing left of its count is removed the next time it is drawn.
void IceChunk::msg_draw()
{
    if (f4C == 0)
        delete this;
}
