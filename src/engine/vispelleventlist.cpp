// VISpellEventList: destructor.
class VISpellEventList {
public:
    ~VISpellEventList();
    void Destroy();
    VISpellEventList();

    int f0;
    int f4;
    int f8;
};

VISpellEventList::~VISpellEventList()
{
    Destroy();
}

VISpellEventList::VISpellEventList()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
}
