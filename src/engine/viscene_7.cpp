// srs/VIScene.

class VIVect3;
struct VITerrainProfileBlend {
    char unknown0[0x20];
};

class VIWorld {
public:
    void CalcProfileBlend(const VIVect3 &position, VITerrainProfileBlend &blend);
};

class VIScene {
public:
    float CalcFarPlane(const VIVect3 &position);
    void CalcTimeOfDayClipPlanes(VITerrainProfileBlend &blend, float &nearPlane, float &farPlane);
    int unknown0;
    VIWorld world;
};

float VIScene::CalcFarPlane(const VIVect3 &position)
{
    float nearPlane;
    float farPlane;
    VITerrainProfileBlend blend;
    world.CalcProfileBlend(position, blend);
    CalcTimeOfDayClipPlanes(blend, nearPlane, farPlane);
    return farPlane;
}
