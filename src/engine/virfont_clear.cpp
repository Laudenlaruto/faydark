// VIRFont::Clear.

class VIRFont {
public:
    int Clear();

    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    char *mData;
};

int VIRFont::Clear()
{
    delete[] mData;
    f8 = 0;
    f1C = 1;
    f20 = 2;
    fC = -1;
    f10 = -1;
    f14 = 0;
    f18 = 0;
    f24 = 0;
    f28 = 0;
    f2C = 0;
    f30 = 0;
    f34 = 0;
    f38 = -1;
    f3C = -1;
    f40 = 0;
    f44 = 0;
    f48 = 0;
    f4C = 0;
    f50 = 0;
    mData = 0;
    return 0;
}
