// srs/VIPad.

class VIPad {
public:
    void VibrateHf(int duration);
    bool IsReady() const { return state == 2; }
    char unknown0[8];
    long time;
    long stopTimeLf;
    long stopTimeHf;
    long state;
    unsigned char powerHf;
    char unknown29[7];
    int vibrating;
};

void VIPad::VibrateHf(int duration)
{
    if (IsReady()) {
        powerHf = 1;
        stopTimeHf = time + duration;
        vibrating = 1;
    }
}
