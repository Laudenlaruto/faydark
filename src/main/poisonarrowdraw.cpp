// PoisonArrowProjectile::msg_draw (unit main/SkillPoisonArrow), on its own: the projectile class is not declared yet.
#include "monsters.h"
#include "list.h"
#include "vec.h"

void matMakeTransYaw(Matrix34 *m, Point3 pos, short yaw);
void *callMemset(void *, int, unsigned int) __asm__("memset");
void lightSetAmbientOffset(short *p);
void lightResetOptionalParams(void);

class PoisonArrowProjectile {
public:
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x64 - 0x1C];
    short heading;              // 0x64
    void msg_draw();
};

// Draws the arrow (the first global item's model) a little ahead of its position, turned along its heading and lit greenish.
void PoisonArrowProjectile::msg_draw()
{
    Matrix34 mat;
    Point3 off;
    Point3 *p = &pos;
    int a = (int)item::globalItem[0].resource0;
    int b = (int)item::globalItem[0].resource1;

    off.x = icos(heading) * 8.0f;
    off.y = isin(heading) * 8.0f;
    off.z = 0.0f;
    matMakeTransYaw(&mat, Point3(p->x + off.x, p->y + off.y, p->z), heading - 0x4000);
    struct {
        int a;
        short b;
        short c;
    } attr;
    callMemset(&attr, 0, 8);
    attr.b = 0x80;
    lightSetAmbientOffset((short *)&attr);
    modelDraw((_modelHeader *)a, (_texture *)b, 1, *p, &mat, 0, -1, 0, 0);
    lightResetOptionalParams();
}
