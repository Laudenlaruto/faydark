// Small members of srs/VIWalkCamera. The class is partial: only the members these functions touch.

class VIWalkCamera {
public:
    int SetOrbitPitchAngle(float a0);

    char pad0[0x1B0 - 0x0];
    float f1B0;
    char pad1B4[0x208 - 0x1B4];
    float f208;
};

int VIWalkCamera::SetOrbitPitchAngle(float a0)
{
    f208 = a0;
    f1B0 = a0;
    return 0;
}
