// HolyBolt::msg_draw (unit main/SkillDismissUndead), on its own: the bolt is declared only as far as its draw uses it.
#include "creature.h"
#include "item.h"
#include "resource.h"
#include "vec.h"
#include "math3d.h"

extern char D_00486500[];       // "fx.lmp"
extern char D_004797C0[];       // the skull mesh
extern char D_004797D0[];       // the skull texture
extern HaloDef D_004797E0;
struct Ambient {
    short v[4];
};
extern Ambient D_00486510[];    // ambient offset while the skull is drawn

void matMakeTransYaw(Matrix34 *m, Point3 at, short yaw);
void lightResetOptionalParams();
void matRot(Matrix34 *m, int axis, short ang);

class HolyBolt {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x38 - 0x1C];
    short heading;              // 0x38
    void msg_draw();
};

// Draws the spinning skull with its halo and a bluish ambient light.
void HolyBolt::msg_draw()
{
    static ResourceMap skullVif(D_00486500, D_004797C0);
    static ResourceMap skullTex(D_00486500, D_004797D0);
    _modelHeader *model = (_modelHeader *)skullVif.get();
    _texture *tex = (_texture *)skullTex.get();
    HaloDef halo = D_004797E0;
    modelSetHalo(&halo, 2);
    Ambient ambient = D_00486510[0];
    lightSetAmbientOffset(ambient.v);
    Matrix34 mat;
    matMakeTransYaw(&mat, pos, heading + 0x4000);
    matRot(&mat, 0, (short)(frameNm << 10));
    modelDraw(model, tex, 3, pos, &mat, 0, -1, 0, 0);
    lightResetOptionalParams();
}
