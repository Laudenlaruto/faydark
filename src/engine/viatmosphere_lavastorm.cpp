// VIAtmosphere::SetLavastormIntensity.

class VIAtmosphere {
public:
    void SetLavastormIntensity(float intensity);
    void ClearAllFireballs();

    char pad0[0x4C];
    float mIntensity;
    char pad50[0x1180 - 0x50];
    int f1180;
    int f1184;
};

void VIAtmosphere::SetLavastormIntensity(float intensity)
{
    if (f1180 != -1 && f1184 != -1) {
        if (intensity > 0.0f && mIntensity == 0.0f)
            ClearAllFireballs();
        mIntensity = intensity;
    }
}
