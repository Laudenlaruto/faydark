// VIKeyboard: the keyboard; its keys wait in a queue until they are read.
#ifndef VIKEYBOARD_H
#define VIKEYBOARD_H

struct _lgKbdEvent;

struct VIConsoleKey {
    unsigned char code;         // 0x00
    unsigned char down;         // 0x01
    unsigned char unknown2[2];
};

class VIKeyboard {
public:
    VIKeyboard();
    ~VIKeyboard();
    int Init();
    void Free();
    int Read(VIConsoleKey &key);
    int PrepareQueueKeyEvent(VIConsoleKey *key);
    int CombineDeadkey(unsigned char code);
    int TranslateEvent(_lgKbdEvent *event);
    int QueueKeyEvent(VIConsoleKey *key);
    int DequeueKeyEvent(VIConsoleKey *key);

    int unknown0[134];
};

#endif
