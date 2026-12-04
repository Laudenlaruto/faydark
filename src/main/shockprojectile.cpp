// ShockProjectile (main/ShockProjectile).
#include "creature.h"
#include "innoruuk.h"

extern const float D_004825E8;
extern const float D_004825EC;
extern const float D_004825F0;

// A grey flare that fades over its last 300 frames and wobbles with the frame counter.
void ShockProjectile::msg_draw()
{
    float fade = (endFrame - frameNm + 300) * D_004825E8;
    if (fade > 1.0f)
        fade = 1.0f;
    float wobble = isin(frameNm % 0x8000 * 0x1DD7);
    float size = fade * D_004825EC;
    int a = (int)(size * D_004825F0);
    P_FaceSprite(pos, 0.0f, (float)(int)(size + wobble * (float)a), 0x80, 0x80, 0x80, (int)(fade * 128.0f),
                 haloTexture5, (short)(frameNm << 10), 1);
}
