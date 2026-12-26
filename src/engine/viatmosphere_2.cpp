// srs/VIAtmosphere.

class VIAtmosphere {
public:
    void SetIntensity(float value);
    void ClearAllSplashes();
    char unknown0[0x48];
    float intensity;
};

void VIAtmosphere::SetIntensity(float value)
{
    if (value > 0.0f && intensity == 0.0f)
        ClearAllSplashes();
    intensity = value;
}
