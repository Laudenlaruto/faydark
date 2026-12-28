// VIStation: letting go, the end of the licence, and sounds that repeat. The classes are partial.

extern "C" {
void printf(const char *format, ...);
unsigned int VIHashResourceID(const char *name);
}

enum VIResourceType {};
enum VISOUNDCLASS {};

class VIWnd {
public:
    void SetFocus(VIWnd *child, bool on);
    void RemoveChild(VIWnd *child);
};
class VIWndEula { public: void Free(); };
class VIUI { public: void Close(); };
class VIScene { public: void Clear(); };
class VIXm { public: int SetRepeat(int on); };
class VISound { public: VIXm *AsXm(); };
class VISoundDevice {
public:
    void Close();
    VISound *Sound(int index);
    int Play(int sound, int priority, VISOUNDCLASS type);
    int SetVolume(int handle, float volume);
};
class VIDictionary {
public:
    void Clear();
    int Find(unsigned int id, VIResourceType &type, int &index);
};
class VICollide { public: void Close(); };
class VIFader { public: void Free(); };
class VIRaster { public: void Close(); };
class VIGUIObject { public: static void CleanUp(); };
class VIWindowManager { public: void Free(); };
class VIKeyboard { public: void Free(); };

class VIStation {
public:
    void Free();
    void End();
    void EulaComplete(unsigned char accepted);
    int RepeatSound(const char *name, float volume);

    char pad0[0x610];
    char raster[0x5270 - 0x610];        // 0x00610
    char collide[0x5690 - 0x5270];      // 0x05270
    char dictionary[0x56A8 - 0x5690];   // 0x05690
    char sound[0x6830 - 0x56A8];        // 0x056A8
    char scene[0xB3F0 - 0x6830];        // 0x06830
    char ui[0xB448 - 0xB3F0];           // 0x0B3F0
    char fader[0xB4D0 - 0xB448];        // 0x0B448
    char keyboard[0xB798 - 0xB4D0];     // 0x0B4D0
    char windows[0xB81C - 0xB798];      // 0x0B798
    char *current;                      // 0x0B81C
    char renderer[0xBD98 - 0xB820];     // 0x0B820
    int state;                          // 0x0BD98
    char padBD9C[0x15408 - 0xBD9C];
    char eula[0x15424 - 0x15408];       // 0x15408
    int eulaShown;                      // 0x15424
};

void VIStation::Free()
{
    ((VIWndEula *)eula)->Free();
    ((VIUI *)ui)->Close();
    printf("qaa54\n");
    ((VIScene *)scene)->Clear();
    printf("qaa\n");
    ((VISoundDevice *)sound)->Close();
    printf("qaa1\n");
    ((VIDictionary *)dictionary)->Clear();
    ((VICollide *)collide)->Close();
    ((VIFader *)fader)->Free();
    printf("qav\n");
    ((VIRaster *)raster)->Close();
    VIGUIObject::CleanUp();
    ((VIWindowManager *)windows)->Free();
    ((VIKeyboard *)keyboard)->Free();
}

void VIStation::EulaComplete(unsigned char accepted)
{
    if (accepted == 1) {
        eulaShown = 0;
        current = renderer;
        ((VIWnd *)windows)->SetFocus((VIWnd *)renderer, true);
    } else {
        End();
        current = 0;
        ((VIWnd *)windows)->SetFocus(0, true);
        state = 2;
    }
    ((VIWnd *)renderer)->RemoveChild((VIWnd *)eula);
}

int VIStation::RepeatSound(const char *name, float volume)
{
    VIResourceType type;
    int index;
    if (!((VIDictionary *)dictionary)->Find(VIHashResourceID(name), type, index))
        return 0;
    VISoundDevice *device = (VISoundDevice *)sound;
    VIXm *music = device->Sound(index)->AsXm();
    if (music)
        music->SetRepeat(1);
    int handle = device->Play(index, 127, (VISOUNDCLASS)0);
    if (handle >= 0)
        device->SetVolume(handle, volume);
    return handle;
}
