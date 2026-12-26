// srs/VIBoltHarmonic.

class VIBoltHarmonic {
public:
    int Create(int count, float a, float b);
    void GenerateSamples(int index);
    char unknown0[0x19C];
    int count;
    int f1A0;
    float f1A4;
    float f1A8;
};

int VIBoltHarmonic::Create(int samples, float a, float b)
{
    count = samples;
    f1A4 = b;
    f1A8 = a;
    f1A0 = 0;
    GenerateSamples(0);
    GenerateSamples(1);
    return 0;
}
