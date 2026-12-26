// srs/VIGUIObject: stepping the alpha towards its target.

class VIGUIObject {
public:
    void AdjustAlpha();

    char pad0[0x40];
    int state;                      // 0x40
    char pad44[0x64 - 0x44];
    int selected;                   // 0x64
    int unknown68, unknown6C;
    float alpha;                    // 0x70
    float target;                   // 0x74
    float alphaLow;                 // 0x78
    float alphaHigh;                // 0x7C
    float step;                     // 0x80
};

void VIGUIObject::AdjustAlpha()
{
    switch (state) {
    case 2:
        if (selected)
            target = alphaHigh;
        else
            target = alphaLow;
        if (alpha != target) {
            if (alpha < target)
                alpha += step;
            else
                alpha -= step;
        }
        break;
    case 3:
        if (alpha != target) {
            if (alpha < target)
                alpha += step;
            else
                alpha -= step;
        }
        break;
    }
}
