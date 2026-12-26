// srs/VIWndMcErr.

extern "C" int scePrintf(const char *format, ...);

class VIWndMcErr {
public:
    void GotoScreen(int screen);
    char unknown0[0x198];
    int f198;
    int screen;
    int f1A0;
};

void VIWndMcErr::GotoScreen(int next)
{
    scePrintf("VIWndMcErr::GotoScreen %d\n", next);
    screen = next;
    f1A0 = 0;
    f198 = 0;
}
