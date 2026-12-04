// FireFlare (main/FireFlare): the boulder a fire flare throws.
#include "creature.h"

struct AmbientOffset {
    short v[4];
};
extern AmbientOffset D_004862C0[];
extern char D_004862C8[];       // "fx.lmp"
extern char D_004785B0[];       // "boulder.vif"
extern char D_004785C0[];       // "boulder.tex"
extern const float D_00482A80;
void lightSetAmbientOnly();

class FireFlare : public GameObject {
public:
    char pad4C[0x58 - 0x4C];
    int hidden;                 // 0x58
    void msg_draw();
};

void FireFlare::msg_draw()
{
    Matrix34 m;
    if (!hidden) {
        AmbientOffset off = D_004862C0[0];
        lightSetAmbientOffset(off.v);
        lightSetAmbientOnly();
        matMakeTransYawScale(&m, pos, 0, D_00482A80);
        _modelHeader *vif = (_modelHeader *)lumpFindResource(D_004862C8, D_004785B0);
        _texture *tex = (_texture *)lumpFindResource(D_004862C8, D_004785C0);
        modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
        lightResetOptionalParams();
    }
}
