// The start-up code of the unit that begins with soundSfxVolume: the sound sequences that are playing.
#include "vec.h"
#include "list.h"
#include "animationstate.h"
#include "resource.h"

float soundSfxVolume = 1.0f;

// A sequence: the animation whose events are its sounds, and who makes them.
struct Sequence {
    AnimationState state;       // 0x00
    ListHead source;            // 0x28
    char rest[32];              // 0x2C
};
Sequence sequence[32];
ResourceMap globalDialogDir("mouth.lmp", "dialog.bin");

// A sound to be started later.
struct DelaySound {
    struct _vagHeader *vag;
    Point3 pos;
    float volume, pitch;
    int frame;
    int sequence;
    char positioned;
};
DelaySound delaySoundList[32];
