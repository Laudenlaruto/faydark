// VIScene::SetupTimeOfDay.

class VICamera;
class VITerrainProfileBlend;

class VIScene {
public:
    int SetupTimeOfDay(VICamera &camera, VITerrainProfileBlend &blend, unsigned int flags);
    void SetupTimeOfDayLights(VICamera &camera, VITerrainProfileBlend &blend);
    void SetupTimeOfDayFog(VITerrainProfileBlend &blend, unsigned int flags);
    void SetupTimeOfDaySky(VITerrainProfileBlend &blend);
};

int VIScene::SetupTimeOfDay(VICamera &camera, VITerrainProfileBlend &blend, unsigned int flags)
{
    SetupTimeOfDayLights(camera, blend);
    SetupTimeOfDayFog(blend, flags);
    SetupTimeOfDaySky(blend);
    return 0;
}
