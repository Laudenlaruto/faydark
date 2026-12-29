// Small accessors of srs/VISceneQuery. The classes are partial: only the members these functions touch.
class VIScene;

class VISceneQuery {
public:
    virtual int FilterActor(VIScene & a0, int a1);
    int Init();

    int f0;
};

int VISceneQuery::FilterActor(VIScene & a0, int a1)
{
    return 0;
}

int VISceneQuery::Init()
{
    f0 = 0;
    return 0;
}
