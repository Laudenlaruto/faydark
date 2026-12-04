// FireArrowProjectile (main/FireArrowProjectile).
#include "creature.h"

extern _texture *haloTexture4;

class FireArrowProjectile : public GameObject {
public:
    void msg_draw();
};

// A red halo; the arrow's radius sets the spin.
void FireArrowProjectile::msg_draw()
{
    P_FaceSprite(pos, 10.0f, radius * 1408.0f, 0x93, 0x62, 0x49, 0x49, haloTexture4, 0, 6);
}
