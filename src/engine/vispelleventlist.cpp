// VISpellEventList: destructor.
class VIScene;
struct VISpellEvent { int unknown[11]; };

class VISpellEventList {
public:
    ~VISpellEventList();
    void Destroy();
    VISpellEventList();
    int Create(int n, VIScene *s);

    VIScene *scene;       // 0x00
    int count;            // 0x04
    VISpellEvent *events; // 0x08
};

VISpellEventList::~VISpellEventList()
{
    Destroy();
}

VISpellEventList::VISpellEventList()
{
    scene = 0;
    count = 0;
    events = 0;
}

int VISpellEventList::Create(int n, VIScene *s)
{
    scene = s;
    if (events)
        Destroy();
    count = n;
    events = new VISpellEvent[n];
    return 0;
}
