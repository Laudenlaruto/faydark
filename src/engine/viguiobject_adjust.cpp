// One-step position easing of srs/VIGUIObject towards its focused or unfocused position. The
// class is partial: only the members these functions touch.

class VIGUIObject {
public:
    void AdjustX();

    char pad0[0x30];
    short x;
    short y;
    short targetX;
    short restX;
    short focusX;
    char pad3A[0x40 - 0x3A];
    int mode;
    char pad44[0x64 - 0x44];
    int focused;
};

void VIGUIObject::AdjustX()
{
    switch (mode) {
    case 0:
        break;
    case 1:
        if (focused)
            targetX = focusX;
        else
            targetX = restX;
        if (x != targetX) {
            if (x < targetX)
                x++;
            else
                x--;
        }
        break;
    }
}
