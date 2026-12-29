// VIHSprite: which level of detail to show, and playing an animation with its own speed. The classes are partial.
#include "vimath.h"

enum VIPlaybackType {};

class VIHSpriteAnim {
public:
    int unknown0[7];
    float speed;                // 0x1C
};

class VIScene {
public:
    VIHSpriteAnim &Animation(int index);
};

class VIHSprite {
public:
    int CalcLODLevelIndex(const VIMatrix44 &matrix);
    int AddPlay(int anim, VIPlaybackType type, float speed, VIScene &scene);
    int AddPlay(int anim, VIPlaybackType type, VIScene &scene);

    int unknown0[42];
    int lodCount;               // 0xA8
    float lodDistances[53];     // 0xAC
};

int VIHSprite::CalcLODLevelIndex(const VIMatrix44 &matrix)
{
    VIVect3 at;
    at[0] = matrix.row[3][0];
    at[1] = matrix.row[3][1];
    at[2] = matrix.row[3][2];
    float distance = at.x * at.x + at.y * at.y + at.z * at.z;
    int level = -1;
    for (int i = 0; i < lodCount; i++) {
        float limit = lodDistances[i];
        if (distance < limit * limit)
            break;
        level++;
    }
    return level;
}

int VIHSprite::AddPlay(int anim, VIPlaybackType type, VIScene &scene)
{
    return AddPlay(anim, type, scene.Animation(anim).speed, scene);
}
