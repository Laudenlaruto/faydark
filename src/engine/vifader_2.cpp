// srs/VIFader.

class VIFader {
public:
    void Begin(float target, float time);
    char unknown0[8];
    float value;
    float target;
    float rate;
};

void VIFader::Begin(float to, float time)
{
    if (time == 0.0f) {
        target = to;
        value = to;
        rate = 0.0f;
    } else {
        target = to;
        rate = (to - value) / time;
    }
}
