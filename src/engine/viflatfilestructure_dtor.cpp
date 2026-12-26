// VIFlatFileStructure destructor.

class VIFlatFileDirectory {
public:
    ~VIFlatFileDirectory();
};

class VIFlatFileStructure {
public:
    ~VIFlatFileStructure();

    VIFlatFileDirectory mMember;
};

VIFlatFileStructure::~VIFlatFileStructure()
{
}
