// srs/VIMotifBlender.

class VIMotifBlender {
public:
    void SetFactor(float factor);
    char unknown0[0x14];
    float factor;
    int dirty;
};

void VIMotifBlender::SetFactor(float value)
{
    if (factor != value) {
        factor = value;
        dirty = 1;
    }
}
