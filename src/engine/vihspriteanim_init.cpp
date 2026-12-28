// srs/VIHSpriteAnim: Init. The class is partial.

enum VIHSpriteAnimFormat {};
enum VIPlaybackType {};

class VIHSpriteAnim {
public:
    struct Track {
        int unknown0;
        int first;              // 0x04
    };

    int Init(VIHSpriteAnimFormat newFormat, int newTracks, int newFrames, int a3, float a4, float a5, VIPlaybackType newType);
    int CalcDataSize();
    int Allocate();

    int f0;
    int f4;
    VIHSpriteAnimFormat format; // 0x08
    int tracks;                 // 0x0C
    int frames;                 // 0x10
    int f14;
    float f18;
    float f1C;
    VIPlaybackType type;        // 0x20
    Track *track;               // 0x24: offsets until the memory is there
    char *f28;
    char *f2C;
    int f30;
    char *data;                 // 0x34
};

int VIHSpriteAnim::Init(VIHSpriteAnimFormat newFormat, int newTracks, int newFrames, int a3, float a4, float a5, VIPlaybackType newType)
{
    format = newFormat;
    tracks = newTracks;
    frames = newFrames;
    f14 = a3;
    f18 = a4;
    f1C = a5;
    type = newType;
    if (CalcDataSize() < 0)
        return -1;
    if (Allocate() < 0)
        return -1;
    track = (Track *)(data + (int)track);
    f28 = data + (int)f28;
    f2C = data + (int)f2C;
    int first = 0;
    for (int i = 0; i < tracks; i++) {
        track[i].first = first;
        first += frames;
    }
    return 0;
}
