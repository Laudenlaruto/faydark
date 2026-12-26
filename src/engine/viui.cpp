// Small accessors of srs/VIUI. The classes are partial: only the members these functions touch.

class VIRaster {
public:
    void Begin2D();
    void End2D();
};

class VIUI {
public:
    void SetLanguage(int a0);
    void Begin2D();
    void End2D();

    char pad0[0x30 - 0x0];
    int f30;
    char pad34[0x48 - 0x34];
    VIRaster *f48;
};

void VIUI::SetLanguage(int a0)
{
    f30 = a0;
}

void VIUI::Begin2D()
{
    f48->Begin2D();
}

void VIUI::End2D()
{
    f48->End2D();
}
