// Small members of srs/VIGUIText. The class is partial: only the members these functions touch.

class VIGUIText {
public:
    void SetMaxChars(int a0);

    char pad0[0xC4 - 0x0];
    int fC4;
};

void VIGUIText::SetMaxChars(int a0)
{
    if (a0 >= -1) {
        fC4 = a0;
    }
}
