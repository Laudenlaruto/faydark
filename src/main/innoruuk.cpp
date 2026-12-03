// Unit main/Innoruuk.
#include "innoruuk.h"

#if 0
// Matches (tools/match.py OK) once Innoruuk is declared with its fields (f3C0 at 0x3C0, `short glow[3]` at 0x490) in
// monsters.h, but those new names in a shared header shift Creature::msg_poke (+8 bytes, matched by luck) and equipMenu /
// shopFrame; waits until those are isolated. Needs modelSetRelightAttachment(Point3), modelDrawAttachment and
// modelResetOptionalParams declared.
// Draws it; while f3C0 is set its second model goes on it, relit with its own ambient offset.
void Innoruuk::msg_draw()
{
    _drawRecord *rec = draw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0);
    if (f3C0) {
        modelSetRelightAttachment(pos);
        lightSetAmbientOffset(glow);
        modelDrawAttachment((_modelHeader *)resources[0x15].anim, (_texture *)resources[0x16].anim, 0,
                            (_modelHeader *)resources[1].anim, rec, -1, -1, 0);
        lightResetOptionalParams();
        modelResetOptionalParams();
    }
}
#endif

// Whether the shock already went through `o`.
int HateProjectile::alreadyChained(GameObject *o)
{
    for (__listNode *n = chain.first; n; n = n->next) {
        if (n->object == o)
            return 1;
    }
    return 0;
}

// The chained shock's glow: fades in over the last 180 frames before its end frame, pulsing with the frame counter.
void HateProjectile::msg_draw()
{
    float k = (float)(endFrame - frameNm + 180) * 0.03333333135f;
    if (k > 1.0f)
        k = 1.0f;
    float s = isin((frameNm % 32768) * 0xA8D);
    float a = k * 10000.0f;
    P_FaceSprite(pos, 0.0f, (float)(int)(a + s * (float)(int)(a * 0.25f)), 0x50, 0, 0, (int)(k * 128.0f), haloTexture5,
                 (short)(frameNm << 10), 1);
}
