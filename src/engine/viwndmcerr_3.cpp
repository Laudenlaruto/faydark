// srs/VIWndMcErr.

extern "C" int scePrintf(const char *format, ...);

class VIWndMcErr {
public:
    int Init();
    char unknown0[0x198];
    int f198;
};

int VIWndMcErr::Init()
{
    scePrintf("VIWndMcErr::Init()\n");
    f198 = 0;
    return 0;
}
