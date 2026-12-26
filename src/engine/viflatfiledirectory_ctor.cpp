// VIFlatFileDirectory constructor.

class VIFlatFile;

template <class T> class VIList {
public:
    VIList();

    char pad[0x10];
};

// The vtable pointer follows the members of the class introducing the virtual.
class VIFlatFileDirectoryBase {
public:
    VIFlatFileDirectoryBase() : f0(0), f4(0), f8(-1), fC(2) {}

    int f0;
    int f4;
    int f8;
    int fC;
    virtual void Update();
};

class VIFlatFileDirectory : public VIFlatFileDirectoryBase {
public:
    VIFlatFileDirectory();
    virtual void Update();

    int f14;
    VIList<VIFlatFile *> mFiles;
};

VIFlatFileDirectory::VIFlatFileDirectory()
{
    f14 = 0;
}
