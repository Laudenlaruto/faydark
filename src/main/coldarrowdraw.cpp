// ColdArrowProjectile::msg_draw (unit main/ColdArrowProjectile).
#include "monsters.h"
#include "list.h"
#include "vec.h"

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void lightSetAmbientOffset(short *p);
void lightResetOptionalParams(void);

class ColdArrowProjectile {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x64 - 0x1C];
    short heading;              // 0x64
    void msg_draw();
};

// Draws the arrow (the first global item's model) turned along its heading and lit blue.
void ColdArrowProjectile::msg_draw()
{
    Matrix34 mat;
    Point3 off;
    Point3 *p = &pos;
    int a = (int)item::globalItem[0].resource0;
    int b = (int)item::globalItem[0].resource1;

    off.x = icos(heading) * 13.276893f;
    off.y = isin(heading) * 13.276893f;
    off.z = 0.0f;
    matMakeTransYaw(&mat, *p, heading - 0x4000);
    short ambient[4] = {0, 0, 0x80, 0};
    lightSetAmbientOffset(ambient);
    modelDraw((_modelHeader *)a, (_texture *)b, 1, *p, &mat, 0, -1, 0, 0);
    lightResetOptionalParams();
}
