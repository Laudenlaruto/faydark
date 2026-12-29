// VIHSprite::ProcessPlayTiming: moves an animation on, trips what lies on its way, and blends it. The classes are partial.
#define VIARRAY_SIZE
#include "vicontainers.h"

extern "C" float fmodf(float a, float b);

enum VIPlaybackType { VIPLAYBACK_LOOP, VIPLAYBACK_ONCE, VIPLAYBACK_FROZEN, VIPLAYBACK_STOPPED };
enum { BLEND_NONE, BLEND_IN };

class VIHSpriteAnim {
public:
    struct Trigger {
        float frame;            // 0x00
        int id;                 // 0x04
    };

    int unknown0[4];
    int frames;                 // 0x10
    int triggerCount;           // 0x14
    int unknown18[5];
    Trigger *triggers;          // 0x2C
};

class VIScene {
public:
    VIHSpriteAnim *Animation(int index);
    long GetTime();

    int unknown;
};

struct VIHSpriteTrigger {
    int id;                     // 0x00
    int tripped;                // 0x04
    long time;                  // 0x08
};

struct VIHSpritePlay {
    int animation;              // 0x00
    int type;                   // 0x04: a VIPlaybackType
    int unknown8;
    int blend;                  // 0x0C
    long blendStart;            // 0x10
    long blendTime;             // 0x18
    float blendPart;            // 0x20
    int unknown24;
    float speed;                // 0x28: below 0 it runs backwards
    int frame;                  // 0x2C
    int nextFrame;              // 0x30
    float elapsed;              // 0x34: since the frame
    float part;                 // 0x38: of the way to the next one
    long time;                  // 0x40
    float rate;                 // 0x48: frames in a millisecond
    float step;                 // 0x4C: milliseconds of a frame
    int unknown50[4];
};

class VIHSprite {
public:
    int ProcessPlayTiming(int index, VIScene &scene);
    int FindTrigger(int id, int &index)
    {
        for (int i = 0; i < triggers.Size(); i++) {
            if (triggers[i].id == id) {
                index = i;
                return 1;
            }
        }
        return 0;
    }

    int unknown0[22];
    VIArray<VIHSpriteTrigger> triggers; // 0x058
    int unknown60[6];
    VIPool<VIHSpritePlay> plays;        // 0x078
};

int VIHSprite::ProcessPlayTiming(int index, VIScene &scene)
{
    VIHSpriteAnim *animation = scene.Animation(plays[index].animation);
    VIHSpritePlay &play = plays[index];

    if (play.type != VIPLAYBACK_FROZEN && play.type != VIPLAYBACK_STOPPED) {
        float passed = (int)(scene.GetTime() - play.time);
        float before;
        if (play.speed > 0.0f)
            before = play.frame + play.part;
        else
            before = play.frame - play.part;
        if (play.rate != 0.0f) {
            play.elapsed += passed;
            int count = (int)(play.elapsed * play.rate);
            play.elapsed -= count * play.step;
            if (play.speed > 0.0f) {
                play.frame += count;
                if (play.type == VIPLAYBACK_ONCE) {
                    if (play.frame > animation->frames - 1)
                        play.frame = animation->frames - 1;
                    play.nextFrame = play.frame + 1;
                    if (play.nextFrame > animation->frames - 1) {
                        play.nextFrame = play.frame;
                        play.elapsed = 0.0f;
                        play.type = VIPLAYBACK_STOPPED;
                    }
                } else {
                    play.frame %= animation->frames;
                    play.nextFrame = play.frame + 1;
                    if (play.nextFrame > animation->frames - 1)
                        play.nextFrame = 0;
                }
            } else {
                play.frame -= count;
                if (play.type == VIPLAYBACK_ONCE) {
                    if (play.frame < 0)
                        play.frame = 0;
                    play.nextFrame = play.frame - 1;
                    if (play.nextFrame < 0) {
                        play.nextFrame = play.frame;
                        play.elapsed = 0.0f;
                        play.type = VIPLAYBACK_STOPPED;
                    }
                } else {
                    play.frame %= animation->frames;
                    if (play.frame < 0)
                        play.frame += animation->frames;
                    play.nextFrame = play.frame - 1;
                    if (play.nextFrame < 0)
                        play.nextFrame = animation->frames - 1;
                }
            }
            play.part = play.elapsed * play.rate;

            if (animation->triggerCount) {
                float after;
                if (play.speed > 0.0f) {
                    after = play.frame + play.part;
                    if (after > animation->frames)
                        after = fmodf(after, animation->frames) + animation->frames;
                } else {
                    after = play.frame - play.part;
                    if (after < -(float)animation->frames)
                        after = fmodf(after, animation->frames) - animation->frames;
                }
                for (int i = 0; i < animation->triggerCount; i++) {
                    int trigger;
                    if (FindTrigger(animation->triggers[i].id, trigger)) {
                        float at = animation->triggers[i].frame;
                        if (play.speed > 0.0f) {
                            if (at > before && at <= after) {
                                triggers[trigger].time = scene.GetTime() - (long)((after - at) * play.step);
                                triggers[trigger].tripped = 1;
                            } else {
                                at += animation->frames;
                                if (at > before && at <= after) {
                                    triggers[trigger].time = scene.GetTime() - (long)((after - at) * play.step);
                                    triggers[trigger].tripped = 1;
                                }
                            }
                        } else {
                            if (at < before && at >= after) {
                                triggers[trigger].time = scene.GetTime() - (long)((at - after) * play.step);
                                triggers[trigger].tripped = 1;
                            } else {
                                at -= animation->frames;
                                if (at < before && at >= after) {
                                    triggers[trigger].time = scene.GetTime() - (long)((at - after) * play.step);
                                    triggers[trigger].tripped = 1;
                                }
                            }
                        }
                    }
                }
            }
        }

        switch (play.blend) {
        case BLEND_NONE:
            play.blendPart = 0.0f;
            break;
        case BLEND_IN: {
            long blending = scene.GetTime() - play.blendStart;
            passed = (int)blending;
            if (blending > play.blendTime)
                play.blend = BLEND_NONE;
            else
                play.blendPart = passed / (float)(int)play.blendTime;
            break;
        }
        }
    }
    play.time = scene.GetTime();
    return 0;
}
