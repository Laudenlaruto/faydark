// srs/VIAtmosphere: how far the sky has clouded over. The class is partial.

class VIAtmosphere {
public:
    float GetOvercastInterp();

    char pad0[0x5EC];
    int from;                   // 0x5EC
    int to;                     // 0x5F0
    char pad5F4[0x608 - 0x5F4];
    float progress;             // 0x608
};

float VIAtmosphere::GetOvercastInterp()
{
    if (from == 0) {
        if (to == 0)
            return 0.0f;
        if (to == 1)
            return progress;
    }
    if (from == 1 && to == 0)
        return 1.0f - progress;
    return 1.0f;
}
