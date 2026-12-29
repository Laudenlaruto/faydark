// VIScene::SetSoundTrack: the music of the place, by day and by night: loading it, and fading from one to the next. The classes are partial.
#include "vimath.h"

enum VISOUNDCLASS { VISOUNDCLASS_0 };
enum VIResourceType { VIRESOURCE_SOUND = 14 };
class VIScene;

class VIDictionary {
public:
    int FindTyped(unsigned int id, VIResourceType type, int &index);
};

class VILoader {
public:
    int IsResourceAvailable(int priority, unsigned int resource);
    int Load(int priority, unsigned int resource);
    int IsComplete(int transfer);
    int Release(int transfer, VIScene &scene);
};

class VIXm;

class VISound {
public:
    VIXm *AsXm();

    int unknown0[3];
    virtual ~VISound();         // vtable at 0x0C
    virtual float Volume() const;
    virtual void SetVolume(float volume);
    virtual float Pan() const;
    virtual void SetPan(float pan);
    virtual int IsCached();
};

class VIXm : public VISound {
public:
    virtual ~VIXm();
    void SetRepeat(int on);
};

class VISoundDevice {
public:
    VISound *Sound(int index);
    int ShareSound(int index);
    int ReleaseSound(int index, VIDictionary &dictionary);
    int Play(int sound, int priority, VISOUNDCLASS soundClass);
    int Stop(int handle);
    void SetVolume(int handle, float volume);
};

struct VIPickSegment {
    VIPickSegment();

    int unknown0[24];
};

struct VITerrainProfileBlend {
    int profiles[4];            // 0x00
    float weights[4];           // 0x10
};

struct VITerrainProfile {
    int soundTrack;             // 0x00
    int unknown4[9];
};

class VIWorld {
public:
    void CalcProfileBlend(const VIVect3 &position, VITerrainProfileBlend &blend);

    int unknown0[30];
    VITerrainProfile profiles[1];   // 0x78
};

class VICamera {
public:
    const VIVect3 &Location() const { return location; }

    int unknown0[7];
    VIVect3 location;           // 0x1C
};

class VISceneSoundTrackState {
public:
    enum STATE { NONE, FADE_OUT, FADE_IN, DONE };

    int Clear();

    int state;                  // 0x00
    long time;                  // 0x08: when it began to fade
    float from;                 // 0x10
    float volume;               // 0x14
    int transfer;               // 0x18: -1 for none
    int handle;                 // 0x1C: -1 for none
    int track;                  // 0x20: a resource
    int sound;                  // 0x24: -1 for none
};

class VISceneSoundTrack {
public:
    int first;                  // 0x00: nothing has been played yet
    float volume;               // 0x04
    int unknown8[2];
    long fadeTime;              // 0x10
    long changed;               // 0x18
    int muffled;                // 0x20: the sound under water, -1 for none
    int muffledHandle;          // 0x24
    int unknown28[2];
    float master;               // 0x30
    VISceneSoundTrackState states[2];   // 0x38: the one that comes and the one that goes
    int tracks[1][2];           // 0x88: by day and by night
};

class VIAtmosphere {
public:
    float Loudness() const { return 1.0f - quiet; }

    int unknown0[18];
    float quiet;                // 0x48: 1 for silence
};

class VIScene {
public:
    int SetSoundTrack(VICamera &camera, VILoader &loader, int priority);
    int GetEnvFlags(const VIVect3 &position);

    int unknown0;
    VIWorld world;              // 0x0004
    char padA4[0x480 - 0xA4];
    long time;                  // 0x0480
    char pad488[0x640 - 0x488];
    VIAtmosphere atmosphere;    // 0x0640
    char pad68C[0x1A90 - 0x68C];
    VISceneSoundTrack music;    // 0x1A90
    char pad1B20[0x1FE0 - 0x1B20];
    float hour;                 // 0x1FE0
    char pad1FE4[0x4B98 - 0x1FE4];
    VIDictionary *dictionary;   // 0x4B98
    int raster;                 // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
};

int VIScene::SetSoundTrack(VICamera &camera, VILoader &loader, int priority)
{
    VITerrainProfileBlend blend;
    int index;
    VIPickSegment segment;
    int current;                // the profile that counts most, later the state of a track
    float weight;
    int i;
    float volume;

    world.CalcProfileBlend(camera.Location(), blend);
    for (i = 0; i < 4; i++) {
        if (i == 0 || weight < blend.weights[i]) {
            weight = blend.weights[i];
            current = i;
        }
    }
    int flags = GetEnvFlags(camera.Location());
    int profile = world.profiles[blend.profiles[current]].soundTrack;
    int night = hour < 5.0f || hour > 20.0f ? 1 : 0;
    int track = music.tracks[profile][night];

    long now = time - music.changed;
    if (now > music.fadeTime || music.first) {
        if (track != music.states[0].track) {
            if (music.states[1].handle != -1)
                sound->Stop(music.states[1].handle);
            if (music.states[1].transfer != -1)
                loader.Release(music.states[1].transfer, *this);
            if (music.states[1].sound != -1)
                sound->ReleaseSound(music.states[1].sound, *dictionary);
            if (music.states[0].sound != -1) {
                music.states[0].state = VISceneSoundTrackState::FADE_OUT;
                music.states[0].time = time;
                music.states[0].from = music.states[0].volume;
            }
            music.states[1].Clear();
            music.states[1] = music.states[0];
            music.states[0].Clear();
            music.states[0].track = track;
            music.changed = time;
        }
    }

    if (music.states[0].transfer != -1) {
        if (loader.IsComplete(music.states[0].transfer)) {
            if (dictionary->FindTyped(track, VIRESOURCE_SOUND, index)) {
                sound->ShareSound(index);
                sound->Sound(index)->AsXm()->SetRepeat(1);
                music.states[0].sound = index;
                loader.Release(music.states[0].transfer, *this);
                music.states[0].transfer = -1;
            } else {
                return -1;
            }
        }
    } else if (music.states[0].sound == -1) {
        if (dictionary->FindTyped(track, VIRESOURCE_SOUND, index)) {
            sound->ShareSound(index);
            sound->Sound(index)->AsXm()->SetRepeat(1);
            music.states[0].sound = index;
        } else if (loader.IsResourceAvailable(priority, track)) {
            music.states[0].transfer = loader.Load(priority, track);
            if (music.states[0].transfer < 0)
                return -1;
        }
    }

    for (i = 0; i < 2; i++) {
        if (music.states[i].handle != -1) {
            current = music.states[i].state;
            if (current < VISceneSoundTrackState::DONE) {
                if (current > VISceneSoundTrackState::NONE) {
                    now = time;
                    float part = (float)(now - music.states[i].time);
                    part /= (float)music.fadeTime;
                    part = (part >? 0.0f) <? 1.0f;
                    volume = current == VISceneSoundTrackState::FADE_OUT ? 0.0f : music.volume;
                    volume -= music.states[i].from;
                    volume *= part;
                    volume += music.states[i].from;
                    music.states[i].volume = volume;
                    if (part == 1.0f) {
                        if (music.states[i].state == VISceneSoundTrackState::FADE_OUT)
                            music.states[i].state = VISceneSoundTrackState::DONE;
                        else if (music.states[i].state == VISceneSoundTrackState::FADE_IN)
                            music.states[i].state = VISceneSoundTrackState::NONE;
                    }
                }
            }
            volume = music.states[i].volume;
            volume *= atmosphere.Loudness();
            volume *= atmosphere.Loudness();
            volume *= atmosphere.Loudness();
            volume *= music.master;
            if (flags & 15)
                volume = 0.0f;
            sound->SetVolume(music.states[i].handle, volume);
        }
    }
    for (i = 0; i < 2; i++) {
        if (music.states[i].state == VISceneSoundTrackState::DONE) {
            if (music.states[i].handle != -1)
                sound->Stop(music.states[i].handle);
            if (music.states[i].transfer != -1)
                loader.Release(music.states[i].transfer, *this);
            if (music.states[i].sound != -1)
                sound->ReleaseSound(music.states[i].sound, *dictionary);
            music.states[i].Clear();
        }
    }
    for (i = 0; i < 2; i++) {
        if (music.states[i].handle == -1 && music.states[i].sound != -1) {
            index = music.states[i].sound;
            if (sound->Sound(index)->AsXm()->IsCached()) {
                music.states[i].handle = sound->Play(index, 0, VISOUNDCLASS_0);
                if (music.first) {
                    music.states[i].volume = 1.0f;
                    music.first = 0;
                } else {
                    music.states[i].volume = 0.0f;
                }
                music.states[i].from = music.states[i].volume;
                music.states[i].state = VISceneSoundTrackState::FADE_IN;
                music.states[i].time = time;
                volume = music.states[i].volume;
                volume *= atmosphere.Loudness();
                volume *= atmosphere.Loudness();
                volume *= atmosphere.Loudness();
                volume *= music.master;
                if (flags & 15)
                    volume = 0.0f;
                sound->SetVolume(music.states[i].handle, volume);
            }
        }
    }

    if (flags & 15) {
        if (music.muffledHandle == -1 && music.muffled != -1) {
            music.muffledHandle = sound->Play(music.muffled, 0, VISOUNDCLASS_0);
            sound->SetVolume(music.muffledHandle, 0.7f);
        }
    } else if (music.muffledHandle != -1) {
        sound->Stop(music.muffledHandle);
        music.muffledHandle = -1;
    }
    return 0;
}
