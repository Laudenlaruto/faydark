// VISpellEventList: destructor.
class VISpellEventList {
public:
    ~VISpellEventList();
    void Destroy();
};

VISpellEventList::~VISpellEventList()
{
    Destroy();
}
