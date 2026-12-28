// VIPad: Init. The class is partial.

extern "C" int scePadPortOpen(int port, int slot, void *buffer);

extern char PadData[];

class VIPad {
public:
    int Init(int newPort, int newSlot);

    int port;                   // 0x00
    int slot;                   // 0x04
    long f8;
    long f10;
    long f18;
    int f20;
    int f24;
    char sticks[6];             // 0x28
    int f30;
    int open;                   // 0x34
};

int VIPad::Init(int newPort, int newSlot)
{
    int result = scePadPortOpen(newPort, newSlot, PadData);
    if (result != 1)
        return -1;
    port = newPort;
    slot = newSlot;
    f30 = 0;
    f8 = 0;
    f10 = 0;
    f18 = 0;
    f20 = 0;
    f24 = 0;
    sticks[0] = 0;
    sticks[1] = 0;
    sticks[2] = 0;
    sticks[3] = 0;
    sticks[4] = 0;
    sticks[5] = 0;
    open = result;
    return 0;
}
