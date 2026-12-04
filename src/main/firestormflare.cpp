// FireStormFlare (main/SkillFireStorm): the boulders a firestorm throws.
#include "creature.h"

struct AmbientOffset {
    short v[4];
};
extern AmbientOffset D_00486240[];
extern char D_00486248[];       // "fx.lmp"
extern char D_00478060[];       // "boulder.vif"
extern char D_00478070[];       // "boulder.tex"
extern const float D_0048291C;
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
        AmbientOffset off = D_00486240[0];
        lightSetAmbientOffset(off.v);
        lightSetAmbientOnly();
        matMakeTransYawScale(&m, pos, 0, scale * D_0048291C);
        _modelHeader *vif = (_modelHeader *)lumpFindResource(D_00486248, D_00478060);
        _texture *tex = (_texture *)lumpFindResource(D_00486248, D_00478070);
        modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
        lightResetOptionalParams();
    }
}
