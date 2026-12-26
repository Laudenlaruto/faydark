// VIHSpriteAnim::Clear.

class VIHSpriteAnim {
public:
    int Clear();

    char pad0[8];
    int f8;
    int fC;
    int f10;
    int f14;
    float f18;
    float f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    char *mData;
};

int VIHSpriteAnim::Clear()
{
    if (mData) {
        delete[] mData;
        mData = 0;
    }
    f18 = 10.0f;
    f1C = 1.0f;
    f8 = 0;
    fC = 0;
    f10 = 0;
    f20 = 0;
    f24 = 0;
    f28 = 0;
    f2C = 0;
    f30 = 0;
    return 0;
}
