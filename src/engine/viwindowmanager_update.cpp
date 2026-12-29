// VIWindowManager::Update: the keys and the buttons go to the window in front, and the windows are drawn. The classes are partial.

struct VIConsoleKey {
    unsigned char code;         // 0x00
    unsigned char down;         // 0x01
    unsigned char unknown2[2];
};

struct VIConsolePad {
    int unknown0;
    float buttons[20];          // 0x04
};

class VIKeyboard {
public:
    int Read(VIConsoleKey &key);
};

class VIPad {
public:
    int Read(VIConsolePad &pad);
};

class VIWnd {
public:
    static VIWnd *mFocus;

    int unknown0[7];
    int visible;                // 0x1C
    virtual ~VIWnd();           // vtable at 0x20
    virtual void OnDraw();
    virtual void OnTick();
    virtual void OnKeyUp(int key);
    virtual void OnKeyDown(int key);
};

#define PAD_KEYS 128

class VIWindowManager {
public:
    int Update();

    int unknown0[9];
    VIWnd *root;                // 0x24
    VIPad *pad;                 // 0x28
    VIKeyboard *keyboard;       // 0x2C
    VIConsolePad last;          // 0x30
};

int VIWindowManager::Update()
{
    VIConsoleKey key;
    VIConsolePad now;
    if (VIWnd::mFocus) {
        if (keyboard && keyboard->Read(key) == 1) {
            if (key.down) {
                if (VIWnd::mFocus)
                    VIWnd::mFocus->OnKeyDown(key.code);
            } else {
                if (VIWnd::mFocus)
                    VIWnd::mFocus->OnKeyUp(key.code);
            }
        }
        if (pad && pad->Read(now)) {
            for (int i = 0; i < 20; i++) {
                if ((last.buttons[i] != 0.0f) != (now.buttons[i] != 0.0f)) {
                    if (now.buttons[i] != 0.0f) {
                        if (VIWnd::mFocus)
                            VIWnd::mFocus->OnKeyDown(PAD_KEYS + i);
                    } else {
                        if (VIWnd::mFocus)
                            VIWnd::mFocus->OnKeyUp(PAD_KEYS + i);
                    }
                }
            }
            last = now;
        }
    }
    if (root && root->visible)
        root->OnDraw();
    return VIWnd::mFocus != 0;
}
