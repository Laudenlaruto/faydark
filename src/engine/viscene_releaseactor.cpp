// VIScene::ReleaseActor.

class VIActor;

template <class T> class VIList {
public:
    int Erase(int it);
};

struct VISceneActorNode {
    char pad0[0x60];
    int sprite;
    char pad64[8];
    int lighting;
};

class VIScene {
public:
    int ReleaseActor(int it);
    int RemoveActor(int it);
    int ReleaseSprite(int sprite);
    int ReleaseStaticLighting(int lighting);

    char pad0[0x3CC];
    VIList<VIActor> mActors;
};

#ifdef NONMATCHING
// not yet matching: one branch is not branch-likely in retail
int VIScene::ReleaseActor(int it)
{
    if (RemoveActor(it) < 0) {
        return -1;
    }
    VISceneActorNode *node = (VISceneActorNode *)it;
    if (node->sprite != -1 && ReleaseSprite(node->sprite) < 0) {
        return -1;
    }
    if (node->lighting != -1) {
        if (ReleaseStaticLighting(node->lighting) < 0) {
            return -1;
        }
    }
    return mActors.Erase(it);
}
#endif
