// VICamera::operator().

class VIRaster;
class VIVect3;

class VICamera {
public:
    int operator()(VIRaster &raster, VIVect3 &position, VIVect3 &target, float aspect);
    int Init(VIRaster &raster, const VIVect3 &position, const VIVect3 &target, float fov, float nearClip, float farClip,
              float aspect);

    float mFov;
    char pad4[0x10];
    float mNear;
    float mFar;
};

int VICamera::operator()(VIRaster &raster, VIVect3 &position, VIVect3 &target, float aspect)
{
    return Init(raster, position, target, mNear, mFar, mFov, aspect);
}
