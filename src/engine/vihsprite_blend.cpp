// VIHSprite: the center that it turns about, on its way from one to another. The classes are partial.
#include "vimath.h"
#include "vicontainers.h"

class VIScene {
public:
    long GetTime();
};

class VIPickSegment {
public:
    VIVect3 from;               // 0x00
};

class VIRaster {
public:
    const VIMatrix44 &GetModelView() const;
};

// A place, a turn and a size.
struct VIHSpriteFrame {
    VIQuat rotation;            // 0x00
    float scale;                // 0x10
    VIVect3 position;           // 0x14
};

struct VIHSpritePlay {
    int unknown0[9];
    float speed;                // 0x24
    float factor;               // 0x28
    int unknown2C[7];
    float rate;                 // 0x48
    float step;                 // 0x4C
    int unknown50[2];
    long unknown58;
};

class VIHSprite {
public:
    int BlendToCenterTransform(VIVect3 &center, const VIVect3 &turn, float size, const VIVect3 &place, int time, VIScene &scene);
    int InterpTransAboutCenter(VIScene &scene, VIVect3 &at, VIHSpriteFrame &frame);
    int PrecalcPlayback(int play);
    int CalcLODLevelIndex(VIPickSegment &segment, VIRaster &raster);

    int unknown0[30];
    VIPool<VIHSpritePlay> plays;        // 0x078
    int unknown90[6];
    int levelCount;                     // 0x0A8
    float levels[10];                   // 0x0AC: up to which distance
    VIVect3 centers[2];                 // 0x0D4: the last one and the next one
    VIHSpriteFrame frames[2];           // 0x0EC
    int blendTime;                      // 0x12C: 0: not under way
    long blendStart;                    // 0x130
};

int VIHSprite::BlendToCenterTransform(VIVect3 &center, const VIVect3 &turn, float size, const VIVect3 &place, int time, VIScene &scene)
{
    if (blendTime == 0 || scene.GetTime() - blendStart > blendTime) {
        centers[0] = centers[1];
        frames[0] = frames[1];
        centers[1] = center;
        frames[1].rotation.ConvertFrom(turn);
        frames[1].scale = size;
        blendTime = time;
        frames[1].position = place;
        blendStart = scene.GetTime();
    }
    return 0;
}

int VIHSprite::InterpTransAboutCenter(VIScene &scene, VIVect3 &at, VIHSpriteFrame &frame)
{
    if (blendTime == 0 || scene.GetTime() - blendStart > blendTime) {
        at = centers[1];
        frame = frames[1];
        blendTime = 0;
        return 0;
    }
    float part;
    if (blendTime == 0) {
        part = 1.0f;
    } else {
        part = (float)(int)(scene.GetTime() - blendStart) / blendTime;
        part = part >? 0.0f;
        part = part <? 1.0f;
    }
    if (blendTime == 0) {
        at = centers[1];
    } else {
        at = centers[1];
        at -= centers[0];
        at *= part;
        at += centers[0];
    }
    if (blendTime == 0) {
        frame = frames[1];
    } else {
        frame.rotation.Slerp(frames[0].rotation, frames[1].rotation, part);
        frame.scale = frames[0].scale + (frames[1].scale - frames[0].scale) * part;
        frame.position = frames[1].position;
        frame.position -= frames[0].position;
        frame.position *= part;
        frame.position += frames[0].position;
    }
    return 0;
}

#ifdef NONMATCHING
// 35/39: retail reads the speed in each branch of its own.
int VIHSprite::PrecalcPlayback(int index)
{
    VIHSpritePlay &play = plays[index];
    if (play.factor != 0.0f) {
        if (play.factor < 0.0f) {
            play.rate = play.speed * -play.factor * 0.001f;
            play.step = 1.0f / play.rate;
        } else {
            play.rate = play.speed * play.factor * 0.001f;
            play.step = 1.0f / play.rate;
        }
    } else {
        play.rate = 0.0f;
        play.step = 0.0f;
    }
    return 0;
}
#endif

int VIHSprite::CalcLODLevelIndex(VIPickSegment &segment, VIRaster &raster)
{
    VIVect3 at;
    at[0] = raster.GetModelView().row[3][0] - segment.from[0];
    at[1] = raster.GetModelView().row[3][1] - segment.from[1];
    at[2] = raster.GetModelView().row[3][2] - segment.from[2];
    float distance = at.Dot(at);
    int level = -1;
    for (int i = 0; i < levelCount; i++) {
        float limit = levels[i];
        if (distance < limit * limit)
            break;
        level++;
    }
    return level;
}
