// VIGUIDialog: its keys. The classes are partial.

extern "C" int strcmp(const char *a, const char *b);

enum VIUISoundId { VIUISOUND_BACK = 8, VIUISOUND_NO = 9, VIUISOUND_KEY = 11 };

class VIUI {
public:
    void SoundPlay(VIUISoundId sound);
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

class VIWndGenericRenderer : public VIWnd {
public:
    void ActionOccured(const char *action);
};

class VIUIWindow {
public:
    void Close(bool now);

    int unknown[92];
};

class VIGUIDialog {
public:
    void OnKeyDown(int key);

    int unknown0[25];
    VIWndGenericRenderer *renderer; // 0x064
    int unknown68[6];
    VIUIWindow window;          // 0x080
    unsigned short text[1024];  // 0x1F0
    char action[1024];          // 0x9F0
    int question;               // 0xDF0: with a yes and a no
    int lines;                  // 0xDF4
    int scroll;                 // 0xDF8
};

void VIGUIDialog::OnKeyDown(int key)
{
    if (!renderer)
        return;
    VIApp *app = renderer->GetAppPtr();
    if (!app)
        return;
    VIUI &ui = app->UI();
    if (question) {
        if (key == 135) {
            question = 0;
            ui.SoundPlay(VIUISOUND_BACK);
            window.Close(false);
        } else if (key == 134) {
            if (strcmp(action, "DisconnectConfirmed") == 0)
                renderer->ActionOccured(action);
        }
        return;
    }
    if (key == 134 || strcmp(action, "DisconnectConfirmed") == 0) {
        if (action[0]) {
            renderer->ActionOccured(action);
            return;
        }
    }
    if (key == 134 || key == 135) {
        ui.SoundPlay(VIUISOUND_BACK);
        window.Close(false);
    }
    if (key == 138) {
        if (scroll > 0) {
            scroll--;
            ui.SoundPlay(VIUISOUND_KEY);
        } else {
            ui.SoundPlay(VIUISOUND_NO);
        }
    }
    if (key == 139) {
        if (scroll < lines - 7) {
            scroll++;
            ui.SoundPlay(VIUISOUND_KEY);
        } else {
            ui.SoundPlay(VIUISOUND_NO);
        }
    }
}
