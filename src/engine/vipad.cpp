// VIPad: destructor.
class VIPad {
public:
    ~VIPad();
    void Close();
};

VIPad::~VIPad()
{
    Close();
}
