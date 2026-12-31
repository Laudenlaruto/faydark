// VIScene actor sprite type.
#include "viscene.h"

VISpriteType VIScene::GetActorSpriteType(int actor) const
{
    return sprites[((VIActor *)actor)->sprite]->type;
}
