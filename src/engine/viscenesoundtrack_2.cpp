// srs/VISceneSoundTrack.

class VISceneSoundTrackState {
public:
    int Clear();
    int f0;
    int unknown4;
    long f8;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
};

int VISceneSoundTrackState::Clear()
{
    f0 = 0;
    f8 = 0;
    f10 = 0;
    f14 = 0;
    f18 = -1;
    f1C = -1;
    f20 = 0;
    f24 = -1;
    return 0;
}
