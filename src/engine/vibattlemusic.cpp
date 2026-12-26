// Small accessors of srs/VIBattleMusic. The classes are partial: only the members these functions touch.

class VIBattleMusic {
public:
    ~VIBattleMusic();
    void Free();
    void Unload();
    VIBattleMusic();

    int f0;
    int f4;
    int f8;
    int fC;
};

VIBattleMusic::VIBattleMusic()
{
    f0 = 0;
}

VIBattleMusic::~VIBattleMusic()
{
    Free();
}

void VIBattleMusic::Free()
{
    if (f0) {
        Unload();
        f0 = 0;
        fC = 0;
        f4 = -1;
    }
}
