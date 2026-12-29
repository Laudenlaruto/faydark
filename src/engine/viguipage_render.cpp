// VIGUIPage: drawing its objects, and the destructor. The classes are partial.

extern "C" int printf(const char *format, ...);

template <class T> class VIList {
public:
    struct Node {
        T item;                 // 0x00
        int next;
    };

    ~VIList();
    int Begin() const;
    int End() const;
    int Next(int node) const;
    int Erase(int node);
    T &operator[](int node) { return ((Node *)node)->item; }

    char pad[0xC];
};

class VIUI {
public:
    void Begin2D();
    void End2D();
};

class VIApp {
public:
    VIUI &UI() { return *(VIUI *)ui; }

    char pad0[0xB3F0];
    int ui[1];                  // 0xB3F0
};

class VIWnd {
public:
    VIApp *GetAppPtr();
};

class VIGUIObject {
public:
    short GetX();
    short GetY();
    short GetButtonX();
    void SetPosition(short x, short y);
    void SetAlphaTarget(float alpha);

    char pad0[0x94];
    virtual ~VIGUIObject();     // the table is at 0x94
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Render(float alpha);
};

class VIGUISelectionGrid {
public:
    virtual ~VIGUISelectionGrid()
    {
        if (cells) {
            for (int i = 0; i < width; i++) {
                if (cells[i])
                    delete[] cells[i];
                cells[i] = 0;
            }
            if (cells)
                delete[] cells;
        }
        width = -1;
        height = -1;
        column = 0;
        row = 0;
        cells = 0;
    }
    VIGUIObject *GetSelectedObject()
    {
        VIGUIObject *object = 0;
        if (cells)
            object = cells[column][row];
        return object;
    }

    int width;                      // 0x00
    int height;                     // 0x04
    int column;                     // 0x08
    int row;                        // 0x0C
    VIGUIObject ***cells;           // 0x10
};

class VIGUIPage {
public:
    void InternalInit();
    void Render();

    char name[64];                  // 0x00
    VIList<VIGUIObject *> objects;  // 0x40
    VIGUISelectionGrid grid;        // 0x4C
    VIWnd *renderer;                // 0x64
    VIGUIObject *selector;          // 0x68: drawn at the selected object
    short selectorX;                // 0x6C
    short selectorY;                // 0x6E
    float alpha;                    // 0x70
    float alphaStep;                // 0x74
    virtual ~VIGUIPage();           // 0x78
};

void VIGUIPage::Render()
{
    if (!renderer)
        return;
    VIApp *app = renderer->GetAppPtr();
    if (!app)
        return;
    VIUI &ui = app->UI();
    ui.Begin2D();
    VIGUIObject *selected = grid.GetSelectedObject();
    for (int i = objects.Begin(); i != objects.End(); i = objects.Next(i)) {
        VIGUIObject *object = objects[i];
        if (object) {
            if (object == selected || object->GetButtonX() < 0)
                object->Render(1.0f);
            else
                object->Render(1.0f);
        }
    }
    if (selector && selected) {
        short x = selected->GetX();
        short y = selected->GetY();
        if (selectorX != -1)
            x = selectorX;
        if (selectorY != -1)
            y = selectorY;
        selector->SetPosition(x, y);
        selector->Render(alpha);
    }
    ui.End2D();
    alpha += alphaStep;
    if (selector)
        selector->SetAlphaTarget(alpha);
    if (alpha > 1.0f) {
        alpha = 1.0f;
        alphaStep = -alphaStep;
    } else if (alpha < 0.3f) {
        alpha = 0.3f;
        alphaStep = -alphaStep;
    }
}

VIGUIPage::~VIGUIPage()
{
    printf("Page destructor for %s\n", name);
    for (int i = objects.Begin(); i != objects.End();) {
        VIGUIObject *object = objects[i];
        int next = objects.Erase(i);
        if (object)
            delete object;
        i = next;
    }
    if (selector) {
        delete selector;
        selector = 0;
    }
    InternalInit();
}
