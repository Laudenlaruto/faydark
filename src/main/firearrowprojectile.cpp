// FireArrowProjectile (main/FireArrowProjectile).
#include "gameobject.h"

extern _texture *haloTexture4;
extern char D_00486260[];       // "fx.lmp"
extern char D_004781C8[];       // "spel_we_firearrow_hit.anm"

class FireArrowProjectile : public GameObject {
public:
    char pad4C[0x60 - 0x4C];
    int done;                   // 0x60
    void msg_draw();
    void terminate(int hit);
};

// A red halo; the arrow's radius sets the spin.
void FireArrowProjectile::msg_draw()
{
    P_FaceSprite(pos, 10.0f, radius * 1408.0f, 0x93, 0x62, 0x49, 0x49, haloTexture4, 0, 6);
}

// Ends the arrow once; a hit (1) leaves a burning patch and any hit plays the sound.
void FireArrowProjectile::terminate(int hit)
{
    if (!done) {
        if (hit == 1)
            new (blockAlloc(sizeof(StaticFire))) StaticFire(pos, 300.0f, 0x3FC, 0.5f);
        if (hit)
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486260, D_004781C8), this, 1.0f);
        objectAddToDeleteList(this);
        done = 1;
    }
}
