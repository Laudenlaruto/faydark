// srs/VIUI: the tables of its sounds and textures, and loading what it needs. The classes are partial.

class VIRaster;
enum VISOUNDCLASS { VISOUNDCLASS0 };
enum VIResourceType { VIResourceType0 };
enum VIUISoundId { VIUISound0 };
enum VIUITexId { VIUITex0 };

extern "C" unsigned int VIHashResourceID(const char *name);

class VISoundDevice {
public:
    int Play(int sound, int priority, VISOUNDCLASS kind);
    int SetVolume(int handle, float volume);
};

class VIDictionary {
public:
    int Find(unsigned int id, VIResourceType &type, int &index);
};

class VIStringTable {
public:
    int Load(const char *name);

    char pad[0x10];
};

class VIUI {
public:
    int Init(VIRaster *raster, VISoundDevice *sound, VIDictionary *dictionary);
    int ReloadWords();
    int SoundPlay(const char *name, float volume);

    char pad0[0x10];
    VIStringTable textures;         // 0x10
    VIStringTable sounds;           // 0x20
    int f30;                        // 0x30
    char pad34[0x48 - 0x34];
    VIRaster *mRaster;              // 0x48
    VISoundDevice *mSound;          // 0x4C
    VIDictionary *mDictionary;      // 0x50
};

struct VIUISound {
    int f0, f4;
};
struct VIUITexture {
    int f0[9];
};

extern VIUISound UISounds[17];
extern VIUITexture UITextures[251];

#ifdef NONMATCHING
// 3/11 aligned.
VIUISound *GetUISound(VIUISoundId id)
{
    if ((unsigned int)id < 17)
        return &UISounds[id];
    return &UISounds[0];
}
#endif

#ifdef NONMATCHING
// 6/14 aligned.
VIUITexture *GetUITexture(VIUITexId id)
{
    if ((unsigned int)id < 251)
        return &UITextures[id];
    return &UITextures[0];
}
#endif

int VIUI::Init(VIRaster *raster, VISoundDevice *sound, VIDictionary *dictionary)
{
    mRaster = raster;
    mSound = sound;
    mDictionary = dictionary;
    int result;
    if (ReloadWords() < 0) {
        result = -1;
    } else {
        result = textures.Load("data\\textures.txt");
        if (result == 0) {
            result = sounds.Load("data\\UISound.txt");
            if (result == 0)
                f30 = 0;
        }
    }
    return result;
}

int VIUI::SoundPlay(const char *name, float volume)
{
    VIResourceType type;
    int index;
    if (mDictionary->Find(VIHashResourceID(name), type, index)) {
        int handle = mSound->Play(index, 127, VISOUNDCLASS0);
        if (handle >= 0)
            mSound->SetVolume(handle, volume);
    }
    return 0;
}
