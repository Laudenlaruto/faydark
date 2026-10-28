// Unit main/worldInitWorld: world setup and queries.
#include "prop.h"

extern const float D_004800C4;
extern float farClip;
void worldSetFrustum(float, float, float, float);

float worldQueryLightMap(_worldHeader *header, Point3 pos)
{
    return 1.0f;
}

void worldInit()
{
    farClip = 1800.0f;
    worldSetFrustum(50.0f, D_004800C4, 80.0f, 1.0f);
}
