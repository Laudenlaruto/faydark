// VIUI constructor.

class VIStringTable {
public:
    VIStringTable();

    char pad[0x10];
};

class VIFont {
public:
    VIFont();

    char pad[0x10];
};

class VIUI {
public:
    VIUI();

    VIStringTable mTable0;
    VIStringTable mTable1;
    VIStringTable mTable2;
    char pad30[8];
    VIFont mFont;
    int f48;
    int f4C;
    int f50;
};

VIUI::VIUI()
{
    f48 = 0;
    f4C = 0;
    f50 = 0;
}
