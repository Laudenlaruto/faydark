// The keyboard and the text chat built on it (unit main/keyboardGetNextKey).
#ifndef KEYBOARD_H
#define KEYBOARD_H

// The Snowblind keyboard driver; its fields aren't identified yet.
class VIKeyboard {
public:
    char pad000[0x218];  // up to outMsg; big enough that it isn't addressed gp-relative
    void Init();
    void Free();
};

extern VIKeyboard vik;  // 0x8D86A0

// A chat message as sent over the network.
struct msg {
    unsigned char type;         // 0x00
    unsigned char b01;          // 0x01
    unsigned char pad02;
    unsigned char length;       // 0x03: how many characters it has room for
    unsigned char b04;          // 0x04
    char text[0x20];            // 0x05: the characters typed so far
};

extern msg outMsg;      // 0x8D88B8
extern int dataHandle;  // 0x486DB0: the handle netRegisterMessageHandler gave textHandler

void textHandler(unsigned char *data, int size);
int netRegisterMessageHandler(void (*handler)(unsigned char *, int));

void keyboardFree();
void keyboardRestart();
void initOutMsg();
void textInitNet();

#endif
