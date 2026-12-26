// VIGUIDialog destructor and Init.

extern "C" void *memset(void *s, int c, unsigned int n);

class VIWndGenericRenderer;
class VIUI;

class VIWnd {
public:
    VIUI *GetAppPtr();
};

class VIVect2I {
public:
    int x;
    int y;
};

class VIGUIPageLayout {
public:
    char pad0[0x64];
    VIWnd *mRenderer;
    char pad68[0x10];
};

class VIGUIPage : public VIGUIPageLayout {
public:
    virtual void Dummy();
    virtual ~VIGUIPage();
    int Init(VIWndGenericRenderer *renderer, int width, int height);
};

class VIUIWindow {
public:
    ~VIUIWindow();
    void Free();
    int Init(VIUI *ui, const VIVect2I &pos, const VIVect2I &size, int a, int b, int c);

    char pad[0x170];
} __attribute__((aligned(16)));

class VIGUIDialog : public VIGUIPage {
public:
    virtual void Dummy();
    virtual ~VIGUIDialog();
    void Init(VIWndGenericRenderer *renderer, int width, int height);

    VIUIWindow mWindow;
    char mItems[0x800];
    char pad9F0[0xDF0 - 0x9F0];
    int fDF0;
    int fDF4;
    int fDF8;
    int fDFC;
};

VIGUIDialog::~VIGUIDialog()
{
    mWindow.Free();
    memset(mItems, 0, sizeof(mItems));
}

#ifdef NONMATCHING
// not yet matching: retail stack frame has larger vector temporaries
void VIGUIDialog::Init(VIWndGenericRenderer *renderer, int width, int height)
{
    VIGUIPage::Init(renderer, width, height);
    memset(mItems, 0, sizeof(mItems));
    char *app = (char *)mRenderer->GetAppPtr();
    if (app) {
        VIVect2I pos;
        VIVect2I size;
        pos.x = 0;
        pos.y = 0;
        size.x = 0x140;
        size.y = 0xC8;
        fDF4 = 0;
        fDF8 = 0;
        fDFC = 0;
        fDF0 = 0;
        mWindow.Init((VIUI *)(app + 0xB3F0), pos, size, 0x190, 0xB, 0);
    }
}
#endif
