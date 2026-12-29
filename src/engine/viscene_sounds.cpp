// VIScene::UpdateSoundEmitters: starts, places and stops the sounds and the music that stand in the world. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"
#include "vimap.h"

extern "C" {
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
}

enum VISOUNDCLASS { VISOUNDCLASS_0 };
enum VISpriteType { VISPRITE_SOUND = 9, VISPRITE_STREAMAUDIO = 12 };
class VIScene;

class VIFile {
public:
    static int IsIopStreamingEnabled();
};

class VISoundDevice {
public:
    int Play(int sound, int priority, VISOUNDCLASS soundClass);
    int Stop(int handle);
    void SetVolume(int handle, float volume);
    void SetPan(int handle, float pan);
    int PlayBgm(int channel, const char *name);
    void StopBgm(int channel);
};

class VICamera {
public:
    const VIVect3 &Forward() const { return forward; }
    const VIVect3 &Location() const { return location; }

    int unknown0[2];
    VIVect3 forward;            // 0x08
    int unknown14[2];
    VIVect3 location;           // 0x1C
};

struct VIActor {
    int unknown0[17];
    VIVect3 location;           // 0x44
    int unknown50[3];
    float scale;                // 0x5C
};

struct VIEmitterEntry {
    int unknown0[3];
    VIActor *actor;             // 0x0C
    int sprite;                 // 0x10
    int unknown14[2];
    VIMatrix44 matrix;          // 0x1C
};

class VIEmitterQuery {
public:
    int Init(int size, VISpriteType type);

    VISpriteType type;          // 0x00
    int size;                   // 0x04
    int f8;
    int fC;
    VIMultiMap<float, VIEmitterEntry> entries;  // 0x10
};

class VISprite {
public:
    int unknown0[2];
    VIBBox bounds;              // 0x08
    VISphere sphere;            // 0x20
    float range;                // 0x30
    int type;                   // 0x34
    int shared;                 // 0x38
    int vtable;                 // 0x3C
};

class VIStreamAudioSprite : public VISprite {
public:
    int GetPriority() const;
    int IsLooping() const;
    const char *GetRelativePathname() const;
};

class VISoundSprite : public VISprite {
public:
    enum ATTENUATIONMODE { ATTENUATE_0, ATTENUATE_1, ATTENUATE_2 };

    int AttenuationMode() const;
    int IsPanEnabled() const;

    int sound;                  // 0x40
    int handle;                 // 0x44
    int stamp;                  // 0x48: of the last update that heard it
    int unknown4C[2];
    float volume;               // 0x54
};

class VIScene {
public:
    int UpdateSoundEmitters(VICamera &camera);
    int QueryEmittersAtLocation(const VICamera &camera, VIEmitterQuery &query);
    VISoundSprite *SoundSprite(int i) const { return (VISoundSprite *)sprites[i]; }
    VIStreamAudioSprite *StreamSprite(int i) const { return (VIStreamAudioSprite *)sprites[i]; }

    int unknown0[249];
    VIPool<VISprite *> sprites; // 0x03E4
    int unknown3FC[111];
    int heard[32];              // 0x05B8: the sounds of the last update, -1 for none
    int soundStamp;             // 0x0638
    int music;                  // 0x063C: -1 for none
    int unknown640[4438];
    int dictionary;             // 0x4B98
    int raster;                 // 0x4B9C
    VISoundDevice *sound;       // 0x4BA0
};

int VIScene::UpdateSoundEmitters(VICamera &camera)
{
    VIEmitterQuery query;
    int i;

    if (VIFile::IsIopStreamingEnabled()) {
        query.Init(32, VISPRITE_STREAMAUDIO);
        if (QueryEmittersAtLocation(camera, query) >= 0) {
            int best = -1;
            int priority = 0;
            for (i = query.entries.Begin(); i != query.entries.End(); i = query.entries.Next(i)) {
                int sprite = query.entries[i].sprite;
                if (StreamSprite(sprite)->GetPriority() >= priority) {
                    best = sprite;
                    priority = StreamSprite(sprite)->GetPriority();
                }
            }
            if (best >= 0) {
                if (music != best || StreamSprite(best)->IsLooping()) {
                    char path[256];
                    strcpy(path, "Music\\");
                    music = best;
                    strcat(path, StreamSprite(best)->GetRelativePathname());
                    sound->PlayBgm(1, path);
                }
            } else {
                music = -1;
                sound->StopBgm(1);
            }
        }
    }

    query.Init(32, VISPRITE_SOUND);
    int found = 1;
    if (QueryEmittersAtLocation(camera, query) < 0)
        found = 0;
    if (found) {
        i = query.entries.Begin();
        while (i != query.entries.End()) {
            int sprite = query.entries[i].sprite;
            if (SoundSprite(sprite)->stamp != soundStamp - 1) {
                int handle = sound->Play(SoundSprite(sprite)->sound, 0, VISOUNDCLASS_0);
                SoundSprite(sprite)->handle = handle;
                if (handle <= 0) {
                    i = query.entries.Next(i);
                    continue;
                }
            }
            VIVect3 to;
            VIVect3 right;
            to.x = camera.Location().x - query.entries[i].actor->location.x;
            to.y = 0.0f;
            to.z = camera.Location().z - query.entries[i].actor->location.z;
            right.x = camera.Forward().z;
            right.y = 0.0f;
            right.z = -camera.Forward().x;
            to.Normalize();
            right.Normalize();
            float pan = to.x * right.x + to.z * right.z;
            VISoundSprite *heardSprite = SoundSprite(sprite);
            float distance = camera.Location().Distance(query.entries[i].actor->location) / (query.entries[i].actor->scale * SoundSprite(sprite)->sphere.r);
            switch (heardSprite->AttenuationMode()) {
            case VISoundSprite::ATTENUATE_0:
                break;
            case VISoundSprite::ATTENUATE_1:
                distance = distance * distance * distance * distance;
                break;
            case VISoundSprite::ATTENUATE_2:
                distance = 1.0f - distance;
                distance = distance * distance * distance * distance;
                distance = 1.0f - distance;
                break;
            }
            sound->SetVolume(heardSprite->handle, (1.0f - distance) * heardSprite->volume);
            sound->SetPan(heardSprite->handle, heardSprite->IsPanEnabled() ? pan : 0.0f);
            SoundSprite(sprite)->stamp = soundStamp;
            i = query.entries.Next(i);
        }
    }

    for (i = 0; i < 32; i++) {
        if (heard[i] != -1) {
            int exists = 0;
            for (int k = sprites.Begin(); k != sprites.End(); k = sprites.Next(k)) {
                if (k == heard[i]) {
                    exists = 1;
                    break;
                }
            }
            if (exists) {
                VISoundSprite *old = SoundSprite(heard[i]);
                if (old->stamp != soundStamp)
                    sound->Stop(old->handle);
            }
            heard[i] = -1;
        }
    }
    if (found) {
        int n = 0;
        for (i = query.entries.Begin(); i != query.entries.End(); i = query.entries.Next(i))
            heard[n++] = query.entries[i].sprite;
    }
    return 0;
}
