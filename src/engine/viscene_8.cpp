// srs/VIScene.

class VIVect3 { public: float x, y, z; };
class VIRaster;

class VICamera {
public:
    void operator()(VIRaster &raster, float farPlane);
    char unknown0[0x1C];
    VIVect3 position;
};

class VIScene {
public:
    int SetFarPlane(VICamera &camera);
    float CalcFarPlane(const VIVect3 &position);
    char unknown0[0x4B9C];
    VIRaster *raster;
};

int VIScene::SetFarPlane(VICamera &camera)
{
    if (raster) {
        float farPlane = CalcFarPlane(camera.position);
        camera(*raster, farPlane);
    }
    return 0;
}
