// Small accessors of srs/VIUI. The classes are partial: only the members these functions touch.

class VIRaster {
public:
    void Begin2D();
    void End2D();
};

class VIStringTable {
public:
    void Unload();
    char pad0[0x10];
};

class VIUI {
public:
    void Close();
    void SetLanguage(int a0);
    void Begin2D();
    void End2D();

    VIStringTable tables[3];
    int f30;
    char pad34[0x48 - 0x34];
    VIRaster *f48;
    int f4C;
    int f50;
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

void VIUI::Close()
{
    tables[0].Unload();
    tables[1].Unload();
    tables[2].Unload();
    f48 = 0;
    f4C = 0;
    f50 = 0;
}
