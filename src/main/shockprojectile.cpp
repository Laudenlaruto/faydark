// ShockProjectile (main/ShockProjectile).
#include "creature.h"
#include "innoruuk.h"


// A grey flare that fades over its last 300 frames and wobbles with the frame counter.
void ShockProjectile::msg_draw()
{
    float fade = (endFrame - frameNm + 300) * 0.033333332f;
    if (fade > 1.0f)
        fade = 1.0f;
    float wobble = isin(frameNm % 0x8000 * 0x1DD7);
    float size = fade * 15152.0f;
    int a = (int)(size * 0.195006f);
    P_FaceSprite(pos, 0.0f, (float)(int)(size + wobble * (float)a), 0x80, 0x80, 0x80, (int)(fade * 128.0f),
                 haloTexture5, (short)(frameNm << 10), 1);
}

// Whether obj is already one of the targets this bolt has chained to.
int ShockProjectile::alreadyChained(GameObject *obj)
{
    ShockChainLink *node = (ShockChainLink *)list54.first;
    int result = 0;
    if (node) {
        do {
            result = 1;
            if (node->target == obj)
                return result;
            node = node->next;
        } while (node);
    }
    return 0;
}

ShockProjectile::~ShockProjectile() {}
