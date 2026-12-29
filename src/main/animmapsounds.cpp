// animMapAnimationSounds (main/AnimationState), on its own.
#include "animationstate.h"

extern "C" int strcmp(const char *, const char *);
int soundMapSound(char *name, int unused);
float soundComputeSequenceLength(AnimationHeader *h);

// An event of an animation: a sound at a time, or something else that is to happen then.
struct AnimSoundEvent {
    int time;                   // 0x00: 0x7FFFFFFF behind the last one
    short sound;                // 0x04: index into the sounds of the animation; below 0 something else (-3: the body falls, -4: nothing)
    char pad06[2];
    signed char group;          // 0x08: 1 to 6: one of its group is chosen at random; 0: always plays
    char pad09;
    char b0A, b0B, b0C, b0D, b0E;       // how far pitch, volume and delay may differ
    char pad0F[0x1C - 0x0F];
};

inline AnimSoundEvent *events(AnimationHeader *h) { return (AnimSoundEvent *)h->events; }

// Looks up the sounds of an animation that has just been loaded, and puts its events in order.
void animMapAnimationSounds(AnimationHeader *h)
{
    if (h->sounds) {
        int count = 0;
        for (; h->sounds[count].name; count++)
            h->sounds[count].arg = soundMapSound(h->sounds[count].name, 0);
        for (int i = 0; events(h)[i].time != 0x7FFFFFFF; i++) {
            if (events(h)[i].sound >= 0) {
                if (strcmp(h->sounds[events(h)[i].sound].name, "*bodyfall*") == 0)
                    events(h)[i].sound = -3;
                else if (strcmp(h->sounds[events(h)[i].sound].name, "*blank*") == 0)
                    events(h)[i].sound = -4;
            }
        }
        if (h->soundMode < 1) {
            for (int i = 0; events(h)[i].time != 0x7FFFFFFF; i++) {
                events(h)[i].b0A = 0;
                events(h)[i].b0B = 0;
                events(h)[i].b0C = 0;
                events(h)[i].b0D = 0;
                events(h)[i].b0E = 0;
            }
        }
        if (h->soundMode < 2) {
            for (int i = 0; events(h)[i].time != 0x7FFFFFFF; i++) {
                int sound = events(h)[i].sound;
                events(h)[i].sound = sound;         // retail writes it back (0x0015FF8C)
                if (events(h)[i].sound < -2 || events(h)[i].sound >= count)
                    events(h)[i].sound = count ? 0 : -1;
            }
        }
        h->soundLength = (int)(soundComputeSequenceLength(h) * 60.0f);
    }
}
