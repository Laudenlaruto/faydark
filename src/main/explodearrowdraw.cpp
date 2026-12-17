// ExplodeArrowProjectile::msg_draw (unit main/ExplodeArrowProjectile), on its own: the projectile class is not declared yet.
#include "monsters.h"
#include "list.h"
#include "vec.h"

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);

class ExplodeArrowProjectile {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x64 - 0x1C];
    unsigned short heading;     // 0x64
    void msg_draw();
};

// Draws the arrow (the first global item's model) at its position, turned along its heading.
void ExplodeArrowProjectile::msg_draw()
{
    Matrix34 mat;
    _modelHeader *model = (_modelHeader *)item::globalItem[0].resource0;
    _texture *tex = (_texture *)item::globalItem[0].resource1;
    int angle = (int)heading - 0x4000;
    matMakeTransYaw(&mat, pos, (angle << 16) >> 16);
    modelDraw(model, tex, 1, pos, &mat, 0, -1, 0, 0);
}
