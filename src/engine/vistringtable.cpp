// VIStringTable: destructor.
class VIStringTable {
public:
    ~VIStringTable();
    void Unload();
    VIStringTable();

    int f0;
    int f4;
    int f8;
    int fC;
};

VIStringTable::~VIStringTable()
{
    Unload();
}

VIStringTable::VIStringTable()
{
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = 0;
}

void VIStringTable::Unload()
{
    if (f8)
        delete[] (char *)f8;
    if (fC)
        delete[] (char *)fC;
    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = 0;
}
