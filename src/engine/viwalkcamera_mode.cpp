// VIWalkCamera::SetCameraMode.

enum VIWalkCameraMode { VIWALKCAMERA_0, VIWALKCAMERA_1, VIWALKCAMERA_2, VIWALKCAMERA_3 };

class VIWalkCamera {
public:
    int SetCameraMode(VIWalkCameraMode mode);

    char pad0[0xBC];
    float fBC;
    char padC0[0xF8 - 0xC0];
    int fF8;
    char padFC[0x108 - 0xFC];
    float f108;
    char pad10C[0x144 - 0x10C];
    float f144;
    char pad148[0x180 - 0x148];
    int f180;
    char pad184[0x190 - 0x184];
    float f190;
    char pad194[0x27C - 0x194];
    VIWalkCameraMode mMode;
};

int VIWalkCamera::SetCameraMode(VIWalkCameraMode mode)
{
    mMode = mode;
    if (mode == VIWALKCAMERA_3) {
        fF8 |= 0x100;
        f180 |= 0x100;
        f108 = fBC;
        f190 = f144;
    } else {
        fF8 &= ~0x100;
        f180 &= ~0x100;
    }
    return 0;
}
