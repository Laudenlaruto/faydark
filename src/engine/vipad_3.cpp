// srs/VIPad.

class VIPad {
public:
    bool IsReady() const { return state == 2; }
    void VibrateLf(unsigned char power, int duration);
    char unknown0[8];
    long time;
    long stopTime;
    char unknown18[8];
    long state;
    char unknown28;
    unsigned char powerLf;
    char unknown2A[6];
    int vibrating;
};

void VIPad::VibrateLf(unsigned char power, int duration)
{
    if (IsReady()) {
        powerLf = power;
        vibrating = 1;
        stopTime = time + duration;
    }
}
