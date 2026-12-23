// Small accessors of srs/VISpellEffect. The classes are partial: only the members these functions touch.
class VIScene;

class VISpellEffect {
public:
    int Create(VIScene * a0);

    char pad0[0x8 - 0x0];
    VIScene *f8;
};

int VISpellEffect::Create(VIScene * a0)
{
    f8 = a0;
    return 0;
}
