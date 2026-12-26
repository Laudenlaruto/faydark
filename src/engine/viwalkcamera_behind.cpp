// VIWalkCamera: orbit behind the player.
class VIWalkCamera {
public:
    char pad0[0x144];
    float heading;          // 0x144
    int SetOrbitAngle(float a);
    int SetOrbitAngleBehind();
};

#ifdef NONMATCHING
// matches with -G0 only (pi literal).
int VIWalkCamera::SetOrbitAngleBehind()
{
    return SetOrbitAngle(heading + 3.14159265f);
}
#endif
