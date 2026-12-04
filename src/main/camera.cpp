// Unit main/Camera (the functions whose only view of the camera is a couple of fields).

struct Point3 {
    float x, y, z;
};

class Camera {
public:
    char pad00[0x34];
    int mode;                           // 0x34
    int f38;                            // 0x38
    int f3C;                            // 0x3C
    char pad40[0x90 - 0x40];
    float zoomMag;                      // 0x90: how far the camera is zoomed, 0..1
    char pad94[4];
    int f98;                            // 0x98
    char pad9C[0x162 - 0x9C];
    short savedYaw;                     // 0x162
    short savedPitch;                   // 0x164
    char pad166[2];
    float savedZoom;                    // 0x168
    char pad16C[4];
    float savedPos[3];                  // 0x170

    void Pop();
    void SetMode(int mode);
    void SetYaw(int v);
    void SetPitch(int v);
    void SetZoomDistance(float d);
    void BuildMatrix(float x, float y, float z, Point3 *out);
    int clampZoomMag();
    void enforceMaxSpeed(Point3 *v);
};

#ifdef NONMATCHING
struct map {
    static void revealEntireMap(void);
};

extern int gameShowEnemiesInMap;

// 27/28 aligned: only the callee's name differs, ours mangles map::revealEntireMap as revealEntireMap__3map, retail as
// revealEntireMap__3mapv.
// Switches mode (1 follows the players, 3..5 are the map views, which uncover the whole map).
void Camera::SetMode(int newMode)
{
    if (newMode == 1) {
        f38 = 0;
        f3C = 0;
        f98 = 0;
    } else if ((unsigned)(newMode - 3) < 3) {
        map::revealEntireMap();
        gameShowEnemiesInMap = 1;
    }
    mode = newMode;
}
#endif

// Goes back to the mode, angles, position and zoom that were saved.
void Camera::Pop()
{
    SetMode(1);
    SetYaw(savedYaw);
    SetPitch(savedPitch);
    BuildMatrix(savedPos[0], savedPos[1], savedPos[2], 0);
    SetZoomDistance(savedZoom);
}

// Clamps the zoom to 0..1; 1 when it had to.
int Camera::clampZoomMag()
{
    float x = zoomMag;
    if (x > 1.0f) {
        zoomMag = 1.0f;
        return 1;
    }
    if (x < 0.0f) {
        zoomMag = 0.0f;
        return 1;
    }
    return 0;
}

// Limits a per-frame step: x and y to +-3, z to +-1.
void Camera::enforceMaxSpeed(Point3 *v)
{
    float x = v->x;
    if (x > 3.0f)
        v->x = 3.0f;
    else if (x < -3.0f)
        v->x = -3.0f;
    x = v->y;
    if (x > 3.0f)
        v->y = 3.0f;
    else if (x < -3.0f)
        v->y = -3.0f;
    x = v->z;
    if (x > 1.0f)
        v->z = 1.0f;
    else if (x < -1.0f)
        v->z = -1.0f;
}
