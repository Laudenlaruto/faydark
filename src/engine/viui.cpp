// Small accessors of srs/VIUI. The classes are partial: only the members these functions touch.

class VIUI {
public:
    void SetLanguage(int a0);

    char pad0[0x30 - 0x0];
    int f30;
};

void VIUI::SetLanguage(int a0)
{
    f30 = a0;
}
