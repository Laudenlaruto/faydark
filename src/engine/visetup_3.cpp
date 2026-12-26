// srs/VISetup.

class VISetup {
public:
    int MainLoop();
    int MainLoopBegin();
    int MainLoopEnd();
};

int VISetup::MainLoop()
{
    int result = MainLoopBegin();
    if (MainLoopEnd() < 0)
        return -1;
    return result;
}
