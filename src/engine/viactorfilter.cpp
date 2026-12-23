// Small accessors of srs/VIActorFilter. The classes are partial: only the members these functions touch.

class VIActorFilter {
public:
    int Init(int a0);

    int f0;
};

int VIActorFilter::Init(int a0)
{
    f0 = a0;
    return 0;
}
