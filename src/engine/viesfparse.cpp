// Small accessors of srs/VIESFParse. The classes are partial: only the members these functions touch.

class VIESFParse {
public:
    int SetPermResource(int a0);
    void SetProgressCallback(void (*a0)(void *), void *a1);
    ~VIESFParse();

    int f0;
    void (*f4)(void *);
    void *f8;
};

VIESFParse::~VIESFParse()
{
}

int VIESFParse::SetPermResource(int a0)
{
    f0 = a0;
    return 0;
}

void VIESFParse::SetProgressCallback(void (*a0)(void *), void *a1)
{
    f4 = a0;
    f8 = a1;
}
