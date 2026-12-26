// srs/VIConsole.

class VIPad {
public:
    void Process(long time);
};

class VIConsole : public VIPad {
public:
    int Process(long time);
};

int VIConsole::Process(long time)
{
    VIPad::Process(time);
    return 0;
}
