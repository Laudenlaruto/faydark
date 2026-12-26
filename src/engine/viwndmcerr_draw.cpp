// VIWndMcErr::OnDrawSelf.

extern "C" int scePrintf(const char *format, ...);

class VIWndMcErr {
public:
    void OnDrawSelf();
    void ProcessScreen(int a, int b, int c);

    char pad0[0x19C];
    int mScreen;
};

void VIWndMcErr::OnDrawSelf()
{
    if (mScreen == 10)
        mScreen = 15;
    if (mScreen == 11)
        mScreen = 50;
    scePrintf("VIWndMcErr :: OnDrawSelf(mScreen = %d)\n", mScreen);
    ProcessScreen(0, 0, 0);
}
