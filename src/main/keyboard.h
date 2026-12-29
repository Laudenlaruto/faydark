// The keyboard and the text chat built on it (unit main/keyboardGetNextKey).
#ifndef KEYBOARD_H
#define KEYBOARD_H

// The Snowblind keyboard driver.
struct VIConsoleKey {
#ifdef VIKEYBOARD_READ            // vikeyboardread.cpp
    unsigned char key;
#else
    signed char key;
#endif
    unsigned char flags;
};

struct _lgKbdEvent {
    char pad00[4];
    unsigned short code;        // 0x04: the key
    char pad06[2];
    unsigned short state;       // 0x08: bit 1 is the shift key
    unsigned short modifiers;   // 0x0A
#ifdef VIKEYBOARD_READ
    unsigned short pressed;     // 0x0C: 1 when it went down
    unsigned short pad0E;
#endif
};

// What the keyboard table remembers of a key.
struct VIKeyState {
    char ch;
    char flag;
};

class VIKeyboard {
public:
    int f00;                    // 0x00: 1 while the device is open
    int deadKey;                // 0x04: the device handle, -1 when closed
    VIConsoleKey *queue;        // 0x08
    int nmQueued;               // 0x0C
    VIKeyState keys[0x100];     // 0x10
    int deadAccent;             // 0x210: the accent typed, waiting for a letter
    int lastAccented;           // 0x214: the letter the last accent was typed with
    int CombineDeadkey(unsigned char ch);
    VIKeyboard();
    ~VIKeyboard();
    int Init();
    void Free();
    unsigned char TranslateEvent(_lgKbdEvent *e);
    void QueueKeyEvent(VIConsoleKey *k);
    void PrepareQueueKeyEvent(VIConsoleKey *k);
    int DequeueKeyEvent(VIConsoleKey *k);
    int Read(VIConsoleKey &k);
};

extern VIKeyboard vik;  // 0x8D86A0

// A chat message as sent over the network.
struct msg {
    unsigned char type;         // 0x00
    unsigned char b01;          // 0x01
    signed char b02;            // 0x02
    char data[0x7B];            // 0x03: data[0] is how many characters fit, then the text
};

extern msg outMsg;          // 0x8D88B8
extern msg inMsg[8];        // 0x8D8938: the last messages received, newest first
extern int msgTimeout[8];   // 0x8D8D28: per received message
extern int waiting;         // 0x486DAC
extern int dataHandle;      // 0x486DB0: the handle netRegisterMessageHandler gave textHandler

void *memcpy(void *dst, const void *src, unsigned int n);
int memcmp(const void *a, const void *b, unsigned int n);

void textHandler(unsigned char *data, int size);
int netRegisterMessageHandler(void (*handler)(unsigned char *, int));

extern int inesc;  // 0x4865D4: an escape was seen; the next key is a command key
int keyboardGetNextKey();
int keyboardGetNextTranslatedKey();

void keyboardFree();
void keyboardRestart();
void initOutMsg();
void textInitNet();

#endif
