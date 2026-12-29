// VIScene::SetPersonalLight: the light that goes with an actor. The classes are partial.
#define VIMATRIX44_CTOR
#include "vimath.h"

class VIColor32F;

class VIScene {
public:
    int SetPersonalLight(int actor, float range, const VIColor32F &color);
    int SetPersonalLight(const VIVect3 &position, float range, const VIColor32F &color);
    int GetActorTransform(int actor, VIMatrix44 &transform);
};

#ifdef NONMATCHING
// 70/72: retail reads x before 3.0f is ready and stores it by its own address the second time.
int VIScene::SetPersonalLight(int actor, float range, const VIColor32F &color)
{
    VIMatrix44 transform;
    VIVect3 position;
    GetActorTransform(actor, transform);
    position.Set(transform.row[3].x, transform.row[3].y, transform.row[3].z);
    position.Set(position.x + transform.row[1].x * 3.0f, position.y + transform.row[1].y * 3.0f, position.z + transform.row[1].z * 3.0f);
    return SetPersonalLight(position, range, color);
}
#endif
