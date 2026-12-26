// VISurface: destructor.
class VISurface {
public:
    ~VISurface();
    void Deallocate();
};

VISurface::~VISurface()
{
    Deallocate();
}
