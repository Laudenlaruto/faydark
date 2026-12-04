// MultiFireProjectile (main/MultiFireProjectile).
#include "gameobject.h"

extern "C" int sprintf(char *, const char *, ...);
void P_DeleteTrail(int id);

extern char D_004783F8[];       // "impct_mtl_ice%d.anm"
extern char D_00478410[];       // "impct_mtl_stone%d.anm"
extern char D_00486290[];       // "fx.lmp"

class MultiFireProjectile : public GameObject {
public:
    char pad4C[0x60 - 0x4C];
    int done;                   // 0x60
    char pad64[0x74 - 0x64];
    int trail;                  // 0x74
    void terminate(int hit);
};

// Ends the projectile once; a hit sounds off on ice (in the ice levels) or stone.
void MultiFireProjectile::terminate(int hit)
{
    if (!done) {
        P_DeleteTrail(trail);
        if (hit) {
            char name[0x40];
            if (levelFlags & 0x40000) {
                sprintf(name, D_004783F8, (eRand() & 3) + 1);
                addEffect(8, pos);
            } else {
                sprintf(name, D_00478410, (eRand() & 3) + 1);
                addEffect(2, pos);
            }
            soundPlaySequence((AnimationHeader *)lumpFindResource(D_00486290, name), this, 1.0f);
        }
        objectAddToDeleteList(this);
        done = 1;
    }
}
