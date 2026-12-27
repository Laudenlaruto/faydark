// VICSprite::IsActionComplete. The classes are partial.

class VIHSprite {
public:
    int IsPlaybackStopped(int i);

    char pad0[0x1190];
};

class VICSprite : public VIHSprite {
public:
    int IsActionComplete(int action);

    int playback; // 0x1190
    char pad1194[0x11E8 - 0x1194];
    int action;   // 0x11E8
};

int VICSprite::IsActionComplete(int which)
{
    if (action == which && (playback == -1 || !IsPlaybackStopped(playback)))
        return 0;
    return 1;
}
