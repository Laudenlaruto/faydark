// VIScene actor scale.
struct VISceneActorScale {
    char pad0[0x5C];
    float scale;            // 0x5C
};

class VIScene {
public:
    int UpdateActor(int actor);
    int SetActorScale(int actor, float scale);
};

int VIScene::SetActorScale(int actor, float scale)
{
    ((VISceneActorScale *)actor)->scale = scale;
    return UpdateActor(actor) < 0 ? -1 : 0;
}
