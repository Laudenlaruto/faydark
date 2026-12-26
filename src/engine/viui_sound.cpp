// srs/VIUI: playing one of the interface sounds. Partial classes.

enum VIUISoundId {};

struct VIUISound {
    int unknown0;
    float volume;                   // 0x04
};

VIUISound *GetUISound(VIUISoundId id);

class VIString {
public:
    static int str16to8(char *out, unsigned int size, const unsigned short *in);
};

class VIStringTable {
public:
    unsigned short *GetString(int group, int i);
    int unknown0[4];
};

class VIUI {
public:
    int SoundPlay(VIUISoundId id);
    int SoundPlay(const char *name, float volume);

    char pad0[0x20];
    VIStringTable strings;          // 0x20
};

int VIUI::SoundPlay(VIUISoundId id)
{
    char name[64];
    VIString::str16to8(name, 0x40, strings.GetString(id, 0));
    VIUISound *sound = GetUISound(id);
    int result = -1;
    if (sound)
        result = SoundPlay(name, sound->volume);
    return result;
}
