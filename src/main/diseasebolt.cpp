// DiseaseBolt (main/DiseaseBolt).
#include "creature.h"

extern char D_00486170[];       // "fx.lmp"
extern char D_00477AB8[];       // "skull.vif"
extern char D_00477AC8[];       // "skull.tex"

class DiseaseBolt : public GameObject {
public:
    void msg_draw();
};

// A green-lit skull, turned a quarter and a bit from the bolt's heading.
void DiseaseBolt::msg_draw()
{
    Matrix34 m;
    matMakeTransYawScale(&m, pos, heading + 0x40E4, 1.0f);
    short color[4];
    color[0] = 7;
    color[1] = 0x11;
    color[2] = 7;
    color[3] = 0;
    lightSetAmbientColor(color);
    _modelHeader *vif = (_modelHeader *)lumpFindResource(D_00486170, D_00477AB8);
    _texture *tex = (_texture *)lumpFindResource(D_00486170, D_00477AC8);
    modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
    lightResetOptionalParams();
}
