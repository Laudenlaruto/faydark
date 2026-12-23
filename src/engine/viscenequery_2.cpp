// Small accessors of srs/VISceneQuery_2. The classes are partial: only the members these functions touch.

class VISceneQuery {
public:
    int NumObjects();

    char pad0[0x4 - 0x0];
    int f4;
};

int VISceneQuery::NumObjects()
{
    return f4;
}
