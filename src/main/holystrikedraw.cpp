// HolyStrike::msg_draw (unit main/SkillHolyStrike), on its own: the HolyStrike object is not declared yet. Its position
// sits at 0x10 and its flight direction in the xy plane at 0x6C/0x70.
#include "gameobject.h"
#include "creature.h"

extern "C" float sqrtf(float);
float isin(int a);
struct _texture;
extern _texture *haloTexture5;
extern int frameNm;

class HolyStrike : public GameObject {
public:
    char pad4C[0x6C - sizeof(GameObject)];
    float dirX;                 // 0x6C
    float dirY;                 // 0x70
    void msg_draw();
};

#ifdef NONMATCHING
// NONMATCHING: first draft, 18/85 aligned, size 0xDC vs 0x15C; retail runs the normalisation and the sums through stack
// Point3 temporaries (an inlined vector helper) that this flat version folds away.
// A flashing halo sprite drawn one unit off the strike along its sideways direction.
void HolyStrike::msg_draw()
{
    Point3 side;
    side.x = dirY;
    side.y = -dirX;
    side.z = 0.0f;
    float inv = 1.0f / sqrtf(side.x * side.x + side.y * side.y + side.z * side.z);
    side.x *= inv;
    side.y *= inv;
    side.z *= inv;
    Point3 up;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    Point3 at;
    at.x = side.x + up.x;
    at.y = side.y + up.y;
    at.z = side.z + up.z;
    at.x += pos.x;
    at.y += pos.y;
    at.z += pos.z;
    P_FaceSprite(at, 5.0f, isin(frameNm << 10) * 250.0f + 5000.0f, 0xFA, 0xC8, 0x64, 0x80, haloTexture5,
                 (short)(frameNm << 9), 3);
}
#endif
