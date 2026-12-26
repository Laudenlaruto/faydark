// VIScene actor transform.
class VIVect3 {
public:
    float x, y, z;
};
class VIMatrix44 {
public:
    void Transform(const VIVect3 &a, float s, const VIVect3 &b);
};
struct VISceneActorPos {
    char pad0[0x44];
    VIVect3 position;       // 0x44
    VIVect3 angles;         // 0x50
    float scale;            // 0x5C
};

class VIScene {
public:
    int GetActorTransform(int actor, VIMatrix44 &m);
};

int VIScene::GetActorTransform(int actor, VIMatrix44 &m)
{
    VISceneActorPos *a = (VISceneActorPos *)actor;
    m.Transform(a->angles, a->scale, a->position);
    return 0;
}
