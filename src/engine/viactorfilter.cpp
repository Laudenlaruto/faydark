// Small accessors of srs/VIActorFilter. The classes are partial: only the members these functions touch.

class VIScene;

class VIActorFilter {
public:
    int Init(int a0);
    int Init();
    virtual int FilterActor(VIScene &a0, int a1);

    int f0;
};

int VIActorFilter::Init(int a0)
{
    f0 = a0;
    return 0;
}

int VIActorFilter::Init()
{
    f0 = -1;
    return 0;
}

int VIActorFilter::FilterActor(VIScene &a0, int a1)
{
    return a1 == f0;
}
