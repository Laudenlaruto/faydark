// FireStormFlare (main/SkillFireStorm): the boulders a firestorm throws.
#include "creature.h"

void lightSetAmbientOnly();

class FireStormFlare : public GameObject {
public:
    char pad4C[0x50 - 0x4C];
    float scale;                // 0x50
    char pad54[0x58 - 0x54];
    int hidden;                 // 0x58
    void msg_draw();
};

void FireStormFlare::msg_draw()
{
    Matrix34 m;
    if (!hidden) {
        short off[4] = {200, 0, -150, 50};
        lightSetAmbientOffset(off);
        lightSetAmbientOnly();
        matMakeTransYawScale(&m, pos, 0, scale * 0.85f);
        _modelHeader *vif = (_modelHeader *)lumpFindResource("fx.lmp", "boulder.vif");
        _texture *tex = (_texture *)lumpFindResource("fx.lmp", "boulder.tex");
        modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
        lightResetOptionalParams();
    }
}
