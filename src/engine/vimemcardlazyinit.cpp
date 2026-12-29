// srs/VIMemCardLazyInit.

extern "C" int sceMcFormat(int port, int slot);
extern "C" int sceMcSync(int mode, int *command, int *result);

class VIIconDefinition {
public:
    int SetTitle(const char *title);
    void SetIcon(void *data, int size);
};

extern int sMemCardInitialized;
extern int sAsyncFd;
extern char sProductTitle[];
extern char sListIcon[0x1CDD8];
extern VIIconDefinition sIconDefinition;

int VIMemCardLazyInit()
{
    if (!sMemCardInitialized) {
        sAsyncFd = -1;
        sIconDefinition.SetTitle(sProductTitle);
        sIconDefinition.SetIcon(sListIcon, sizeof(sListIcon));
        sMemCardInitialized = 1;
    }
    return 0;
}

int VIMemCardFormat()
{
    int command;
    int result;
    sceMcFormat(0, 0);
    sceMcSync(0, &command, &result);
    return result ? -1 : 0;
}
