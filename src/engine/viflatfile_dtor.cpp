// VIFlatFile destructor.

extern "C" void __wrap_free(void *);

class VIFlatFileLayout {
public:
    void *f0;
    void *f4;
    int f8;
    int fC;
};

class VIFlatFile : public VIFlatFileLayout {
public:
    virtual void Dummy();
    virtual ~VIFlatFile();
};

VIFlatFile::~VIFlatFile()
{
    if (f0) {
        __wrap_free(f0);
        f0 = 0;
    }
    if (f4) {
        __wrap_free(f4);
        f4 = 0;
    }
    f8 = -1;
    fC = 0;
}
