// VIWalkCamera and VIWalkControl: walking about. The classes are partial.

class VIVect2 {
public:
    VIVect2(float ax, float ay) { x = ax; y = ay; }
    float Magnitude() const;
    int Normalize();

    float x, y;
};

class VIVect3 {
public:
    VIVect3(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    float x, y, z;
};

extern "C" float fmodf(float x, float y);

class VIScene;

class VIWalkCamera {
public:
    int ChooseOrbitAngle(float angle, VIScene &scene);
    int FindBestOrbitAngle(float angle, VIScene &scene, float &best);
    int SetOrbitAngle(float angle);
};

int VIWalkCamera::ChooseOrbitAngle(float angle, VIScene &scene)
{
    float best;
    angle = fmodf(angle, 2.0f * 3.1415926f);
    FindBestOrbitAngle(angle, scene, best);
    SetOrbitAngle(best);
    return 0;
}

class VIWalkControl {
public:
    static VIVect3 Gravity;
    static VIVect3 WGravity;

    int Move(float x, float y);
    int Walk(float x, float y);
    int Run(float x, float y);
    int Init(const VIVect3 &location, const VIVect3 &direction, VIScene &scene);
    int InitParms();
    int SetLocation(const VIVect3 &location, const VIVect3 &direction, VIScene &scene);

    char pad0[88];
    float walkStick;            // 0x58
    float runStick;             // 0x5C
    char pad60[248 - 96];
    int state;                  // 0xF8
    char padFC[384 - 252];
    int f180;                   // 0x180
};

VIVect3 VIWalkControl::Gravity(0.0f, -19.6f, 0.0f);
VIVect3 VIWalkControl::WGravity(0.0f, -1.0f, 0.0f);

int VIWalkControl::Move(float x, float y)
{
    VIVect2 stick(x, y);
    float size = stick.Magnitude();
    if (size > walkStick) {
        stick.Normalize();
        if (size > runStick)
            Run(stick.x, stick.y);
        else
            Walk(stick.x, stick.y);
    }
    return 0;
}

int VIWalkControl::Init(const VIVect3 &location, const VIVect3 &direction, VIScene &scene)
{
    InitParms();
    f180 = 1;
    state = 1;
    SetLocation(location, direction, scene);
    return 0;
}
