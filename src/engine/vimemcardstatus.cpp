// Small accessors of srs/VIMemCardStatus. The classes are partial: only the members these functions touch.

int VIMemCardIsPrepared()
{
    return 1;
}

extern char sProductId[];

const char *VIMemCardProductId()
{
    return sProductId;
}

class VIIconDefinition {
public:
    void SetTitle(const char *title);
    void SetIcon(void *data, int size);
};

extern int sMemCardInitialized;
extern int sAsyncFd;
extern VIIconDefinition sIconDefinition;
extern char sProductTitle[];
extern char sListIcon[0x1CDD8];

int VIMemCardDeleteFile(const char *name);

#ifdef NONMATCHING
// 30/31 aligned: retail loads -1 one instruction later.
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
#endif

#ifdef NONMATCHING
// 32/33 aligned: the same, in VIMemCardLazyInit().
int VIMemCardUnpad()
{
    VIMemCardLazyInit();
    return VIMemCardDeleteFile("pad.dat");
}
#endif
