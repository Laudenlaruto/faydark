// VIPad: destructor.
class VIPad {
public:
    VIPad();
    ~VIPad();
    void Close();

    int f0;
    int f4;
    char pad8[0x34 - 0x8];
    int f34;
};

VIPad::~VIPad()
{
    Close();
}

VIPad::VIPad()
{
    f34 = 0;
    f0 = 0;
    f4 = 0;
}
