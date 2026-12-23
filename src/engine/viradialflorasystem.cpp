// Small accessors of srs/VIRadialFloraSystem. The classes are partial: only the members these functions touch.
class VIScene;

class VIRadialFloraFilter {
public:
    int FilterActor(VIScene & a0, int a1);
};

int VIRadialFloraFilter::FilterActor(VIScene & a0, int a1)
{
    return 1;
}
