// VIWalkCamera orbit distance.

class VIWalkCamera {
public:
    int SetOrbitDistance(float distance);

    char pad0[0x1D0];
    float f1D0;
    float f1D4;
    float f1D8;
    char pad1[0x228 - 0x1DC];
    float f228;
    float f22C;
    float f230;
    char pad2[0x260 - 0x234];
    float mMin;
    float mMax;
};

int VIWalkCamera::SetOrbitDistance(float distance)
{
    float d = distance >? mMin;
    d = d <? mMax;
    f230 = 0.0f;
    f1D0 = d;
    f1D4 = 0.0f;
    f22C = 0.0f;
    f1D8 = 0.0f;
    f228 = d;
    return 0;
}
