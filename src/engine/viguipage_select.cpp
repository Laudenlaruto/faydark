// VIGUISelectionGrid and VIGUIPage: the selected object. The classes are partial.

extern "C" int strcmp(const char *a, const char *b);

enum VIUISoundId {};

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);
};

class VIStation {
public:
    char pad0[0xB3F0];
    VIUI ui;                    // 0xB3F0
};

class VIWnd {
public:
    VIStation *GetAppPtr();
};

class VIWndGenericRenderer : public VIWnd {
public:
    void GoBack();
};

class VIGUIObject {
public:
    const char *GetName();
    void SetSelected(bool on);

    char pad0[148];
    virtual ~VIGUIObject();     // vtable at 0x94
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int OnKeyDown(int key);
};

class VIGUISelectionGrid {
public:
    void SelectObject(const char *name);
    VIGUIObject *GetSelectedObject();
    int HandleKeyPress(int key);

    int rows;                   // 0x00
    int columns;                // 0x04
    int row;                    // 0x08
    int column;                 // 0x0C
    VIGUIObject ***objects;     // 0x10
};

class VIGUIPage {
public:
    void SelectObject(const char *name);
    void OnKeyDown(int key);

    char pad0[76];
    VIGUISelectionGrid grid;    // 0x4C
    int f60;
    VIWndGenericRenderer *renderer; // 0x64
};

void VIGUISelectionGrid::SelectObject(const char *name)
{
    if (name) {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                VIGUIObject *object = objects[i][j];
                if (object) {
                    const char *objectName = object->GetName();
                    if (objectName && strcmp(name, objectName) == 0) {
                        VIGUIObject *old = GetSelectedObject();
                        row = i;
                        column = j;
                        if (old != object && old)
                            old->SetSelected(false);
                        object->SetSelected(true);
                        return;
                    }
                }
            }
        }
    }
}

VIGUIObject *VIGUISelectionGrid::GetSelectedObject()
{
    VIGUIObject *object = 0;
    if (objects)
        object = objects[row][column];
    return object;
}

void VIGUIPage::SelectObject(const char *name)
{
    grid.SelectObject(name);
}

void VIGUIPage::OnKeyDown(int key)
{
    if (!renderer)
        return;
    VIStation *station = renderer->GetAppPtr();
    if (!station)
        return;
    VIUI *ui = &station->ui;
    int handled = 0;
    VIGUIObject *object = grid.GetSelectedObject();
    if (object)
        handled = object->OnKeyDown(key);
    if (handled)
        return;
    if (key == 135) {
        ui->SoundPlay((VIUISoundId)8);
        return renderer->GoBack();
    }
    int result = grid.HandleKeyPress(key);
    if (result == 0)
        ui->SoundPlay((VIUISoundId)11);
    else if (result == 1)
        ui->SoundPlay((VIUISoundId)9);
}

