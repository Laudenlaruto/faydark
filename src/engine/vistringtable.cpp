// VIStringTable: destructor.
class VIStringTable {
public:
    ~VIStringTable();
    void Unload();
};

VIStringTable::~VIStringTable()
{
    Unload();
}
