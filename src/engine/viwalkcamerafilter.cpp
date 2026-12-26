// srs/VIWalkCameraFilter.

class VIScene {
public:
    int GetActorSpriteType(int actor) const;
};

class VIWalkCameraFilter {
public:
    int FilterActor(VIScene &scene, int actor);
    int actor;
};

int VIWalkCameraFilter::FilterActor(VIScene &scene, int id)
{
    if (scene.GetActorSpriteType(id) == 5 || id == actor)
        return 1;
    return 0;
}
