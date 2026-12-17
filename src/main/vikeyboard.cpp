// Unit main/VIKeyboard.
#include "keyboard.h"

extern unsigned char USEnglishKbdMapTable[];    // 0x4A entries of 10 bytes: the key at 1, then the characters

#define COMBINE(a, b) \
    case a:           \
        r = b;        \
        break;

// The accented letter made of the pending accent and a letter, or 0.
int VIKeyboard::CombineDeadkey(unsigned char ch)
{
    int r = 0;
    int c = ch & 0xFF;
    switch (deadAccent) {
    case 0x5E:
        switch (c) {
            COMBINE(0x61, 0xE2) COMBINE(0x41, 0xC2) COMBINE(0x65, 0xEA) COMBINE(0x45, 0xCA) COMBINE(0x69, 0xEE)
            COMBINE(0x49, 0xCE) COMBINE(0x6F, 0xF4) COMBINE(0x4F, 0xD4) COMBINE(0x75, 0xFB) COMBINE(0x55, 0xDB)
        }
        break;
    case 0xB4:
        switch (c) {
            COMBINE(0x61, 0xE1) COMBINE(0x41, 0xC1) COMBINE(0x65, 0xE9) COMBINE(0x45, 0xC9) COMBINE(0x69, 0xED)
            COMBINE(0x49, 0xCD) COMBINE(0x6F, 0xF3) COMBINE(0x4F, 0xD3) COMBINE(0x75, 0xFA) COMBINE(0x55, 0xDA)
            COMBINE(0x79, 0xFD) COMBINE(0x59, 0xDD)
        }
        break;
    case 0x60:
        switch (c) {
            COMBINE(0x61, 0xE0) COMBINE(0x41, 0xC0) COMBINE(0x65, 0xE8) COMBINE(0x45, 0xC8) COMBINE(0x69, 0xEC)
            COMBINE(0x49, 0xCC) COMBINE(0x6F, 0xF2) COMBINE(0x4F, 0xD2) COMBINE(0x75, 0xF9) COMBINE(0x55, 0xD9)
        }
        break;
    case 0xA8:
        switch (c) {
            COMBINE(0x61, 0xE4) COMBINE(0x41, 0xC4) COMBINE(0x65, 0xEB) COMBINE(0x45, 0xCB) COMBINE(0x69, 0xEF)
            COMBINE(0x49, 0xCF) COMBINE(0x6F, 0xF6) COMBINE(0x4F, 0xD6) COMBINE(0x75, 0xFC) COMBINE(0x55, 0xDC)
            COMBINE(0x79, 0xFF) COMBINE(0x59, 0xDF)
        }
        break;
    case 0x7E:
        switch (c) {
            COMBINE(0x61, 0xE3) COMBINE(0x41, 0xC3) COMBINE(0x6E, 0xF1) COMBINE(0x4E, 0xD1) COMBINE(0x6F, 0xF5)
            COMBINE(0x4F, 0xD5)
        }
        break;
    }
    return r;
}

extern "C" void lgKbMPrepareForRebootIOP(void);
extern "C" int lgKbMInit(int kbdCount, int mouseCount, int prio, void *timeFn);

int VIStartKeyboardDriver()
{
    return (lgKbMInit(1, 0, 0xF, 0) == 0) ? 0 : -1;
}

void VIStopKeyboardDriver()
{
    void (*fp)(void) = lgKbMPrepareForRebootIOP;
    fp();
}

VIKeyboard::VIKeyboard() { deadKey = -1; }

extern "C" int printf(const char *fmt, ...);
extern "C" int lgKbdClose(int handle);

// Closes the keyboard device (field 4 holds its handle) and forgets it.
void VIKeyboard::Free()
{
    printf("======= FREE KEYBOARD =======\n");
    if (deadKey != -1) {
        lgKbdClose(deadKey);
        deadKey = -1;
    }
}

// Turns a key event into a character through the US English table.
unsigned char VIKeyboard::TranslateEvent(_lgKbdEvent *e)
{
    unsigned char *t = USEnglishKbdMapTable;
    unsigned char r = 0;
    int i = 0;
    while (i < 0x4A) {
        if (e->code == t[1]) {
            unsigned short f = e->modifiers;
            if (f & 0x22)
                r = t[4];
            else if (f & 0x40)
                r = t[6];
            else
                r = t[2];
            if ((e->state & 2) && r >= 0x61 && r < 0x7B)
                r = (r + 0xE0) & 255;
            break;
        }
        t += 10;
        i++;
    }
    return r;
}

// Adds a key to the queue, while it is not full.
void VIKeyboard::QueueKeyEvent(VIConsoleKey *k)
{
    if (nmQueued < 0x80)
        queue[nmQueued++] = *k;
}
