// Small members of srs/VIConsole. The classes are partial: only the members these functions touch.

class VIKeyboard {
public:
    void Free();
};

class VIPad {
public:
    void Close();

    char pad0[0x60];
};

void VIStopKeyboardDriver();

class VIConsole {
public:
    int Close();

    VIPad pad;                  // 0x00
    VIKeyboard keyboard;        // 0x60
};

int VIConsole::Close()
{
    keyboard.Free();
    VIStopKeyboardDriver();
    pad.Close();
    return 0;
}
