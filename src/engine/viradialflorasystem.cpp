// Small accessors of srs/VIRadialFloraSystem. The classes are partial: only the members these functions touch.
class VIScene;

class VIActorFilter {
public:
    virtual int FilterActor(VIScene &scene, int actor);

    int only;
};

class VIRadialFloraFilter : public VIActorFilter {
public:
    virtual int FilterActor(VIScene & a0, int a1);
};

int VIRadialFloraFilter::FilterActor(VIScene & a0, int a1)
{
    return 1;
}
