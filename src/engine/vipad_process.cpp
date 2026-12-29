// VIPad: ending the shaking when its time is over. The class is partial.

extern "C" int scePadSetActDirect(int port, int slot, const unsigned char *data);

class VIPad {
public:
    bool IsReady() const { return state == 2; }
    int Process(long now);

    int port;                   // 0x00
    int slot;                   // 0x04
    long time;                  // 0x08
    long stopTimeLf;            // 0x10
    long stopTimeHf;            // 0x18
    long state;                 // 0x20
    unsigned char powerHf;      // 0x28
    unsigned char powerLf;      // 0x29
    char unknown2A[6];
    int vibrating;              // 0x30
};

int VIPad::Process(long now)
{
    time = now;
    if (IsReady()) {
        if (stopTimeLf && stopTimeLf < now) {
            powerLf = 0;
            stopTimeLf = 0;
            vibrating = 1;
        }
        if (stopTimeHf && stopTimeHf < now) {
            powerHf = 0;
            stopTimeHf = 0;
            vibrating = 1;
        }
        if (vibrating) {
            scePadSetActDirect(port, slot, &powerHf);
            vibrating = 0;
        }
    }
    return 0;
}
