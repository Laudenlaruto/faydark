// VIScene actor sprite type.
struct VISpriteDef {
    char pad0[0x34];
    int type;           // 0x34
};
struct VISceneActorEntry {
    VISpriteDef *sprite;
    int unknown[2];
};
struct VISceneActorRef {
    char pad0[0x60];
    int index;          // 0x60
};

class VIScene {
public:
    char pad0[0x3EC];
    VISceneActorEntry *entries;    // 0x3EC
    int GetActorSpriteType(int actor) const;
};

int VIScene::GetActorSpriteType(int actor) const
{
    VISceneActorEntry *e = &entries[((VISceneActorRef *)actor)->index];
    return e->sprite->type;
}
