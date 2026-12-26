// VIFader: destructor.
class VIFader {
public:
    ~VIFader();
    void Free();
};

VIFader::~VIFader()
{
    Free();
}
