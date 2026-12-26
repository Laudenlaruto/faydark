// VIWalkCamera default orbit pitch.
class VIWalkCamera {
public:
    int SetDefOrbitPitchAngle(float a);
    int SetOrbitPitchAngle(float a) { pitch = a; targetPitch = a; return 0; }

    char pad0[0x1B0];
    float pitch;        // 0x1B0
    char pad1B4[0x208 - 0x1B4];
    float targetPitch;  // 0x208
    char pad20C[0x268 - 0x20C];
    float defPitch;     // 0x268
};

#ifdef NONMATCHING
// store order of the three pitch fields differs.
int VIWalkCamera::SetDefOrbitPitchAngle(float a)
{
    defPitch = a;
    SetOrbitPitchAngle(a);
    return 0;
}
#endif
