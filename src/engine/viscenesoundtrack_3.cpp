// srs/VISceneSoundTrack.

class VISceneSoundTrack {
public:
    int Init();
    int Clear();
    int SetTracks();
};

int VISceneSoundTrack::Init()
{
    if (Clear() < 0)
        return -1;
    return SetTracks();
}
