// FireFlare (main/FireFlare): the boulder a fire flare throws.
#include "creature.h"

struct AmbientOffset {
    short v[4];
};
extern AmbientOffset D_004862C0[];
extern char D_004862C8[];       // "fx.lmp"
extern char D_004785B0[];       // "boulder.vif"
extern char D_004785C0[];       // "boulder.tex"
void lightSetAmbientOnly();
void objectAddToRunList(GameObject *o);
class Skill;

class FireFlare : public GameObject {
public:
    Creature *caster;           // 0x4C
    int f50;
    Skill *skill;               // 0x54
    int hidden;                 // 0x58
    short f5C;
    short f5E;
    FireFlare(Point3 at, int a, Creature *c, Skill *s, short b);
    void msg_draw();
};

FireFlare::FireFlare(Point3 at, int a, Creature *c, Skill *s, short b) : GameObject(at, 0, 0)
{
    flags |= 0x421D;
    caster = c;
    skill = s;
    f50 = a;
    pos = at;
    radius = 24.0f;
    f5C = b;
    hidden = 0;
    f5E = 0;
    objectUpdateInGrid(this);
    objectAddToRunList(this);
}

void FireFlare::msg_draw()
{
    Matrix34 m;
    if (!hidden) {
        AmbientOffset off = D_004862C0[0];
        lightSetAmbientOffset(off.v);
        lightSetAmbientOnly();
        matMakeTransYawScale(&m, pos, 0, 0.850001f);
        _modelHeader *vif = (_modelHeader *)lumpFindResource(D_004862C8, D_004785B0);
        _texture *tex = (_texture *)lumpFindResource(D_004862C8, D_004785C0);
        modelDraw(vif, tex, 3, pos, &m, 0, -1, 0, 0);
        lightResetOptionalParams();
    }
}
