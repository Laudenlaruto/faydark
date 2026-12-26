// Small accessors of srs/VIBattleMusic. The classes are partial: only the members these functions touch.

class VIBattleMusic {
public:
    ~VIBattleMusic();
    void Free();
    VIBattleMusic();

    int f0;
};

VIBattleMusic::VIBattleMusic()
{
    f0 = 0;
}

VIBattleMusic::~VIBattleMusic()
{
    Free();
}
