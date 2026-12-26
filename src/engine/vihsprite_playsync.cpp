// VIHSprite::AddPlayWithSync.

class VIScene;

enum VIPlaybackType { VIPLAYBACK_ONCE };

struct VIHSpriteAnim {
    int f0;
    VIPlaybackType type;
    char pad8[0x20];
    float speed;
    char pad2C[0x68 - 0x2C];
};

class VIHSprite {
public:
    int AddPlayWithSync(int anim, int sync, VIScene &scene);
    int AddPlay(int anim, VIPlaybackType type, float speed, VIScene &scene);
    int SyncTiming(int play, int sync, VIScene &scene);

    char pad0[0x80];
    VIHSpriteAnim *mAnims;

    VIHSpriteAnim &Anim(int i) { return mAnims[i]; }
};

int VIHSprite::AddPlayWithSync(int anim, int sync, VIScene &scene)
{
    int play = AddPlay(anim, Anim(sync).type, Anim(sync).speed, scene);
    if (play < 0) {
        return -1;
    }
    return SyncTiming(play, sync, scene) < 0 ? -1 : play;
}
