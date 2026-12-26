// Small accessors of srs/VIRealmInterface. The classes are partial: only the members these functions touch.

extern "C" int snprintf(char *, unsigned int, const char *, ...);

class VIRealmInterface {
public:
    void SetGameName(const char *name);
    char *GetSessionId();
    void onUpdateGameData(unsigned int a0, int a1, void * a2);

    char pad0[0x10 - 0x0];
    char f10;
    char pad11[0x114 - 0x11];
    char gameName[0x400];
};

char *VIRealmInterface::GetSessionId()
{
    return &f10;
}

void VIRealmInterface::onUpdateGameData(unsigned int a0, int a1, void * a2)
{
}

void VIRealmInterface::SetGameName(const char *name)
{
    snprintf(gameName, 0x400, name);
}
