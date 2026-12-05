// Unit main/VIKeyboard.
#include "keyboard.h"

extern unsigned char USEnglishKbdMapTable[];    // 0x4A entries of 10 bytes: the key at 1, then the characters

VIKeyboard::VIKeyboard() { deadKey = -1; }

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
