// VIWndGenericRenderer: the pages of the online part: starting, its messages and drawing. The classes are partial.
#define VIWND_CTOR
#define VIUIWINDOW_CTOR
#define VIWND_SETAPPPTR
#define VIUI_STRETCHBLIT
#define VISTRING_COMPARE
#include "viuiwindow.h"
#include "vicontainers.h"

extern "C" {
int printf(const char *format, ...);
void *memset(void *to, int value, unsigned int size);
void *__wrap_malloc(unsigned int size);
void *__wrap_memalign(unsigned int alignment, unsigned int size);
void __wrap_free(void *p);
int VIHashResourceID(const char *name);
}

class VIWndGenericRenderer;

class VITimer {
public:
    static long GetTime();
};

class VIFile {
public:
    enum SeekOrigin { SEEK_START = 1, SEEK_END = 2 };

    VIFile();
    ~VIFile();
    int Open(const char *name, int mode);
    int Close();
    int Seek(long offset, SeekOrigin origin);
    long Tell();
    int Read(void *to, int size);

    long unknown0[24];
};

class VIFlatFileStructure {
public:
    VIFlatFileStructure();
    ~VIFlatFileStructure();
    int ParseFileStructureData(const char *data, int size);

    int unknown0[9];
};

class VIGUIPage {
public:
    void Render();

    int unknown0[30];

    virtual ~VIGUIPage();       // the table is at 0x78
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);
};

class VIGUIDialog : public VIGUIPage {
public:
    VIGUIDialog();
    void Init(VIWndGenericRenderer *renderer, int x, int y);
    int IsOpen();
    void Render();
    void Show(const unsigned short *title, const char *handler);
    void SetText(const unsigned short *text, bool centered);

    int unknown7C[3592 / 4 - 31];
};

class VIGUIPageBuilder {
public:
    VIGUIPageBuilder(VIWndGenericRenderer *renderer);
    VIGUIPage *BuildPageFromFile(const char *name);

    int unknown0[4];
};

class VIWndEdit : public VIWnd {
public:
    VIWndEdit();
    ~VIWndEdit();
    void ClearText();

    int unknown24[5];
    VIVect2I leftTop;           // 0x038
    int unknown40[96];
};

class VIRealmInterface {
public:
    VIRealmInterface(VIWndGenericRenderer *renderer, const char *server);
    ~VIRealmInterface();
    void process();

    int unknown0[8];
};

class VINetworkStatus {
public:
    VINetworkStatus();
    ~VINetworkStatus();
    int Initialize();
    int CheckNetwork();

    int unknown0[28];
};

class VIApp {
public:
    int memCard;                // 0x0000
};

class VIStation : public VIApp {
public:
    void StopEula();

    char unknown4[0xB3F0 - 4];
    VIUI ui;                    // 0xB3F0
    char unknownB444[0xB4C8 - 0xB444];
    int connected;              // 0xB4C8
    char unknownB4CC[0xB798 - 0xB4CC];
    VIWnd windows;              // 0xB798
    char unknownB7BC[0xB81C - 0xB7BC];
    VIWnd *current;             // 0xB81C
};

const char *LoadSRSServer();
extern int mcerror;
extern int mcerring;

class VIWndGenericRenderer : public VIWnd {
public:
    VIWndGenericRenderer();
    virtual ~VIWndGenericRenderer();
    virtual void OnDraw();
    virtual void OnDrawSelf();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
    virtual void OnMessage(VIWnd *from, int message, int value, int extra);

    void PostInit();
    void AddPage(const char *name);
    void AddPage(VIGUIPage *added);
    const char *GetValidMonth(const char *month);
    void DrawBackdrop(VIUI *ui, int second, const unsigned short *title, const unsigned short *text);

    VIWndEdit *child;           // 0x024
    VIList<VIGUIPage *> pages;  // 0x028
    VIGUIPage *page;            // 0x034
    VIGUIDialog *dialog;        // 0x038
    int unknown3C;
    char unknown40[1024];       // 0x040
    int onlyPage;               // 0x440: draws the page and does nothing else
    char unknown444[64];
    char unknown484[64];
    char unknown4C4[64];
    char unknown504[64];
    int unknown544;
    int unknown548;
    int unknown54C;
    int unknown550;
    VIFlatFileStructure files;  // 0x554
    int busy;                   // 0x578
    int ready;                  // 0x57C
    int errors;                 // 0x580
    VIWnd *removed;             // 0x584: to be taken out at the next drawing
    int unknown588;
    VIWnd *editOwner;           // 0x58C
    VIWndEdit edit;             // 0x590
    long tickStart;             // 0x750
    VIRealmInterface realm;     // 0x758
};

VIWndGenericRenderer::VIWndGenericRenderer() : realm(this, LoadSRSServer())
{
    child = 0;
    page = 0;
    unknown54C = -1;
    unknown3C = 0;
    dialog = 0;
    unknown550 = 0;
    busy = 0;
    ready = 0;
    errors = 0;
    unknown544 = 0;
    unknown548 = 0;
    removed = 0;
    unknown588 = 0;
    onlyPage = 0;
    memset(unknown4C4, 0, sizeof(unknown4C4));
    memset(unknown504, 0, sizeof(unknown504));
    memset(unknown444, 0, sizeof(unknown444));
    memset(unknown484, 0, sizeof(unknown484));
    memset(unknown40, 0, sizeof(unknown40));
}

VIWndGenericRenderer::~VIWndGenericRenderer()
{
    if (child) {
        RemoveChild(child);
        delete child;
        child = 0;
    }
    for (int i = pages.Begin(); i != pages.End();) {
        delete ((VIList<VIGUIPage *>::Node *)i)->item;
        int next = pages.Next(i);
        pages.Erase(i);
        i = next;
    }
    page = 0;
    if (dialog) {
        delete dialog;
        dialog = 0;
    }
}

#ifdef NONMATCHING
// 169/177: retail has the address of the temporary place before that of leftTop (0x010B95A0, 0x010B95CC).
void VIWndGenericRenderer::PostInit()
{
    VIStation *app = (VIStation *)GetAppPtr();
    editOwner = 0;
    tickStart = VITimer::GetTime();
    if (!mcerror) {
        char *buffer = (char *)__wrap_malloc(0x32000);
        memset(buffer, 0, 0x32000);
        {
            VIFile file;
            printf("!!Not Using mem card\n");
            __wrap_free(buffer);
            if (file.Open("/station.pak", 33) == 0) {
                file.Seek(0, VIFile::SEEK_END);
                int size = file.Tell();
                if (size <= 0)
                    return;
                buffer = (char *)__wrap_memalign(64, size + 1);
                memset(buffer, 0, size + 1);
                file.Seek(0, VIFile::SEEK_START);
                file.Read(buffer, size);
                file.Close();
                files.ParseFileStructureData(buffer, size);
                __wrap_free(buffer);
            }
        }
        if (app->memCard == 1)
            AddPage("data/ui/SRSMains.xml");
        else
            AddPage("data/ui/SRSMainc.xml");
    }
    dialog = new VIGUIDialog;
    dialog->Init(this, 0, 0);
    if (mcerror) {
        dialog->Show(UI()->GetString(767), "DisconnectConfirmed");
        dialog->SetText(UI()->GetString(1341), false);
    } else {
        if (!child)
            child = new VIWndEdit;
        child->Hide();
        child->leftTop = VIVect2I(32, 190);
        child->SetAppPtr(GetAppPtr());
        child->ClearText();
        AddChild(child);
    }
    ready = 1;
}
#endif

void VIWndGenericRenderer::AddPage(VIGUIPage *added)
{
    if (added) {
        pages.Insert(added, pages.Begin());
        page = added;
    }
}

void VIWndGenericRenderer::AddPage(const char *name)
{
    if (name) {
        VIGUIPageBuilder builder(this);
        VIGUIPage *added = builder.BuildPageFromFile(name);
        if (added)
            AddPage(added);
    }
}

// The month's English name for the one in the player's language.
const char *VIWndGenericRenderer::GetValidMonth(const char *month)
{
    VIStation *app = (VIStation *)GetAppPtr();
    if (app) {
        VIUI &ui = app->ui;
        unsigned short text[1024];
        VIString::snprintf16(text, sizeof(text), "%s", month);
        if (VIString::strcmp16(text, ui.GetString(1408)) == 0)
            return "Jan";
        if (VIString::strcmp16(text, ui.GetString(1409)) == 0)
            return "Feb";
        if (VIString::strcmp16(text, ui.GetString(1410)) == 0)
            return "Mar";
        if (VIString::strcmp16(text, ui.GetString(1411)) == 0)
            return "Apr";
        if (VIString::strcmp16(text, ui.GetString(1412)) == 0)
            return "May";
        if (VIString::strcmp16(text, ui.GetString(1413)) == 0)
            return "Jun";
        if (VIString::strcmp16(text, ui.GetString(1414)) == 0)
            return "Jul";
        if (VIString::strcmp16(text, ui.GetString(1415)) == 0)
            return "Aug";
        if (VIString::strcmp16(text, ui.GetString(1416)) == 0)
            return "Sep";
        if (VIString::strcmp16(text, ui.GetString(1417)) == 0)
            return "Oct";
        if (VIString::strcmp16(text, ui.GetString(1418)) == 0)
            return "Nov";
        if (VIString::strcmp16(text, ui.GetString(1419)) == 0)
            return "Dec";
    }
    return "Jan";
}

#ifdef NONMATCHING
// 155/157: retail jumps to the second test of ready (0x010BD3D8), ours past it with the next instruction in the slot.
void VIWndGenericRenderer::OnDrawSelf()
{
    VIStation *app = (VIStation *)GetAppPtr();
    if (removed) {
        printf("!!!Removing the child\n");
        RemoveChild(removed);
        removed = 0;
        return;
    }
    if (onlyPage) {
        page->Render();
        if (dialog && dialog->IsOpen())
            dialog->Render();
        return;
    }
    if (!ready)
        PostInit();
    if (!ready)
        return;
    if (mcerror == 1) {
        if (dialog && dialog->IsOpen())
            dialog->Render();
        return;
    }
    if (page) {
        static int renderCount;
        if (renderCount < 1000)
            renderCount++;
        page->Render();
        if (!app->connected) {
            app->StopEula();
            child->Hide();
            app->current = this;
            app->windows.SetFocus(this, true);
            dialog->SetText(UI()->GetString(1862), false);
            dialog->Show(UI()->GetString(1863), 0);
        }
        if (dialog && dialog->IsOpen())
            dialog->Render();
        VINetworkStatus status;
        status.Initialize();
        if (status.CheckNetwork()) {
            app->StopEula();
            child->Hide();
            app->current = this;
            app->windows.SetFocus(this, true);
            printf("Network disconnected\n");
            dialog->SetText(UI()->GetString(1395), false);
            dialog->Show(UI()->GetString(1306), "DisconnectConfirmed");
        } else {
            realm.process();
        }
    }
}
#endif

void VIWndGenericRenderer::OnMessage(VIWnd *from, int message, int value, int extra)
{
    printf("!!Entered OnMessage, id == %i\n", message);
    switch (message) {
    case 307:
        SetFocus(this, true);
        break;
    case 0x1104:
        SetFocus(from, true);
        break;
    case 0x1100:
        AddChild(from);
        break;
    case 0x1102:
        printf("!!!Remove Child.....\n");
        removed = from;
        printf("!!!removing child, param = %i\n", value);
        break;
    case 0x1106:
        if (value == 3)
            mcerror = 1;
        printf("DONE!  code = %i\n", value);
        mcerring = 0;
        SetFocus(this, true);
        errors++;
        break;
    case 308:
        break;
    default:
        printf("!!Yo, its the default!\n");
        VIWnd::OnMessage(from, message, value, extra);
        break;
    }
    if (page) {
        if (dialog && dialog->IsOpen())
            dialog->OnMessage(from, message, value, extra);
        else
            page->OnMessage(from, message, value, extra);
    }
}

void VIWndGenericRenderer::DrawBackdrop(VIUI *ui, int second, const unsigned short *title, const unsigned short *text)
{
    ui->Blit(VIHashResourceID(second ? "P:\\studio\\eqps2\\Game_Assets\\UI\\2stbk00.tga" : "P:\\studio\\eqps2\\Game_Assets\\UI\\stbk00.tga"), VIVect2I(0, 0), VIALPHABLEND_NONE, 1.0f, 0);
    ui->Blit(VIHashResourceID(second ? "P:\\studio\\eqps2\\Game_Assets\\UI\\2stbk10.tga" : "P:\\studio\\eqps2\\Game_Assets\\UI\\stbk10.tga"), VIVect2I(320, 0), VIALPHABLEND_NONE, 1.0f, 0);
    VIUIWindow window;
    window.Init(ui, VIVect2I(0, 0), VIVect2I(520, 210), 200, 14, 0);
    window.Close(true);
    if (title && text) {
        ui->StretchBlitEx((VIUITexId)61, window.Corner() + VIVect2I(0, 12), window.End() - window.Corner() + VIVect2I(0, 9), VIALPHABLEND_3, 0.5f);
        window.TextBox(title, 10, 0, 180, 1, VIColor32F(1.0f, 1.0f, 1.0f, 1.0f), 8);
        window.TextBox(text, 10, 2, 180, 14, VIColor32F(1.0f, 1.0f, 1.0f, 1.0f), 0);
    }
}
