// Small accessors of srs/VISceneFilter_2. The classes are partial: only the members these functions touch.

class VISceneFilter {
public:
    int GetActor();
    int GetSprite();
    int GetAttachment();

    char pad0[0x4 - 0x0];
    int f4;
    int f8;
    int fC;
};

int VISceneFilter::GetActor()
{
    return f4;
}

int VISceneFilter::GetSprite()
{
    return f8;
}

int VISceneFilter::GetAttachment()
{
    return fC;
}
