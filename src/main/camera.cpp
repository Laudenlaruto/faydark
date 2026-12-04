// Unit main/Camera (the functions whose only view of the camera is a couple of fields).

struct Point3 {
    float x, y, z;
};

class Camera {
public:
    char pad00[0x90];
    float zoomMag;                      // 0x90: how far the camera is zoomed, 0..1

    int clampZoomMag();
    void enforceMaxSpeed(Point3 *v);
};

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
