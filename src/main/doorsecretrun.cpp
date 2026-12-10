// DoorSecret::msg_run (unit main/Container), on its own: the shared DoorSecret declaration has no msg_run.
struct Point3 {
    float x, y, z;
};
struct AnimationHeader;
struct _worldHeader;

struct GameObject {
    char pad000[0x4C];
};

class DoorSecret : public GameObject {
public:
    short f4C;
    short pad4E;
    unsigned short f50;
    short f52;
    int f54;
    void msg_run();
};

extern int frameNm;
extern _worldHeader *world;
extern char D_00485380[];       // "fx.lmp"
extern char D_00470628[];
extern const float D_0048156C;
float evalHermite(float t, float p0, float p1, float m0, float m1);
char *lumpFindResource(char *a, char *b);
void soundPlaySequence(AnimationHeader *a, GameObject *o, float v);
void objectRemoveFromRunList(GameObject *o);
void worldSetDoorCollision(_worldHeader *w, int id, int v);
void worldMoveDoor(_worldHeader *w, int id, Point3 p, short a);

// Runs: slides open on a timer (sound at frame 0x78, eased move, collision off at 0xB5, removed at 0x12D).
void DoorSecret::msg_run()
{
    int t = frameNm - f54;
    if (t < 0x14)
        f50++;
    if (t == 0x78)
        soundPlaySequence((AnimationHeader *)lumpFindResource(D_00485380, D_00470628), this, 1.0f);
    if (t >= 0x79) {
        float f = (t - 0x78) * D_0048156C;
        if (f > 1.0f)
            f = 1.0f;
        f52 = (int)(evalHermite(f, 0.0f, 1.0f, 0.0f, 1.5f) * 400.0f);
    }
    if (t >= 0xB5)
        worldSetDoorCollision(world, f4C, 0);
    if (t >= 0x12D)
        objectRemoveFromRunList(this);
    Point3 p;
    p.x = -(short)f50 * 0.25f;
    p.y = f52 * 0.25f;
    p.z = 0.0f;
    worldMoveDoor(world, f4C, p, 0);
}
