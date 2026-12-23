// Small accessors of srs/VIRealmInterface. The classes are partial: only the members these functions touch.

class VIRealmInterface {
public:
    char *GetSessionId();
    void onUpdateGameData(unsigned int a0, int a1, void * a2);

    char pad0[0x10 - 0x0];
    char f10;
};

char *VIRealmInterface::GetSessionId()
{
    return &f10;
}

void VIRealmInterface::onUpdateGameData(unsigned int a0, int a1, void * a2)
{
}
