// VISpellEffect constructor.

struct VIVect3 {
    int x;
    int y;
    int z;
    VIVect3() : x(0), y(0), z(0) {}
};

class VISpellEffect {
public:
    VISpellEffect();

    int f0;
    int f4;
    int f8;
    VIVect3 fC;
    VIVect3 f18;
    VIVect3 f24;
};

#ifdef NONMATCHING
// store order differs
VISpellEffect::VISpellEffect()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
}
#endif
