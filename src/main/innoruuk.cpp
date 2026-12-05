// Unit main/Innoruuk.
#include "innoruuk.h"

void modelSetRelightAttachment(Point3 pos);
void modelDrawAttachment(_modelHeader *model, _texture *tex, int flags, _modelHeader *parent, _drawRecord *rec,
                         unsigned long mask, int a, int b);
void modelResetOptionalParams();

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

extern int bossMeterCurrent;            // the boss's health, as the boss meter shows it
extern char bossMeterName[];            // the text key of the boss's name
extern "C" char *strcpy(char *dst, const char *src);
void soundResetStream(int stream);
void soundStartMusic(char *name, int flags);

// The trigger puts him on the boss meter and starts his music.
void Innoruuk::msg_trigger(int id)
{
    strcpy(bossMeterName, "Innoruuk");
    bossMeterCurrent = (int)hitPoints;
    soundResetStream(0);
    soundStartMusic("mx_boss_act5_innoruuk_l.vag", 0x103);
}

// The meter follows his hit points.
void Innoruuk::msg_hurt(float damage, GameObject *from, int kind)
{
    if (f3D8 == 0) {
        Creature::msg_hurt(damage, from, kind);
        bossMeterCurrent = (int)hitPoints;
    }
}
