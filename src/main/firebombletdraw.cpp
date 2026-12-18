// FireBomblet::msg_draw (main/FireBomblet), on its own with the few declarations it needs: declared in gameobject.h it
// changes the code of unrelated functions (Cyclops::Cyclops, Player::msg_hurt).

struct Point3 {
    float x, y, z;
};
struct Matrix34 {
    float m[3][4];
};
struct AnimData;
struct AnimationState;
struct _modelHeader;
struct _texture;
struct _drawRecord;

class GameObject {
public:
    struct resourceMap {
        int id;
        AnimData *anim;
    };
    char pad00[0x10];
    Point3 pos;                 // 0x10
    char pad1C[0x24 - 0x1C];
    resourceMap *resources;     // 0x24
    char pad28[0x38 - 0x28];
    short heading;              // 0x38
    char pad3A[0x4C - 0x3A];
};

class FireBomblet : public GameObject {
public:
    char pad4C[0xA8 - 0x4C];
    unsigned short fA8;         // 0xA8: the tumble angle
    char padAA[0xB0 - 0xAA];
    long long fB0;              // 0xB0: the draw flags
    void msg_draw();
};

struct Amb4 {
    short s[4];
};
extern Amb4 D_004860D0[];
void matIdent(Matrix34 *m);
void matTrans(Matrix34 *m, float x, float y, float z);
void matRot(Matrix34 *m, int axis, short angle);
void lightSetAmbientOffset(short *offset);
void lightSetAmbientOnly();
void lightResetOptionalParams();
_drawRecord *modelDraw(_modelHeader *m, _texture *t, int a, Point3 at, Matrix34 *mat, AnimationState *st,
              unsigned long flags, _drawRecord *rec, int b);

// Lit by the ambient light alone, turned by its heading and its tumble.
void FireBomblet::msg_draw()
{
    Matrix34 mat;
    Amb4 amb = D_004860D0[0];
    lightSetAmbientOffset(amb.s);
    lightSetAmbientOnly();
    matIdent(&mat);
    matTrans(&mat, pos.x, pos.y, pos.z);
    matRot(&mat, 2, heading);
    matRot(&mat, 0, fA8);
    modelDraw((_modelHeader *)resources[1].anim, (_texture *)resources[2].anim, 0, pos, &mat, 0, fB0, 0, 0);
    lightResetOptionalParams();
}
